/*
 * teste.c — Execução dos testes unitários e resumo do resultado.
 */
#include "teste.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int casos_executados;
static int casos_com_falha;
static int verificacoes;
static int falhas;
static const char *caso_atual = "?";

static void registrar_falha(const char *arquivo, int linha)
{
    falhas++;
    fprintf(stderr, "      %s:%d (%s)\n", arquivo, linha, caso_atual);
}

void teste_verificar(bool ok, const char *expressao, const char *arquivo, int linha)
{
    verificacoes++;
    if (!ok) {
        registrar_falha(arquivo, linha);
        fprintf(stderr, "        falhou: %s\n", expressao);
    }
}

void teste_verificar_inteiro(long long esperado, long long obtido, const char *expressao,
                             const char *arquivo, int linha)
{
    verificacoes++;
    if (esperado != obtido) {
        registrar_falha(arquivo, linha);
        fprintf(stderr, "        %s: esperado %lld, obtido %lld\n", expressao, esperado, obtido);
    }
}

void teste_verificar_texto(const char *esperado, const char *obtido, const char *expressao,
                           const char *arquivo, int linha)
{
    verificacoes++;
    if (obtido == NULL || strcmp(esperado, obtido) != 0) {
        registrar_falha(arquivo, linha);
        fprintf(stderr, "        %s: esperado \"%s\", obtido \"%s\"\n", expressao, esperado,
                obtido == NULL ? "(NULL)" : obtido);
    }
}

void teste_executar(const char *nome, void (*caso)(void))
{
    int falhas_antes = falhas;
    caso_atual = nome;
    caso();
    casos_executados++;

    if (falhas > falhas_antes) {
        casos_com_falha++;
        printf("  [FALHOU] %s\n", nome);
    } else {
        printf("  [PASSOU] %s\n", nome);
    }
    fflush(stdout);
}

Produto *teste_cadastrar(Estoque *estoque, int codigo, Centavos preco, int quantidade)
{
    if (estoque_cadastrar(estoque, codigo, "Produto de teste", preco, quantidade) != ESTOQUE_OK) {
        fprintf(stderr, "Nao foi possivel cadastrar o produto de teste %d.\n", codigo);
        exit(EXIT_FAILURE);
    }
    return estoque_buscar(estoque, codigo);
}

int main(void)
{
    suite_dinheiro();
    suite_estoque();
    suite_carrinho();
    suite_venda();
    suite_relatorio();

    printf("\nResultado: %d casos (%d verificacoes), %d com falha.\n", casos_executados,
           verificacoes, casos_com_falha);
    return casos_com_falha == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
