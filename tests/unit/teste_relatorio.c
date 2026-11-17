/*
 * teste_relatorio.c — Acumulação dos totais do dia.
 */
#include "relatorio.h"

#include "teste.h"

static Venda venda_de(Centavos total, int unidades)
{
    Venda venda;
    venda.total = total;
    venda.unidades = unidades;
    return venda;
}

static void relatorio_comeca_zerado(void)
{
    Relatorio relatorio;
    relatorio_inicializar(&relatorio);

    VERIFICA_IGUAL(0, relatorio.vendas_realizadas);
    VERIFICA_IGUAL(0, relatorio.unidades_vendidas);
    VERIFICA_IGUAL(0, relatorio.total_arrecadado);
    VERIFICA_IGUAL(0, relatorio_ticket_medio(&relatorio));
}

static void relatorio_acumula_vendas(void)
{
    Relatorio relatorio;
    relatorio_inicializar(&relatorio);

    Venda a = venda_de(3488, 4);
    Venda b = venda_de(1996, 3);
    relatorio_registrar_venda(&relatorio, &a);
    relatorio_registrar_venda(&relatorio, &b);

    VERIFICA_IGUAL(2, relatorio.vendas_realizadas);
    VERIFICA_IGUAL(7, relatorio.unidades_vendidas);
    VERIFICA_IGUAL(5484, relatorio.total_arrecadado);
}

static void relatorio_calcula_ticket_medio_arredondado(void)
{
    Relatorio relatorio;
    relatorio_inicializar(&relatorio);

    Venda a = venda_de(3488, 1);
    Venda b = venda_de(1996, 1);
    relatorio_registrar_venda(&relatorio, &a);
    relatorio_registrar_venda(&relatorio, &b);
    VERIFICA_IGUAL(2742, relatorio_ticket_medio(&relatorio)); /* 54,84 / 2 */

    Venda c = venda_de(1, 1);
    relatorio_registrar_venda(&relatorio, &c);
    VERIFICA_IGUAL(1828, relatorio_ticket_medio(&relatorio)); /* 54,85 / 3 = 18,2833 */
}

void suite_relatorio(void)
{
    EXECUTA(relatorio_comeca_zerado);
    EXECUTA(relatorio_acumula_vendas);
    EXECUTA(relatorio_calcula_ticket_medio_arredondado);
}
