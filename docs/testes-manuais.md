# Roteiro de Testes Manuais

## Preparação

Na raiz do projeto, execute:

```powershell
Set-Location "C:\sistema-vendas-cpp"
powershell -ExecutionPolicy Bypass -File ".\scripts\run.ps1"
```

---

## 1. Clientes

### 1.1 Cadastrar cliente válido

**Dados de teste:**

- Nome: `Cliente Teste`
- E-mail: `cliente.teste@email.com`
- Telefone: `(11) 99999-9999`

**Resultado esperado:**

- O cliente é cadastrado com sucesso.
- O ID gerado é exibido.
- O cliente aparece na listagem.

### 1.2 Cadastrar cliente sem dados opcionais

**Dados de teste:**

- Nome: `Cliente Sem Contato`
- E-mail: deixar vazio
- Telefone: deixar vazio

**Resultado esperado:**

- O cadastro é realizado.
- E-mail e telefone aparecem como `Nao informado`.

### 1.3 Validar nome vazio

**Dados de teste:**

- Nome: deixar vazio

**Resultado esperado:**

- O cadastro é rejeitado imediatamente.
- O sistema informa que o nome não pode ficar vazio.

### 1.4 Validar e-mail inválido

**Dados de teste:**

- Nome: `Cliente Email Invalido`
- E-mail: `clienteemail.com`

**Resultado esperado:**

- O cadastro é rejeitado.
- O sistema informa que o e-mail é inválido.

### 1.5 Validar telefone inválido

**Dados de teste:**

- Nome: `Cliente Telefone Invalido`
- E-mail: deixar vazio
- Telefone: `abc123`

**Resultado esperado:**

- O cadastro é rejeitado.
- O sistema informa que o telefone possui caracteres inválidos.

### 1.6 Validar e-mail duplicado

Cadastre um cliente com:

- E-mail: `cliente.teste@email.com`

Depois tente cadastrar outro cliente com o mesmo e-mail.

**Resultado esperado:**

- O segundo cadastro é rejeitado.
- O sistema informa que já existe um cliente com esse e-mail.

Repita o teste usando letras maiúsculas:

- E-mail: `CLIENTE.TESTE@EMAIL.COM`

**Resultado esperado:**

- O cadastro também é rejeitado.

### 1.7 Buscar cliente por ID

**Procedimento:**

1. Cadastre um cliente.
2. Copie o ID exibido.
3. Use a opção de busca por ID.

**Resultado esperado:**

- O cliente correto é exibido.
- Nome, e-mail, telefone e data de cadastro aparecem corretamente.

### 1.8 Buscar clientes por nome

**Pesquisa:**

```text
Cliente
```

**Resultado esperado:**

- Todos os clientes cujo nome contém `Cliente` são exibidos.
- A busca não diferencia letras maiúsculas e minúsculas.

### 1.9 Editar cliente mantendo dados opcionais

**Procedimento:**

1. Escolha um cliente que possua e-mail e telefone.
2. Altere o nome.
3. Pressione Enter no e-mail.
4. Pressione Enter no telefone.

**Resultado esperado:**

- O nome é atualizado.
- O e-mail anterior é mantido.
- O telefone anterior é mantido.

### 1.10 Editar cliente removendo dado opcional

**Procedimento:**

1. Escolha um cliente que possua e-mail ou telefone.
2. Digite `-` no campo que deseja remover.

**Resultado esperado:**

- O campo é salvo como `NULL`.
- Na consulta, aparece como `Nao informado`.

### 1.11 Remover cliente

**Procedimento:**

1. Escolha a opção de remover cliente.
2. Informe um ID válido.
3. Confirme com `S`.

**Resultado esperado:**

- O cliente é removido.
- O cliente não aparece mais na listagem.

Repita respondendo `N`.

**Resultado esperado:**

- A operação é cancelada.
- O cliente continua cadastrado.

---

## 2. Produtos

### 2.1 Cadastrar produto válido

**Dados de teste:**

- Nome: `Produto Teste`
- Descrição: `Produto usado nos testes`
- Preço: `100,50`
- Estoque inicial: `10`

**Resultado esperado:**

- O produto é cadastrado.
- O ID gerado é exibido.
- O preço aparece como `100.50`.
- O estoque inicial é `10`.

### 2.2 Cadastrar produto com ponto decimal

**Dados de teste:**

- Nome: `Produto Decimal`
- Descrição: `Teste de valor com ponto`
- Preço: `75.90`
- Estoque inicial: `5`

