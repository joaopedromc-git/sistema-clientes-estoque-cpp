#include "Produto.h"

#include <stdexcept>
#include <utility>

Produto::Produto(
    int id,
    std::string nome,
    std::string descricao,
    double preco,
    int estoque,
    int estoqueMinimo,
    bool ativo
)
    : id_{id},
      nome_{std::move(nome)},
      descricao_{std::move(descricao)},
      preco_{preco},
      estoque_{estoque},
      estoqueMinimo_{estoqueMinimo},
      ativo_{ativo}
{
    if (preco_ < 0)
    {
        throw std::invalid_argument(
            "O preco nao pode ser negativo."
        );
    }

    if (estoque_ < 0)
    {
        throw std::invalid_argument(
            "O estoque nao pode ser negativo."
        );
    }

    if (estoqueMinimo_ < 0)
    {
        throw std::invalid_argument(
            "O estoque minimo nao pode ser negativo."
        );
    }
}

int Produto::getId() const
{
    return id_;
}

int Produto::getEstoqueMinimo() const
{
    return estoqueMinimo_;
}

const std::string& Produto::getNome() const
{
    return nome_;
}

const std::string& Produto::getDescricao() const
{
    return descricao_;
}

double Produto::getPreco() const
{
    return preco_;
}

int Produto::getEstoque() const
{
    return estoque_;
}

bool Produto::isAtivo() const
{
    return ativo_;
}

void Produto::setNome(const std::string& nome)
{
    nome_ = nome;
}

void Produto::setDescricao(const std::string& descricao)
{
    descricao_ = descricao;
}

void Produto::setPreco(double preco)
{
    if (preco < 0)
    {
        throw std::invalid_argument(
            "O preco nao pode ser negativo."
        );
    }

    preco_ = preco;
}

void Produto::setEstoque(int estoque)
{
    if (estoque < 0)
    {
        throw std::invalid_argument(
            "O estoque nao pode ser negativo."
        );
    }

    estoque_ = estoque;
}

void Produto::setAtivo(bool ativo)
{
    ativo_ = ativo;
}