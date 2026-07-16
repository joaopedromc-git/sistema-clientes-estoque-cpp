#include "SistemaMenu.h"

#include <iostream>
#include <stdexcept>

SistemaMenu::SistemaMenu(
    ProdutoMenu& produtoMenu,
    ClienteMenu& clienteMenu,
    EstoqueMenu& estoqueMenu,
    RelatorioMenu& relatorioMenu
)
    : produtoMenu_{produtoMenu},
      clienteMenu_{clienteMenu},
      estoqueMenu_{estoqueMenu},
      relatorioMenu_{relatorioMenu}
{
}

void SistemaMenu::executar()
{
    int opcao = 0;

    do
    {
        std::cout << "\n====================================\n";
        std::cout << "       SISTEMA DE GESTAO DE VENDAS\n";
        std::cout << "====================================\n";
        std::cout << "1. Gerenciar produtos\n";
        std::cout << "2. Gerenciar clientes\n";
        std::cout << "3. Gerenciar estoque\n";
        std::cout << "4. Relatorios\n";
        std::cout << "5. Encerrar\n";

        opcao = lerInteiro("Escolha uma opcao: ");
        
        std::cout << "\n====================================\n";

        switch (opcao)
        {
            case 1:
                produtoMenu_.executar();
                break;

            case 2:
                clienteMenu_.executar();
                break;

            case 3:
                estoqueMenu_.executar();
                break;

            case 4:
                relatorioMenu_.executar();
                break;

            case 5:
                std::cout << "Sistema encerrado.\n";
                break;

            default:
                std::cout << "Opcao invalida.\n";
        }
    } while (opcao != 5);
}

int SistemaMenu::lerInteiro(
    const std::string& mensagem
)
{
    while (true)
    {
        std::cout << mensagem;

        std::string entrada;
        std::getline(std::cin, entrada);

        try
        {
            std::size_t posicao = 0;

            const int valor = std::stoi(
                entrada,
                &posicao
            );

            if (posicao != entrada.size())
            {
                throw std::invalid_argument{
                    "Entrada invalida"
                };
            }

            return valor;
        }
        catch (const std::exception&)
        {
            std::cout << "Digite um numero inteiro valido.\n";
        }
    }
}