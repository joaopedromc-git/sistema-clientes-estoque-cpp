#include "RelatorioRepository.h"

RelatorioRepository::RelatorioRepository(
    Database& database
)
    : database_{database}
{
}

ResumoEstoque
RelatorioRepository::obterResumoEstoque()
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::row row = transaction.exec1(
        R"(
            SELECT
                COUNT(*) FILTER (
                    WHERE ativo = TRUE
                ) AS total_produtos,

                COALESCE(
                    SUM(estoque) FILTER (
                        WHERE ativo = TRUE
                    ),
                    0
                ) AS total_unidades,

                COALESCE(
                    SUM(preco * estoque) FILTER (
                        WHERE ativo = TRUE
                    ),
                    0
                ) AS valor_total
            FROM produtos
        )"
    );

    ResumoEstoque resumo{
        row["total_produtos"].as<long long>(),
        row["total_unidades"].as<long long>(),
        row["valor_total"].as<double>()
    };

    transaction.commit();

    return resumo;
}

std::vector<MovimentacaoRecente>
RelatorioRepository::listarMovimentacoesRecentes(
    int limite
)
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            SELECT
                m.id,
                p.nome AS produto,
                m.tipo,
                m.quantidade,
                m.observacao,
                TO_CHAR(
                    m.data_movimentacao,
                    'DD/MM/YYYY HH24:MI'
                ) AS data
            FROM movimentacoes_estoque m
            INNER JOIN produtos p
                ON p.id = m.produto_id
            ORDER BY
                m.data_movimentacao DESC,
                m.id DESC
            LIMIT $1
        )",
        pqxx::params{limite}
    );

    std::vector<MovimentacaoRecente> movimentacoes;
    movimentacoes.reserve(result.size());

    for (const pqxx::row& row : result)
    {
        const std::optional<std::string> observacao =
            row["observacao"].is_null()
                ? std::nullopt
                : std::optional<std::string>{
                      row["observacao"].as<std::string>()
                  };

        movimentacoes.push_back(
            MovimentacaoRecente{
                row["id"].as<int>(),
                row["produto"].as<std::string>(),
                row["tipo"].as<std::string>(),
                row["quantidade"].as<int>(),
                observacao,
                row["data"].as<std::string>()
            }
        );
    }

    transaction.commit();

    return movimentacoes;
}

ResumoClientes
RelatorioRepository::obterResumoClientes()
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::row row = transaction.exec1(
        R"(
            SELECT
                COUNT(*) AS total_clientes,

                COUNT(*) FILTER (
                    WHERE data_cadastro >=
                        CURRENT_TIMESTAMP - INTERVAL '30 days'
                ) AS clientes_ultimos_30_dias
            FROM clientes
        )"
    );

    ResumoClientes resumo{
        row["total_clientes"].as<long long>(),
        row["clientes_ultimos_30_dias"].as<long long>()
    };

    transaction.commit();

    return resumo;
}

std::vector<ClienteRecente>
RelatorioRepository::listarClientesRecentes(
    int limite
)
{
    if (limite <= 0)
    {
        throw std::invalid_argument(
            "O limite deve ser maior que zero."
        );
    }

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
            ORDER BY
                data_cadastro DESC,
                id DESC
            LIMIT $1
        )",
        pqxx::params{limite}
    );

    std::vector<ClienteRecente> clientes;
    clientes.reserve(result.size());

    for (const pqxx::row& row : result)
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

        clientes.push_back(
            ClienteRecente{
                row["id"].as<int>(),
                row["nome"].as<std::string>(),
                email,
                telefone,
                row["data_cadastro"].as<std::string>()
            }
        );
    }

    transaction.commit();

    return clientes;
}

std::vector<ProdutoMaisSaida>
RelatorioRepository::listarProdutosComMaisSaidas(
    int limite
)
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            SELECT
                p.id AS produto_id,
                p.nome,
                SUM(m.quantidade) AS total_saidas
            FROM movimentacoes_estoque m
            INNER JOIN produtos p
                ON p.id = m.produto_id
            WHERE m.tipo = 'SAIDA'
            GROUP BY
                p.id,
                p.nome
            ORDER BY
                total_saidas DESC,
                p.nome ASC
            LIMIT $1
        )",
        pqxx::params{limite}
    );

    std::vector<ProdutoMaisSaida> produtos;
    produtos.reserve(result.size());

    for (const pqxx::row& row : result)
    {
        produtos.push_back(
            ProdutoMaisSaida{
                row["produto_id"].as<int>(),
                row["nome"].as<std::string>(),
                row["total_saidas"].as<long long>()
            }
        );
    }

    transaction.commit();

    return produtos;
}

std::vector<ProdutoEstoqueBaixo>
RelatorioRepository::listarProdutosEstoqueBaixo()
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            SELECT
                id,
                nome,
                estoque,
                estoque_minimo
            FROM produtos
            WHERE ativo = TRUE
              AND estoque <= estoque_minimo
            ORDER BY estoque ASC, nome ASC
        )"
    );

    std::vector<ProdutoEstoqueBaixo> produtos;
    produtos.reserve(result.size());

    for (const pqxx::row& row : result)
    {
        produtos.push_back(
            ProdutoEstoqueBaixo{
                row["id"].as<int>(),
                row["nome"].as<std::string>(),
                row["estoque"].as<int>(),
                row["estoque_minimo"].as<int>()
            }
        );
    }

    transaction.commit();

    return produtos;
}