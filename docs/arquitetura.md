# Arquitetura do Projeto

## Visão geral

O projeto é um sistema de gerenciamento de clientes e estoque desenvolvido em C++17, com persistência de dados em PostgreSQL e acesso ao banco por meio da biblioteca libpqxx.

O sistema é executado no terminal e possui três módulos principais:

1. Gestão de clientes
2. Gestão de produtos e estoque
3. Relatórios e exportação CSV

## Objetivo

Demonstrar conhecimentos intermediários de C++ e SQL por meio de uma aplicação prática, organizada e explicável, sem adicionar complexidade artificial.

O projeto aborda:

- orientação a objetos;
- separação entre arquivos de declaração e implementação;
- referências e const-correctness;
- RAII;
- STL;
- std::optional;
- enum class;
- tratamento de exceções;
- CMake;
- PostgreSQL;
- consultas parametrizadas;
- transações;
- controle de concorrência;
- relatórios SQL;
- exportação de arquivos CSV.

## Estrutura de diretórios

```text
sistema-vendas-cpp/
├── database/
│   ├── migrations/
│   │   ├── 001_movimentacoes_estoque.sql
│   │   └── 002_email_cliente_unico.sql
│   ├── schema.sql
│   └── seed.sql
├── docs/
│   ├── arquitetura.md
│   └── testes-manuais.md
├── exports/
├── include/
├── scripts/
│   ├── config.example.ps1
│   └── run.ps1
├── src/
├── .gitignore
├── CMakeLists.txt
└── README.md
```

## Organização em camadas

O projeto utiliza uma separação simples por responsabilidades.

```text
main.cpp
   ↓
SistemaMenu
   ↓
Menus de cada módulo
   ↓
Repositories
   ↓
Database
   ↓
PostgreSQL
```

### Entidades

As entidades representam dados do domínio da aplicação.

- `Cliente`
- `Produto`
- `MovimentacaoEstoque`

Elas concentram os atributos e regras básicas de validade dos objetos.

### Repositories

Os repositories executam as operações no PostgreSQL.

- `ClienteRepository`
- `ProdutoRepository`
- `MovimentacaoEstoqueRepository`
- `RelatorioRepository`

Suas responsabilidades incluem:

- executar consultas SQL;
- enviar parâmetros de forma segura;
- mapear linhas do banco para objetos C++;
- controlar transações;
- converter valores nulos para `std::optional`;
- traduzir erros técnicos em mensagens de negócio quando necessário.

### Menus

Os menus controlam a interação com o usuário.

- `SistemaMenu`
- `ClienteMenu`
- `ProdutoMenu`
- `EstoqueMenu`
- `RelatorioMenu`

Eles recebem dados, aplicam validações, chamam os repositories e exibem os resultados.

### Serviços auxiliares

#### Database

A classe `Database` controla a conexão com o PostgreSQL.

A conexão é criada no construtor e liberada automaticamente quando o objeto sai de escopo, seguindo o princípio RAII.

#### Validador

O namespace `Validador` concentra regras reutilizáveis, como:

- remoção de espaços externos;
- validação de textos obrigatórios;
- tamanho máximo;
- formato básico de e-mail;
- caracteres aceitos em telefone;
- valores não negativos.

#### RelatorioCsvExporter

Responsável por exportar os resultados dos relatórios para CSV.

A classe:

- cria a pasta de destino;
- gera nomes com data e hora;
- usa ponto e vírgula como separador;
- adiciona BOM UTF-8;
- escapa aspas, quebras de linha e separadores.

## Fluxo de inicialização

O arquivo `main.cpp` monta as dependências do sistema.

```text
Database
├── ClienteRepository
│   └── ClienteMenu
├── ProdutoRepository
│   ├── ProdutoMenu
│   └── EstoqueMenu
├── MovimentacaoEstoqueRepository
│   └── EstoqueMenu
└── RelatorioRepository
    ├── RelatorioCsvExporter
    └── RelatorioMenu
```

Depois, os menus são entregues ao `SistemaMenu`, que inicia o fluxo principal.

## Banco de dados

### Tabela clientes

Armazena:

- nome;
- e-mail opcional;
- telefone opcional;
- data de cadastro.

O e-mail possui índice único sem diferenciação entre letras maiúsculas e minúsculas.

### Tabela produtos

Armazena:

- nome;
- descrição;
- preço;
- estoque atual;
- estoque mínimo;
- status ativo ou inativo.

A inativação é lógica para preservar o histórico de movimentações.

### Tabela movimentacoes_estoque

Registra:

- produto;
- tipo de movimentação;
- quantidade;
- observação opcional;
- data e hora.

