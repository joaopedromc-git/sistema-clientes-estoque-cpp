#include "ProdutoMenu.h"
#include "Validador.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>

ProdutoMenu::ProdutoMenu(ProdutoRepository& repository)
    : repository_{repository}
{
}

void ProdutoMenu::executar()
{
    int opcao = 0;

    do
    {
        std::cout << "\n====================================\n";
        std::cout << "       GERENCIAMENTO DE PRODUTOS\n";
        std::cout << "====================================\n";
        std::cout << "1. Listar produtos\n";
        std::cout << "2. Buscar produto por ID\n";
        std::cout << "3. Cadastrar produto\n";
        std::cout << "4. Editar produto\n";
        std::cout << "5. Configurar estoque minimo\n";
        std::cout << "6. Inativar produto\n";
        std::cout << "7. Voltar\n";

        opcao = lerInteiro("Escolha uma opcao: ");

        try
        {
          switch (opcao)
        {
            case 1:
                listarProdutos();
                break;

            case 2:
                buscarProduto();
                break;

            case 3:
                cadastrarProduto();
                break;

            case 4:
                editarProduto();
                break;

            case 5:
                configurarEstoqueMinimo();
                break;

            case 6:
                inativarProduto();
                break;

            case 7:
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

    } while (opcao != 7);
}
void ProdutoMenu::configurarEstoqueMinimo()
{
    const int id =
        lerInteiro("ID do produto: ");

    const std::optional<Produto> produto =
        repository_.buscarPorId(id);

    if (!produto.has_value())
    {
        std::cout << "Produto nao encontrado.\n";
        return;
    }

    std::cout << "Produto: "
              << produto->getNome()
              << '\n';

    std::cout << "Estoque minimo atual: "
              << produto->getEstoqueMinimo()
              << '\n';

    const int estoqueMinimo =
        lerInteiro("Novo estoque minimo: ");

    if (estoqueMinimo < 0)
    {
        throw std::invalid_argument(
            "O estoque minimo nao pode ser negativo."
        );
    }

    const bool atualizado =
        repository_.atualizarEstoqueMinimo(
            id,
            estoqueMinimo
        );

    if (atualizado)
    {
        std::cout
            << "Estoque minimo atualizado com sucesso.\n";
    }
    else
    {
        std::cout << "Produto nao encontrado.\n";
    }
}

void ProdutoMenu::editarProduto()
{
    const int id =
        lerInteiro("ID do produto: ");

    const std::optional<Produto> produto =
        repository_.buscarPorId(id);

    if (!produto.has_value())
    {
        std::cout << "Produto nao encontrado.\n";
        return;
    }

    std::string nome;
    std::string descricao;

    std::cout << "Novo nome: ";
    std::getline(std::cin, nome);

    std::cout << "Nova descricao: ";
    std::getline(std::cin, descricao);

    const double preco =
        lerDecimal("Novo preco: R$ ");

    if (nome.empty())
    {
        throw std::invalid_argument(
            "O nome nao pode ficar vazio."
        );
    }

    if (preco < 0)
    {
        throw std::invalid_argument(
            "O preco nao pode ser negativo."
        );
    }

    nome = Validador::trim(nome);
    descricao = Validador::trim(descricao);

    Validador::validarTextoObrigatorio(
        nome,
        "nome do produto",
        100
    );

    Validador::validarTextoOpcional(
        descricao,
        "descricao",
        255
    );
    Validador::validarNaoNegativo(
        preco,
        "preco"
    );
    
    const bool atualizado = repository_.atualizar(
        id,
        nome,
        descricao,
        preco
    );

    if (atualizado)
    {
        std::cout << "Produto atualizado com sucesso.\n";
    }
    else
    {
        std::cout << "Produto nao encontrado.\n";
    }
}

void ProdutoMenu::inativarProduto()
{
    const int id =
        lerInteiro("ID do produto: ");

    const std::optional<Produto> produto =
        repository_.buscarPorId(id);

    if (!produto.has_value())
    {
        std::cout << "Produto nao encontrado.\n";
        return;
    }

    if (!produto->isAtivo())
    {
        std::cout << "O produto ja esta inativo.\n";
        return;
    }

    std::string confirmacao;

    std::cout << "Inativar o produto "
              << produto->getNome()
              << "? (S/N): ";

    std::getline(std::cin, confirmacao);

    if (confirmacao != "S" &&
        confirmacao != "s")
    {
        std::cout << "Operacao cancelada.\n";
        return;
    }

    const bool inativado =
        repository_.inativar(id);

    if (inativado)
    {
        std::cout << "Produto inativado com sucesso.\n";
    }
    else
    {
        std::cout << "Nao foi possivel inativar o produto.\n";
    }
}

void ProdutoMenu::listarProdutos()
{
    const std::vector<Produto> produtos =
        repository_.listarTodos();

    if (produtos.empty())
    {
        std::cout << "Nenhum produto cadastrado.\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(2);

    for (const Produto& produto : produtos)
    {
        std::cout << "\nID: " << produto.getId();
        std::cout << "\nNome: " << produto.getNome();
        std::cout << "\nDescricao: " << produto.getDescricao();
        std::cout << "\nPreco: R$ " << produto.getPreco();
        std::cout << "\nEstoque: " << produto.getEstoque();
        std::cout << "\nEstoque minimo: "
          << produto.getEstoqueMinimo();
        std::cout << "\nStatus: "
                  << (produto.isAtivo() ? "Ativo" : "Inativo");
        std::cout << "\n------------------------------------\n";
    }
}

bool ProdutoRepository::atualizar(
    int id,
    const std::string& nome,
    const std::string& descricao,
    double preco
)
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            UPDATE produtos
            SET
                nome = $1,
                descricao = $2,
                preco = $3
            WHERE id = $4
            RETURNING id
        )",
        pqxx::params{
            nome,
            descricao,
            preco,
            id
        }
    );

    transaction.commit();

    return !result.empty();
}

