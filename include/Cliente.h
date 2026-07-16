#ifndef CLIENTE_H
#define CLIENTE_H

#include <optional>
#include <string>

class Cliente
{
public:
    Cliente(
        int id,
        std::string nome,
        std::optional<std::string> email,
        std::optional<std::string> telefone,
        std::string dataCadastro
    );

    int getId() const;
    const std::string& getNome() const;
    const std::optional<std::string>& getEmail() const;
    const std::optional<std::string>& getTelefone() const;
    const std::string& getDataCadastro() const;

private:
    int id_;
    std::string nome_;
    std::optional<std::string> email_;
    std::optional<std::string> telefone_;
    std::string dataCadastro_;
};

#endif