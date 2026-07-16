#include "ClienteRepository.h"

#include <optional>
#include <stdexcept>
#include <string>

ClienteRepository::ClienteRepository(Database& database)
    : database_{database}
{
}

std::vector<Cliente> ClienteRepository::listarTodos()
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            SELECT
                id,
                nome,
                email,
                telefone,
                TO_CHAR(
                    data_cadastro,
                    'DD/MM/YYYY HH24:MI'
                ) AS data_cadastro
            FROM clientes
            ORDER BY nome
        )"
    );

    std::vector<Cliente> clientes;
    clientes.reserve(result.size());

    for (const pqxx::row& row : result)
    {
        clientes.push_back(
            mapearCliente(row)
        );
    }

    transaction.commit();

    return clientes;
}

std::optional<Cliente> ClienteRepository::buscarPorId(int id)
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            SELECT
                id,
                nome,
                email,
                telefone,
                TO_CHAR(
                    data_cadastro,
                    'DD/MM/YYYY HH24:MI'
                ) AS data_cadastro
            FROM clientes
            WHERE id = $1
        )",
        pqxx::params{id}
    );

    if (result.empty())
    {
        transaction.commit();
        return std::nullopt;
    }

    Cliente cliente = mapearCliente(result[0]);

    transaction.commit();

    return cliente;
}

Cliente ClienteRepository::cadastrar(
    const std::string& nome,
    const std::string& email,
    const std::string& telefone
)
{
    try
    {
        pqxx::work transaction{
            database_.getConnection()
        };

        const pqxx::result result = transaction.exec(
            R"(
                INSERT INTO clientes (
                    nome,
                    email,
                    telefone
                )
                VALUES (
                    $1,
                    NULLIF($2, ''),
                    NULLIF($3, '')
                )
                RETURNING
                    id,
                    nome,
                    email,
                    telefone,
                    TO_CHAR(
                        data_cadastro,
                        'DD/MM/YYYY HH24:MI'
                    ) AS data_cadastro
            )",
            pqxx::params{
                nome,
                email,
                telefone
            }
        );

        Cliente cliente =
            mapearCliente(result[0]);

        transaction.commit();

        return cliente;
    }
    catch (const pqxx::unique_violation&)
    {
        throw std::invalid_argument(
            "Ja existe um cliente com este email."
        );
    }
}

std::vector<Cliente>
ClienteRepository::buscarPorNome(
    const std::string& nome
)
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            SELECT
                id,
                nome,
                email,
                telefone,
                TO_CHAR(
                    data_cadastro,
                    'DD/MM/YYYY HH24:MI'
                ) AS data_cadastro
            FROM clientes
            WHERE nome ILIKE '%' || $1 || '%'
            ORDER BY nome
        )",
        pqxx::params{nome}
    );

    std::vector<Cliente> clientes;
    clientes.reserve(result.size());

    for (const pqxx::row& row : result)
    {
        clientes.push_back(
            mapearCliente(row)
        );
    }

    transaction.commit();

    return clientes;
}

bool ClienteRepository::atualizar(
    int id,
    const std::string& nome,
    const std::string& email,
    const std::string& telefone
)
{
    try
    {
        pqxx::work transaction{
            database_.getConnection()
        };

        const pqxx::result result = transaction.exec(
            R"(
                UPDATE clientes
                SET
                    nome = $1,
                    email = NULLIF($2, ''),
                    telefone = NULLIF($3, '')
                WHERE id = $4
                RETURNING id
            )",
            pqxx::params{
                nome,
                email,
                telefone,
                id
            }
        );

        transaction.commit();

        return !result.empty();
    }
    catch (const pqxx::unique_violation&)
    {
        throw std::invalid_argument(
            "Ja existe outro cliente com este email."
        );
    }
}

bool ClienteRepository::remover(int id)
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            DELETE FROM clientes
            WHERE id = $1
            RETURNING id
        )",
        pqxx::params{id}
    );

    transaction.commit();

    return !result.empty();
}
    
Cliente ClienteRepository::mapearCliente(
    const pqxx::row& row
)
{
    const std::optional<std::string> email =
        row["email"].is_null()
            ? std::nullopt
            : std::optional<std::string>{
                  row["email"].as<std::string>()
              };

    const std::optional<std::string> telefone =
        row["telefone"].is_null()
            ? std::nullopt
            : std::optional<std::string>{
                  row["telefone"].as<std::string>()
              };

    return Cliente{
        row["id"].as<int>(),
        row["nome"].as<std::string>(),
        email,
        telefone,
        row["data_cadastro"].as<std::string>()
    };
}