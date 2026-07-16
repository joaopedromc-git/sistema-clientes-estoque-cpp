#include <exception>
#include <iostream>

#include "ClienteMenu.h"
#include "ClienteRepository.h"
#include "EstoqueMenu.h"
#include "MovimentacaoEstoqueRepository.h"
#include "RelatorioMenu.h"
#include "RelatorioCsvExporter.h"
#include "RelatorioRepository.h"
#include "Database.h"
#include "ProdutoMenu.h"
#include "ProdutoRepository.h"
#include "SistemaMenu.h"

int main()
{
    try
    {
        Database database;

        ProdutoRepository produtoRepository{
            database
        };

        ClienteRepository clienteRepository{
            database
        };
        
        MovimentacaoEstoqueRepository movimentacaoRepository{
        database
        };

        RelatorioRepository relatorioRepository{
            database
        };

        RelatorioCsvExporter relatorioExporter{
            relatorioRepository
        };

        ProdutoMenu produtoMenu{
            produtoRepository
        };

        ClienteMenu clienteMenu{
            clienteRepository
        };
        
        EstoqueMenu estoqueMenu{
        produtoRepository,
        movimentacaoRepository
        };

        RelatorioMenu relatorioMenu{
            relatorioRepository,
            relatorioExporter
        };

        SistemaMenu sistemaMenu{
            produtoMenu,
            clienteMenu,
            estoqueMenu,
            relatorioMenu
        };
        
        sistemaMenu.executar();

        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Erro ao iniciar o sistema: "
                  << error.what()
                  << '\n';

        return 1;
    }

}