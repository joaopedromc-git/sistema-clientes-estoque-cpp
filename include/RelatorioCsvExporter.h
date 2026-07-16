#ifndef RELATORIO_CSV_EXPORTER_H
#define RELATORIO_CSV_EXPORTER_H

#include <string>
#include <vector>

#include "RelatorioRepository.h"

class RelatorioCsvExporter
{
public:
    explicit RelatorioCsvExporter(
        RelatorioRepository& repository
    );

    std::vector<std::string> exportarTodos(
        const std::string& diretorio = "exports"
    );

private:
    RelatorioRepository& repository_;

    std::string exportarResumoEstoque(
        const std::string& diretorio,
        const std::string& sufixo
    );

    std::string exportarEstoqueBaixo(
        const std::string& diretorio,
        const std::string& sufixo
    );

    std::string exportarMovimentacoesRecentes(
        const std::string& diretorio,
        const std::string& sufixo
    );

    std::string exportarProdutosComMaisSaidas(
        const std::string& diretorio,
        const std::string& sufixo
    );

    static std::string escaparCampo(
        const std::string& campo
    );

    std::string exportarResumoClientes(
    const std::string& diretorio,
    const std::string& sufixo
    );

    std::string exportarClientesRecentes(
        const std::string& diretorio,
        const std::string& sufixo
    );

    static std::string gerarSufixoDataHora();
};

#endif