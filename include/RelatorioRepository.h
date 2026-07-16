#ifndef RELATORIO_REPOSITORY_H
#define RELATORIO_REPOSITORY_H

#include <string>
#include <optional>
#include <vector>

#include "Database.h"

struct ResumoEstoque
{
    long long totalProdutosAtivos;
    long long totalUnidades;
    double valorTotal;
};

struct ProdutoEstoqueBaixo
{
    int id;
    std::string nome;
    int estoque;
    int estoqueMinimo;
};

struct MovimentacaoRecente
{
    int id;
    std::string produto;
    std::string tipo;
    int quantidade;
    std::optional<std::string> observacao;
    std::string data;
};

struct ProdutoMaisSaida
{
    int produtoId;
    std::string nome;
    long long totalSaidas;
};

struct ResumoClientes
{
    long long totalClientes;
    long long clientesUltimos30Dias;
};

struct ClienteRecente
{
    int id;
    std::string nome;
    std::optional<std::string> email;
    std::optional<std::string> telefone;
    std::string dataCadastro;
};

class RelatorioRepository
{
public:
    explicit RelatorioRepository(Database& database);

    ResumoEstoque obterResumoEstoque();

    ResumoClientes obterResumoClientes();

    std::vector<ClienteRecente>
    listarClientesRecentes(int limite = 10);

    std::vector<ProdutoEstoqueBaixo>
    listarProdutosEstoqueBaixo();

    std::vector<MovimentacaoRecente>
    listarMovimentacoesRecentes(int limite = 20);

    std::vector<ProdutoMaisSaida>
    listarProdutosComMaisSaidas(int limite = 10);

private:
    Database& database_;
};

#endif