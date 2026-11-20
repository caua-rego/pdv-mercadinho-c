/*
 * teste_venda.c — Desconto, total, troco e formas de pagamento.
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

static void venda_sem_desconto_cobra_o_bruto(void)
{
    Estoque estoque;
    Carrinho carrinho;
    preparar(&estoque, &carrinho);

    Venda venda = venda_calcular(&carrinho, 0);
    VERIFICA_IGUAL(1000, venda.bruto);
    VERIFICA_IGUAL(0, venda.desconto);
    VERIFICA_IGUAL(1000, venda.total);
    VERIFICA_IGUAL(4, venda.unidades);
}

static void venda_aplica_desconto_percentual(void)
{
    Estoque estoque;
    Carrinho carrinho;
    preparar(&estoque, &carrinho);

    Venda venda = venda_calcular(&carrinho, 1000); /* 10% */
    VERIFICA_IGUAL(100, venda.desconto);
    VERIFICA_IGUAL(900, venda.total);

    venda = venda_calcular(&carrinho, DESCONTO_MAX_PONTOS_BASE); /* 50% */
    VERIFICA_IGUAL(500, venda.desconto);
    VERIFICA_IGUAL(500, venda.total);
}

static void venda_arredonda_o_desconto_ao_centavo(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    Carrinho carrinho;
    carrinho_inicializar(&carrinho);
    carrinho_adicionar(&carrinho, teste_cadastrar(&estoque, 1, 999, 1), 1);

    Venda venda = venda_calcular(&carrinho, 1250); /* 12,5% de 9,99 = 1,24875 */
    VERIFICA_IGUAL(125, venda.desconto);
    VERIFICA_IGUAL(874, venda.total);
    VERIFICA_IGUAL(venda.bruto, venda.desconto + venda.total);
}

static void venda_calcula_o_troco(void)
{
    Estoque estoque;
    Carrinho carrinho;
    preparar(&estoque, &carrinho);
    Venda venda = venda_calcular(&carrinho, 0);

    VERIFICA_IGUAL(0, venda_troco(&venda, 1000));
    VERIFICA_IGUAL(1, venda_troco(&venda, 1001));
    VERIFICA_IGUAL(9000, venda_troco(&venda, 10000));
}

static void venda_nomeia_as_formas_de_pagamento(void)
{
    VERIFICA_TEXTO("Dinheiro", forma_pagamento_nome(PAGAMENTO_DINHEIRO));
    VERIFICA_TEXTO("Cartao de debito", forma_pagamento_nome(PAGAMENTO_DEBITO));
    VERIFICA_TEXTO("Cartao de credito", forma_pagamento_nome(PAGAMENTO_CREDITO));
    VERIFICA_TEXTO("PIX", forma_pagamento_nome(PAGAMENTO_PIX));
}

void suite_venda(void)
{
    EXECUTA(venda_sem_desconto_cobra_o_bruto);
    EXECUTA(venda_aplica_desconto_percentual);
    EXECUTA(venda_arredonda_o_desconto_ao_centavo);
    EXECUTA(venda_calcula_o_troco);
    EXECUTA(venda_nomeia_as_formas_de_pagamento);
}
