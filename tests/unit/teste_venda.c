/*
 * teste_venda.c — Total e troco.
 */
#include "venda.h"

#include "teste.h"

/* Monta um carrinho de R$ 10,00 (4 x R$ 2,50) para os casos de venda. */
static void preparar(Estoque *estoque, Carrinho *carrinho)
{
    estoque_inicializar(estoque);
    carrinho_inicializar(carrinho);
    carrinho_adicionar(carrinho, teste_cadastrar(estoque, 501, 250, 6), 4);
}

static void venda_soma_o_carrinho(void)
{
    Estoque estoque;
    Carrinho carrinho;
    preparar(&estoque, &carrinho);

    Venda venda = venda_calcular(&carrinho);
    VERIFICA_IGUAL(1000, venda.total);
    VERIFICA_IGUAL(4, venda.unidades);
}

static void venda_calcula_o_troco(void)
{
    Estoque estoque;
    Carrinho carrinho;
    preparar(&estoque, &carrinho);
    Venda venda = venda_calcular(&carrinho);

    VERIFICA_IGUAL(0, venda_troco(&venda, 1000));
    VERIFICA_IGUAL(1, venda_troco(&venda, 1001));
    VERIFICA_IGUAL(9000, venda_troco(&venda, 10000));
}

void suite_venda(void)
{
    EXECUTA(venda_soma_o_carrinho);
    EXECUTA(venda_calcula_o_troco);
}
