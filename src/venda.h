/*
 * venda.h — Fechamento de uma venda: desconto, total, troco e formas de
 * pagamento (regras de negócio).
 */
#ifndef VENDA_H
#define VENDA_H

#include "carrinho.h"
#include "dinheiro.h"

/* Maior desconto permitido: 50,00% em pontos-base. */
#define DESCONTO_MAX_PONTOS_BASE 5000

typedef enum {
    PAGAMENTO_DINHEIRO = 0,
    PAGAMENTO_DEBITO,
    PAGAMENTO_CREDITO,
    PAGAMENTO_PIX,
    PAGAMENTO_QUANTIDADE /* número de formas; mantenha sempre por último */
} FormaPagamento;

/* Valores de uma venda fechada. */
typedef struct {
    Centavos bruto;    /* soma dos subtotais do carrinho */
    Centavos desconto; /* desconto concedido */
    Centavos total;    /* bruto - desconto: o que o cliente paga */
    int unidades;      /* unidades vendidas */
} Venda;

/* Nome da forma de pagamento para exibição, ex.: "Cartao de debito". */
const char *forma_pagamento_nome(FormaPagamento forma);

/*
 * Fecha os valores da venda a partir do carrinho e do desconto em
 * pontos-base (0 a DESCONTO_MAX_PONTOS_BASE). O desconto é arredondado para
 * o centavo mais próximo, com meio centavo arredondado para cima.
 */
Venda venda_calcular(const Carrinho *carrinho, long long desconto_pontos_base);

/* Troco para um pagamento em dinheiro. Pré-condição: pago >= venda->total. */
Centavos venda_troco(const Venda *venda, Centavos pago);

#endif /* VENDA_H */
