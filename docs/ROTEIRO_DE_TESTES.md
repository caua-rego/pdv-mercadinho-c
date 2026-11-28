# Roteiro de testes — PDV de Mercadinho

## 1. Estratégia

| Nível | O que cobre | Quantidade | Comando |
|---|---|---|---|
| Unitário | Regras de negócio isoladas: dinheiro, estoque, carrinho, venda e relatório | 35 casos, 218 verificações | `make test-unit` |
| Ponta a ponta | O programa real, alimentado com o que o operador digitaria | 12 cenários | `make test-e2e` |
| Memória e comportamento indefinido | Os dois níveis acima sob AddressSanitizer + UBSan e sob o Valgrind | todos | `make sanitize`, `make memcheck` |
| Estático | Analisador do Clang e warnings como erros (`-Wall -Wextra -Wpedantic -Wconversion` e outros) | todo o código | `make analyze`, `make WERROR=1` |

Os testes unitários usam um mini framework próprio (`tests/unit/teste.h`), sem dependências
externas. Os testes ponta a ponta usam um script POSIX (`tests/e2e/run.sh`). Tudo roda no
[CI](../.github/workflows/ci.yml) a cada push, com GCC e Clang, no Linux e no macOS.

```bash
make test        # unitários + ponta a ponta
make sanitize    # tudo de novo com AddressSanitizer e UndefinedBehaviorSanitizer
make memcheck    # tudo de novo sob o Valgrind (Linux)
```

## 2. Testes unitários

| Suíte | Casos | O que garante |
|---|---|---|
| `dinheiro` | 9 | Conversão de `4,99`/`4.99`/`4,9`; recusa de `4,999`, `1.234,56`, `1e3`, `nan`, `12abc` e números grandes demais; formatação `1.234,56` inclusive nos extremos do `long long`; buffer pequeno não estoura; desconto com meio centavo arredondado para cima |
| `estoque` | 10 | Cadastro e busca; recusa de código repetido ou fora da faixa, nome inválido (vazio, longo, com espaços nas pontas ou tabulação), preço e quantidade fora da faixa; limite de 50 produtos; reposição até o limite; estoque baixo (4 é baixo, 5 não); mais vendido com desempate pelo primeiro cadastrado |
| `carrinho` | 7 | Subtotais e total; mesmo produto somado na mesma linha; disponível descontando o que já está no carrinho; recusa de quantidade não positiva; limite de 20 itens distintos (somar a um item existente continua permitido); baixa no estoque e contagem de vendidos só na confirmação |
| `venda` | 5 | Total sem desconto, com 10% e com 50%; arredondamento do desconto (12,5% de R$ 9,99 = R$ 1,25); troco; nomes das formas de pagamento |
| `relatorio` | 4 | Começa zerado; acumula totais e valores por forma de pagamento; cancelamentos não mexem nos totais; ticket médio arredondado |

## 3. Testes ponta a ponta

Cada cenário é um par de arquivos em `tests/e2e/casos/`:

- `NN_nome.in`: o que o operador digita, uma resposta por linha;
- `NN_nome.esperado`: as linhas que precisam aparecer na saída, **nesta ordem** (cada uma pode ser
  só um trecho da linha).

O cenário passa se o programa terminar com status 0 e todas as linhas esperadas aparecerem na
ordem. Quase todos os cenários terminam esperando `Encerrando o PDV. Ate logo!`. Isso garante que o
roteiro foi consumido até o fim, sem perguntas a mais ou a menos. Para repetir um cenário à mão:

```bash
./pdv < tests/e2e/casos/04_estoque_insuficiente.in
```