bool ProdutoRepository::inativar(int id)
{
    pqxx::work transaction{
        database_.getConnection()
    };

    const pqxx::result result = transaction.exec(
        R"(
            UPDATE produtos
            SET ativo = FALSE
            WHERE id = $1
              AND ativo = TRUE
            RETURNING id
        )",
        pqxx::params{id}
    );

    transaction.commit();

    return !result.empty();
}

void ProdutoMenu::buscarProduto()
{
    const int id = lerInteiro("Informe o ID do produto: ");

    const std::optional<Produto> produto =
        repository_.buscarPorId(id);

    if (!produto.has_value())
    {
        std::cout << "Produto nao encontrado.\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\nID: " << produto->getId();
    std::cout << "\nNome: " << produto->getNome();
    std::cout << "\nDescricao: " << produto->getDescricao();
    std::cout << "\nPreco: R$ " << produto->getPreco();
    std::cout << "\nEstoque: " << produto->getEstoque();
    std::cout << "\nEstoque minimo: "
          << produto->getEstoqueMinimo();
    std::cout << "\nStatus: "
              << (produto->isAtivo() ? "Ativo" : "Inativo");
    std::cout << '\n';
}

void ProdutoMenu::cadastrarProduto()
{
    std::string nome;
    std::string descricao;

    std::cout << "Nome do produto: ";
    std::getline(std::cin, nome);

    std::cout << "Descricao: ";
    std::getline(std::cin, descricao);

    if (nome.empty())
    {
        throw std::invalid_argument(
            "O nome do produto nao pode ficar vazio."
        );
    }

    const double preco =
        lerDecimal("Preco: R$ ");

    const int estoque =
        lerInteiro("Quantidade em estoque: ");

    if (preco < 0)
    {
        throw std::invalid_argument(
            "O preco nao pode ser negativo."
        );
    }

    if (estoque < 0)
    {
        throw std::invalid_argument(
            "O estoque nao pode ser negativo."
        );
    }

    nome = Validador::trim(nome);
    descricao = Validador::trim(descricao);

    Validador::validarTextoObrigatorio(
        nome,
        "nome do produto",
        100
    );

    Validador::validarTextoOpcional(
        descricao,
        "descricao",
        255
    );

    Validador::validarNaoNegativo(
        preco,
        "preco"
    );

    Validador::validarNaoNegativo(
        estoque,
        "estoque"
    );
    

    const Produto produto = repository_.cadastrar(
        nome,
        descricao,
        preco,
        estoque
    );

    std::cout << "\nProduto cadastrado com sucesso!\n";
    std::cout << "ID gerado: " << produto.getId() << '\n';
}

int ProdutoMenu::lerInteiro(const std::string& mensagem)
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
                    "Caracteres invalidos"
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

double ProdutoMenu::lerDecimal(const std::string& mensagem)
{
    while (true)
    {
        std::cout << mensagem;

        std::string entrada;
        std::getline(std::cin, entrada);

        std::replace(
            entrada.begin(),
            entrada.end(),
            ',',
            '.'
        );

        try
        {
            std::size_t posicao = 0;

            const double valor = std::stod(
                entrada,
                &posicao
            );

            if (posicao != entrada.size())
            {
                throw std::invalid_argument{
                    "Caracteres invalidos"
                };
            }

            return valor;
        }
        catch (const std::exception&)
        {
            std::cout << "Digite um valor decimal valido.\n";
        }
    }
}