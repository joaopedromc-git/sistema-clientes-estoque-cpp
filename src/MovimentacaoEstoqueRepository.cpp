#include "MovimentacaoEstoqueRepository.h"

#include <optional>
#include <stdexcept>
#include <string>

MovimentacaoEstoqueRepository::
MovimentacaoEstoqueRepository(Database& database)
    : database_{database}
{
}

MovimentacaoEstoque
MovimentacaoEstoqueRepository::registrarEntrada(
    int produtoId,
    int quantidade,
    const std::string& observacao
)
{
    return registrar(
        produtoId,
        TipoMovimentacao::Entrada,
        quantidade,
        observacao
    );
}

MovimentacaoEstoque
MovimentacaoEstoqueRepository::registrarSaida(
    int produtoId,
    int quantidade,
    const std::string& observacao
)
{
    return registrar(
        produtoId,
        TipoMovimentacao::Saida,
        quantidade,
        observacao
    );
}

MovimentacaoEstoque
MovimentacaoEstoqueRepository::registrar(
    int produtoId,
    TipoMovimentacao tipo,
    int quantidade,
    const std::string& observacao
)
{
    if (quantidade <= 0)
    {
        throw std::invalid_argument(
            "A quantidade deve ser maior que zero."
        );
    }

    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result produtoResult =
        transaction.exec(
            R"(
                SELECT
                    estoque,
                    ativo
                FROM produtos
                WHERE id = $1
                FOR UPDATE
            )",
            pqxx::params{produtoId}
        );

    if (produtoResult.empty())
    {
        throw std::invalid_argument(
            "Produto nao encontrado."
        );
    }

    if (!produtoResult[0]["ativo"].as<bool>())
    {
        throw std::logic_error(
            "Nao e possivel movimentar um produto inativo."
        );
    }

    const int estoqueAtual =
        produtoResult[0]["estoque"].as<int>();

    int novoEstoque = estoqueAtual;

    if (tipo == TipoMovimentacao::Entrada)
    {
        novoEstoque += quantidade;
    }
    else
    {
        if (quantidade > estoqueAtual)
        {
            throw std::logic_error(
                "Estoque insuficiente para realizar a saida."
            );
        }

        novoEstoque -= quantidade;
    }

    transaction.exec(
        R"(
            UPDATE produtos
            SET estoque = $1
            WHERE id = $2
        )",
        pqxx::params{
            novoEstoque,
            produtoId
        }
    );

    const std::string tipoTexto =
        tipo == TipoMovimentacao::Entrada
            ? "ENTRADA"
            : "SAIDA";

    const pqxx::result movimentacaoResult =
        transaction.exec(
            R"(
                INSERT INTO movimentacoes_estoque (
                    produto_id,
                    tipo,
                    quantidade,
                    observacao
                )
                VALUES (
                    $1,
                    $2,
                    $3,
                    NULLIF($4, '')
                )
                RETURNING
                    id,
                    produto_id,
                    tipo,
                    quantidade,
                    observacao,
                    TO_CHAR(
                        data_movimentacao,
                        'DD/MM/YYYY HH24:MI'
                    ) AS data_movimentacao
            )",
            pqxx::params{
                produtoId,
                tipoTexto,
                quantidade,
                observacao
            }
        );

    MovimentacaoEstoque movimentacao =
        mapear(movimentacaoResult[0]);

    transaction.commit();

    return movimentacao;
}

std::vector<MovimentacaoEstoque>
MovimentacaoEstoqueRepository::listarPorProduto(
    int produtoId
)
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result =
        transaction.exec(
            R"(
                SELECT
                    id,
                    produto_id,
                    tipo,
                    quantidade,
                    observacao,
                    TO_CHAR(
                        data_movimentacao,
                        'DD/MM/YYYY HH24:MI'
                    ) AS data_movimentacao
                FROM movimentacoes_estoque
                WHERE produto_id = $1
                ORDER BY data_movimentacao DESC, id DESC
            )",
            pqxx::params{produtoId}
        );

    std::vector<MovimentacaoEstoque> movimentacoes;
    movimentacoes.reserve(result.size());

    for (const pqxx::row& row : result)
    {
        movimentacoes.push_back(
            mapear(row)
        );
    }

    transaction.commit();

    return movimentacoes;
}

MovimentacaoEstoque
MovimentacaoEstoqueRepository::mapear(
    const pqxx::row& row
)
{
    const std::string tipoTexto =
        row["tipo"].as<std::string>();

    const TipoMovimentacao tipo =
        tipoTexto == "ENTRADA"
            ? TipoMovimentacao::Entrada
            : TipoMovimentacao::Saida;

    const std::optional<std::string> observacao =
        row["observacao"].is_null()
            ? std::nullopt
            : std::optional<std::string>{
                  row["observacao"].as<std::string>()
              };

    return MovimentacaoEstoque{
        row["id"].as<int>(),
        row["produto_id"].as<int>(),        
        tipo,
        row["quantidade"].as<int>(),
        observacao,
        row["data_movimentacao"].as<std::string>()
    };
}