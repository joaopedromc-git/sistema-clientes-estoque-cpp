#ifndef MOVIMENTACAO_ESTOQUE_REPOSITORY_H
#define MOVIMENTACAO_ESTOQUE_REPOSITORY_H

#include <string>
#include <vector>

#include "Database.h"
#include "MovimentacaoEstoque.h"

class MovimentacaoEstoqueRepository
{
public:
    explicit MovimentacaoEstoqueRepository(
        Database& database
    );

    MovimentacaoEstoque registrarEntrada(
        int produtoId,
        int quantidade,
        const std::string& observacao
    );

    MovimentacaoEstoque registrarSaida(
        int produtoId,
        int quantidade,
        const std::string& observacao
    );

    std::vector<MovimentacaoEstoque>
    listarPorProduto(int produtoId);

private:
    Database& database_;

    MovimentacaoEstoque registrar(
        int produtoId,
        TipoMovimentacao tipo,
        int quantidade,
        const std::string& observacao
    );

    static MovimentacaoEstoque mapear(
        const pqxx::row& row
    );
};

#endif