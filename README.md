# Sistema de Gestão de Clientes e Estoque em C++

Sistema de terminal desenvolvido em **C++17** com **PostgreSQL**, voltado ao gerenciamento de clientes, produtos, movimentações de estoque e relatórios.

O projeto foi criado para aplicar, de forma prática, conceitos de orientação a objetos, integração com banco de dados, transações, consultas SQL e organização de código em camadas.

---

## Objetivo

Construir uma aplicação de nível intermediário que demonstre conhecimentos reais em:

- C++;
- orientação a objetos;
- PostgreSQL;
- SQL;
- CMake;
- integração entre aplicação e banco de dados;
- validação e tratamento de erros;
- geração de relatórios.

O projeto prioriza um escopo enxuto e explicável, evitando funcionalidades adicionadas apenas para aumentar artificialmente o tamanho da aplicação.

---

## Funcionalidades

### Clientes

- Cadastrar clientes;
- listar todos os clientes;
- buscar cliente por ID;
- pesquisar clientes por nome;
- editar dados;
- manter campos opcionais durante a edição;
- remover e-mail ou telefone;
- remover clientes;
- validar nome, e-mail e telefone;
- impedir e-mails duplicados.

### Produtos

- Cadastrar produtos;
- listar produtos;
- buscar produto por ID;
- editar nome, descrição e preço;
- configurar estoque mínimo;
- inativar produtos;
- impedir preço e estoque negativos.

### Estoque

- Registrar entrada de estoque;
- registrar saída;
- bloquear saída maior que o estoque disponível;
- impedir movimentação de produtos inativos;
- armazenar observações opcionais;
- consultar o histórico de movimentações.

### Relatórios

- Resumo do estoque;
- valor total armazenado;
- produtos com estoque baixo;
- movimentações recentes;
- produtos com maior volume de saída;
- resumo de clientes;
- clientes cadastrados recentemente;
- exportação dos relatórios para CSV.

---

## Tecnologias

- C++17
- PostgreSQL
- libpqxx
- CMake
- Ninja
- GCC
- MSYS2 UCRT64
- PowerShell
- Git

---

## Conceitos aplicados

- Classes e objetos;
- encapsulamento;
- arquivos `.h` e `.cpp`;
- construtores e listas de inicialização;
- referências;
- métodos `const`;
- RAII;
- `std::vector`;
- `std::optional`;
- `enum class`;
- `std::filesystem`;
- tratamento de exceções;
- namespaces;
- consultas parametrizadas;
- transações;
- bloqueio com `FOR UPDATE`;
- exclusão lógica;
- Repository Pattern;
- exportação CSV.

---

## Arquitetura

O projeto possui uma separação simples por responsabilidades:

```text
main.cpp
   ↓
SistemaMenu
   ↓
Menus dos módulos
   ↓
Repositories
   ↓
Database
   ↓
PostgreSQL
```

### Entidades

Representam os dados e regras básicas do domínio:

```text
Cliente
Produto
MovimentacaoEstoque
```

### Repositories

Executam as operações no banco:

```text
ClienteRepository
ProdutoRepository
MovimentacaoEstoqueRepository
RelatorioRepository
```

### Menus

Controlam a interação pelo terminal:

```text
SistemaMenu
ClienteMenu
ProdutoMenu
EstoqueMenu
RelatorioMenu
```

### Componentes auxiliares

```text
Database
Validador
RelatorioCsvExporter
```

A documentação completa da arquitetura está disponível em:

```text
docs/arquitetura.md
```

---

## Estrutura do projeto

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

---

## Banco de dados

O sistema utiliza três tabelas principais:

```text
clientes
produtos
movimentacoes_estoque
```

### Relacionamento

```text
produtos 1 ─── N movimentacoes_estoque
```

A tabela `produtos` mantém o saldo atual.

A tabela `movimentacoes_estoque` mantém o histórico de entradas e saídas.

---

## Controle transacional do estoque

Uma movimentação segue este fluxo:

```text
Iniciar transação
→ bloquear produto com FOR UPDATE
→ validar produto
→ validar saldo
→ atualizar estoque
→ inserir histórico
→ confirmar transação
```

Caso alguma etapa falhe, a transação não é confirmada.

Isso evita que o estoque seja alterado sem o registro correspondente no histórico.

---

## Consultas SQL utilizadas

O projeto utiliza recursos como:

- `INNER JOIN`;
- `GROUP BY`;
- `SUM`;
- `COUNT`;
- `FILTER`;
- `COALESCE`;
- `ILIKE`;
- `ORDER BY`;
- `LIMIT`;
- `RETURNING`;
- `NULLIF`;
- `FOR UPDATE`;
- filtros por data;
- índices;
- constraints;
- consultas parametrizadas.

Exemplo:

```sql
SELECT
    p.id,
    p.nome,
    SUM(m.quantidade) AS total_saidas
FROM movimentacoes_estoque m
INNER JOIN produtos p
    ON p.id = m.produto_id
WHERE m.tipo = 'SAIDA'
GROUP BY
    p.id,
    p.nome
ORDER BY
    total_saidas DESC;
```

---

## Pré-requisitos

Para executar no Windows:

- PostgreSQL instalado e em execução;
- MSYS2 UCRT64;
- GCC;
- CMake;
- Ninja;
- libpqxx;
- PowerShell.

