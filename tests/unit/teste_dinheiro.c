/*
 * teste_dinheiro.c — Conversão, formatação e percentuais em centavos.
 */
#include "dinheiro.h"

#include <limits.h>

#include "teste.h"

/* Converte e devolve o valor, ou -999 se a conversão for recusada. */
static Centavos converter(const char *texto)
{
    Centavos valor = -999;
    return dinheiro_de_texto(texto, &valor) ? valor : -999;
}

static void dinheiro_converte_inteiros_e_decimais(void)
{
    VERIFICA_IGUAL(1000, converter("10"));
    VERIFICA_IGUAL(499, converter("4,99"));
    VERIFICA_IGUAL(499, converter("4.99"));
    VERIFICA_IGUAL(490, converter("4,9"));
    VERIFICA_IGUAL(0, converter("0"));
    VERIFICA_IGUAL(1, converter("0,01"));
    VERIFICA_IGUAL(999999999, converter("9999999,99"));
}

static void dinheiro_converte_sinal(void)
{
    VERIFICA_IGUAL(-350, converter("-3,50"));
    VERIFICA_IGUAL(200, converter("+2"));
}

static void dinheiro_recusa_formatos_invalidos(void)
{
    const char *invalidos[] = {"",    "abc",   "4,999", "4,",    ",50", "1.234,56",
                               "1e3", "12abc", " 5",    "5 ",    "--1", "0x10",
                               "nan", "inf",   "-",     "4,5,0", "R$ 5"};
    for (size_t i = 0; i < sizeof invalidos / sizeof invalidos[0]; i++) {
        Centavos valor = 123;
        VERIFICA(!dinheiro_de_texto(invalidos[i], &valor));
        VERIFICA_IGUAL(123, valor); /* não altera o destino ao recusar */
    }
}

static void dinheiro_recusa_numeros_grandes_demais(void)
{
    Centavos valor = 0;
    VERIFICA(dinheiro_de_texto("999999999999999", &valor));   /* 15 dígitos */
    VERIFICA(!dinheiro_de_texto("1000000000000000", &valor)); /* 16 dígitos */
}

static void dinheiro_formata_no_padrao_brasileiro(void)
{
    char texto[DINHEIRO_TAM_TEXTO];
    VERIFICA_TEXTO("0,00", dinheiro_formatar(0, texto, sizeof texto));
    VERIFICA_TEXTO("0,05", dinheiro_formatar(5, texto, sizeof texto));
    VERIFICA_TEXTO("4,99", dinheiro_formatar(499, texto, sizeof texto));
    VERIFICA_TEXTO("999,99", dinheiro_formatar(99999, texto, sizeof texto));
    VERIFICA_TEXTO("1.234,56", dinheiro_formatar(123456, texto, sizeof texto));
    VERIFICA_TEXTO("1.000.000,00", dinheiro_formatar(100000000, texto, sizeof texto));
    VERIFICA_TEXTO("-3,50", dinheiro_formatar(-350, texto, sizeof texto));
}

static void dinheiro_formata_extremos_sem_estourar(void)
{
    char texto[DINHEIRO_TAM_TEXTO];
    VERIFICA_TEXTO("92.233.720.368.547.758,07", dinheiro_formatar(LLONG_MAX, texto, sizeof texto));
    VERIFICA_TEXTO("-92.233.720.368.547.758,08", dinheiro_formatar(LLONG_MIN, texto, sizeof texto));
}

static void dinheiro_formatar_respeita_tamanho_do_buffer(void)
{
    char texto[5];
    VERIFICA_TEXTO("1.23", dinheiro_formatar(123456, texto, sizeof texto));
}

static void dinheiro_converte_e_formata_ida_e_volta(void)
{
    const char *valores[] = {"0,00", "0,01", "12,50", "999,99", "1.000,00", "99.999,99"};
    for (size_t i = 0; i < sizeof valores / sizeof valores[0]; i++) {
        /* Remove o separador de milhar para a conversão. */
        char sem_milhar[DINHEIRO_TAM_TEXTO];
        size_t n = 0;
        for (const char *p = valores[i]; *p != '\0'; p++) {
            if (*p != '.') {
                sem_milhar[n++] = *p;
            }
        }
        sem_milhar[n] = '\0';

        char texto[DINHEIRO_TAM_TEXTO];
        VERIFICA_TEXTO(valores[i], dinheiro_formatar(converter(sem_milhar), texto, sizeof texto));
    }
}

static void dinheiro_percentual_arredonda_meio_centavo_para_cima(void)
{
    VERIFICA_IGUAL(100, dinheiro_percentual(1000, 1000)); /* 10% de 10,00 = 1,00 */
    VERIFICA_IGUAL(100, dinheiro_percentual(999, 1000));  /* 10% de 9,99 = 0,999 */
    VERIFICA_IGUAL(1, dinheiro_percentual(1, 5000));      /* 50% de 0,01 = 0,005 */
    VERIFICA_IGUAL(0, dinheiro_percentual(1, 4999));      /* 49,99% de 0,01 = 0,004999 */
    VERIFICA_IGUAL(0, dinheiro_percentual(123456, 0));    /* 0% */
    VERIFICA_IGUAL(123456, dinheiro_percentual(123456, CEM_POR_CENTO)); /* 100% */
    VERIFICA_IGUAL(1563, dinheiro_percentual(12500, 1250)); /* 12,5% de 125,00 = 15,625 */
}

void suite_dinheiro(void)
{
    EXECUTA(dinheiro_converte_inteiros_e_decimais);
    EXECUTA(dinheiro_converte_sinal);
    EXECUTA(dinheiro_recusa_formatos_invalidos);
    EXECUTA(dinheiro_recusa_numeros_grandes_demais);
    EXECUTA(dinheiro_formata_no_padrao_brasileiro);
    EXECUTA(dinheiro_formata_extremos_sem_estourar);
    EXECUTA(dinheiro_formatar_respeita_tamanho_do_buffer);
    EXECUTA(dinheiro_converte_e_formata_ida_e_volta);
    EXECUTA(dinheiro_percentual_arredonda_meio_centavo_para_cima);
}
