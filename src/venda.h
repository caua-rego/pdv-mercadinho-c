/*
 * venda.h — Fechamento de uma venda: total e troco (regras de negócio).
 */
#ifndef VENDA_H
#define VENDA_H

#include "carrinho.h"
#include "dinheiro.h"

/* Valores de uma venda fechada. */
typedef struct {
    Centavos total; /* soma dos subtotais: o que o cliente paga */
    int unidades;   /* unidades vendidas */
} Venda;

/* Fecha os valores da venda a partir do carrinho. */
Venda venda_calcular(const Carrinho *carrinho);

/* Troco para um pagamento em dinheiro. Pré-condição: pago >= venda->total. */
Centavos venda_troco(const Venda *venda, Centavos pago);

#endif /* VENDA_H */
