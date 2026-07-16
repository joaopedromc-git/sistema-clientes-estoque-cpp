#include "RelatorioCsvExporter.h"

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

RelatorioCsvExporter::RelatorioCsvExporter(
    RelatorioRepository& repository
)
    : repository_{repository}
{
}

std::vector<std::string>
RelatorioCsvExporter::exportarTodos(
    const std::string& diretorio
)
{
    fs::create_directories(diretorio);

    const std::string sufixo =
        gerarSufixoDataHora();

    return {
        exportarResumoEstoque(diretorio, sufixo),
        exportarEstoqueBaixo(diretorio, sufixo),
        exportarMovimentacoesRecentes(diretorio, sufixo),
        exportarProdutosComMaisSaidas(diretorio, sufixo),
        exportarResumoClientes(diretorio, sufixo),
        exportarClientesRecentes(diretorio, sufixo)
    };
}

std::string
RelatorioCsvExporter::exportarResumoClientes(
    const std::string& diretorio,
    const std::string& sufixo
)
{
    const fs::path caminho =
        fs::path{diretorio} /
        ("resumo_clientes_" + sufixo + ".csv");

    std::ofstream arquivo{
        caminho,
        std::ios::binary
    };

    if (!arquivo)
    {
        throw std::runtime_error(
            "Nao foi possivel criar o CSV de clientes."
        );
    }

    const ResumoClientes resumo =
        repository_.obterResumoClientes();

    arquivo << "\xEF\xBB\xBF";
    arquivo << "metrica;valor\n";

    arquivo << "Total de clientes;"
            << resumo.totalClientes
            << '\n';

    arquivo << "Clientes cadastrados nos ultimos 30 dias;"
            << resumo.clientesUltimos30Dias
            << '\n';

    return caminho.string();
}

std::string
RelatorioCsvExporter::exportarClientesRecentes(
    const std::string& diretorio,
    const std::string& sufixo
)
{
    const fs::path caminho =
        fs::path{diretorio} /
        ("clientes_recentes_" + sufixo + ".csv");

    std::ofstream arquivo{
        caminho,
        std::ios::binary
    };

    if (!arquivo)
    {
        throw std::runtime_error(
            "Nao foi possivel criar o CSV de clientes recentes."
        );
    }

    const std::vector<ClienteRecente> clientes =
        repository_.listarClientesRecentes();

    arquivo << "\xEF\xBB\xBF";
    arquivo
        << "id;nome;email;telefone;data_cadastro\n";

    for (const ClienteRecente& cliente : clientes)
    {
        arquivo
            << cliente.id << ';'
            << escaparCampo(cliente.nome) << ';'
            << escaparCampo(
                   cliente.email.value_or("")
               )
            << ';'
            << escaparCampo(
                   cliente.telefone.value_or("")
               )
            << ';'
            << escaparCampo(cliente.dataCadastro)
            << '\n';
    }

    return caminho.string();
}

std::string
RelatorioCsvExporter::exportarResumoEstoque(
    const std::string& diretorio,
    const std::string& sufixo
)
{
    const fs::path caminho =
        fs::path{diretorio} /
        ("resumo_estoque_" + sufixo + ".csv");

    std::ofstream arquivo{
        caminho,
        std::ios::binary
    };

    if (!arquivo)
    {
        throw std::runtime_error(
            "Nao foi possivel criar o CSV de resumo."
        );
    }

    const ResumoEstoque resumo =
        repository_.obterResumoEstoque();

    // BOM UTF-8 para melhorar compatibilidade com Excel.
    arquivo << "\xEF\xBB\xBF";

    arquivo << "metrica;valor\n";
    arquivo << "Produtos ativos;"
            << resumo.totalProdutosAtivos << '\n';

    arquivo << "Unidades em estoque;"
            << resumo.totalUnidades << '\n';

    arquivo << std::fixed << std::setprecision(2);
    arquivo << "Valor total do estoque;"
            << resumo.valorTotal << '\n';

    return caminho.string();
}

