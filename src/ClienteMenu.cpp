#include "ClienteMenu.h"

#include <iostream>
#include <stdexcept>
#include "Validador.h"

ClienteMenu::ClienteMenu(ClienteRepository& repository)
    : repository_{repository}
{
}

void ClienteMenu::executar()
{
    int opcao = 0;

    do
    {
        std::cout << "\n====================================\n";
        std::cout << "       GERENCIAMENTO DE CLIENTES\n";
        std::cout << "====================================\n";
        std::cout << "1. Listar clientes\n";
        std::cout << "2. Buscar cliente por ID\n";
        std::cout << "3. Buscar clientes por nome\n";
        std::cout << "4. Cadastrar cliente\n";
        std::cout << "5. Editar cliente\n";
        std::cout << "6. Remover cliente\n";
        std::cout << "7. Voltar\n";

        opcao = lerInteiro("Escolha uma opcao: ");

        std::cout << "====================================\n";

        try
        {
            switch (opcao)
            {
                case 1:
                    listarClientes();
                    break;

                case 2:
                    buscarCliente();
                    break;

                case 3:
                    buscarClientesPorNome();
                    break;

                case 4:
                    cadastrarCliente();
                    break;

                case 5:
                    editarCliente();
                    break;

                case 6:
                    removerCliente();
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

void ClienteMenu::listarClientes()
{
    const std::vector<Cliente> clientes =
        repository_.listarTodos();

    if (clientes.empty())
    {
        std::cout << "Nenhum cliente cadastrado.\n";
        return;
    }

    for (const Cliente& cliente : clientes)
    {
        exibirCliente(cliente);
    }
}

void ClienteMenu::exibirCliente(
    const Cliente& cliente
)
{
    std::cout << "\nID: "
              << cliente.getId();

    std::cout << "\nNome: "
              << cliente.getNome();

    std::cout << "\nEmail: "
              << cliente.getEmail().value_or(
                     "Nao informado"
                 );

    std::cout << "\nTelefone: "
              << cliente.getTelefone().value_or(
                     "Nao informado"
                 );

    std::cout << "\nData de cadastro: "
              << cliente.getDataCadastro();

    std::cout << "\n------------------------------------\n";
}

void ClienteMenu::buscarClientesPorNome()
{
    std::string nome;

    std::cout << "Informe parte do nome: ";
    std::getline(std::cin, nome);

    if (nome.empty())
    {
        throw std::invalid_argument(
            "Informe um nome para pesquisar."
        );
    }

    const std::vector<Cliente> clientes =
        repository_.buscarPorNome(nome);

    if (clientes.empty())
    {
        std::cout << "Nenhum cliente encontrado.\n";
        return;
    }

    for (const Cliente& cliente : clientes)
    {
        exibirCliente(cliente);
    }
}

void ClienteMenu::editarCliente()
{
    const int id =
        lerInteiro("ID do cliente: ");

    const std::optional<Cliente> cliente =
        repository_.buscarPorId(id);

    if (!cliente.has_value())
    {
        std::cout << "Cliente nao encontrado.\n";
        return;
    }

    std::string nome;
    std::string email;
    std::string telefone;

    std::cout << "Novo nome: ";
    std::getline(std::cin, nome);

    if (nome.empty())
    {
        throw std::invalid_argument(
            "O nome nao pode ficar vazio."
        );
    }

    std::cout << "Novo email (Enter para manter, - para remover): ";
    std::getline(std::cin, email);

    if (email.empty())
    {
        email = cliente->getEmail().value_or("");
    }
    else if (email == "-")
    {
        email.clear();
    }

    std::cout << "Novo telefone (Enter para manter, - para remover): ";
    std::getline(std::cin, telefone);

    if (telefone.empty())
    {
        telefone = cliente->getTelefone().value_or("");
    }
    else if (telefone == "-")
    {
        telefone.clear();
    }

    nome = Validador::trim(nome);
    email = Validador::trim(email);
    telefone = Validador::trim(telefone);

    Validador::validarTextoObrigatorio(
        nome,
        "nome",
        100
    );

    Validador::validarEmailOpcional(email);
    Validador::validarTelefoneOpcional(telefone);

    const bool atualizado =
        repository_.atualizar(
            id,
            nome,
            email,
            telefone
        );

    if (atualizado)
    {
        std::cout << "Cliente atualizado com sucesso.\n";
    }
    else
    {
        std::cout << "Cliente nao encontrado.\n";
    }
}

void ClienteMenu::removerCliente()
{
    const int id =
        lerInteiro("ID do cliente: ");

    const std::optional<Cliente> cliente =
        repository_.buscarPorId(id);

    if (!cliente.has_value())
    {
        std::cout << "Cliente nao encontrado.\n";
        return;
    }

    std::string confirmacao;

    std::cout << "Remover o cliente "
              << cliente->getNome()
              << "? (S/N): ";

    std::getline(std::cin, confirmacao);

    if (confirmacao != "S" &&
        confirmacao != "s")
    {
        std::cout << "Operacao cancelada.\n";
        return;
    }

    const bool removido =
        repository_.remover(id);

    if (removido)
    {
        std::cout << "Cliente removido com sucesso.\n";
    }
    else
    {
        std::cout << "Cliente nao encontrado.\n";
    }
}

void ClienteMenu::buscarCliente()
{
    const int id =
        lerInteiro("Informe o ID do cliente: ");

    const std::optional<Cliente> cliente =
        repository_.buscarPorId(id);

    if (!cliente.has_value())
    {
        std::cout << "Cliente nao encontrado.\n";
        return;
    }

    exibirCliente(*cliente);
}

void ClienteMenu::cadastrarCliente()
{
    std::string nome;
    std::string email;
    std::string telefone;

    std::cout << "Nome: ";
    std::getline(std::cin, nome);

    std::cout << "Email, opcional: ";
    std::getline(std::cin, email);

    std::cout << "Telefone, opcional: ";
    std::getline(std::cin, telefone);
    nome = Validador::trim(nome);
    email = Validador::trim(email);
    telefone = Validador::trim(telefone);

    Validador::validarTextoObrigatorio(
        nome,
        "nome",
        100
    );

    Validador::validarEmailOpcional(email);
    Validador::validarTelefoneOpcional(telefone);

    const Cliente cliente = repository_.cadastrar(
        nome,
        email,
        telefone
    );

    std::cout << "\nCliente cadastrado com sucesso!\n";
    std::cout << "ID gerado: "
              << cliente.getId()
              << '\n';
}

int ClienteMenu::lerInteiro(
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