/*
 * venda.c — Cálculo do total e do troco.
 */
#include "venda.h"

#include <assert.h>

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
