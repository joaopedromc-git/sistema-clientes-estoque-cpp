#ifndef RELATORIO_MENU_H
#define RELATORIO_MENU_H

#include <string>

#include "RelatorioRepository.h"
#include "RelatorioCsvExporter.h"

class RelatorioMenu
{
public:
    explicit RelatorioMenu(
        RelatorioRepository& repository,
        RelatorioCsvExporter& exporter
    );

    void exibirResumoEstoque();
    void exibirProdutosEstoqueBaixo();
    void exibirMovimentacoesRecentes();
    void exibirProdutosComMaisSaidas();
    void exportarRelatorios();
    void exibirResumoClientes();
    void exibirClientesRecentes();
    void executar();

private:
    RelatorioRepository& repository_;
    RelatorioCsvExporter& exporter_;

    static int lerInteiro(
        const std::string& mensagem
    );
};

#endif