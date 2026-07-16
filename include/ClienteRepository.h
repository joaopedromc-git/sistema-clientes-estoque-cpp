#ifndef CLIENTE_REPOSITORY_H
#define CLIENTE_REPOSITORY_H

#include <optional>
#include <string>
#include <vector>

#include "Cliente.h"
#include "Database.h"

class ClienteRepository
{
public:
    explicit ClienteRepository(Database& database);

    std::vector<Cliente> listarTodos();

    std::optional<Cliente> buscarPorId(int id);

    Cliente cadastrar(
        const std::string& nome,
        const std::string& email,
        const std::string& telefone
    );
        std::vector<Cliente> buscarPorNome(
        const std::string& nome
    );

    bool atualizar(
        int id,
        const std::string& nome,
        const std::string& email,
        const std::string& telefone
    );

    bool remover(int id);

private:
    Database& database_;

    static Cliente mapearCliente(const pqxx::row& row);
};

#endif