# Arquitetura — PDV de Mercadinho

Este documento explica como o código está organizado, como os dados se relacionam e por que as
principais decisões técnicas foram tomadas. Para compilar e usar, veja o [README](../README.md).

## 1. Visão geral

O programa tem três camadas, e as dependências só apontam para baixo:

| Camada | Arquivos | Pode fazer entrada/saída? | Como é testada |
|---|---|---|---|
| Aplicação | `main.c` | Sim (menu) | Testes ponta a ponta |
| Interface | `tela_estoque.c`, `tela_venda.c`, `tela_relatorio.c`, `entrada.c` | Sim | Testes ponta a ponta |
| Domínio | `estoque.c`, `carrinho.c`, `venda.c`, `relatorio.c`, `dinheiro.c` | **Não** | Testes unitários |

Os módulos de domínio não chamam `printf` nem `scanf`. Eles recebem dados já lidos, aplicam as regras
e devolvem o resultado, muitas vezes como um código (`ResultadoEstoque`, `ResultadoCarrinho`). A
tela decide o que mostrar ao operador. Com essa separação, cada regra (por exemplo, "não vender mais
do que o disponível, contando o que já está no carrinho") é testada diretamente, sem simular o
teclado.

## 2. Módulos

| Módulo | Responsabilidade | Principais funções |
|---|---|---|
| `dinheiro` | Valores em centavos: conversão de texto, formatação `1.234,56`, percentuais | `dinheiro_de_texto`, `dinheiro_formatar`, `dinheiro_percentual` |
| `estoque` | `Produto` e `Estoque`: cadastro validado, busca, reposição, estoque baixo, mais vendido | `estoque_cadastrar`, `estoque_buscar`, `produto_repor`, `estoque_mais_vendido` |
| `carrinho` | Itens de uma compra, com controle do disponível e baixa no estoque | `carrinho_adicionar`, `carrinho_disponivel`, `carrinho_total`, `carrinho_confirmar` |
| `venda` | Formas de pagamento e valores da venda fechada (desconto, total, troco) | `venda_calcular`, `venda_troco`, `forma_pagamento_nome` |
| `relatorio` | Totais acumulados do dia | `relatorio_registrar_venda`, `relatorio_registrar_cancelamento`, `relatorio_ticket_medio` |
| `entrada` | Leitura validada do teclado, com nova pergunta em caso de erro | `ler_inteiro`, `ler_decimal`, `ler_texto`, `ler_confirmacao` |
| `telas` | Uma função por opção do menu, ligando a entrada às regras de negócio | `tela_cadastrar_produto`, `tela_realizar_venda`, ... |
| `main` | Estado do dia (estoque e relatório) e laço do menu | `main` |

Cada `.h` documenta o contrato das funções públicas: o que fazem, os parâmetros e as
pré-condições. Funções auxiliares ficam `static` no `.c`.

## 3. Modelo de dados

```mermaid
classDiagram
    direction LR
    class Estoque {
        Produto itens[50]
        int total
    }
    class Produto {
        int codigo
        char nome[31]
        Centavos preco
        int quantidade
        int vendidos
    }
    class Carrinho {
        ItemCarrinho itens[20]
        int total_itens
    }
    class ItemCarrinho {
        Produto* produto
        int quantidade
    }
    class Venda {
        Centavos bruto
        Centavos desconto
        Centavos total
        int unidades
    }
    class Relatorio {
        int vendas_realizadas
        int vendas_canceladas
        int unidades_vendidas
        Centavos total_bruto
        Centavos total_descontos
        Centavos total_arrecadado
        Centavos por_forma[4]
    }
    Estoque "1" *-- "0..50" Produto
    Carrinho "1" *-- "0..20" ItemCarrinho
    ItemCarrinho --> Produto : aponta para
    Venda ..> Carrinho : calculada a partir de
    Relatorio ..> Venda : acumula
```

`Centavos` é um `typedef` para `long long`. O estado do dia (um `Estoque` e um `Relatorio`) vive em
`main`. O `Carrinho` existe só durante uma venda, como variável local da tela de venda.

## 4. Fluxo de uma venda

```mermaid
flowchart TD
    A([Opção 5]) --> B{Há produtos<br/>cadastrados?}
    B -- não --> X1[Avisa e volta ao menu]
    B -- sim --> C[Lê código e quantidade]
    C --> D{Código existe e há<br/>quantidade disponível?}
    D -- sim --> D2[carrinho_adicionar] --> C
    D -- não --> E[Explica o erro] --> C
    C -- código 0 --> F{Carrinho vazio?}
    F -- sim --> X2[Venda cancelada]
    F -- não --> G[Mostra o carrinho<br/>e pergunta o desconto]
    G --> H[venda_calcular]
    H --> I{Forma de pagamento}
    I -- 0 --> X3[Cancelamento registrado<br/>estoque intacto]
    I -- dinheiro --> J{Valor pago}
    J -- 0 --> I
    J -- menor que o total --> J
    J -- suficiente --> K
    I -- débito, crédito, PIX --> K[carrinho_confirmar:<br/>baixa no estoque]
    K --> L[relatorio_registrar_venda]
    L --> M[Mostra total e troco<br/>e o alerta de reposição]
```

## 5. Decisões técnicas

### D1. Dinheiro em centavos inteiros

**Contexto.** Em ponto flutuante, `0.1 + 0.2 != 0.3`. Num caixa, essas frações de centavo se
acumulam ao longo do dia e aparecem em totais e trocos errados.

**Decisão.** Todo valor monetário é um `Centavos` (`long long`): R$ 4,99 vira `499`. A conversão de
texto (`dinheiro_de_texto`) é feita à mão, dígito a dígito, sem `strtod`. Ela aceita vírgula ou
ponto e no máximo duas casas decimais, e recusa notação científica, `nan`, `inf`, hexadecimal e
separador de milhar. Percentuais usam a mesma representação, em pontos-base (10,50% = `1050`).

**Consequências.** Somas e subtrações são exatas. O único arredondamento do sistema está em
`dinheiro_percentual` (desconto) e no ticket médio, ambos com meio centavo arredondado para cima,
e ambos testados. 64 bits cobrem com folga o maior total possível (cerca de 2 × 10¹³ centavos).

### D2. Domínio sem entrada/saída, com códigos de resultado

**Contexto.** Se as regras de negócio chamassem `printf` e `scanf`, só daria para testá-las
rodando o programa inteiro.

**Decisão.** As funções de domínio devolvem um `enum` de resultado (`ESTOQUE_CODIGO_DUPLICADO`,
`CARRINHO_ESTOQUE_INSUFICIENTE`, ...) e a tela transforma isso em mensagem. A tela também valida
cada campo enquanto pergunta, para o operador corrigir na hora, e o domínio valida de novo antes de
gravar (defesa em profundidade).

### D3. Leitura com `fgets` e conversão validada

**Contexto.** Com `scanf("%d")`, digitar uma letra deixa o caractere no buffer e o programa entra
em laço infinito. Também não há como recusar entradas como `12abc`.

**Decisão.** `entrada.c` lê sempre a linha inteira (até 255 caracteres) e só depois converte, com
`strtol` ou `dinheiro_de_texto`, exigindo que a linha inteira seja consumida. Linhas longas demais
são descartadas até o `\n`. O `\r` de arquivos do Windows é removido, e uma última linha sem
quebra também é aceita. Toda pergunta é repetida em laço até o valor ser válido.

**Fim da entrada.** Se a entrada acabar (Ctrl+D, Ctrl+Z ou fim de um arquivo redirecionado), não
há mais o que perguntar. O programa avisa e encerra com `exit(EXIT_SUCCESS)`. Como os dados vivem
só em memória e não há recursos alocados, encerrar nesse ponto é seguro. Propagar o fim da entrada
por todas as telas complicaria o código sem nenhum benefício para o usuário.

### D4. Memória fixa e ponteiros estáveis

**Decisão.** O estoque e o carrinho são vetores de capacidade fixa (50 e 20, como pede o
enunciado). Não há `malloc`, então não há vazamentos possíveis, o que o Valgrind confirma no CI.
Como o vetor do estoque nunca é realocado e produtos nunca são removidos, um `Produto *` continua
válido durante toda a execução. O carrinho guarda ponteiros para os produtos em vez de cópias, e
a baixa no estoque altera o próprio produto.

### D5. Baixa no estoque só depois do pagamento

**Decisão.** Montar o carrinho não altera o estoque. Para não vender o que não existe, o disponível
de um produto é calculado como estoque menos o que já está no carrinho (`carrinho_disponivel`).
O estoque só muda em `carrinho_confirmar`, chamado depois que o pagamento é concluído.

**Consequências.** Cancelar a venda em qualquer etapa não exige desfazer nada. Incluir o mesmo
produto duas vezes soma as quantidades na mesma linha do carrinho, que continua contando como um
único item para o limite de 20.

### D6. Contratos verificados com `assert`

As pré-condições das funções de domínio (ponteiros não nulos, valores dentro da faixa, pagamento
suficiente antes do troco) são verificadas com `assert`. Uma violação indica um bug no programa,
não um erro do operador. Por isso ela interrompe a execução nos testes e com sanitizers, em vez de
virar uma mensagem na tela.

### D7. Mensagens sem acentos

O código-fonte e a documentação usam UTF-8 com acentos. As mensagens exibidas pelo programa não
usam acentos, porque o console do Windows nem sempre está em UTF-8 e mostraria caracteres
quebrados. É uma escolha de compatibilidade, documentada também no README.

## 6. Limites

| Constante | Valor | Onde |
|---|---|---|
| `ESTOQUE_CAPACIDADE` | 50 produtos | `estoque.h` |
| `PRODUTO_NOME_MAX` | 30 caracteres | `estoque.h` |
| `PRODUTO_CODIGO_MIN` / `MAX` | 1 a 999.999 | `estoque.h` |
| `PRODUTO_PRECO_MIN` / `MAX` | R$ 0,01 a R$ 99.999,99 | `estoque.h` |
| `PRODUTO_QTD_MAX` | 99.999 unidades por produto | `estoque.h` |
| `ESTOQUE_MINIMO` | abaixo de 5 unidades, o estoque é baixo | `estoque.h` |
| `CARRINHO_MAX_ITENS` | 20 itens distintos por venda | `carrinho.h` |
| `DESCONTO_MAX_PONTOS_BASE` | 50,00% | `venda.h` |

## 7. Como estender

- **Nova forma de pagamento:** acrescente o valor ao `enum FormaPagamento` (antes de
  `PAGAMENTO_QUANTIDADE`) e o nome em `NOMES_PAGAMENTO`, em `venda.c`. O menu de pagamento e o
  relatório percorrem o `enum` e se ajustam sozinhos.
- **Nova regra de negócio:** implemente no módulo de domínio, devolvendo um código de resultado,
  escreva o teste unitário em `tests/unit/` e só então use a regra na tela.
- **Novo cenário de uso:** crie `tests/e2e/casos/NN_nome.in` e `NN_nome.esperado` (ver o
  [roteiro de testes](ROTEIRO_DE_TESTES.md)).