std::string
RelatorioCsvExporter::exportarEstoqueBaixo(
    const std::string& diretorio,
    const std::string& sufixo
)
{
    const fs::path caminho =
        fs::path{diretorio} /
        ("estoque_baixo_" + sufixo + ".csv");

    std::ofstream arquivo{
        caminho,
        std::ios::binary
    };

    if (!arquivo)
    {
        throw std::runtime_error(
            "Nao foi possivel criar o CSV de estoque baixo."
        );
    }

    const std::vector<ProdutoEstoqueBaixo> produtos =
        repository_.listarProdutosEstoqueBaixo();

    arquivo << "\xEF\xBB\xBF";
    arquivo
        << "id;produto;estoque_atual;estoque_minimo\n";

    for (const ProdutoEstoqueBaixo& produto : produtos)
    {
        arquivo << produto.id << ';'
                << escaparCampo(produto.nome) << ';'
                << produto.estoque << ';'
                << produto.estoqueMinimo << '\n';
    }

    return caminho.string();
}

std::string
RelatorioCsvExporter::exportarMovimentacoesRecentes(
    const std::string& diretorio,
    const std::string& sufixo
)
{
    const fs::path caminho =
        fs::path{diretorio} /
        ("movimentacoes_recentes_" + sufixo + ".csv");

    std::ofstream arquivo{
        caminho,
        std::ios::binary
    };

    if (!arquivo)
    {
        throw std::runtime_error(
            "Nao foi possivel criar o CSV de movimentacoes."
        );
    }

    const std::vector<MovimentacaoRecente> movimentacoes =
        repository_.listarMovimentacoesRecentes();

    arquivo << "\xEF\xBB\xBF";
    arquivo
        << "id;produto;tipo;quantidade;observacao;data\n";

    for (
        const MovimentacaoRecente& movimentacao :
        movimentacoes
    )
    {
        arquivo
            << movimentacao.id << ';'
            << escaparCampo(movimentacao.produto) << ';'
            << movimentacao.tipo << ';'
            << movimentacao.quantidade << ';'
            << escaparCampo(
                   movimentacao.observacao.value_or("")
               )
            << ';'
            << movimentacao.data
            << '\n';
    }

    return caminho.string();
}

std::string
RelatorioCsvExporter::exportarProdutosComMaisSaidas(
    const std::string& diretorio,
    const std::string& sufixo
)
{
    const fs::path caminho =
        fs::path{diretorio} /
        ("produtos_mais_saidas_" + sufixo + ".csv");

    std::ofstream arquivo{
        caminho,
        std::ios::binary
    };

    if (!arquivo)
    {
        throw std::runtime_error(
            "Nao foi possivel criar o CSV de saidas."
        );
    }

    const std::vector<ProdutoMaisSaida> produtos =
        repository_.listarProdutosComMaisSaidas();

    arquivo << "\xEF\xBB\xBF";
    arquivo
        << "posicao;produto_id;produto;total_saidas\n";

    int posicao = 1;

    for (const ProdutoMaisSaida& produto : produtos)
    {
        arquivo << posicao++ << ';'
                << produto.produtoId << ';'
                << escaparCampo(produto.nome) << ';'
                << produto.totalSaidas << '\n';
    }

    return caminho.string();
}

std::string RelatorioCsvExporter::escaparCampo(
    const std::string& campo
)
{
    const bool precisaAspas =
        campo.find(';') != std::string::npos ||
        campo.find('"') != std::string::npos ||
        campo.find('\n') != std::string::npos ||
        campo.find('\r') != std::string::npos;

    if (!precisaAspas)
    {
        return campo;
    }

    std::string resultado;
    resultado.reserve(campo.size() + 2);
    resultado.push_back('"');

    for (const char caractere : campo)
    {
        if (caractere == '"')
        {
            resultado.push_back('"');
        }

        resultado.push_back(caractere);
    }

    resultado.push_back('"');

    return resultado;
}

std::string
RelatorioCsvExporter::gerarSufixoDataHora()
{
    const auto agora =
        std::chrono::system_clock::now();

    const std::time_t tempo =
        std::chrono::system_clock::to_time_t(agora);

    std::tm horario{};

#ifdef _WIN32
    localtime_s(&horario, &tempo);
#else
    localtime_r(&tempo, &horario);
#endif

    std::ostringstream texto;

    texto << std::put_time(
        &horario,
        "%Y%m%d_%H%M%S"
    );

    return texto.str();
}