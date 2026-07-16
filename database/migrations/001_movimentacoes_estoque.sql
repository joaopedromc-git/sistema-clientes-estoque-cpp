ALTER TABLE produtos
ADD COLUMN estoque_minimo INTEGER NOT NULL DEFAULT 5
CHECK (estoque_minimo >= 0);

CREATE TABLE movimentacoes_estoque (
    id INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    produto_id INTEGER NOT NULL,
    tipo VARCHAR(10) NOT NULL,
    quantidade INTEGER NOT NULL,
    observacao VARCHAR(255),
    data_movimentacao TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,

    CONSTRAINT fk_movimentacao_produto
        FOREIGN KEY (produto_id)
        REFERENCES produtos(id),

    CONSTRAINT ck_movimentacao_tipo
        CHECK (tipo IN ('ENTRADA', 'SAIDA')),

    CONSTRAINT ck_movimentacao_quantidade
        CHECK (quantidade > 0)
);

CREATE INDEX idx_movimentacoes_produto
ON movimentacoes_estoque(produto_id);

CREATE INDEX idx_movimentacoes_data
ON movimentacoes_estoque(data_movimentacao);