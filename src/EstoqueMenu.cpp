#include "EstoqueMenu.h"

#include <iostream>
#include <stdexcept>
#include <vector>

EstoqueMenu::EstoqueMenu(
    ProdutoRepository& produtoRepository,
    MovimentacaoEstoqueRepository& movimentacaoRepository
)
    : produtoRepository_{produtoRepository},
      movimentacaoRepository_{movimentacaoRepository}
{
}

void EstoqueMenu::executar()
{
    int opcao = 0;

    do
    {
        std::cout << "\n====================================\n";
        std::cout << "       GERENCIAMENTO DE ESTOQUE\n";
        std::cout << "====================================\n";
        std::cout << "1. Registrar entrada\n";
        std::cout << "2. Registrar saida\n";
        std::cout << "3. Consultar movimentacoes\n";
        std::cout << "4. Voltar\n";

        opcao = lerInteiro("Escolha uma opcao: ");

        try
        {
            switch (opcao)
            {
                case 1:
                    registrarEntrada();
                    break;

                case 2:
                    registrarSaida();
                    break;

                case 3:
                    listarMovimentacoes();
                    break;

                case 4:
                    break;

                default:
                    std::cout << "Opcao invalida.\n";
            }
        }
        catch (const std::exception& error)
        {
            std::cerr << "Erro: "
                      << error.what()
                      << '\n';
        }

    } while (opcao != 4);
}

void EstoqueMenu::registrarEntrada()
{
    const int produtoId =
        lerInteiro("ID do produto: ");

    const std::optional<Produto> produto =
        produtoRepository_.buscarPorId(produtoId);

    if (!produto.has_value())
    {
        std::cout << "Produto nao encontrado.\n";
        return;
    }

    const int quantidade =
        lerInteiro("Quantidade de entrada: ");

    if (quantidade <= 0)
    {
        throw std::invalid_argument(
            "A quantidade deve ser maior que zero."
        );
    }

    std::string observacao;

    std::cout << "Observacao, opcional: ";
    std::getline(std::cin, observacao);

    movimentacaoRepository_.registrarEntrada(
        produtoId,
        quantidade,
        observacao
    );

    const std::optional<Produto> produtoAtualizado =
        produtoRepository_.buscarPorId(produtoId);

    std::cout << "\nEntrada registrada com sucesso.\n";
    std::cout << "Produto: "
              << produto->getNome()
              << '\n';

    if (produtoAtualizado.has_value())
    {
        std::cout << "Estoque atual: "
                  << produtoAtualizado->getEstoque()
                  << '\n';
    }
}

void EstoqueMenu::registrarSaida()
{
    const int produtoId =
        lerInteiro("ID do produto: ");

    const std::optional<Produto> produto =
        produtoRepository_.buscarPorId(produtoId);

    if (!produto.has_value())
    {
        std::cout << "Produto nao encontrado.\n";
        return;
    }

    std::cout << "Produto: "
              << produto->getNome()
              << '\n';

    std::cout << "Estoque atual: "
              << produto->getEstoque()
              << '\n';

    const int quantidade =
        lerInteiro("Quantidade de saida: ");

    if (quantidade <= 0)
    {
        throw std::invalid_argument(
            "A quantidade deve ser maior que zero."
        );
    }

    std::string observacao;

    std::cout << "Observacao, opcional: ";
    std::getline(std::cin, observacao);

    movimentacaoRepository_.registrarSaida(
        produtoId,
        quantidade,
        observacao
    );

    const std::optional<Produto> produtoAtualizado =
        produtoRepository_.buscarPorId(produtoId);

    std::cout << "\nSaida registrada com sucesso.\n";

    if (produtoAtualizado.has_value())
    {
        std::cout << "Estoque atual: "
                  << produtoAtualizado->getEstoque()
                  << '\n';
    }
}

void EstoqueMenu::listarMovimentacoes()
{
    const int produtoId =
        lerInteiro("ID do produto: ");

    const std::optional<Produto> produto =
        produtoRepository_.buscarPorId(produtoId);

    if (!produto.has_value())
    {
        std::cout << "Produto nao encontrado.\n";
        return;
    }

    const std::vector<MovimentacaoEstoque> movimentacoes =
        movimentacaoRepository_.listarPorProduto(produtoId);

    std::cout << "\nProduto: "
              << produto->getNome()
              << '\n';

    std::cout << "Estoque atual: "
              << produto->getEstoque()
              << '\n';

    if (movimentacoes.empty())
    {
        std::cout << "Nenhuma movimentacao registrada.\n";
        return;
    }

    for (const MovimentacaoEstoque& movimentacao : movimentacoes)
    {
        std::cout << "\nID: "
                  << movimentacao.getId();

        std::cout << "\nTipo: "
                  << tipoParaTexto(
                         movimentacao.getTipo()
                     );

        std::cout << "\nQuantidade: "
                  << movimentacao.getQuantidade();

        std::cout << "\nObservacao: "
                  << movimentacao
                         .getObservacao()
                         .value_or("Nao informada");

        std::cout << "\nData: "
                  << movimentacao.getDataMovimentacao();

        std::cout << "\n------------------------------------\n";
    }
}

int EstoqueMenu::lerInteiro(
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

            const int valor =
                std::stoi(entrada, &posicao);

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

const char* EstoqueMenu::tipoParaTexto(
    TipoMovimentacao tipo
)
{
    return tipo == TipoMovimentacao::Entrada
        ? "ENTRADA"
        : "SAIDA";
}