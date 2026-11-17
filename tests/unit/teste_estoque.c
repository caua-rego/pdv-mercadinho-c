/*
 * teste_estoque.c — Cadastro, busca, reposição e estoque baixo.
 */
#include "estoque.h"

#include <stddef.h>

#include "teste.h"

static void estoque_comeca_vazio(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);

    VERIFICA(estoque_vazio(&estoque));
    VERIFICA(!estoque_cheio(&estoque));
    VERIFICA(estoque_buscar(&estoque, 101) == NULL);
    VERIFICA(estoque_mais_vendido(&estoque) == NULL);
}

static void estoque_cadastra_e_encontra_produto(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);

    VERIFICA_IGUAL(ESTOQUE_OK, estoque_cadastrar(&estoque, 101, "Arroz 5kg", 2490, 10));
    VERIFICA_IGUAL(1, estoque.total);

    const Produto *arroz = estoque_consultar(&estoque, 101);
    VERIFICA(arroz != NULL);
    if (arroz != NULL) {
        VERIFICA_IGUAL(101, arroz->codigo);
        VERIFICA_TEXTO("Arroz 5kg", arroz->nome);
        VERIFICA_IGUAL(2490, arroz->preco);
        VERIFICA_IGUAL(10, arroz->quantidade);
        VERIFICA_IGUAL(0, arroz->vendidos);
    }
    VERIFICA(estoque_buscar(&estoque, 101) == &estoque.itens[0]);
    VERIFICA(estoque_consultar(&estoque, 999) == NULL);
}

static void estoque_recusa_codigo_repetido_ou_fora_da_faixa(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    teste_cadastrar(&estoque, 101, 100, 1);

    VERIFICA_IGUAL(ESTOQUE_CODIGO_DUPLICADO, estoque_cadastrar(&estoque, 101, "Outro", 100, 1));
    VERIFICA_IGUAL(ESTOQUE_CODIGO_INVALIDO, estoque_cadastrar(&estoque, 0, "Zero", 100, 1));
    VERIFICA_IGUAL(ESTOQUE_CODIGO_INVALIDO,
                   estoque_cadastrar(&estoque, PRODUTO_CODIGO_MAX + 1, "Grande", 100, 1));
    VERIFICA_IGUAL(1, estoque.total);
}

static void estoque_valida_nome(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);

    VERIFICA_IGUAL(ESTOQUE_NOME_INVALIDO, estoque_cadastrar(&estoque, 1, "", 100, 1));
    VERIFICA_IGUAL(ESTOQUE_NOME_INVALIDO, estoque_cadastrar(&estoque, 1, " Arroz", 100, 1));
    VERIFICA_IGUAL(ESTOQUE_NOME_INVALIDO, estoque_cadastrar(&estoque, 1, "Arroz ", 100, 1));
    VERIFICA_IGUAL(ESTOQUE_NOME_INVALIDO, estoque_cadastrar(&estoque, 1, "Ar\troz", 100, 1));
    VERIFICA_IGUAL(ESTOQUE_NOME_INVALIDO,
                   estoque_cadastrar(&estoque, 1, "1234567890123456789012345678901", 100, 1));
    VERIFICA_IGUAL(ESTOQUE_OK,
                   estoque_cadastrar(&estoque, 1, "123456789012345678901234567890", 100, 1));
}

static void estoque_valida_preco_e_quantidade(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);

    VERIFICA_IGUAL(ESTOQUE_PRECO_INVALIDO, estoque_cadastrar(&estoque, 1, "Gratis", 0, 1));
    VERIFICA_IGUAL(ESTOQUE_PRECO_INVALIDO,
                   estoque_cadastrar(&estoque, 1, "Caro", PRODUTO_PRECO_MAX + 1, 1));
    VERIFICA_IGUAL(ESTOQUE_QUANTIDADE_INVALIDA,
                   estoque_cadastrar(&estoque, 1, "Negativo", 100, -1));
    VERIFICA_IGUAL(ESTOQUE_QUANTIDADE_INVALIDA,
                   estoque_cadastrar(&estoque, 1, "Demais", 100, PRODUTO_QTD_MAX + 1));
    VERIFICA_IGUAL(ESTOQUE_OK, estoque_cadastrar(&estoque, 1, "Sem estoque", 100, 0));
    VERIFICA_IGUAL(ESTOQUE_OK,
                   estoque_cadastrar(&estoque, 2, "No limite", PRODUTO_PRECO_MAX, PRODUTO_QTD_MAX));
}

