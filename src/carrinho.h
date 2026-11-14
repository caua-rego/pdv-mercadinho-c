/*
 * carrinho.h — Carrinho de compras de uma venda (regras de negócio).
 *
 * Cada item aponta para o produto no estoque em vez de copiá-lo; é seguro
 * porque o vetor do estoque nunca é realocado (ver estoque.h). Nada sai do
 * estoque enquanto o carrinho é montado: a baixa só acontece em
 * carrinho_confirmar, depois do pagamento.
 */
#ifndef CARRINHO_H
#define CARRINHO_H

#include <stdbool.h>

#include "dinheiro.h"
#include "estoque.h"

#define CARRINHO_MAX_ITENS 20 /* itens distintos por venda (enunciado) */

typedef struct {
    Produto *produto;
    int quantidade;
} ItemCarrinho;

typedef struct {
    ItemCarrinho itens[CARRINHO_MAX_ITENS];
    int total_itens; /* itens distintos: itens[0 .. total_itens-1] */
} Carrinho;

typedef enum {
    CARRINHO_OK = 0,
    CARRINHO_CHEIO,               /* já há CARRINHO_MAX_ITENS produtos distintos */
    CARRINHO_QUANTIDADE_INVALIDA, /* quantidade menor que 1 */
    CARRINHO_ESTOQUE_INSUFICIENTE /* passaria do disponível */
} ResultadoCarrinho;

void carrinho_inicializar(Carrinho *carrinho);

bool carrinho_vazio(const Carrinho *carrinho);
bool carrinho_cheio(const Carrinho *carrinho);

/* O produto já tem uma linha no carrinho? */
bool carrinho_contem(const Carrinho *carrinho, const Produto *produto);

/* Unidades do produto que ainda podem entrar: estoque menos o que já está no carrinho. */
int carrinho_disponivel(const Carrinho *carrinho, const Produto *produto);

/*
 * Inclui `quantidade` unidades do produto. Se ele já estiver no carrinho, a
 * quantidade é somada à mesma linha, o que não conta como item novo para o
 * limite de CARRINHO_MAX_ITENS.
 */
ResultadoCarrinho carrinho_adicionar(Carrinho *carrinho, Produto *produto, int quantidade);

/* Preço unitário x quantidade. */
Centavos item_subtotal(const ItemCarrinho *item);

/* Soma dos subtotais. */
Centavos carrinho_total(const Carrinho *carrinho);

/* Soma das quantidades de todos os itens. */
int carrinho_unidades(const Carrinho *carrinho);

/*
 * Conclui a venda no estoque: tira as unidades de cada produto e as soma às
 * unidades vendidas. Chame uma única vez, depois do pagamento.
 */
void carrinho_confirmar(const Carrinho *carrinho);

#endif /* CARRINHO_H */
