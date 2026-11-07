/*
 * dinheiro.c — Conversão, formatação e percentuais de valores em centavos.
 */
#include "dinheiro.h"

#include <assert.h>
#include <ctype.h>
#include <limits.h>
#include <stdio.h>

/*
 * Com no máximo 15 dígitos na parte inteira, o valor em centavos fica abaixo
 * de 10^17, longe do limite de um long long (~9,2 * 10^18): a conversão
 * nunca transborda.
 */
#define MAX_DIGITOS_INTEIROS 15
#define MAX_CASAS_DECIMAIS   2

bool dinheiro_de_texto(const char *texto, Centavos *valor)
{
    assert(texto != NULL && valor != NULL);

    const char *p = texto;
    bool negativo = false;
    if (*p == '+' || *p == '-') {
        negativo = (*p == '-');
        p++;
    }

    Centavos reais = 0;
    int digitos = 0;
    for (; isdigit((unsigned char)*p); p++) {
        if (++digitos > MAX_DIGITOS_INTEIROS) {
            return false;
        }
        reais = reais * 10 + (*p - '0');
    }
    if (digitos == 0) {
        return false;
    }

    Centavos fracao = 0;
    int casas = 0;
    if (*p == ',' || *p == '.') {
        for (p++; isdigit((unsigned char)*p); p++) {
            if (++casas > MAX_CASAS_DECIMAIS) {
                return false;
            }
            fracao = fracao * 10 + (*p - '0');
        }
        if (casas == 0) {
            return false; /* "5," sem as casas decimais */
        }
    }
    if (*p != '\0') {
        return false;
    }

    /* "4,9" vale 4,90: completa as casas que faltam. */
    for (; casas < MAX_CASAS_DECIMAIS; casas++) {
        fracao *= 10;
    }

    Centavos total = reais * CENTAVOS_POR_REAL + fracao;
    *valor = negativo ? -total : total;
    return true;
}

char *dinheiro_formatar(Centavos valor, char *destino, size_t tamanho)
{
    assert(destino != NULL && tamanho > 0);

    /* O módulo é calculado em unsigned porque -LLONG_MIN não cabe em long long. */
    unsigned long long modulo =
        valor < 0 ? 0ULL - (unsigned long long)valor : (unsigned long long)valor;
    unsigned long long reais = modulo / CENTAVOS_POR_REAL;
    unsigned long long centavos = modulo % CENTAVOS_POR_REAL;

    /* Escreve os dígitos dos reais de trás para frente, com '.' a cada três. */
    char inteiro[DINHEIRO_TAM_TEXTO];
    char *p = inteiro + sizeof inteiro;
    *--p = '\0';
    int digitos = 0;
    do {
        if (digitos > 0 && digitos % 3 == 0) {
            *--p = '.';
        }
        *--p = (char)('0' + reais % 10);
        reais /= 10;
        digitos++;
    } while (reais > 0);

    snprintf(destino, tamanho, "%s%s,%02llu", valor < 0 ? "-" : "", p, centavos);
    return destino;
}

Centavos dinheiro_percentual(Centavos valor, long long pontos_base)
{
    assert(valor >= 0 && valor <= (LLONG_MAX - CEM_POR_CENTO) / CEM_POR_CENTO);
    assert(pontos_base >= 0 && pontos_base <= CEM_POR_CENTO);

    return (valor * pontos_base + CEM_POR_CENTO / 2) / CEM_POR_CENTO;
}
