/*
 * teste.h — Mini framework de testes unitários, sem dependências externas.
 *
 * Cada caso de teste é uma função `static void` sem parâmetros que usa as
 * macros VERIFICA*. Cada suíte (uma por módulo) executa seus casos com
 * EXECUTA. Uma verificação que falha é reportada com arquivo e linha, e o
 * caso continua, para mostrar todas as falhas de uma vez.
 */
#ifndef TESTE_H
#define TESTE_H

#include <stdbool.h>

#include "estoque.h"

#define VERIFICA(condicao) teste_verificar((condicao), #condicao, __FILE__, __LINE__)

#define VERIFICA_IGUAL(esperado, obtido)                                                           \
    teste_verificar_inteiro((long long)(esperado), (long long)(obtido), #obtido, __FILE__, __LINE__)

#define VERIFICA_TEXTO(esperado, obtido)                                                           \
    teste_verificar_texto((esperado), (obtido), #obtido, __FILE__, __LINE__)

#define EXECUTA(caso) teste_executar(#caso, caso)

void teste_verificar(bool ok, const char *expressao, const char *arquivo, int linha);
void teste_verificar_inteiro(long long esperado, long long obtido, const char *expressao,
                             const char *arquivo, int linha);
void teste_verificar_texto(const char *esperado, const char *obtido, const char *expressao,
                           const char *arquivo, int linha);
void teste_executar(const char *nome, void (*caso)(void));

/* Atalho para os testes: cadastra um produto válido e devolve o ponteiro. */
Produto *teste_cadastrar(Estoque *estoque, int codigo, Centavos preco, int quantidade);

/* Suítes, uma por módulo de regras de negócio. */
void suite_dinheiro(void);
void suite_estoque(void);
void suite_carrinho(void);
void suite_venda(void);
void suite_relatorio(void);

#endif /* TESTE_H */