static void estoque_respeita_a_capacidade(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    for (int codigo = 1; codigo <= ESTOQUE_CAPACIDADE; codigo++) {
        teste_cadastrar(&estoque, codigo, 100, 1);
    }

    VERIFICA(estoque_cheio(&estoque));
    VERIFICA_IGUAL(ESTOQUE_CHEIO, estoque_cadastrar(&estoque, 999, "Excedente", 100, 1));
    VERIFICA_IGUAL(ESTOQUE_CAPACIDADE, estoque.total);
}

static void estoque_repoe_ate_o_limite(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    Produto *feijao = teste_cadastrar(&estoque, 102, 849, 3);

    VERIFICA_IGUAL(ESTOQUE_OK, produto_repor(feijao, 12));
    VERIFICA_IGUAL(15, feijao->quantidade);
    VERIFICA_IGUAL(PRODUTO_QTD_MAX - 15, produto_espaco_livre(feijao));

    VERIFICA_IGUAL(ESTOQUE_QUANTIDADE_INVALIDA, produto_repor(feijao, 0));
    VERIFICA_IGUAL(ESTOQUE_QUANTIDADE_INVALIDA, produto_repor(feijao, -5));
    VERIFICA_IGUAL(ESTOQUE_QUANTIDADE_INVALIDA,
                   produto_repor(feijao, produto_espaco_livre(feijao) + 1));
    VERIFICA_IGUAL(15, feijao->quantidade);

    VERIFICA_IGUAL(ESTOQUE_OK, produto_repor(feijao, produto_espaco_livre(feijao)));
    VERIFICA_IGUAL(PRODUTO_QTD_MAX, feijao->quantidade);
    VERIFICA_IGUAL(0, produto_espaco_livre(feijao));
}

static void estoque_identifica_estoque_baixo(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    Produto *quatro = teste_cadastrar(&estoque, 1, 100, ESTOQUE_MINIMO - 1);
    Produto *cinco = teste_cadastrar(&estoque, 2, 100, ESTOQUE_MINIMO);
    teste_cadastrar(&estoque, 3, 100, 0);

    VERIFICA(produto_estoque_baixo(quatro));
    VERIFICA(!produto_estoque_baixo(cinco));
    VERIFICA_IGUAL(2, estoque_contar_baixos(&estoque));
}

static void estoque_aponta_o_mais_vendido(void)
{
    Estoque estoque;
    estoque_inicializar(&estoque);
    Produto *arroz = teste_cadastrar(&estoque, 101, 2490, 10);
    Produto *leite = teste_cadastrar(&estoque, 102, 499, 10);
    teste_cadastrar(&estoque, 103, 100, 10);

    arroz->vendidos = 4;
    leite->vendidos = 6;
    VERIFICA(estoque_mais_vendido(&estoque) == leite);

    arroz->vendidos = 6; /* empate: vence o cadastrado primeiro */
    VERIFICA(estoque_mais_vendido(&estoque) == arroz);
}

static void estoque_descreve_todos_os_resultados(void)
{
    for (int r = ESTOQUE_OK; r <= ESTOQUE_QUANTIDADE_INVALIDA; r++) {
        const char *descricao = estoque_descrever((ResultadoEstoque)r);
        VERIFICA(descricao != NULL && descricao[0] != '\0');
    }
    VERIFICA_TEXTO("codigo ja cadastrado", estoque_descrever(ESTOQUE_CODIGO_DUPLICADO));
}

void suite_estoque(void)
{
    EXECUTA(estoque_comeca_vazio);
    EXECUTA(estoque_cadastra_e_encontra_produto);
    EXECUTA(estoque_recusa_codigo_repetido_ou_fora_da_faixa);
    EXECUTA(estoque_valida_nome);
    EXECUTA(estoque_valida_preco_e_quantidade);
    EXECUTA(estoque_respeita_a_capacidade);
    EXECUTA(estoque_repoe_ate_o_limite);
    EXECUTA(estoque_identifica_estoque_baixo);
    EXECUTA(estoque_aponta_o_mais_vendido);
    EXECUTA(estoque_descreve_todos_os_resultados);
}
