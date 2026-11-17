/*
 * relatorio.h — Totais acumulados do dia (regras de negócio).
 *
 * "Dia" é o período em que o programa fica aberto: os totais começam
 * zerados e, como tudo vive em memória, se perdem ao sair.
 */
#ifndef RELATORIO_H
#define RELATORIO_H

#include "dinheiro.h"
#include "venda.h"

typedef struct {
    int vendas_realizadas;     /* vendas pagas */
    int unidades_vendidas;     /* soma das unidades das vendas pagas */
    Centavos total_arrecadado; /* soma dos totais das vendas pagas */
} Relatorio;

/* Zera todos os totais. */
void relatorio_inicializar(Relatorio *relatorio);

/* Soma uma venda concluída aos totais do dia. */
void relatorio_registrar_venda(Relatorio *relatorio, const Venda *venda);

/* Valor médio por venda, arredondado ao centavo; 0 se não houve vendas. */
Centavos relatorio_ticket_medio(const Relatorio *relatorio);

#endif /* RELATORIO_H */
