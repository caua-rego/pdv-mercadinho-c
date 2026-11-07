/*
 * entrada.h — Leitura validada do teclado.
 *
 * Cada função lê a linha inteira com fgets (sem deixar lixo no buffer, como
 * acontece com scanf), converte o texto e, se ele for inválido, explica o
 * problema e repete a pergunta até receber um valor aceitável.
 *
 * Quando a entrada termina (Ctrl+D, Ctrl+Z no Windows ou fim de um arquivo
 * redirecionado), o programa avisa e é encerrado com status de sucesso: não
 * há mais o que ler, e todos os dados vivem só em memória.
 */
#ifndef ENTRADA_H
#define ENTRADA_H

#include <stdbool.h>
#include <stddef.h>

/* Lê um número inteiro no intervalo [min, max]. */
int ler_inteiro(const char *pergunta, int min, int max);

/*
 * Lê um número com até duas casas decimais, com vírgula ou ponto, no
 * intervalo [min, max], e o devolve em centésimos ("4,99" -> 499). Serve
 * para valores em reais (centavos) e para percentuais (pontos-base).
 */
long long ler_decimal(const char *pergunta, long long min, long long max);

/*
 * Lê um texto não vazio, sem espaços nas pontas e sem caracteres de
 * controle, com no máximo (tamanho - 1) caracteres, e o copia em `destino`.
 */
void ler_texto(const char *pergunta, char *destino, size_t tamanho);

/* Pergunta de sim ou não. Aceita s, sim, n ou nao, sem diferenciar caixa. */
bool ler_confirmacao(const char *pergunta);

#endif /* ENTRADA_H */
