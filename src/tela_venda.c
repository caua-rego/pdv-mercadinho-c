/*
 * tela_venda.c — Opção 5: conduz uma venda, do carrinho ao troco.
 *
 * Fluxo: incluir itens -> revisar o carrinho -> desconto (opcional) ->
 * forma de pagamento -> valor pago e troco (dinheiro) -> baixa no estoque.
 *
 * Nada sai do estoque antes de o pagamento ser concluído: cancelar a venda
 * em qualquer ponto anterior deixa o estoque exatamente como estava.
 */
#include "telas.h"

#include <stdbool.h>
#include <stdio.h>

#include "carrinho.h"
#include "entrada.h"
#include "venda.h"

/* Maior valor aceito como pagamento em dinheiro: R$ 9.999.999.999,99. */
#define VALOR_PAGO_MAX 999999999999LL

/* Separador com a largura da tabela do carrinho (77 colunas). */
static const char LINHA_CARRINHO[] =
    "-----------------------------------------------------------------------------";

static void exibir_carrinho(const Carrinho *carrinho)
{
    printf("\n%-3s %-7s %-30s %6s %11s %15s\n", "#", "CODIGO", "PRODUTO", "QTD", "UNIT (R$)",
           "SUBTOTAL (R$)");
    puts(LINHA_CARRINHO);

    for (int i = 0; i < carrinho->total_itens; i++) {
        const ItemCarrinho *item = &carrinho->itens[i];
        char unitario[DINHEIRO_TAM_TEXTO];
        char subtotal[DINHEIRO_TAM_TEXTO];
        printf("%-3d %-7d %-30s %6d %11s %15s\n", i + 1, item->produto->codigo, item->produto->nome,
               item->quantidade, dinheiro_formatar(item->produto->preco, unitario, sizeof unitario),
               dinheiro_formatar(item_subtotal(item), subtotal, sizeof subtotal));
    }

    char total[DINHEIRO_TAM_TEXTO];
    puts(LINHA_CARRINHO);
    printf("%61s %15s\n",
           "TOTAL (R$):", dinheiro_formatar(carrinho_total(carrinho), total, sizeof total));
}

/*
 * Pede um código e uma quantidade e tenta incluir o item no carrinho.
 * Retorna false quando o operador digita 0 para fechar a compra.
 */
static bool incluir_item(Estoque *estoque, Carrinho *carrinho)
{
    int codigo =
        ler_inteiro("\nCodigo do produto (0 para fechar a compra): ", 0, PRODUTO_CODIGO_MAX);
    if (codigo == 0) {
        return false;
    }

    Produto *produto = estoque_buscar(estoque, codigo);
    if (produto == NULL) {
        printf("  [!] Codigo inexistente: %d. Item nao incluido.\n", codigo);
        return true;
    }
    if (!carrinho_contem(carrinho, produto) && carrinho_cheio(carrinho)) {
        printf("  [!] Limite de %d itens diferentes por venda atingido.\n", CARRINHO_MAX_ITENS);
        return true;
    }

    int disponivel = carrinho_disponivel(carrinho, produto);
    if (disponivel < 1) {
        printf("  [!] \"%s\" sem estoque disponivel.\n", produto->nome);
        return true;
    }

    char preco[DINHEIRO_TAM_TEXTO];
    printf("  %s - R$ %s (disponivel: %d un.)\n", produto->nome,
           dinheiro_formatar(produto->preco, preco, sizeof preco), disponivel);
    int quantidade = ler_inteiro("  Quantidade: ", 1, PRODUTO_QTD_MAX);

    char total[DINHEIRO_TAM_TEXTO];
    switch (carrinho_adicionar(carrinho, produto, quantidade)) {
    case CARRINHO_OK:
        printf("  [+] %d x %s adicionado. Subtotal da compra: R$ %s\n", quantidade, produto->nome,
               dinheiro_formatar(carrinho_total(carrinho), total, sizeof total));
        break;
    case CARRINHO_ESTOQUE_INSUFICIENTE:
        printf("  [!] Estoque insuficiente: pedido %d, disponivel %d. Item nao incluido.\n",
               quantidade, disponivel);
        break;
    case CARRINHO_CHEIO:
    case CARRINHO_QUANTIDADE_INVALIDA:
        puts("  [!] Item nao incluido.");
        break;
    }
    return true;
}

/* Pergunta se há desconto e devolve o percentual em pontos-base (0 = sem desconto). */
static long long perguntar_desconto(void)
{
    if (!ler_confirmacao("Aplicar desconto")) {
        return 0;
    }

    char pergunta[48];
    snprintf(pergunta, sizeof pergunta,
             "Percentual de desconto (0 a %d%%): ", DESCONTO_MAX_PONTOS_BASE / 100);
    return ler_decimal(pergunta, 0, DESCONTO_MAX_PONTOS_BASE);
}

static void exibir_desconto(const Venda *venda, long long pontos_base)
{
    char percentual[DINHEIRO_TAM_TEXTO];
    char desconto[DINHEIRO_TAM_TEXTO];
    char total[DINHEIRO_TAM_TEXTO];
    printf("  Desconto de %s%%: - R$ %s\n",
           dinheiro_formatar(pontos_base, percentual, sizeof percentual),
           dinheiro_formatar(venda->desconto, desconto, sizeof desconto));
    printf("  TOTAL A PAGAR: R$ %s\n", dinheiro_formatar(venda->total, total, sizeof total));
}

