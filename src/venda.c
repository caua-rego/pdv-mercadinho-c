/*
 * venda.c — Cálculo do total e do troco.
 */
#include "venda.h"

#include <assert.h>

static const char *const NOMES_PAGAMENTO[PAGAMENTO_QUANTIDADE] = {
    [PAGAMENTO_DINHEIRO] = "Dinheiro",
    [PAGAMENTO_DEBITO] = "Cartao de debito",
    [PAGAMENTO_CREDITO] = "Cartao de credito",
    [PAGAMENTO_PIX] = "PIX",
};

const char *forma_pagamento_nome(FormaPagamento forma)
{
    assert(forma >= PAGAMENTO_DINHEIRO && forma < PAGAMENTO_QUANTIDADE);
    return NOMES_PAGAMENTO[forma];
}

Venda venda_calcular(const Carrinho *carrinho)
{
    assert(carrinho != NULL);

    Venda venda;
    venda.total = carrinho_total(carrinho);
    venda.unidades = carrinho_unidades(carrinho);
    return venda;
}

Centavos venda_troco(const Venda *venda, Centavos pago)
{
    assert(venda != NULL && pago >= venda->total);
    return pago - venda->total;
}
