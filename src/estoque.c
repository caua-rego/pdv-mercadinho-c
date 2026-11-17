/*
 * estoque.c — Cadastro, busca e reposição de produtos.
 */
#include "estoque.h"

#include <assert.h>
#include <ctype.h>
#include <string.h>

void estoque_inicializar(Estoque *estoque)
{
    assert(estoque != NULL);
    memset(estoque, 0, sizeof *estoque);
}

bool estoque_vazio(const Estoque *estoque)
{
    return estoque->total == 0;
}

bool estoque_cheio(const Estoque *estoque)
{
    return estoque->total >= ESTOQUE_CAPACIDADE;
}

/* Posição do produto no vetor, ou -1 se o código não estiver cadastrado. */
static int posicao_do_codigo(const Estoque *estoque, int codigo)
{
    for (int i = 0; i < estoque->total; i++) {
        if (estoque->itens[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

Produto *estoque_buscar(Estoque *estoque, int codigo)
{
    int i = posicao_do_codigo(estoque, codigo);
    return i < 0 ? NULL : &estoque->itens[i];
}

const Produto *estoque_consultar(const Estoque *estoque, int codigo)
{
    int i = posicao_do_codigo(estoque, codigo);
    return i < 0 ? NULL : &estoque->itens[i];
}

static bool nome_valido(const char *nome)
{
    size_t tamanho = strlen(nome);
    if (tamanho == 0 || tamanho > PRODUTO_NOME_MAX) {
        return false;
    }
    if (isspace((unsigned char)nome[0]) || isspace((unsigned char)nome[tamanho - 1])) {
        return false;
    }
    for (size_t i = 0; i < tamanho; i++) {
        if (iscntrl((unsigned char)nome[i])) {
            return false;
        }
    }
    return true;
}

ResultadoEstoque estoque_cadastrar(Estoque *estoque, int codigo, const char *nome, Centavos preco,
                                   int quantidade)
{
    assert(estoque != NULL && nome != NULL);

    if (estoque_cheio(estoque)) {
        return ESTOQUE_CHEIO;
    }
    if (codigo < PRODUTO_CODIGO_MIN || codigo > PRODUTO_CODIGO_MAX) {
        return ESTOQUE_CODIGO_INVALIDO;
    }
    if (posicao_do_codigo(estoque, codigo) >= 0) {
        return ESTOQUE_CODIGO_DUPLICADO;
    }
    if (!nome_valido(nome)) {
        return ESTOQUE_NOME_INVALIDO;
    }
    if (preco < PRODUTO_PRECO_MIN || preco > PRODUTO_PRECO_MAX) {
        return ESTOQUE_PRECO_INVALIDO;
    }
    if (quantidade < 0 || quantidade > PRODUTO_QTD_MAX) {
        return ESTOQUE_QUANTIDADE_INVALIDA;
    }

    Produto *novo = &estoque->itens[estoque->total++];
    novo->codigo = codigo;
    memcpy(novo->nome, nome, strlen(nome) + 1);
    novo->preco = preco;
    novo->quantidade = quantidade;
    novo->vendidos = 0;
    return ESTOQUE_OK;
}

const char *estoque_descrever(ResultadoEstoque resultado)
{
    switch (resultado) {
    case ESTOQUE_OK:
        return "operacao concluida";
    case ESTOQUE_CHEIO:
        return "limite de produtos atingido";
    case ESTOQUE_CODIGO_INVALIDO:
        return "codigo fora da faixa permitida";
    case ESTOQUE_CODIGO_DUPLICADO:
        return "codigo ja cadastrado";
    case ESTOQUE_NOME_INVALIDO:
        return "nome invalido";
    case ESTOQUE_PRECO_INVALIDO:
        return "preco fora da faixa permitida";
    case ESTOQUE_QUANTIDADE_INVALIDA:
        return "quantidade fora da faixa permitida";
    }
    return "resultado desconhecido";
}

int produto_espaco_livre(const Produto *produto)
{
    return PRODUTO_QTD_MAX - produto->quantidade;
}

ResultadoEstoque produto_repor(Produto *produto, int quantidade)
{
    assert(produto != NULL);

    if (quantidade < 1 || quantidade > produto_espaco_livre(produto)) {
        return ESTOQUE_QUANTIDADE_INVALIDA;
    }
    produto->quantidade += quantidade;
    return ESTOQUE_OK;
}

bool produto_estoque_baixo(const Produto *produto)
{
    return produto->quantidade < ESTOQUE_MINIMO;
}

int estoque_contar_baixos(const Estoque *estoque)
{
    int baixos = 0;
    for (int i = 0; i < estoque->total; i++) {
        if (produto_estoque_baixo(&estoque->itens[i])) {
            baixos++;
        }
    }
    return baixos;
}

const Produto *estoque_mais_vendido(const Estoque *estoque)
{
    const Produto *melhor = NULL;
    for (int i = 0; i < estoque->total; i++) {
        const Produto *p = &estoque->itens[i];
        if (p->vendidos > 0 && (melhor == NULL || p->vendidos > melhor->vendidos)) {
            melhor = p;
        }
    }
    return melhor;
}
