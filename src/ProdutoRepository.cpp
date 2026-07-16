#include "ProdutoRepository.h"

#include <stdexcept>

ProdutoRepository::ProdutoRepository(Database& database)
    : database_{database}
{
}

std::vector<Produto> ProdutoRepository::listarTodos()
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            SELECT
                id,
                nome,
                descricao,
                preco,
                estoque,
                estoque_minimo,
                ativo
            FROM produtos
            ORDER BY id
        )"
    );

    std::vector<Produto> produtos;
    produtos.reserve(result.size());

    for (const pqxx::row& row : result)
    {
        produtos.push_back(
            mapearProduto(row)
        );
    }

    transaction.commit();

    return produtos;
}

std::optional<Produto> ProdutoRepository::buscarPorId(int id)
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            SELECT
                id,
                nome,
                descricao,
                preco,
                estoque,
                estoque_minimo,
                ativo
            FROM produtos
            WHERE id = $1
        )",
        pqxx::params{id}
    );

    if (result.empty())
    {
        transaction.commit();
        return std::nullopt;
    }

    Produto produto = mapearProduto(result[0]);

    transaction.commit();

    return produto;
}

Produto ProdutoRepository::cadastrar(
    const std::string& nome,
    const std::string& descricao,
    double preco,
    int estoque
)
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            INSERT INTO produtos (
                nome,
                descricao,
                preco,
                estoque
            )
            VALUES ($1, $2, $3, $4)
            RETURNING
                id,
                nome,
                descricao,
                preco,
                estoque,
                estoque_minimo,
                ativo
        )",
        pqxx::params{
            nome,
            descricao,
            preco,
            estoque
        }
    );

    if (result.size() != 1)
    {
        throw std::runtime_error(
            "O banco nao retornou o produto cadastrado."
        );
    }

    Produto produto = mapearProduto(result[0]);

    transaction.commit();

    return produto;
}

bool ProdutoRepository::atualizarEstoqueMinimo(
    int id,
    int estoqueMinimo
)
{
    if (estoqueMinimo < 0)
    {
        throw std::invalid_argument(
            "O estoque minimo nao pode ser negativo."
        );
    }

    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            UPDATE produtos
            SET estoque_minimo = $1
            WHERE id = $2
            RETURNING id
        )",
        pqxx::params{
            estoqueMinimo,
            id
        }
    );

    transaction.commit();

    return !result.empty();
}

Produto ProdutoRepository::mapearProduto(
    const pqxx::row& row
)
{
    const std::string descricao =
        row["descricao"].is_null()
            ? std::string{}
            : row["descricao"].as<std::string>();

    return Produto{
        row["id"].as<int>(),
        row["nome"].as<std::string>(),
        descricao,
        row["preco"].as<double>(),
        row["estoque"].as<int>(),
        row["estoque_minimo"].as<int>(),
        row["ativo"].as<bool>()
    };
}