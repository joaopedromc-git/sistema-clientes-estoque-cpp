#ifndef CLIENTE_MENU_H
#define CLIENTE_MENU_H

#include <string>

#include "ClienteRepository.h"

class ClienteMenu
{
public:
    explicit ClienteMenu(ClienteRepository& repository);

    void executar();

private:
    ClienteRepository& repository_;

    void listarClientes();
    void buscarCliente();
    void buscarClientesPorNome();
    void cadastrarCliente();
    void editarCliente();
    void removerCliente();

    static void exibirCliente(const Cliente& cliente);
    static int lerInteiro(const std::string& mensagem);
};

#endif