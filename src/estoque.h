/*
 * estoque.h — Produtos e estoque do mercadinho (regras de negócio).
 *
 * Este módulo não lê do teclado nem escreve na tela: guarda os dados, valida
 * as operações e devolve um código de resultado. Quem conversa com o
 * operador são as telas (telas.h).
 *
 * O estoque é um vetor de capacidade fixa, sem alocação dinâmica e sem
 * arquivos: tudo vive em memória enquanto o programa está aberto. Como o
 * vetor nunca é realocado e nenhum produto é removido, um `Produto *` obtido
 * aqui continua válido durante toda a execução. O carrinho de compras
 * depende dessa garantia.
 */
#ifndef ESTOQUE_H
#define ESTOQUE_H

#include <stdbool.h>

#include "dinheiro.h"

#define ESTOQUE_CAPACIDADE 50 /* produtos distintos (enunciado) */
#define ESTOQUE_MINIMO     5  /* abaixo disso, o estoque é considerado baixo */

#define PRODUTO_NOME_MAX   30                     /* caracteres do nome (enunciado) */
#define PRODUTO_TAM_NOME   (PRODUTO_NOME_MAX + 1) /* nome + '\0' final */
#define PRODUTO_CODIGO_MIN 1                      /* menor código aceito */
#define PRODUTO_CODIGO_MAX 999999                 /* maior código aceito (6 dígitos) */
#define PRODUTO_PRECO_MIN  1                      /* R$ 0,01 em centavos */
#define PRODUTO_PRECO_MAX  9999999                /* R$ 99.999,99 em centavos */
#define PRODUTO_QTD_MAX    99999                  /* unidades de um produto no estoque */

typedef struct {
    int codigo;                  /* identificador único, informado no cadastro */
    char nome[PRODUTO_TAM_NOME]; /* texto sem espaços nas pontas */
    Centavos preco;              /* preço unitário de venda */
    int quantidade;              /* unidades disponíveis no estoque */
    int vendidos;                /* unidades vendidas desde a abertura */
} Produto;

typedef struct {
    Produto itens[ESTOQUE_CAPACIDADE];
    int total; /* produtos cadastrados: itens[0 .. total-1] */
} Estoque;

typedef enum {
    ESTOQUE_OK = 0,
    ESTOQUE_CHEIO,
    ESTOQUE_CODIGO_INVALIDO,
    ESTOQUE_CODIGO_DUPLICADO,
    ESTOQUE_NOME_INVALIDO,
    ESTOQUE_PRECO_INVALIDO,
    ESTOQUE_QUANTIDADE_INVALIDA
} ResultadoEstoque;

/* Deixa o estoque vazio, pronto para uso. */
void estoque_inicializar(Estoque *estoque);

bool estoque_vazio(const Estoque *estoque);
bool estoque_cheio(const Estoque *estoque);

/* Devolve o produto com o código informado, ou NULL se não existir. */
Produto *estoque_buscar(Estoque *estoque, int codigo);

/* Igual a estoque_buscar, para quem só precisa ler o produto. */
const Produto *estoque_consultar(const Estoque *estoque, int codigo);

/*
 * Cadastra um produto novo, com zero unidades vendidas. Valida todos os
 * campos: código na faixa e ainda não usado, nome com 1 a PRODUTO_NOME_MAX
 * caracteres (sem espaços nas pontas nem caracteres de controle), preço e
 * quantidade dentro dos limites.
 */
ResultadoEstoque estoque_cadastrar(Estoque *estoque, int codigo, const char *nome, Centavos preco,
                                   int quantidade);

/* Descrição curta de um resultado, para mensagens ao operador. */
const char *estoque_descrever(ResultadoEstoque resultado);

/* Quantas unidades ainda cabem no estoque do produto (até PRODUTO_QTD_MAX). */
int produto_espaco_livre(const Produto *produto);

/* Soma `quantidade` (1 até o espaço livre) ao estoque do produto. */
ResultadoEstoque produto_repor(Produto *produto, int quantidade);

/* O produto tem menos de ESTOQUE_MINIMO unidades? */
bool produto_estoque_baixo(const Produto *produto);

/* Quantos produtos cadastrados estão com estoque baixo. */
int estoque_contar_baixos(const Estoque *estoque);

/*
 * Produto com mais unidades vendidas; no empate, o cadastrado primeiro.
 * Devolve NULL se nada foi vendido ainda.
 */
const Produto *estoque_mais_vendido(const Estoque *estoque);

#endif /* ESTOQUE_H */