**Resultado esperado:**

- O produto é cadastrado normalmente.

### 2.3 Validar nome vazio

**Dados de teste:**

- Nome: deixar vazio

**Resultado esperado:**

- O cadastro é rejeitado.
- O sistema informa que o nome do produto é obrigatório.

### 2.4 Validar preço negativo

**Dados de teste:**

- Preço: `-10`

**Resultado esperado:**

- O cadastro é rejeitado.
- O sistema informa que o preço não pode ser negativo.

### 2.5 Validar estoque negativo

**Dados de teste:**

- Estoque: `-5`

**Resultado esperado:**

- O cadastro é rejeitado.
- O sistema informa que o estoque não pode ser negativo.

### 2.6 Buscar produto por ID

**Procedimento:**

1. Cadastre um produto.
2. Use a busca por ID.

**Resultado esperado:**

- O produto correto é exibido.
- Nome, descrição, preço, estoque, estoque mínimo e status aparecem.

### 2.7 Editar produto

**Procedimento:**

1. Escolha um produto.
2. Altere nome, descrição e preço.

**Resultado esperado:**

- Os novos valores aparecem na listagem e na busca por ID.

### 2.8 Configurar estoque mínimo

**Dados de teste:**

- Estoque mínimo: `8`

**Resultado esperado:**

- O novo valor é salvo.
- A busca por ID exibe estoque mínimo igual a `8`.

### 2.9 Validar estoque mínimo negativo

**Dados de teste:**

- Estoque mínimo: `-1`

**Resultado esperado:**

- A operação é rejeitada.
- O valor anterior é mantido.

### 2.10 Inativar produto

**Procedimento:**

1. Escolha um produto ativo.
2. Confirme a inativação com `S`.

**Resultado esperado:**

- O produto continua no banco.
- O status aparece como `Inativo`.

Repita respondendo `N`.

**Resultado esperado:**

- A operação é cancelada.

---

## 3. Movimentações de estoque

### 3.1 Registrar entrada

Considere um produto com estoque atual igual a `10`.

**Dados de teste:**

- Entrada: `5`
- Observação: `Reposicao de estoque`

**Resultado esperado:**

- O estoque final passa para `15`.
- Uma movimentação do tipo `ENTRADA` é registrada.
- A observação é salva.

### 3.2 Registrar saída

Considere um produto com estoque atual igual a `15`.

**Dados de teste:**

- Saída: `4`
- Observação: `Consumo interno`

**Resultado esperado:**

- O estoque final passa para `11`.
- Uma movimentação do tipo `SAIDA` é registrada.

### 3.3 Saída igual ao estoque disponível

Considere um produto com estoque atual igual a `11`.

**Dados de teste:**

- Saída: `11`

**Resultado esperado:**

- A operação é aceita.
- O estoque final passa para `0`.

### 3.4 Saída maior que o estoque

Considere um produto com estoque atual igual a `10`.

**Dados de teste:**

- Saída: `20`

**Resultado esperado:**

- A operação é rejeitada.
- O estoque continua igual a `10`.
- Nenhuma movimentação inválida é registrada.

### 3.5 Quantidade igual a zero

**Dados de teste:**

- Entrada: `0`
- Saída: `0`

**Resultado esperado:**

- As operações são rejeitadas.

### 3.6 Quantidade negativa

**Dados de teste:**

- Entrada: `-1`
- Saída: `-1`

**Resultado esperado:**

- As operações são rejeitadas.

### 3.7 Produto inexistente

**Dados de teste:**

- ID: um valor que não existe

**Resultado esperado:**

- O sistema informa que o produto não foi encontrado.
- Nenhuma movimentação é registrada.

### 3.8 Produto inativo

**Procedimento:**

1. Inative um produto.
2. Tente registrar entrada.
3. Tente registrar saída.

**Resultado esperado:**

- As duas operações são rejeitadas.
- O estoque não é alterado.
- Nenhuma movimentação é inserida.

### 3.9 Consultar histórico

**Procedimento:**

1. Registre pelo menos uma entrada.
2. Registre pelo menos uma saída.
3. Consulte as movimentações do produto.

**Resultado esperado:**

- As movimentações aparecem da mais recente para a mais antiga.
- Tipo, quantidade, observação e data são exibidos.

---

## 4. Relatórios

### 4.1 Resumo do estoque

**Verificar:**

- total de produtos ativos;
- total de unidades em estoque;
- valor financeiro total do estoque.

**Resultado esperado:**

