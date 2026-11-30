# PDV de Mercadinho em C

[![CI](https://github.com/caua-rego/pdv-mercadinho-c/actions/workflows/ci.yml/badge.svg)](https://github.com/caua-rego/pdv-mercadinho-c/actions/workflows/ci.yml)
![C99](https://img.shields.io/badge/C-99-00599C?logo=c&logoColor=white)
![Testes](https://img.shields.io/badge/testes-35%20unit%C3%A1rios%20%2B%2012%20ponta%20a%20ponta-2ea44f)

Sistema de ponto de venda (PDV) de terminal para um mercadinho de bairro. Ele cadastra produtos,
dá entrada no estoque, faz vendas com carrinho, desconto, várias formas de pagamento e troco, e
fecha o dia com um relatório. Trabalho prático de **Programação Imperativa e Funcional (PIF)**,
CESAR School, 2026.2.

Como pede o enunciado, todos os dados ficam **em memória**: o programa não lê nem grava arquivos.

## Destaques

- **Arquitetura em camadas.** As regras de negócio (estoque, carrinho, venda, relatório) não fazem
  entrada nem saída e são testadas isoladamente. As telas cuidam de conversar com o operador.
- **Dinheiro em centavos inteiros.** Nenhum `float`/`double` toca em valores monetários, então
  as contas são exatas: R$ 0,10 + R$ 0,20 dá exatamente R$ 0,30.
- **Entrada à prova de erros.** Toda leitura usa `fgets` mais uma conversão validada. Letras, linha
  vazia, valores fora da faixa, texto longo demais ou fim da entrada nunca travam o programa.
- **47 testes automatizados.** São 35 casos unitários e 12 cenários ponta a ponta. Bugs injetados de
  propósito são detectados pelos testes (ver o [roteiro de testes](docs/ROTEIRO_DE_TESTES.md)).
- **Verificado a cada commit.** O CI compila com GCC e Clang no Linux e no macOS com warnings como
  erros e roda os testes com AddressSanitizer, UndefinedBehaviorSanitizer, Valgrind e o analisador
  estático do Clang.

## Como compilar e executar

Requisitos: um compilador C99 (`gcc` ou `clang`) e `make`.

```bash
make            # compila e gera ./pdv
./pdv           # executa o PDV
make test       # roda os testes unitários e ponta a ponta
make help       # lista todos os alvos
```

Sem `make` (por exemplo, no Windows com MinGW):

```bash
gcc -std=c99 -Wall -Wextra -O2 -o pdv src/*.c
./pdv           # no Windows: pdv.exe
```

> As mensagens do programa são escritas sem acentos de propósito, para aparecerem corretamente em
> qualquer terminal, inclusive no console do Windows, que nem sempre usa UTF-8.

## Exemplo de uso

Uma venda com dois itens paga em dinheiro (o que o operador digita aparece depois de cada pergunta):

```text
--- NOVA VENDA ---

Codigo do produto (0 para fechar a compra): 101
  Arroz 5kg - R$ 24,90 (disponivel: 10 un.)
  Quantidade: 2
  [+] 2 x Arroz 5kg adicionado. Subtotal da compra: R$ 49,80

Codigo do produto (0 para fechar a compra): 102
  Leite Integral 1L - R$ 4,99 (disponivel: 12 un.)
  Quantidade: 3
  [+] 3 x Leite Integral 1L adicionado. Subtotal da compra: R$ 64,77

Codigo do produto (0 para fechar a compra): 0

#   CODIGO  PRODUTO                           QTD   UNIT (R$)   SUBTOTAL (R$)
-----------------------------------------------------------------------------
1   101     Arroz 5kg                           2       24,90           49,80
2   102     Leite Integral 1L                   3        4,99           14,97
-----------------------------------------------------------------------------
                                                  TOTAL (R$):           64,77
Aplicar desconto (s/n): n

Forma de pagamento:
  1) Dinheiro
  2) Cartao de debito
  3) Cartao de credito
  4) PIX
  0) Cancelar venda
Opcao: 1
Valor pago (R$, 0 para voltar): 100

[OK] Venda #1 finalizada (Dinheiro). Total: R$ 64,77 | Troco: R$ 35,23
```

## Funcionalidades

| # | Opção do menu | O que faz |
|---|---|---|
| 1 | Cadastrar produto | Código, nome (até 30 caracteres), preço e quantidade inicial. Recusa código repetido, nome vazio, preço zero ou negativo e quantidade negativa. |
| 2 | Dar entrada em estoque | Soma as unidades recebidas ao estoque de um produto já cadastrado. |
| 3 | Listar estoque | Tabela com todos os produtos; os que têm **menos de 5 unidades** aparecem destacados. |
| 4 | Consultar produto | Busca pelo código e mostra a ficha do produto. |
| 5 | Realizar venda | Carrinho com vários itens, subtotais, total, pagamento, troco e baixa no estoque. |
| 6 | Relatório do dia | Vendas, unidades, total arrecadado, ticket médio, produto mais vendido e valor por forma de pagamento. |
| 7 | Sair | Encerra o programa. |

**Extras (bônus do enunciado):**

- **Ponteiros.** As funções recebem `Estoque *`, `Carrinho *` e `Relatorio *`. A busca devolve um
  `Produto *`, e cada item do carrinho aponta para o produto no estoque.
- **Formas de pagamento.** Dinheiro (com troco), cartão de débito, cartão de crédito e PIX. No
  pagamento em dinheiro, digitar `0` volta para a escolha da forma.
- **Desconto** opcional de 0% a 50% na compra, com duas casas decimais (ex.: `12,5`).
- **Cancelamento** da venda antes do pagamento, sem mexer no estoque.
- **Alerta de reposição** ao fim da venda, para os itens que ficaram com menos de 5 unidades.

**Validação de entradas.** Valores em reais aceitam vírgula ou ponto (`4,99` ou `4.99`). Se um
valor for inválido, o programa explica o motivo e pergunta de novo. Se a entrada terminar
(Ctrl+D, ou Ctrl+Z no Windows), ele encerra de forma limpa.

## Arquitetura

```mermaid
flowchart TB
    main["main.c<br/>menu principal"]

    subgraph interface["Interface: conversa com o operador"]
        telas["tela_estoque.c · tela_venda.c · tela_relatorio.c"]
        entrada["entrada.c<br/>leitura validada"]
    end

    subgraph dominio["Domínio: regras de negócio, sem entrada/saída"]
        relatorio["relatorio<br/>totais do dia"]
        venda["venda<br/>desconto, total, troco"]
        carrinho["carrinho<br/>itens da compra"]
        estoque["estoque<br/>produtos"]
        dinheiro["dinheiro<br/>centavos"]
    end

    main --> telas
    main --> entrada
    telas --> entrada
    telas --> relatorio
    telas --> venda
    telas --> carrinho
    telas --> estoque
    entrada --> dinheiro
    relatorio --> venda --> carrinho --> estoque --> dinheiro
```

As dependências só descem: o domínio nunca depende da interface. Por isso cada regra de negócio é
testada sem precisar simular o teclado. Os detalhes de cada módulo, o modelo de dados e as decisões
técnicas estão em [docs/ARQUITETURA.md](docs/ARQUITETURA.md).

| Módulo | Responsabilidade |
|---|---|
| `main.c` | Estado do dia e laço do menu principal |
| `tela_*.c`, `telas.h` | Uma tela por opção do menu |
| `entrada.c/.h` | Leitura validada de inteiros, decimais, textos e confirmações |
| `estoque.c/.h` | `Produto` e `Estoque`: cadastro, busca, reposição, estoque baixo, mais vendido |
| `carrinho.c/.h` | `Carrinho`: inclusão com controle do disponível, totais, baixa no estoque |
| `venda.c/.h` | Formas de pagamento, desconto, total e troco |
| `relatorio.c/.h` | Totais acumulados do dia e ticket médio |
| `dinheiro.c/.h` | Conversão de texto, formatação `1.234,56` e percentuais em centavos |

## Qualidade

| Comando | O que verifica |
|---|---|
| `make test-unit` | 35 casos unitários das regras de negócio |
| `make test-e2e` | 12 cenários ponta a ponta com o programa real, incluindo os casos de erro do enunciado |
| `make sanitize` | Todos os testes com AddressSanitizer e UndefinedBehaviorSanitizer |
| `make memcheck` | Todos os testes sob o Valgrind (Linux) |
| `make analyze` | Analisador estático do Clang |
| `make WERROR=1` | Compilação com `-Wall -Wextra -Wpedantic -Wshadow -Wconversion` e outros, warnings como erros |
| `make format` | Formatação com `clang-format` (estilo em `.clang-format`) |

O [pipeline de CI](.github/workflows/ci.yml) roda tudo isso a cada push e pull request. A estratégia
de testes e a descrição de cada caso estão no [roteiro de testes](docs/ROTEIRO_DE_TESTES.md).

## Estrutura do projeto

```text
pdv-mercadinho-c/
├── src/                     código-fonte (domínio, interface e main)
├── tests/
│   ├── unit/                testes unitários e o mini framework teste.h
│   └── e2e/
│       ├── run.sh           executor dos testes ponta a ponta
│       └── casos/           NN_nome.in (entrada) + NN_nome.esperado (saída)
├── docs/
│   ├── ARQUITETURA.md       módulos, modelo de dados e decisões técnicas
│   ├── ROTEIRO_DE_TESTES.md estratégia e casos de teste
│   ├── RELATORIO.md         relatório do trabalho (fonte)
│   └── relatorio.pdf        relatório do trabalho (entrega)
├── .github/workflows/ci.yml pipeline de integração contínua
├── CHANGELOG.md
└── Makefile
```

## Convenções

- **Código:** C99 sem extensões, formatado com `clang-format`. Nomes e comentários em português,
  funções públicas documentadas no `.h`, pré-condições verificadas com `assert`.
- **Commits:** [Conventional Commits](https://www.conventionalcommits.org/pt-br/) em português
  (`feat(venda): ...`, `fix(entrada): ...`, `test(e2e): ...`). Cada commit compila e passa nos testes.
- **Versões:** [Versionamento Semântico](https://semver.org/lang/pt-BR/), com o histórico em
  [CHANGELOG.md](CHANGELOG.md).

## Documentação

- [Arquitetura e decisões técnicas](docs/ARQUITETURA.md)
- [Roteiro de testes](docs/ROTEIRO_DE_TESTES.md)
- [Relatório do trabalho](docs/RELATORIO.md) ([PDF](docs/relatorio.pdf))
- [Histórico de versões](CHANGELOG.md)

## Autor

**Cauã Rego** ([caua-rego](https://github.com/caua-rego)), PIF, CESAR School 2026.2.
