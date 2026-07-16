#include "Validador.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

std::string Validador::trim(
    const std::string& valor
)
{
    const auto inicio = std::find_if_not(
        valor.begin(),
        valor.end(),
        [](unsigned char caractere)
        {
            return std::isspace(caractere);
        }
    );

    if (inicio == valor.end())
    {
        return {};
    }

    const auto fim = std::find_if_not(
        valor.rbegin(),
        valor.rend(),
        [](unsigned char caractere)
        {
            return std::isspace(caractere);
        }
    ).base();

    return std::string{inicio, fim};
}

void Validador::validarTextoObrigatorio(
    const std::string& valor,
    const std::string& campo,
    std::size_t tamanhoMaximo
)
{
    if (valor.empty())
    {
        throw std::invalid_argument(
            "O campo " + campo + " nao pode ficar vazio."
        );
    }

    if (valor.size() > tamanhoMaximo)
    {
        throw std::invalid_argument(
            "O campo " + campo +
            " excedeu o tamanho maximo de " +
            std::to_string(tamanhoMaximo) +
            " caracteres."
        );
    }
}

void Validador::validarTextoOpcional(
    const std::string& valor,
    const std::string& campo,
    std::size_t tamanhoMaximo
)
{
    if (valor.size() > tamanhoMaximo)
    {
        throw std::invalid_argument(
            "O campo " + campo +
            " excedeu o tamanho maximo de " +
            std::to_string(tamanhoMaximo) +
            " caracteres."
        );
    }
}

void Validador::validarEmailOpcional(
    const std::string& email
)
{
    if (email.empty())
    {
        return;
    }

    validarTextoOpcional(
        email,
        "email",
        150
    );

    const std::size_t arroba =
        email.find('@');

    const std::size_t ultimoPonto =
        email.rfind('.');

    const bool possuiEspaco =
        email.find(' ') != std::string::npos;

    const bool formatoInvalido =
        arroba == std::string::npos ||
        arroba == 0 ||
        ultimoPonto == std::string::npos ||
        ultimoPonto <= arroba + 1 ||
        ultimoPonto + 1 >= email.size() ||
        possuiEspaco;

    if (formatoInvalido)
    {
        throw std::invalid_argument(
            "Informe um email valido."
        );
    }
}

void Validador::validarTelefoneOpcional(
    const std::string& telefone
)
{
    if (telefone.empty())
    {
        return;
    }

    validarTextoOpcional(
        telefone,
        "telefone",
        20
    );

    const bool caracteresValidos = std::all_of(
        telefone.begin(),
        telefone.end(),
        [](unsigned char caractere)
        {
            return std::isdigit(caractere) ||
                   caractere == ' ' ||
                   caractere == '+' ||
                   caractere == '-' ||
                   caractere == '(' ||
                   caractere == ')';
        }
    );

    if (!caracteresValidos)
    {
        throw std::invalid_argument(
            "O telefone possui caracteres invalidos."
        );
    }
}

void Validador::validarNaoNegativo(
    double valor,
    const std::string& campo
)
{
    if (valor < 0)
    {
        throw std::invalid_argument(
            "O campo " + campo +
            " nao pode ser negativo."
        );
    }
}

void Validador::validarNaoNegativo(
    int valor,
    const std::string& campo
)
{
    if (valor < 0)
    {
        throw std::invalid_argument(
            "O campo " + campo +
            " nao pode ser negativo."
        );
    }
}