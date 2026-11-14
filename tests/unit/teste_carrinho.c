/*
 * teste_carrinho.c — Montagem do carrinho, totais e baixa no estoque.
 */
#include "carrinho.h"

#include "teste.h"

static void carrinho_comeca_vazio(void)
{
    Carrinho carrinho;
    carrinho_inicializar(&carrinho);

    VERIFICA(carrinho_vazio(&carrinho));
    VERIFICA(!carrinho_cheio(&carrinho));
    VERIFICA_IGUAL(0, carrinho_total(&carrinho));
    VERIFICA_IGUAL(0, carrinho_unidades(&carrinho));
}

static void carrinho_calcula_subtotais_e_total(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    Produto *arroz = teste_cadastrar(&estoque, 101, 2490, 10);
    Produto *leite = teste_cadastrar(&estoque, 102, 499, 12);

    Carrinho carrinho;
    carrinho_inicializar(&carrinho);
    VERIFICA_IGUAL(CARRINHO_OK, carrinho_adicionar(&carrinho, arroz, 2));
    VERIFICA_IGUAL(CARRINHO_OK, carrinho_adicionar(&carrinho, leite, 3));

    VERIFICA_IGUAL(2, carrinho.total_itens);
    VERIFICA_IGUAL(4980, item_subtotal(&carrinho.itens[0]));
    VERIFICA_IGUAL(1497, item_subtotal(&carrinho.itens[1]));
    VERIFICA_IGUAL(6477, carrinho_total(&carrinho));
    VERIFICA_IGUAL(5, carrinho_unidades(&carrinho));
}

static void carrinho_soma_o_mesmo_produto_na_mesma_linha(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    Produto *cafe = teste_cadastrar(&estoque, 201, 1500, 10);

    Carrinho carrinho;
    carrinho_inicializar(&carrinho);
    carrinho_adicionar(&carrinho, cafe, 3);
    carrinho_adicionar(&carrinho, cafe, 2);

    VERIFICA_IGUAL(1, carrinho.total_itens);
    VERIFICA_IGUAL(5, carrinho.itens[0].quantidade);
    VERIFICA(carrinho_contem(&carrinho, cafe));
}

static void carrinho_desconta_do_disponivel_o_que_ja_esta_nele(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    Produto *cafe = teste_cadastrar(&estoque, 201, 1500, 4);

    Carrinho carrinho;
    carrinho_inicializar(&carrinho);
    VERIFICA_IGUAL(CARRINHO_ESTOQUE_INSUFICIENTE, carrinho_adicionar(&carrinho, cafe, 5));
    VERIFICA_IGUAL(CARRINHO_OK, carrinho_adicionar(&carrinho, cafe, 3));
    VERIFICA_IGUAL(1, carrinho_disponivel(&carrinho, cafe));
    VERIFICA_IGUAL(CARRINHO_ESTOQUE_INSUFICIENTE, carrinho_adicionar(&carrinho, cafe, 2));
    VERIFICA_IGUAL(CARRINHO_OK, carrinho_adicionar(&carrinho, cafe, 1));
    VERIFICA_IGUAL(0, carrinho_disponivel(&carrinho, cafe));

    VERIFICA_IGUAL(4, carrinho.itens[0].quantidade);
    VERIFICA_IGUAL(4, cafe->quantidade); /* o estoque só muda na confirmação */
}

static void carrinho_recusa_quantidade_nao_positiva(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    Produto *p = teste_cadastrar(&estoque, 1, 100, 10);

    Carrinho carrinho;
    carrinho_inicializar(&carrinho);
    VERIFICA_IGUAL(CARRINHO_QUANTIDADE_INVALIDA, carrinho_adicionar(&carrinho, p, 0));
    VERIFICA_IGUAL(CARRINHO_QUANTIDADE_INVALIDA, carrinho_adicionar(&carrinho, p, -1));
    VERIFICA(carrinho_vazio(&carrinho));
}

static void carrinho_limita_itens_distintos(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    Carrinho carrinho;
    carrinho_inicializar(&carrinho);

    for (int codigo = 1; codigo <= CARRINHO_MAX_ITENS; codigo++) {
        Produto *p = teste_cadastrar(&estoque, codigo, 100, 10);
        VERIFICA_IGUAL(CARRINHO_OK, carrinho_adicionar(&carrinho, p, 1));
    }
    Produto *excedente = teste_cadastrar(&estoque, 999, 100, 10);

    VERIFICA(carrinho_cheio(&carrinho));
    VERIFICA_IGUAL(CARRINHO_CHEIO, carrinho_adicionar(&carrinho, excedente, 1));

    /* Somar a um item que já está no carrinho continua permitido. */
    VERIFICA_IGUAL(CARRINHO_OK, carrinho_adicionar(&carrinho, estoque_buscar(&estoque, 1), 2));
    VERIFICA_IGUAL(CARRINHO_MAX_ITENS, carrinho.total_itens);
}

static void carrinho_confirmar_baixa_o_estoque_e_conta_vendidos(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    Produto *arroz = teste_cadastrar(&estoque, 101, 2490, 10);
    Produto *leite = teste_cadastrar(&estoque, 102, 499, 12);

    Carrinho carrinho;
    carrinho_inicializar(&carrinho);
    carrinho_adicionar(&carrinho, arroz, 2);
    carrinho_adicionar(&carrinho, leite, 12);
    carrinho_confirmar(&carrinho);

    VERIFICA_IGUAL(8, arroz->quantidade);
    VERIFICA_IGUAL(2, arroz->vendidos);
    VERIFICA_IGUAL(0, leite->quantidade);
    VERIFICA_IGUAL(12, leite->vendidos);
}

void suite_carrinho(void)
{
    EXECUTA(carrinho_comeca_vazio);
    EXECUTA(carrinho_calcula_subtotais_e_total);
    EXECUTA(carrinho_soma_o_mesmo_produto_na_mesma_linha);
    EXECUTA(carrinho_desconta_do_disponivel_o_que_ja_esta_nele);
    EXECUTA(carrinho_recusa_quantidade_nao_positiva);
    EXECUTA(carrinho_limita_itens_distintos);
    EXECUTA(carrinho_confirmar_baixa_o_estoque_e_conta_vendidos);
}
