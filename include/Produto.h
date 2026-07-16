#ifndef PRODUTO_H
#define PRODUTO_H

#include <string>

class Produto
{
public:
    Produto(
        int id,
        std::string nome,
        std::string descricao,
        double preco,
        int estoque,
        int estoqueMinimo,
        bool ativo
    );

    int getId() const;
    int getEstoqueMinimo() const;
    const std::string& getNome() const;
    const std::string& getDescricao() const;
    double getPreco() const;
    int getEstoque() const;
    bool isAtivo() const;

    void setNome(const std::string& nome);
    void setDescricao(const std::string& descricao);
    void setPreco(double preco);
    void setEstoque(int estoque);
    void setAtivo(bool ativo);

private:
    int id_;
    std::string nome_;
    std::string descricao_;
    double preco_;
    int estoqueMinimo_;
    int estoque_;
    bool ativo_;
};

#endif