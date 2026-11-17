/*
 * main.c — Ponto de entrada do PDV do mercadinho.
 *
 * Mantém o estado do dia (estoque e relatório) e repete o menu principal
 * até o operador escolher "Sair". Cada opção é conduzida por uma tela.
 */
#include <stdio.h>
#include <stdlib.h>

#include "entrada.h"
#include "estoque.h"
#include "relatorio.h"
#include "telas.h"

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

int main(void)
{
    Estoque estoque;
    Relatorio relatorio;

    estoque_inicializar(&estoque);
    relatorio_inicializar(&relatorio);

    OpcaoMenu opcao;
    do {
        exibir_menu();
        opcao = (OpcaoMenu)ler_inteiro("Escolha uma opcao: ", OPCAO_CADASTRAR, OPCAO_SAIR);

        switch (opcao) {
        case OPCAO_CADASTRAR:
            tela_cadastrar_produto(&estoque);
            break;
        case OPCAO_ENTRADA:
            tela_entrada_estoque(&estoque);
            break;
        case OPCAO_LISTAR:
            tela_listar_estoque(&estoque);
            break;
        case OPCAO_CONSULTAR:
            tela_consultar_produto(&estoque);
            break;
        case OPCAO_VENDA:
            tela_realizar_venda(&estoque, &relatorio);
            break;
        case OPCAO_RELATORIO:
            tela_relatorio_do_dia(&relatorio, &estoque);
            break;
        case OPCAO_SAIR:
            puts("\nEncerrando o PDV. Ate logo!");
            break;
        }
    } while (opcao != OPCAO_SAIR);

    return EXIT_SUCCESS;
}
