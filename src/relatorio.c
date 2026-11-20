/*
 * relatorio.c — Acumulação dos totais do dia.
 */
#include "relatorio.h"

#include <assert.h>
#include <string.h>

void relatorio_inicializar(Relatorio *relatorio)
{
    assert(relatorio != NULL);
    memset(relatorio, 0, sizeof *relatorio);
}

void relatorio_registrar_venda(Relatorio *relatorio, const Venda *venda, FormaPagamento forma)
{
    assert(relatorio != NULL && venda != NULL);
    assert(forma >= PAGAMENTO_DINHEIRO && forma < PAGAMENTO_QUANTIDADE);

    relatorio->vendas_realizadas++;
    relatorio->unidades_vendidas += venda->unidades;
    relatorio->total_bruto += venda->bruto;
    relatorio->total_descontos += venda->desconto;
    relatorio->total_arrecadado += venda->total;
    relatorio->por_forma[forma] += venda->total;
}

void relatorio_registrar_cancelamento(Relatorio *relatorio)
{
    assert(relatorio != NULL);
    relatorio->vendas_canceladas++;
}

Centavos relatorio_ticket_medio(const Relatorio *relatorio)
{
    if (relatorio->vendas_realizadas == 0) {
        return 0;
    }
    Centavos vendas = relatorio->vendas_realizadas;
    return (relatorio->total_arrecadado + vendas / 2) / vendas;
}
