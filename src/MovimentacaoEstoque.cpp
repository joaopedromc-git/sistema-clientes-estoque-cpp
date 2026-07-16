#include "MovimentacaoEstoque.h"

#include <stdexcept>
#include <utility>

MovimentacaoEstoque::MovimentacaoEstoque(
    int id,
    int produtoId,
    TipoMovimentacao tipo,
    int quantidade,
    std::optional<std::string> observacao,
    std::string dataMovimentacao
)
    : id_{id},
      produtoId_{produtoId},
      tipo_{tipo},
      quantidade_{quantidade},
      observacao_{std::move(observacao)},
      dataMovimentacao_{std::move(dataMovimentacao)}
{
    if (quantidade_ <= 0)
    {
        throw std::invalid_argument(
            "A quantidade deve ser maior que zero."
        );
    }
}

int MovimentacaoEstoque::getId() const
{
    return id_;
}

int MovimentacaoEstoque::getProdutoId() const
{
    return produtoId_;
}

TipoMovimentacao MovimentacaoEstoque::getTipo() const
{
    return tipo_;
}

int MovimentacaoEstoque::getQuantidade() const
{
    return quantidade_;
}

const std::optional<std::string>&
MovimentacaoEstoque::getObservacao() const
{
    return observacao_;
}

const std::string&
MovimentacaoEstoque::getDataMovimentacao() const
{
    return dataMovimentacao_;
}