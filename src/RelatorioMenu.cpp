#include "RelatorioMenu.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

RelatorioMenu::RelatorioMenu(
    RelatorioRepository& repository,
    RelatorioCsvExporter& exporter
)
    : repository_{repository},
      exporter_{exporter}
{
}

void RelatorioMenu::executar()
{
    int opcao = 0;

    do
    {
        std::cout << "\n====================================\n";
        std::cout << "             RELATORIOS\n";
        std::cout << "====================================\n";
        std::cout << "1. Resumo do estoque\n";
        std::cout << "2. Produtos com estoque baixo\n";
        std::cout << "3. Movimentacoes recentes\n";
        std::cout << "4. Produtos com mais saidas\n";
        std::cout << "5. Resumo de clientes\n";
        std::cout << "6. Clientes cadastrados recentemente\n";
        std::cout << "7. Exportar relatorios para CSV\n";
        std::cout << "8. Voltar\n";

        opcao = lerInteiro("Escolha uma opcao: ");

        try
        {
            switch (opcao)
            {
                case 1:
                    exibirResumoEstoque();
                    break;

                case 2:
                    exibirProdutosEstoqueBaixo();
                    break;

                case 3:
                    exibirMovimentacoesRecentes();
                    break;

                case 4:
                    exibirProdutosComMaisSaidas();
                    break;

                case 5:
                    exibirResumoClientes();
                    break;

                case 6:
                    exibirClientesRecentes();
                    break;

                case 7:
                    exportarRelatorios();
                    break;

                case 8:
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

    } while (opcao != 8);
}

void RelatorioMenu::exibirResumoClientes()
{
    const ResumoClientes resumo =
        repository_.obterResumoClientes();

    std::cout << "\nTotal de clientes: "
              << resumo.totalClientes;

    std::cout << "\nCadastrados nos ultimos 30 dias: "
              << resumo.clientesUltimos30Dias
              << '\n';
}

void RelatorioMenu::exibirClientesRecentes()
{
    const std::vector<ClienteRecente> clientes =
        repository_.listarClientesRecentes();

    if (clientes.empty())
    {
        std::cout << "Nenhum cliente cadastrado.\n";
        return;
    }

    for (const ClienteRecente& cliente : clientes)
    {
        std::cout << "\nID: "
                  << cliente.id;

        std::cout << "\nNome: "
                  << cliente.nome;

        std::cout << "\nEmail: "
                  << cliente.email.value_or(
                         "Nao informado"
                     );

        std::cout << "\nTelefone: "
                  << cliente.telefone.value_or(
                         "Nao informado"
                     );

        std::cout << "\nData de cadastro: "
                  << cliente.dataCadastro;

        std::cout
            << "\n------------------------------------\n";
    }
}

void RelatorioMenu::exportarRelatorios()
{
    const std::vector<std::string> arquivos =
        exporter_.exportarTodos();

    std::cout
        << "\nRelatorios exportados com sucesso:\n";

    for (const std::string& arquivo : arquivos)
    {
        std::cout << "- " << arquivo << '\n';
    }
}

void RelatorioMenu::exibirMovimentacoesRecentes()
{
    const std::vector<MovimentacaoRecente> movimentacoes =
        repository_.listarMovimentacoesRecentes();

    if (movimentacoes.empty())
    {
        std::cout << "Nenhuma movimentacao registrada.\n";
        return;
    }

    for (const MovimentacaoRecente& movimentacao : movimentacoes)
    {
        std::cout << "\nID: "
                  << movimentacao.id;

        std::cout << "\nProduto: "
                  << movimentacao.produto;

        std::cout << "\nTipo: "
                  << movimentacao.tipo;

        std::cout << "\nQuantidade: "
                  << movimentacao.quantidade;

        std::cout << "\nObservacao: "
                  << movimentacao.observacao.value_or(
                         "Nao informada"
                     );

        std::cout << "\nData: "
                  << movimentacao.data;

        std::cout
            << "\n------------------------------------\n";
    }
}

void RelatorioMenu::exibirProdutosComMaisSaidas()
{
    const std::vector<ProdutoMaisSaida> produtos =
        repository_.listarProdutosComMaisSaidas();

    if (produtos.empty())
    {
        std::cout << "Nenhuma saida registrada.\n";
        return;
    }

    int posicao = 1;

    for (const ProdutoMaisSaida& produto : produtos)
    {
        std::cout << "\nPosicao: "
                  << posicao++;

        std::cout << "\nID: "
                  << produto.produtoId;

        std::cout << "\nProduto: "
                  << produto.nome;

        std::cout << "\nQuantidade total de saidas: "
                  << produto.totalSaidas;

        std::cout
            << "\n------------------------------------\n";
    }
}

void RelatorioMenu::exibirResumoEstoque()
{
    const ResumoEstoque resumo =
        repository_.obterResumoEstoque();

    std::cout << std::fixed
              << std::setprecision(2);

    std::cout << "\nProdutos ativos: "
              << resumo.totalProdutosAtivos;

    std::cout << "\nUnidades em estoque: "
              << resumo.totalUnidades;

    std::cout << "\nValor total do estoque: R$ "
              << resumo.valorTotal
              << '\n';
}

void RelatorioMenu::exibirProdutosEstoqueBaixo()
{
    const std::vector<ProdutoEstoqueBaixo> produtos =
        repository_.listarProdutosEstoqueBaixo();

    if (produtos.empty())
    {
        std::cout
            << "Nenhum produto com estoque baixo.\n";
        return;
    }

    for (const ProdutoEstoqueBaixo& produto : produtos)
    {
        std::cout << "\nID: "
                  << produto.id;

        std::cout << "\nProduto: "
                  << produto.nome;

        std::cout << "\nEstoque atual: "
                  << produto.estoque;

        std::cout << "\nEstoque minimo: "
                  << produto.estoqueMinimo;

        std::cout
            << "\n------------------------------------\n";
    }
}

int RelatorioMenu::lerInteiro(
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
            std::cout
                << "Digite um numero inteiro valido.\n";
        }
    }
}