| # | Cenário | Passos (resumo) | Resultado esperado |
|---|---|---|---|
| 01 | Cadastro e listagem | Cadastra o Arroz (101). Tenta o código 101 de novo. Deixa o nome vazio, digita um nome com mais de 30 caracteres e depois um nome com espaços nas pontas. No preço, digita −8,49, 0 e 4,999. Na quantidade, −2. Cadastra o Feijão (102) com 3 un. e lista | Uma mensagem própria para cada erro. O nome é gravado sem os espaços. Na listagem, o Feijão aparece com `<< ESTOQUE BAIXO` |
| 02 | Entrada e consulta | Entrada no código 555 (não existe); entrada de 0 e depois de 12 un. no 102; consulta o 555 e o 102 | "Produto com codigo 555 nao encontrado". A quantidade 0 é recusada. O estoque vai de 3 para 15 un. |
| 03 | Venda com troco | Vende 2 Arroz (R$ 24,90) + 3 Leite (R$ 4,99) e paga R$ 100,00 em dinheiro | Total R$ 64,77, troco R$ 35,23. O estoque cai para 8 e 9 |
| 04 | **Estoque insuficiente** | Café com 4 un.: pede 5; depois pede 3; depois tenta mais 2 | O pedido de 5 é recusado ("disponivel 4"). Os 3 entram no carrinho. Os +2 são recusados, porque só resta 1 contando o que já está no carrinho. Ao fim, alerta de reposição |
| 05 | **Código inexistente** | Tenta vender sem produtos cadastrados; cadastra um produto; na venda, digita o código 999 | "Nenhum produto cadastrado". "Codigo inexistente: 999". Com o carrinho vazio, a venda é cancelada |
| 06 | **Valor pago menor que o total** | Compra de R$ 23,67; paga R$ 20,00, depois digita `abc`, depois R$ 23,67 | "Faltam R$ 3,67". `abc` é recusado. A venda fecha com troco R$ 0,00 |
| 07 | Relatório do dia | Relatório sem vendas; duas vendas (débito R$ 34,88 e dinheiro R$ 19,96); relatório de novo | No início, "nenhuma venda registrada". Depois: 2 vendas, 7 unidades, R$ 54,84 arrecadados, ticket médio R$ 27,42, mais vendido = Leite (6 un.) e o valor de cada forma de pagamento |
| 08 | Bônus: desconto, PIX, cancelamento | Responde `talvez` à pergunta de desconto, depois `sim`; pede 60% (recusado) e depois 10%; paga com PIX; abre outra venda e a cancela; lista e vê o relatório | Total R$ 9,00 após o desconto. Alerta de reposição (2 un.). A venda cancelada não baixa o estoque e aparece no relatório |
| 09 | Menu com entrada inválida | Digita `abc`, `0`, `8`, linha vazia, `-1`, `2 3` e um número de 300 dígitos | Cada entrada é recusada com uma mensagem própria, e o menu continua funcionando |
| 10 | Trocar a forma de pagamento | Escolhe dinheiro, digita `0` no valor pago e escolhe débito | Volta para as formas de pagamento e conclui no débito, sem contar cancelamento |
| 11 | Última linha sem quebra | O arquivo de entrada termina em `7` sem `\n` | A opção 7 é aceita normalmente e o programa encerra pelo menu |
| 12 | Fim da entrada | A entrada acaba no meio do cadastro | "Entrada encerrada. Saindo do PDV.", com status 0 |

Os cenários 04, 05 e 06 são os três casos de erro pedidos no enunciado.

## 4. Os testes realmente detectam erros?

Para conferir que os testes não passam "de graça", foram introduzidos bugs de propósito, um de cada
vez, numa cópia do código. Todos foram detectados:

| Bug introduzido | Detectado por |
|---|---|
| Última linha sem `\n` tratada como linha longa demais | `11_ultima_linha_sem_quebra` |
| Desconto sem arredondamento | `dinheiro_percentual_arredonda_meio_centavo_para_cima`, `venda_arredonda_o_desconto_ao_centavo` |
| Disponível ignorando o que já está no carrinho | `carrinho_desconta_do_disponivel_o_que_ja_esta_nele` |
| Estoque baixo com `<=` em vez de `<` | `estoque_identifica_estoque_baixo` |
| Venda sem somar as unidades vendidas | `carrinho_confirmar_baixa_o_estoque_e_conta_vendidos` |
| Cancelamento não contado | `relatorio_conta_cancelamentos_sem_mexer_nos_totais` |
| Troco calculado ao contrário | `venda_calcula_o_troco` |
| Linhas esperadas fora de ordem | `05_codigo_inexistente` (o executor confere a ordem) |

## 5. Como adicionar um teste

- **Unitário:** escreva uma função `static void nome_do_caso(void)` no arquivo da suíte
  (`tests/unit/teste_<modulo>.c`), use `VERIFICA`, `VERIFICA_IGUAL` ou `VERIFICA_TEXTO`, e registre o
  caso com `EXECUTA(nome_do_caso)` na função `suite_<modulo>`.
- **Ponta a ponta:** crie `tests/e2e/casos/NN_nome.in` com as respostas do operador e
  `NN_nome.esperado` com as linhas que devem aparecer, em ordem. O executor encontra o par
  sozinho.

## 6. Resultado da última execução

```text
$ make test
./build/testes_unitarios
  [PASSOU] dinheiro_converte_inteiros_e_decimais
  ...
  [PASSOU] relatorio_calcula_ticket_medio_arredondado

Resultado: 35 casos (218 verificacoes), 0 com falha.
SAIDA=build/e2e sh tests/e2e/run.sh ./pdv
  [PASSOU] 01_cadastro_e_listagem
  [PASSOU] 02_entrada_e_consulta
  [PASSOU] 03_venda_com_troco
  [PASSOU] 04_estoque_insuficiente
  [PASSOU] 05_codigo_inexistente
  [PASSOU] 06_valor_pago_insuficiente
  [PASSOU] 07_relatorio_do_dia
  [PASSOU] 08_bonus_desconto_pix_cancelamento
  [PASSOU] 09_menu_entrada_invalida
  [PASSOU] 10_pagamento_trocar_forma
  [PASSOU] 11_ultima_linha_sem_quebra
  [PASSOU] 12_fim_de_entrada

Resultado: 12 passaram, 0 falharam.
```

Os mesmos testes passam sem nenhum aviso sob AddressSanitizer + UBSan (GCC 13 e Clang 18), sob o
Valgrind 3.22 e no analisador estático do Clang.
