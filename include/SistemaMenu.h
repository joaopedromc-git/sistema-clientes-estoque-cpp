#ifndef SISTEMA_MENU_H
#define SISTEMA_MENU_H

#include <string>

#include "ClienteMenu.h"
#include "EstoqueMenu.h"
#include "RelatorioMenu.h"
#include "ProdutoMenu.h"

class SistemaMenu
{
public:
        SistemaMenu(
        ProdutoMenu& produtoMenu,
        ClienteMenu& clienteMenu,
        EstoqueMenu& estoqueMenu,
        RelatorioMenu& relatorioMenu
    );
    void executar();

private:
    ProdutoMenu& produtoMenu_;
    ClienteMenu& clienteMenu_;
    EstoqueMenu& estoqueMenu_;
    RelatorioMenu& relatorioMenu_;

    static int lerInteiro(const std::string& mensagem);
};

#endif