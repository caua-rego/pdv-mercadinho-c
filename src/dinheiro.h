/*
 * dinheiro.h — Valores monetários representados em centavos inteiros.
 *
 * Dinheiro nunca é guardado em float/double: em ponto flutuante,
 * 0,1 + 0,2 != 0,3, e os erros de arredondamento se acumulam ao longo do
 * dia. Aqui todo valor em reais é um número inteiro de centavos
 * (R$ 4,99 == 499), e as contas são exatas.
 */
#ifndef DINHEIRO_H
#define DINHEIRO_H

#include <stdbool.h>
#include <stddef.h>

/*
 * Quantia em centavos. 64 bits sobram: o maior total possível de uma venda
 * (20 itens x 99.999 un. x R$ 99.999,99, cerca de 2 * 10^13 centavos) cabe
 * com folga.
 */
typedef long long Centavos;

#define CENTAVOS_POR_REAL 100

/* 100% expresso em pontos-base (1 ponto-base = 0,01%). */
#define CEM_POR_CENTO 10000

/* Tamanho de buffer suficiente para qualquer valor formatado. */
#define DINHEIRO_TAM_TEXTO 32

/*
 * Converte um texto como "4,99", "4.9", "10" ou "-3,50" em centésimos
 * (centavos, no caso de reais). Aceita vírgula ou ponto como separador
 * decimal e no máximo duas casas; não aceita separador de milhar, espaços,
 * notação científica nem mais de 15 dígitos na parte inteira.
 *
 * Retorna false, sem alterar *valor, se o texto não estiver nesse formato.
 */
bool dinheiro_de_texto(const char *texto, Centavos *valor);

/*
 * Escreve o valor no formato brasileiro, sem o símbolo da moeda
 * (123456 -> "1.234,56"), e devolve `destino` para uso direto em printf.
 * Use um buffer de DINHEIRO_TAM_TEXTO bytes para nunca truncar.
 */
char *dinheiro_formatar(Centavos valor, char *destino, size_t tamanho);

/*
 * Calcula a fração `pontos_base` / CEM_POR_CENTO de `valor`, arredondando
 * meio centavo para cima. Ex.: 10% (1000 pontos-base) de R$ 9,99 = R$ 1,00.
 *
 * Pré-condições: valor >= 0 e 0 <= pontos_base <= CEM_POR_CENTO.
 */
Centavos dinheiro_percentual(Centavos valor, long long pontos_base);

#endif /* DINHEIRO_H */