Os tipos permitidos são:

- `ENTRADA`
- `SAIDA`

## Controle de estoque

O saldo atual fica armazenado em `produtos.estoque`.

Cada alteração também gera um registro em `movimentacoes_estoque`.

O fluxo de uma movimentação é:

```text
Iniciar transação
→ bloquear produto com FOR UPDATE
→ validar produto e saldo
→ calcular novo estoque
→ atualizar produto
→ inserir movimentação
→ confirmar transação
```

Se qualquer operação falhar, a transação não é confirmada.

Isso impede situações em que o estoque seja alterado sem o histórico correspondente.

## Consultas parametrizadas

As consultas usam parâmetros como `$1`, `$2` e `$3`.

Exemplo:

```sql
SELECT *
FROM produtos
WHERE id = $1;
```

Os valores são enviados separadamente com `pqxx::params`.

Essa abordagem evita a montagem manual de SQL com entradas do usuário e reduz o risco de SQL injection.

## Tratamento de valores nulos

Campos opcionais são representados com:

```cpp
std::optional<std::string>
```

Exemplos:

- e-mail do cliente;
- telefone do cliente;
- observação da movimentação.

No banco, strings vazias são convertidas para `NULL` usando `NULLIF`.

## Relatórios

O sistema possui relatórios de:

- resumo do estoque;
- produtos com estoque baixo;
- movimentações recentes;
- produtos com maior volume de saída;
- resumo de clientes;
- clientes cadastrados recentemente.

As consultas utilizam recursos como:

- `INNER JOIN`;
- `GROUP BY`;
- `SUM`;
- `COUNT`;
- `FILTER`;
- `COALESCE`;
- `ORDER BY`;
- filtros de data;
- limites de resultados.

## Compilação

O projeto utiliza:

- C++17;
- CMake;
- Ninja;
- GCC do MSYS2 UCRT64;
- libpqxx;
- PostgreSQL.

O arquivo `CMakeLists.txt` define os fontes, diretórios de include, biblioteca vinculada e avisos do compilador.

As opções de aviso utilizadas são:

```text
-Wall
-Wextra
-Wpedantic
-Wshadow
```

## Configuração local

A conexão com o banco é recebida por meio da variável:

```text
DATABASE_URL
```

A configuração real fica em:

```text
scripts/config.local.ps1
```

Esse arquivo não deve ser enviado ao GitHub.

O arquivo público:

```text
scripts/config.example.ps1
```

serve como modelo de configuração.

## Decisões técnicas

### Por que usar terminal

A interface de terminal mantém o foco nas habilidades principais do projeto:

- C++;
- arquitetura;
- banco de dados;
- regras de negócio;
- consultas SQL.

Uma interface gráfica aumentaria o escopo sem melhorar significativamente a demonstração desses conhecimentos.

### Por que usar Repository

O padrão Repository separa o código de banco das entidades e da interação com o usuário.

Isso facilita:

- manutenção;
- leitura;
- testes;
- alteração das consultas;
- evolução do projeto.

### Por que manter saldo e histórico

Consultar todo o histórico para calcular o saldo a cada operação seria desnecessário para este escopo.

Por isso:

- `produtos.estoque` mantém o saldo atual;
- `movimentacoes_estoque` mantém a auditoria.

A transação garante a consistência entre os dois.

### Por que usar exclusão lógica em produtos

Produtos podem possuir movimentações antigas.

Removê-los fisicamente prejudicaria o histórico. Por isso, produtos são inativados.

Clientes não possuem relacionamentos no escopo atual e podem ser removidos fisicamente.

## Limitações conhecidas

- O sistema usa um único usuário de banco.
- Não há autenticação de usuários da aplicação.
- A interface funciona apenas no terminal.
- O preço é tratado como `double` no C++, embora o PostgreSQL use `NUMERIC`.
- Os testes atuais são manuais.
- Não há pool de conexões.

Essas limitações são compatíveis com o escopo intermediário proposto.

## Possíveis evoluções

Evoluções futuras, sem fazer parte do escopo atual:

- testes automatizados;
- paginação;
- categorias de produtos;
- fornecedores;
- autenticação;
- interface gráfica;
- API;
- uso de um tipo monetário baseado em centavos;
- Docker para o PostgreSQL;
- pipeline de integração contínua.

## Conclusão

A arquitetura busca manter o projeto simples, organizado e coerente com um nível intermediário de C++.

O sistema demonstra integração real entre C++ e PostgreSQL, aplicação de orientação a objetos, controle transacional, validações, relatórios SQL e geração de arquivos.
