/*
 * main.c — Ponto de entrada do PDV do mercadinho.
 *
 * Repete o menu principal até o operador escolher "Sair".
 */
#include <stdio.h>
#include <stdlib.h>

#include "entrada.h"

typedef enum {
    OPCAO_CADASTRAR = 1,
    OPCAO_ENTRADA,
    OPCAO_LISTAR,
    OPCAO_CONSULTAR,
    OPCAO_VENDA,
    OPCAO_RELATORIO,
    OPCAO_SAIR
} OpcaoMenu;

static void exibir_menu(void)
{
    puts("\n========== PDV MERCADINHO ==========");
    puts(" 1) Cadastrar produto");
    puts(" 2) Dar entrada em estoque");
    puts(" 3) Listar estoque");
    puts(" 4) Consultar produto");
    puts(" 5) Realizar venda");
    puts(" 6) Relatorio do dia");
    puts(" 7) Sair");
    puts("====================================");
}

static void em_construcao(void)
{
    puts("[i] Opcao em construcao.");
}

int main(void)
{
    OpcaoMenu opcao;
    do {
        exibir_menu();
        opcao = (OpcaoMenu)ler_inteiro("Escolha uma opcao: ", OPCAO_CADASTRAR, OPCAO_SAIR);

        switch (opcao) {
        case OPCAO_CADASTRAR:
        case OPCAO_ENTRADA:
        case OPCAO_LISTAR:
        case OPCAO_CONSULTAR:
        case OPCAO_VENDA:
        case OPCAO_RELATORIO:
            em_construcao();
            break;
        case OPCAO_SAIR:
            puts("\nEncerrando o PDV. Ate logo!");
            break;
        }
    } while (opcao != OPCAO_SAIR);

    return EXIT_SUCCESS;
}
