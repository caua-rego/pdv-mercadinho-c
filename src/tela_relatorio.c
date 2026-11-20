/*
 * tela_relatorio.c — Opção 6: relatório do dia.
 */
#include "telas.h"

#include <stdio.h>

/* Imprime "Rotulo ......: R$ 1.234,56" alinhado com as demais linhas. */
static void linha_valor(const char *rotulo, Centavos valor)
{
    char texto[DINHEIRO_TAM_TEXTO];
    printf("%s: R$ %s\n", rotulo, dinheiro_formatar(valor, texto, sizeof texto));
}

void tela_relatorio_do_dia(const Relatorio *relatorio, const Estoque *estoque)
{
    puts("\n--- RELATORIO DO DIA ---");
    printf("Vendas realizadas ......: %d\n", relatorio->vendas_realizadas);
    printf("Vendas canceladas ......: %d\n", relatorio->vendas_canceladas);
    printf("Unidades vendidas ......: %d\n", relatorio->unidades_vendidas);
    linha_valor("Total bruto ............", relatorio->total_bruto);
    linha_valor("Descontos concedidos ...", relatorio->total_descontos);
    linha_valor("Total arrecadado .......", relatorio->total_arrecadado);

    if (relatorio->vendas_realizadas > 0) {
        linha_valor("Ticket medio ...........", relatorio_ticket_medio(relatorio));
    }

    const Produto *top = estoque_mais_vendido(estoque);
    if (top == NULL) {
        puts("Produto mais vendido ...: nenhuma venda registrada");
    } else {
        printf("Produto mais vendido ...: %s (codigo %d) - %d un.\n", top->nome, top->codigo,
               top->vendidos);
    }

    if (relatorio->vendas_realizadas > 0) {
        puts("\nArrecadado por forma de pagamento:");
        for (int i = 0; i < PAGAMENTO_QUANTIDADE; i++) {
            char valor[DINHEIRO_TAM_TEXTO];
            printf("  %-20s R$ %12s\n", forma_pagamento_nome((FormaPagamento)i),
                   dinheiro_formatar(relatorio->por_forma[i], valor, sizeof valor));
        }
    }
}
