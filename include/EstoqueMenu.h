#ifndef ESTOQUE_MENU_H
#define ESTOQUE_MENU_H

#include <string>

#include "MovimentacaoEstoqueRepository.h"
#include "ProdutoRepository.h"

class EstoqueMenu
{
public:
    EstoqueMenu(
        ProdutoRepository& produtoRepository,
        MovimentacaoEstoqueRepository& movimentacaoRepository
    );

    void executar();

private:
    ProdutoRepository& produtoRepository_;
    MovimentacaoEstoqueRepository& movimentacaoRepository_;

    void registrarEntrada();
    void registrarSaida();
    void listarMovimentacoes();

    static int lerInteiro(const std::string& mensagem);
    static const char* tipoParaTexto(TipoMovimentacao tipo);
};

#endif