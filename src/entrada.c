/*
 * entrada.c — Leitura validada do teclado.
 */
#include "entrada.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dinheiro.h"

/* Maior linha aceita. Uma linha maior é descartada e a pergunta, repetida. */
#define TAM_LINHA 256

static void encerrar_por_fim_de_entrada(void)
{
    printf("\nEntrada encerrada. Saindo do PDV.\n");
    exit(EXIT_SUCCESS);
}

/*
 * Lê uma linha para `buffer`, sem o '\n' final (nem o '\r' de arquivos
 * criados no Windows). Retorna false se a linha não coube no buffer; nesse
 * caso, o restante dela é descartado.
 */
static bool ler_linha(char *buffer, size_t tamanho)
{
    if (fgets(buffer, (int)tamanho, stdin) == NULL) {
        encerrar_por_fim_de_entrada();
    }

    size_t fim = strcspn(buffer, "\n");
    /* Sem '\n', a linha só está completa se a entrada acabou logo depois dela. */
    bool completa = buffer[fim] == '\n' || feof(stdin);
    buffer[fim] = '\0';

    if (!completa) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* descarta o excesso */
        }
        return false;
    }

    if (fim > 0 && buffer[fim - 1] == '\r') {
        buffer[fim - 1] = '\0';
    }
    return true;
}

/* Remove os espaços do início e do fim, no próprio buffer. */
static char *aparar(char *texto)
{
    while (isspace((unsigned char)*texto)) {
        texto++;
    }
    size_t n = strlen(texto);
    while (n > 0 && isspace((unsigned char)texto[n - 1])) {
        texto[--n] = '\0';
    }
    return texto;
}

/*
 * Mostra a pergunta, lê a resposta e devolve o texto já aparado, ou NULL se
 * a linha era longa demais.
 */
static char *perguntar(const char *pergunta, char *buffer, size_t tamanho)
{
    fputs(pergunta, stdout);
    fflush(stdout); /* garante a pergunta na tela antes da leitura */

    if (!ler_linha(buffer, tamanho)) {
        return NULL;
    }
    return aparar(buffer);
}

int ler_inteiro(const char *pergunta, int min, int max)
{
    char linha[TAM_LINHA];

    for (;;) {
        const char *texto = perguntar(pergunta, linha, sizeof linha);
        if (texto == NULL) {
            puts("  [!] Valor invalido. Digite apenas um numero inteiro.");
            continue;
        }
        if (*texto == '\0') {
            puts("  [!] Digite um numero inteiro.");
            continue;
        }

        char *resto;
        errno = 0;
        long valor = strtol(texto, &resto, 10);

        if (*resto != '\0') {
            puts("  [!] Valor invalido. Digite apenas um numero inteiro.");
        } else if (valor < 0 && min >= 0) {
            puts("  [!] O valor nao pode ser negativo.");
        } else if (errno == ERANGE || valor < min || valor > max) {
            printf("  [!] Digite um valor entre %d e %d.\n", min, max);
        } else {
            return (int)valor;
        }
    }
}

long long ler_decimal(const char *pergunta, long long min, long long max)
{
    char linha[TAM_LINHA];

    for (;;) {
        const char *texto = perguntar(pergunta, linha, sizeof linha);
        Centavos valor = 0;

        if (texto == NULL || !dinheiro_de_texto(texto, &valor)) {
            puts("  [!] Valor invalido. Use numeros com ate 2 casas decimais, ex.: 12,50");
        } else if (valor < 0 && min >= 0) {
            puts("  [!] O valor nao pode ser negativo.");
        } else if (valor < min || valor > max) {
            char texto_min[DINHEIRO_TAM_TEXTO];
            char texto_max[DINHEIRO_TAM_TEXTO];
            printf("  [!] Digite um valor entre %s e %s.\n",
                   dinheiro_formatar(min, texto_min, sizeof texto_min),
                   dinheiro_formatar(max, texto_max, sizeof texto_max));
        } else {
            return valor;
        }
    }
}

static bool tem_caractere_de_controle(const char *texto)
{
    for (; *texto != '\0'; texto++) {
        if (iscntrl((unsigned char)*texto)) {
            return true;
        }
    }
    return false;
}

void ler_texto(const char *pergunta, char *destino, size_t tamanho)
{
    char linha[TAM_LINHA];

    for (;;) {
        const char *texto = perguntar(pergunta, linha, sizeof linha);
        size_t n = texto == NULL ? 0 : strlen(texto);

        if (texto == NULL || n >= tamanho) {
            printf("  [!] Texto muito longo (maximo de %zu caracteres).\n", tamanho - 1);
        } else if (n == 0) {
            puts("  [!] O texto nao pode ficar vazio.");
        } else if (tem_caractere_de_controle(texto)) {
            puts("  [!] O texto contem caracteres invalidos.");
        } else {
            memcpy(destino, texto, n + 1);
            return;
        }
    }
}

/* Compara ignorando maiúsculas e minúsculas (strcasecmp não é C99). */
static bool iguais_sem_caixa(const char *a, const char *b)
{
    for (; *a != '\0' && *b != '\0'; a++, b++) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return false;
        }
    }
    return *a == *b;
}

bool ler_confirmacao(const char *pergunta)
{
    char linha[TAM_LINHA];

    for (;;) {
        printf("%s (s/n): ", pergunta);
        const char *texto = perguntar("", linha, sizeof linha);

        if (texto != NULL) {
            if (iguais_sem_caixa(texto, "s") || iguais_sem_caixa(texto, "sim")) {
                return true;
            }
            if (iguais_sem_caixa(texto, "n") || iguais_sem_caixa(texto, "nao")) {
                return false;
            }
        }
        puts("  [!] Responda com 's' ou 'n'.");
    }
}
