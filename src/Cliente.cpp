#include "Cliente.h"

#include <stdexcept>
#include <utility>

Cliente::Cliente(
    int id,
    std::string nome,
    std::optional<std::string> email,
    std::optional<std::string> telefone,
    std::string dataCadastro
)
    : id_{id},
      nome_{std::move(nome)},
      email_{std::move(email)},
      telefone_{std::move(telefone)},
      dataCadastro_{std::move(dataCadastro)}
{
    if (nome_.empty())
    {
        throw std::invalid_argument(
            "O nome do cliente nao pode ficar vazio."
        );
    }
}

int Cliente::getId() const
{
    return id_;
}

const std::string& Cliente::getNome() const
{
    return nome_;
}

const std::optional<std::string>& Cliente::getEmail() const
{
    return email_;
}

const std::optional<std::string>& Cliente::getTelefone() const
{
    return telefone_;
}

const std::string& Cliente::getDataCadastro() const
{
    return dataCadastro_;
}