Pacotes utilizados no MSYS2:

```bash
pacman -S --needed \
mingw-w64-ucrt-x86_64-gcc \
mingw-w64-ucrt-x86_64-cmake \
mingw-w64-ucrt-x86_64-ninja \
mingw-w64-ucrt-x86_64-postgresql \
mingw-w64-ucrt-x86_64-libpqxx
```

---

## Configuração do banco

Entre no PostgreSQL:

```powershell
psql -U postgres -h localhost
```

Crie o banco:

```sql
CREATE DATABASE sistema_vendas;
```

Execute o schema:

```powershell
psql `
    -U postgres `
    -h localhost `
    -d sistema_vendas `
    -f ".\database\schema.sql"
```

Insira os dados fictícios:

```powershell
psql `
    -U postgres `
    -h localhost `
    -d sistema_vendas `
    -f ".\database\seed.sql"
```

Caso esteja atualizando um banco já existente, execute também as migrations:

```powershell
psql `
    -U postgres `
    -h localhost `
    -d sistema_vendas `
    -f ".\database\migrations\001_movimentacoes_estoque.sql"

psql `
    -U postgres `
    -h localhost `
    -d sistema_vendas `
    -f ".\database\migrations\002_email_cliente_unico.sql"
```

---

## Configuração local

Copie o arquivo de exemplo:

```powershell
Copy-Item `
    ".\scripts\config.example.ps1" `
    ".\scripts\config.local.ps1"
```

Abra:

```text
scripts/config.local.ps1
```

Configure a conexão:

```powershell
$env:DATABASE_URL = "host=localhost port=5432 dbname=sistema_vendas user=postgres password=SUA_SENHA"
```

O arquivo `config.local.ps1` está no `.gitignore` e não deve ser enviado ao GitHub.

---

## Executar o projeto

Na raiz:

```powershell
powershell `
    -ExecutionPolicy Bypass `
    -File ".\scripts\run.ps1"
```

O script:

1. valida as ferramentas;
2. carrega a configuração local;
3. configura o CMake;
4. compila o projeto;
5. executa o sistema.

---

## Compilação manual

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"

cmake `
    -S . `
    -B build `
    -G Ninja `
    -DCMAKE_BUILD_TYPE=Debug `
    -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/g++.exe" `
    -DCMAKE_MAKE_PROGRAM="C:/msys64/ucrt64/bin/ninja.exe" `
    -DCMAKE_PREFIX_PATH="C:/msys64/ucrt64"

cmake --build build

.\build\sistema_vendas.exe
```

---

## Exportações

Os relatórios são gerados na pasta:

```text
exports/
```

Arquivos produzidos:

```text
resumo_estoque_DATA_HORA.csv
estoque_baixo_DATA_HORA.csv
movimentacoes_recentes_DATA_HORA.csv
produtos_mais_saidas_DATA_HORA.csv
resumo_clientes_DATA_HORA.csv
clientes_recentes_DATA_HORA.csv
```

Os arquivos utilizam:

- UTF-8 com BOM;
- ponto e vírgula como separador;
- tratamento de aspas;
- nomes com data e hora.

---

## Testes

O projeto possui um roteiro de testes manuais em:

```text
docs/testes-manuais.md
```

Foram testados:

- cadastros válidos e inválidos;
- e-mail duplicado;
- campos opcionais;
- edição e remoção;
- movimentações de estoque;
- estoque insuficiente;
- produtos inativos;
- relatórios;
- geração dos CSVs;
- inicialização pelo script.

---

## Avisos do compilador

O projeto é compilado com:

```text
-Wall
-Wextra
-Wpedantic
-Wshadow
```

Esses avisos ajudam a identificar variáveis não utilizadas, declarações suspeitas e construções fora do padrão.

---

## Decisões técnicas

### Terminal em vez de interface gráfica

A interface de terminal mantém o foco nos objetivos do projeto:

- C++;
- SQL;
- arquitetura;
- regras de negócio;
- persistência de dados.

### Exclusão lógica de produtos

Produtos podem possuir movimentações antigas. Por isso, eles são inativados em vez de removidos fisicamente.

### Remoção física de clientes

Clientes não possuem relacionamentos com outras tabelas no escopo atual, portanto podem ser removidos.

### Saldo atual e histórico

O saldo fica em `produtos.estoque`.

O histórico fica em `movimentacoes_estoque`.

A consistência entre os dois é garantida por transações.

---

## Limitações

- Aplicação executada apenas no terminal;
- um único usuário de banco;
- sem autenticação;
- sem interface gráfica;
- sem testes automatizados;
- preço tratado como `double` no C++;
- sem pool de conexões.

Essas limitações são compatíveis com o objetivo e o nível proposto para o projeto.

---

## Possíveis evoluções

- Testes automatizados;
- Docker;
- paginação;
- categorias de produtos;
- fornecedores;
- autenticação;
- API;
- interface gráfica;
- pipeline de integração contínua;
- tipo monetário baseado em centavos.

---

## Autor

**João Pedro Martins da Costa**

- GitHub: `joaopedromc-git`
- LinkedIn: `joaop-mcosta`

---

## Status

Projeto concluído e testado.