/* Mostra as formas de pagamento. Retorna false se o operador cancelar a venda. */
static bool escolher_pagamento(FormaPagamento *forma)
{
    puts("\nForma de pagamento:");
    for (int i = 0; i < PAGAMENTO_QUANTIDADE; i++) {
        printf("  %d) %s\n", i + 1, forma_pagamento_nome((FormaPagamento)i));
    }
    puts("  0) Cancelar venda");

    int opcao = ler_inteiro("Opcao: ", 0, PAGAMENTO_QUANTIDADE);
    if (opcao == 0) {
        return false;
    }
    *forma = (FormaPagamento)(opcao - 1);
    return true;
}

/*
 * Lê o valor entregue em dinheiro até que ele cubra o total.
 * Retorna false se o operador digitar 0 para escolher outra forma de pagamento.
 */
static bool receber_dinheiro(Centavos total, Centavos *pago)
{
    for (;;) {
        Centavos valor = ler_decimal("Valor pago (R$, 0 para voltar): ", 0, VALOR_PAGO_MAX);
        if (valor == 0) {
            return false;
        }
        if (valor >= total) {
            *pago = valor;
            return true;
        }

        char texto_pago[DINHEIRO_TAM_TEXTO];
        char texto_total[DINHEIRO_TAM_TEXTO];
        char texto_falta[DINHEIRO_TAM_TEXTO];
        printf("  [!] Valor pago (R$ %s) menor que o total (R$ %s). Faltam R$ %s.\n",
               dinheiro_formatar(valor, texto_pago, sizeof texto_pago),
               dinheiro_formatar(total, texto_total, sizeof texto_total),
               dinheiro_formatar(total - valor, texto_falta, sizeof texto_falta));
    }
}

/*
 * Conduz o pagamento até ele ser concluído ou a venda ser cancelada.
 * Retorna false se a venda foi cancelada.
 */
static bool receber_pagamento(const Venda *venda, FormaPagamento *forma, Centavos *troco)
{
    for (;;) {
        if (!escolher_pagamento(forma)) {
            return false;
        }
        if (*forma != PAGAMENTO_DINHEIRO) {
            *troco = 0;
            return true;
        }

        Centavos pago = 0;
        if (receber_dinheiro(venda->total, &pago)) {
            *troco = venda_troco(venda, pago);
            return true;
        }
    }
}

/* Avisa quais produtos vendidos ficaram abaixo do estoque mínimo. */
static void alertar_reposicao(const Carrinho *carrinho)
{
    bool cabecalho_exibido = false;

    for (int i = 0; i < carrinho->total_itens; i++) {
        const Produto *p = carrinho->itens[i].produto;
        if (!produto_estoque_baixo(p)) {
            continue;
        }
        if (!cabecalho_exibido) {
            puts("\n[ALERTA DE REPOSICAO]");
            cabecalho_exibido = true;
        }
        printf("  - %s (codigo %d): restam %d un.\n", p->nome, p->codigo, p->quantidade);
    }
}

void tela_realizar_venda(Estoque *estoque, Relatorio *relatorio)
{
    puts("\n--- NOVA VENDA ---");

    if (estoque_vazio(estoque)) {
        puts("[!] Nenhum produto cadastrado. Cadastre produtos antes de vender.");
        return;
    }

    Carrinho carrinho;
    carrinho_inicializar(&carrinho);
    while (incluir_item(estoque, &carrinho)) {
        /* inclui itens até o operador digitar 0 */
    }

    if (carrinho_vazio(&carrinho)) {
        puts("[i] Carrinho vazio. Venda cancelada.");
        return;
    }

    exibir_carrinho(&carrinho);
    long long desconto = perguntar_desconto();
    Venda venda = venda_calcular(&carrinho, desconto);
    if (desconto > 0) {
        exibir_desconto(&venda, desconto);
    }

    FormaPagamento forma = PAGAMENTO_DINHEIRO;
    Centavos troco = 0;
    if (!receber_pagamento(&venda, &forma, &troco)) {
        relatorio_registrar_cancelamento(relatorio);
        puts("[i] Venda cancelada. Nenhum item saiu do estoque.");
        return;
    }

    carrinho_confirmar(&carrinho);
    relatorio_registrar_venda(relatorio, &venda, forma);

    char total[DINHEIRO_TAM_TEXTO];
    printf("\n[OK] Venda #%d finalizada (%s). Total: R$ %s", relatorio->vendas_realizadas,
           forma_pagamento_nome(forma), dinheiro_formatar(venda.total, total, sizeof total));
    if (forma == PAGAMENTO_DINHEIRO) {
        char texto_troco[DINHEIRO_TAM_TEXTO];
        printf(" | Troco: R$ %s", dinheiro_formatar(troco, texto_troco, sizeof texto_troco));
    }
    putchar('\n');

    alertar_reposicao(&carrinho);
}
