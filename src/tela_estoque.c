/*
 * tela_estoque.c — Opções 1 a 4: cadastro, entrada, listagem e consulta.
 */
#include "telas.h"

#include <stdio.h>

#include "entrada.h"

/* Separador com a largura da tabela de estoque (62 colunas). */
static const char LINHA_TABELA[] = "--------------------------------------------------------------";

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

/* Pede o código de um produto que deveria estar cadastrado. */
static int ler_codigo_cadastrado(void)
{
    return ler_inteiro("Codigo do produto: ", PRODUTO_CODIGO_MIN, PRODUTO_CODIGO_MAX);
}

static void avisar_inexistente(int codigo)
{
    printf("[!] Produto com codigo %d nao encontrado.\n", codigo);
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

void tela_entrada_estoque(Estoque *estoque)
{
    puts("\n--- ENTRADA EM ESTOQUE ---");

    if (estoque_vazio(estoque)) {
        puts("[!] Nenhum produto cadastrado ainda.");
        return;
    }

    int codigo = ler_codigo_cadastrado();
    Produto *produto = estoque_buscar(estoque, codigo);
    if (produto == NULL) {
        avisar_inexistente(codigo);
        return;
    }

    printf("Produto: %s (estoque atual: %d un.)\n", produto->nome, produto->quantidade);

    int espaco = produto_espaco_livre(produto);
    if (espaco < 1) {
        printf("[!] Estoque ja esta no limite maximo de %d unidades.\n", PRODUTO_QTD_MAX);
        return;
    }

    int recebida = ler_inteiro("Quantidade recebida: ", 1, espaco);
    ResultadoEstoque resultado = produto_repor(produto, recebida);
    if (resultado != ESTOQUE_OK) {
        printf("[!] Entrada nao registrada: %s.\n", estoque_descrever(resultado));
        return;
    }
    printf("[OK] Entrada registrada. Novo estoque de \"%s\": %d un.\n", produto->nome,
           produto->quantidade);
}

void tela_listar_estoque(const Estoque *estoque)
{
    puts("\n--- ESTOQUE ---");

    if (estoque_vazio(estoque)) {
        puts("Nenhum produto cadastrado.");
        return;
    }

    printf("%-8s %-30s %12s %8s\n", "CODIGO", "NOME", "PRECO (R$)", "QTD");
    puts(LINHA_TABELA);

    for (int i = 0; i < estoque->total; i++) {
        const Produto *p = &estoque->itens[i];
        char preco[DINHEIRO_TAM_TEXTO];
        printf("%-8d %-30s %12s %8d%s\n", p->codigo, p->nome,
               dinheiro_formatar(p->preco, preco, sizeof preco), p->quantidade,
               produto_estoque_baixo(p) ? "  << ESTOQUE BAIXO" : "");
    }

    puts(LINHA_TABELA);
    printf("%d produto(s) cadastrado(s). %d com estoque baixo (menos de %d un.).\n", estoque->total,
           estoque_contar_baixos(estoque), ESTOQUE_MINIMO);
}

static void exibir_ficha(const Produto *produto)
{
    char preco[DINHEIRO_TAM_TEXTO];
    printf("  Codigo ....: %d\n", produto->codigo);
    printf("  Nome ......: %s\n", produto->nome);
    printf("  Preco .....: R$ %s\n", dinheiro_formatar(produto->preco, preco, sizeof preco));
    printf("  Estoque ...: %d un.%s\n", produto->quantidade,
           produto_estoque_baixo(produto) ? "  [ESTOQUE BAIXO]" : "");
    printf("  Vendidos ..: %d un. hoje\n", produto->vendidos);
}

void tela_consultar_produto(const Estoque *estoque)
{
    puts("\n--- CONSULTAR PRODUTO ---");

    if (estoque_vazio(estoque)) {
        puts("[!] Nenhum produto cadastrado ainda.");
        return;
    }

    int codigo = ler_codigo_cadastrado();
    const Produto *produto = estoque_consultar(estoque, codigo);
    if (produto == NULL) {
        avisar_inexistente(codigo);
        return;
    }
    exibir_ficha(produto);
}
