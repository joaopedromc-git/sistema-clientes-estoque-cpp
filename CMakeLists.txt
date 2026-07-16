cmake_minimum_required(VERSION 3.16)

project(
    SistemaVendasCpp
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(libpqxx CONFIG REQUIRED)

add_executable(
    sistema_vendas
    src/main.cpp
    src/Database.cpp
    src/Produto.cpp
    src/ProdutoRepository.cpp
    src/ProdutoMenu.cpp
    src/Cliente.cpp
    src/RelatorioRepository.cpp
    src/RelatorioMenu.cpp
    src/ClienteRepository.cpp
    src/Validador.cpp
    src/RelatorioCsvExporter.cpp
    src/ClienteMenu.cpp
    src/MovimentacaoEstoque.cpp
    src/MovimentacaoEstoqueRepository.cpp
    src/EstoqueMenu.cpp
    src/SistemaMenu.cpp
)

target_include_directories(
    sistema_vendas
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(
    sistema_vendas
    PRIVATE
    pqxx
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(
        sistema_vendas
        PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
    )
endif()