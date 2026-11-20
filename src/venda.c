/*
 * venda.c — Cálculo de desconto, total e troco.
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

Venda venda_calcular(const Carrinho *carrinho, long long desconto_pontos_base)
{
    assert(carrinho != NULL);
    assert(desconto_pontos_base >= 0 && desconto_pontos_base <= DESCONTO_MAX_PONTOS_BASE);

    Venda venda;
    venda.bruto = carrinho_total(carrinho);
    venda.desconto = dinheiro_percentual(venda.bruto, desconto_pontos_base);
    venda.total = venda.bruto - venda.desconto;
    venda.unidades = carrinho_unidades(carrinho);
    return venda;
}

Centavos venda_troco(const Venda *venda, Centavos pago)
{
    assert(venda != NULL && pago >= venda->total);
    return pago - venda->total;
}
