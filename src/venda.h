/*
 * venda.h — Fechamento de uma venda: total, troco e formas de pagamento
 * (regras de negócio).
 */
#ifndef VENDA_H
#define VENDA_H

#include "carrinho.h"
#include "dinheiro.h"

typedef enum {
    PAGAMENTO_DINHEIRO = 0,
    PAGAMENTO_DEBITO,
    PAGAMENTO_CREDITO,
    PAGAMENTO_PIX,
    PAGAMENTO_QUANTIDADE /* número de formas; mantenha sempre por último */
} FormaPagamento;

/* Valores de uma venda fechada. */
typedef struct {
    Centavos total; /* soma dos subtotais: o que o cliente paga */
    int unidades;   /* unidades vendidas */
} Venda;

/* Nome da forma de pagamento para exibição, ex.: "Cartao de debito". */
const char *forma_pagamento_nome(FormaPagamento forma);

/* Fecha os valores da venda a partir do carrinho. */
Venda venda_calcular(const Carrinho *carrinho);

/* Troco para um pagamento em dinheiro. Pré-condição: pago >= venda->total. */
Centavos venda_troco(const Venda *venda, Centavos pago);

#endif /* VENDA_H */
