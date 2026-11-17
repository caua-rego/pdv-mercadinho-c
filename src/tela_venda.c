/*
 * tela_venda.c — Opção 5: conduz uma venda, do carrinho ao troco.
 *
 * Fluxo: incluir itens -> revisar o carrinho -> valor pago e troco ->
 * baixa no estoque.
 *
 * Nada sai do estoque antes de o pagamento ser concluído.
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

/* Lê o valor entregue em dinheiro até que ele cubra o total. */
static Centavos receber_dinheiro(Centavos total)
{
    for (;;) {
        Centavos valor = ler_decimal("Valor pago (R$): ", 0, VALOR_PAGO_MAX);
        if (valor >= total) {
            return valor;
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
    Venda venda = venda_calcular(&carrinho);
    Centavos troco = venda_troco(&venda, receber_dinheiro(venda.total));

    carrinho_confirmar(&carrinho);
    relatorio_registrar_venda(relatorio, &venda);

    char total[DINHEIRO_TAM_TEXTO];
    char texto_troco[DINHEIRO_TAM_TEXTO];
    printf("\n[OK] Venda #%d finalizada. Total: R$ %s | Troco: R$ %s\n",
           relatorio->vendas_realizadas, dinheiro_formatar(venda.total, total, sizeof total),
           dinheiro_formatar(troco, texto_troco, sizeof texto_troco));
}
