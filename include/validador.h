#ifndef VALIDADOR_H
#define VALIDADOR_H

#include <cstddef>
#include <string>

namespace Validador
{
    std::string trim(const std::string& valor);

    void validarTextoObrigatorio(
        const std::string& valor,
        const std::string& campo,
        std::size_t tamanhoMaximo
    );

    void validarTextoOpcional(
        const std::string& valor,
        const std::string& campo,
        std::size_t tamanhoMaximo
    );

    void validarEmailOpcional(
        const std::string& email
    );

    void validarTelefoneOpcional(
        const std::string& telefone
    );

    void validarNaoNegativo(
        double valor,
        const std::string& campo
    );

    void validarNaoNegativo(
        int valor,
        const std::string& campo
    );
}

#endif