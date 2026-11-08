/*
 * tela_estoque.c — Opções 1 a 4: cadastro, entrada, listagem e consulta.
 */
#include "telas.h"

#include <stdio.h>

#include "entrada.h"

/* Pede códigos até receber um que ainda não esteja cadastrado. */
static int ler_codigo_novo(const Estoque *estoque)
{
    char pergunta[48];
    snprintf(pergunta, sizeof pergunta, "Codigo (%d a %d): ", PRODUTO_CODIGO_MIN,
             PRODUTO_CODIGO_MAX);

    for (;;) {
        int codigo = ler_inteiro(pergunta, PRODUTO_CODIGO_MIN, PRODUTO_CODIGO_MAX);
        if (estoque_consultar(estoque, codigo) == NULL) {
            return codigo;
        }
        printf("  [!] Ja existe um produto com o codigo %d.\n", codigo);
    }
}

void tela_cadastrar_produto(Estoque *estoque)
{
    puts("\n--- CADASTRAR PRODUTO ---");

    if (estoque_cheio(estoque)) {
        printf("[!] Limite de %d produtos atingido. Nao e possivel cadastrar.\n",
               ESTOQUE_CAPACIDADE);
        return;
    }

    char pergunta_nome[48];
    snprintf(pergunta_nome, sizeof pergunta_nome, "Nome (ate %d caracteres): ", PRODUTO_NOME_MAX);

    char nome[PRODUTO_TAM_NOME];
    int codigo = ler_codigo_novo(estoque);
    ler_texto(pergunta_nome, nome, sizeof nome);
    Centavos preco = ler_decimal("Preco de venda (R$): ", PRODUTO_PRECO_MIN, PRODUTO_PRECO_MAX);
    int quantidade = ler_inteiro("Quantidade inicial em estoque: ", 0, PRODUTO_QTD_MAX);

    ResultadoEstoque resultado = estoque_cadastrar(estoque, codigo, nome, preco, quantidade);
    if (resultado != ESTOQUE_OK) {
        printf("[!] Produto nao cadastrado: %s.\n", estoque_descrever(resultado));
        return;
    }
    printf("[OK] Produto \"%s\" cadastrado com sucesso.\n", nome);
}
