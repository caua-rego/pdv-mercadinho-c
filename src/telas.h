/*
 * telas.h — Telas do PDV, uma por opção do menu principal.
 *
 * As telas são a única parte do programa que conversa com o operador: leem
 * os dados com o módulo entrada, acionam as regras de negócio (estoque,
 * carrinho, venda e relatorio) e mostram o resultado.
 */
#ifndef TELAS_H
#define TELAS_H

#include "estoque.h"
#include "relatorio.h"

/* Opção 1: cadastra um produto novo. */
void tela_cadastrar_produto(Estoque *estoque);

/* Opção 2: soma ao estoque as unidades recebidas de um produto. */
void tela_entrada_estoque(Estoque *estoque);

/* Opção 3: lista os produtos, destacando os de estoque baixo. */
void tela_listar_estoque(const Estoque *estoque);

/* Opção 4: mostra a ficha de um produto. */
void tela_consultar_produto(const Estoque *estoque);

/* Opção 5: conduz uma venda, do carrinho ao troco. */
void tela_realizar_venda(Estoque *estoque, Relatorio *relatorio);

/* Opção 6: mostra o relatório do dia. */
void tela_relatorio_do_dia(const Relatorio *relatorio, const Estoque *estoque);

#endif /* TELAS_H */
