#ifndef PRODUTO_MENU_H
#define PRODUTO_MENU_H

#include <string>

#include "ProdutoRepository.h"

class ProdutoMenu
{
public:
    explicit ProdutoMenu(ProdutoRepository& repository);

    void executar();
    void configurarEstoqueMinimo();

private:
    ProdutoRepository& repository_;

    void listarProdutos();
    void buscarProduto();
    void cadastrarProduto();
    void editarProduto();
    void exibirMovimentacoesRecentes();
    void exibirProdutosComMaisSaidas();
    void inativarProduto();

    static int lerInteiro(const std::string& mensagem);
    static double lerDecimal(const std::string& mensagem);
};

#endif