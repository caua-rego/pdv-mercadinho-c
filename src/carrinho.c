/*
 * carrinho.c — Montagem do carrinho, totais e baixa no estoque.
 */
#include "carrinho.h"

#include <assert.h>
#include <stddef.h>

void carrinho_inicializar(Carrinho *carrinho)
{
    assert(carrinho != NULL);
    carrinho->total_itens = 0;
}

bool carrinho_vazio(const Carrinho *carrinho)
{
    return carrinho->total_itens == 0;
}

bool carrinho_cheio(const Carrinho *carrinho)
{
    return carrinho->total_itens >= CARRINHO_MAX_ITENS;
}

/* Posição do produto no carrinho, ou -1 se ele ainda não foi incluído. */
static int posicao_no_carrinho(const Carrinho *carrinho, const Produto *produto)
{
    for (int i = 0; i < carrinho->total_itens; i++) {
        if (carrinho->itens[i].produto == produto) {
            return i;
        }
    }
    return -1;
}

bool carrinho_contem(const Carrinho *carrinho, const Produto *produto)
{
    return posicao_no_carrinho(carrinho, produto) >= 0;
}

int carrinho_disponivel(const Carrinho *carrinho, const Produto *produto)
{
    int i = posicao_no_carrinho(carrinho, produto);
    int no_carrinho = i < 0 ? 0 : carrinho->itens[i].quantidade;
    return produto->quantidade - no_carrinho;
}

ResultadoCarrinho carrinho_adicionar(Carrinho *carrinho, Produto *produto, int quantidade)
{
    assert(carrinho != NULL && produto != NULL);

    if (quantidade < 1) {
        return CARRINHO_QUANTIDADE_INVALIDA;
    }

    int i = posicao_no_carrinho(carrinho, produto);
    if (i < 0 && carrinho_cheio(carrinho)) {
        return CARRINHO_CHEIO;
    }
    if (quantidade > carrinho_disponivel(carrinho, produto)) {
        return CARRINHO_ESTOQUE_INSUFICIENTE;
    }

    if (i >= 0) {
        carrinho->itens[i].quantidade += quantidade;
    } else {
        ItemCarrinho *novo = &carrinho->itens[carrinho->total_itens++];
        novo->produto = produto;
        novo->quantidade = quantidade;
    }
    return CARRINHO_OK;
}

Centavos item_subtotal(const ItemCarrinho *item)
{
    return item->produto->preco * item->quantidade;
}

Centavos carrinho_total(const Carrinho *carrinho)
{
    Centavos total = 0;
    for (int i = 0; i < carrinho->total_itens; i++) {
        total += item_subtotal(&carrinho->itens[i]);
    }
    return total;
}

int carrinho_unidades(const Carrinho *carrinho)
{
    int unidades = 0;
    for (int i = 0; i < carrinho->total_itens; i++) {
        unidades += carrinho->itens[i].quantidade;
    }
    return unidades;
}

void carrinho_confirmar(const Carrinho *carrinho)
{
    for (int i = 0; i < carrinho->total_itens; i++) {
        const ItemCarrinho *item = &carrinho->itens[i];
        assert(item->quantidade <= item->produto->quantidade);

        item->produto->quantidade -= item->quantidade;
        item->produto->vendidos += item->quantidade;
    }
}
