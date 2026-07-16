#ifndef PRODUTO_REPOSITORY_H
#define PRODUTO_REPOSITORY_H

#include <optional>
#include <string>
#include <vector>

#include "Database.h"
#include "Produto.h"

class ProdutoRepository
{
public:
    explicit ProdutoRepository(Database& database);

    std::vector<Produto> listarTodos();

    std::optional<Produto> buscarPorId(int id);

    Produto cadastrar(
        const std::string& nome,
        const std::string& descricao,
        double preco,
        int estoque
    );

    bool atualizar(
        int id,
        const std::string& nome,
        const std::string& descricao,
        double preco
    );

    bool atualizarEstoqueMinimo(
        int id,
        int estoqueMinimo
    );

    bool inativar(int id);

private:
    Database& database_;

    static Produto mapearProduto(const pqxx::row& row);
};

#endif