- Os valores correspondem aos produtos ativos cadastrados.
- Produtos inativos não entram no cálculo.

### 4.2 Produtos com estoque baixo

Configure um produto com:

- Estoque atual: `5`
- Estoque mínimo: `5`

**Resultado esperado:**

- O produto aparece no relatório.

Depois configure:

- Estoque atual: `6`
- Estoque mínimo: `5`

**Resultado esperado:**

- O produto não aparece no relatório.

### 4.3 Movimentações recentes

**Resultado esperado:**

- As movimentações aparecem da mais recente para a mais antiga.
- O nome do produto é exibido por meio do relacionamento entre as tabelas.
- O limite de registros é respeitado.

### 4.4 Produtos com mais saídas

**Procedimento:**

1. Registre saídas em produtos diferentes.
2. Faça um produto acumular mais saídas que os outros.

**Resultado esperado:**

- Os produtos aparecem ordenados pelo total de unidades de saída.
- O produto com mais saídas aparece na primeira posição.

### 4.5 Resumo de clientes

**Verificar:**

- total geral de clientes;
- total de clientes cadastrados nos últimos 30 dias.

**Resultado esperado:**

- Os valores correspondem aos registros da tabela `clientes`.

### 4.6 Clientes recentes

**Resultado esperado:**

- Os clientes aparecem do cadastro mais recente para o mais antigo.
- O limite de registros é respeitado.
- Campos nulos aparecem como `Nao informado`.

---

## 5. Exportação CSV

### 5.1 Executar exportação

No menu de relatórios, use a opção de exportar todos os relatórios.

**Resultado esperado:**

Os seguintes arquivos são criados na pasta `exports`:

- `resumo_estoque_DATA_HORA.csv`
- `estoque_baixo_DATA_HORA.csv`
- `movimentacoes_recentes_DATA_HORA.csv`
- `produtos_mais_saidas_DATA_HORA.csv`
- `resumo_clientes_DATA_HORA.csv`
- `clientes_recentes_DATA_HORA.csv`

### 5.2 Abrir no Excel

**Resultado esperado:**

- Os arquivos abrem normalmente.
- Os dados aparecem separados em colunas.
- Os acentos são exibidos corretamente.
- Os cabeçalhos estão presentes.

### 5.3 Testar caracteres especiais

Cadastre uma descrição ou observação contendo:

```text
Produto com; ponto e vírgula
```

E outra contendo:

```text
Produto "especial"
```

**Resultado esperado:**

- O conteúdo permanece em uma única célula do CSV.
- As aspas são escapadas corretamente.

### 5.4 Executar exportação duas vezes

**Resultado esperado:**

- Arquivos com horários diferentes são criados.
- A exportação anterior não é sobrescrita.

---

## 6. Inicialização e configuração

### 6.1 Executar pelo script

Na raiz do projeto:

```powershell
powershell -ExecutionPolicy Bypass -File ".\scripts\run.ps1"
```

**Resultado esperado:**

- O script encontra CMake, G++ e Ninja.
- A configuração local é carregada.
- O projeto é compilado.
- O sistema é iniciado.

### 6.2 Configuração ausente

Renomeie temporariamente:

```text
scripts/config.local.ps1
```

**Resultado esperado:**

- O script informa que `DATABASE_URL` não está configurada.
- O sistema não inicia com configuração incompleta.

Depois restaure o arquivo.

### 6.3 PostgreSQL parado

Pare temporariamente o serviço do PostgreSQL e execute o sistema.

**Resultado esperado:**

- O sistema exibe uma mensagem de erro de conexão.
- O programa é encerrado sem travar.

Depois inicie novamente o serviço.

---

## 7. Resultado final

Marque os módulos concluídos:

- [ X ] Cadastro e consulta de clientes
- [ X ] Edição e remoção de clientes
- [ X ] Validação de clientes
- [ X ] Cadastro e consulta de produtos
- [ X ] Edição e inativação de produtos
- [ X ] Configuração de estoque mínimo
- [ X ] Entradas de estoque
- [ X ] Saídas de estoque
- [ X ] Bloqueio de estoque insuficiente
- [ X ] Histórico de movimentações
- [ X ] Relatórios de estoque
- [ X ] Relatórios de clientes
- [ X ] Exportação CSV
- [ X ] Script de execução
- [ X ] Tratamento de erros

## Aprovação

- [ X ] Todos os testes obrigatórios foram executados
- [ X ] Nenhum erro crítico foi encontrado
- [ X ] O projeto está pronto para revisão final