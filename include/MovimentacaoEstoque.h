#ifndef MOVIMENTACAO_ESTOQUE_H
#define MOVIMENTACAO_ESTOQUE_H

#include <optional>
#include <string>

enum class TipoMovimentacao
{
    Entrada,
    Saida
};

class MovimentacaoEstoque
{
public:
    MovimentacaoEstoque(
        int id,
        int produtoId,
        TipoMovimentacao tipo,
        int quantidade,
        std::optional<std::string> observacao,
        std::string dataMovimentacao
    );

    int getId() const;
    int getProdutoId() const;
    TipoMovimentacao getTipo() const;
    int getQuantidade() const;
    const std::optional<std::string>& getObservacao() const;
    const std::string& getDataMovimentacao() const;

private:
    int id_;
    int produtoId_;
    TipoMovimentacao tipo_;
    int quantidade_;
    std::optional<std::string> observacao_;
    std::string dataMovimentacao_;
};

#endif