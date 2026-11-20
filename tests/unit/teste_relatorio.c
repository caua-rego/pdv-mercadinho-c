/*
 * teste_relatorio.c — Acumulação dos totais do dia.
 */
#include "relatorio.h"

#include "teste.h"

static Venda venda_de(Centavos bruto, Centavos desconto, int unidades)
{
    Venda venda;
    venda.bruto = bruto;
    venda.desconto = desconto;
    venda.total = bruto - desconto;
    venda.unidades = unidades;
    return venda;
}

static void relatorio_comeca_zerado(void)
{
    Relatorio relatorio;
    relatorio_inicializar(&relatorio);

    VERIFICA_IGUAL(0, relatorio.vendas_realizadas);
    VERIFICA_IGUAL(0, relatorio.vendas_canceladas);
    VERIFICA_IGUAL(0, relatorio.unidades_vendidas);
    VERIFICA_IGUAL(0, relatorio.total_arrecadado);
    for (int i = 0; i < PAGAMENTO_QUANTIDADE; i++) {
        VERIFICA_IGUAL(0, relatorio.por_forma[i]);
    }
    VERIFICA_IGUAL(0, relatorio_ticket_medio(&relatorio));
}

static void relatorio_acumula_vendas_por_forma_de_pagamento(void)
{
    Relatorio relatorio;
    relatorio_inicializar(&relatorio);

    Venda debito = venda_de(3488, 0, 4);
    Venda dinheiro = venda_de(1996, 0, 3);
    Venda pix = venda_de(1000, 100, 4);
    relatorio_registrar_venda(&relatorio, &debito, PAGAMENTO_DEBITO);
    relatorio_registrar_venda(&relatorio, &dinheiro, PAGAMENTO_DINHEIRO);
    relatorio_registrar_venda(&relatorio, &pix, PAGAMENTO_PIX);

    VERIFICA_IGUAL(3, relatorio.vendas_realizadas);
    VERIFICA_IGUAL(11, relatorio.unidades_vendidas);
    VERIFICA_IGUAL(6484, relatorio.total_bruto);
    VERIFICA_IGUAL(100, relatorio.total_descontos);
    VERIFICA_IGUAL(6384, relatorio.total_arrecadado);
    VERIFICA_IGUAL(1996, relatorio.por_forma[PAGAMENTO_DINHEIRO]);
    VERIFICA_IGUAL(3488, relatorio.por_forma[PAGAMENTO_DEBITO]);
    VERIFICA_IGUAL(0, relatorio.por_forma[PAGAMENTO_CREDITO]);
    VERIFICA_IGUAL(900, relatorio.por_forma[PAGAMENTO_PIX]);
}

static void relatorio_conta_cancelamentos_sem_mexer_nos_totais(void)
{
    Relatorio relatorio;
    relatorio_inicializar(&relatorio);
    relatorio_registrar_cancelamento(&relatorio);
    relatorio_registrar_cancelamento(&relatorio);

    VERIFICA_IGUAL(2, relatorio.vendas_canceladas);
    VERIFICA_IGUAL(0, relatorio.vendas_realizadas);
    VERIFICA_IGUAL(0, relatorio.total_arrecadado);
}

static void relatorio_calcula_ticket_medio_arredondado(void)
{
    Relatorio relatorio;
    relatorio_inicializar(&relatorio);

    Venda a = venda_de(3488, 0, 1);
    Venda b = venda_de(1996, 0, 1);
    relatorio_registrar_venda(&relatorio, &a, PAGAMENTO_DEBITO);
    relatorio_registrar_venda(&relatorio, &b, PAGAMENTO_DINHEIRO);
    VERIFICA_IGUAL(2742, relatorio_ticket_medio(&relatorio)); /* 54,84 / 2 */

    Venda c = venda_de(1, 0, 1);
    relatorio_registrar_venda(&relatorio, &c, PAGAMENTO_PIX);
    VERIFICA_IGUAL(1828, relatorio_ticket_medio(&relatorio)); /* 54,85 / 3 = 18,2833 */
}

void suite_relatorio(void)
{
    EXECUTA(relatorio_comeca_zerado);
    EXECUTA(relatorio_acumula_vendas_por_forma_de_pagamento);
    EXECUTA(relatorio_conta_cancelamentos_sem_mexer_nos_totais);
    EXECUTA(relatorio_calcula_ticket_medio_arredondado);
}
