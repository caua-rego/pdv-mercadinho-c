# Relatório — PDV de Mercadinho em C

**Disciplina:** Programação Imperativa e Funcional (PIF), CESAR School 2026.2  
**Docente:** Prof. Danilo Farias Soares da Silva  
**Aluno:** Cauã Rego  
**Repositório:** <https://github.com/caua-rego/pdv-mercadinho-c>

## 1. Integrantes e papéis

| Integrante | Papel no projeto |
|---|---|
| Cauã Rego | Trabalho individual: análise do enunciado, arquitetura, implementação de todos os módulos, testes automatizados, integração contínua e documentação |

## 2. Como compilar e usar

Com `make` instalado, `make` compila o programa e `./pdv` o executa. `make test` roda os 47
testes automatizados. Sem `make`, o comando é `gcc -std=c99 -Wall -Wextra -O2 -o pdv src/*.c`.

O menu principal se repete até o operador escolher **7 (Sair)**. O uso começa pelo cadastro dos
produtos (opção 1). Depois dele já é possível dar entrada no estoque (2), listar (3), consultar
(4) e vender (5). Na venda, o operador digita o código e a quantidade de cada item e **0** para
fechar a compra. O programa mostra o carrinho, pergunta se há desconto (até 50%) e pede a forma
de pagamento: dinheiro, débito, crédito ou PIX, ou 0 para cancelar. Em dinheiro, o operador
informa o valor pago e o programa calcula o troco. A opção 6 mostra o relatório do dia. Valores
em reais podem ser digitados com vírgula ou ponto.

## 3. Decisões de projeto

- **Módulos em camadas.** As regras de negócio ficam em módulos que não fazem entrada nem saída:
  `estoque`, `carrinho`, `venda`, `relatorio` e `dinheiro`. As telas (`tela_estoque.c`,
  `tela_venda.c`, `tela_relatorio.c`) conversam com o operador, e `main.c` só cuida do menu. Assim,
  cada regra pode ser testada isoladamente.
- **Structs no lugar de vetores paralelos.** `Produto` reúne código, nome, preço, quantidade e
  unidades vendidas. `Estoque` guarda até 50 produtos. `ItemCarrinho` e `Carrinho` representam a
  compra (até 20 itens distintos). `Venda` e `Relatorio` guardam os valores da venda e do dia.
- **Dinheiro em centavos inteiros.** Em vez de `float`/`double`, todo valor é um `long long` de
  centavos (R$ 4,99 = 499). Isso elimina erros de arredondamento como 0,1 + 0,2 ≠ 0,3. A conversão
  do texto digitado e a formatação `1.234,56` foram escritas à mão.
- **Ponteiros (bônus).** As funções recebem `Estoque *`, `Carrinho *` e `Relatorio *`, para alterar
  os dados sem copiá-los. Cada item do carrinho guarda um `Produto *`, e a baixa no estoque é feita
  direto no produto. Isso é seguro porque o vetor do estoque nunca é realocado.
- **Leitura com `fgets` + conversão validada.** O buffer nunca fica com lixo (problema comum do
  `scanf`), entradas como `12abc` são recusadas e toda pergunta se repete até o valor ser válido.
- **Baixa no estoque só depois do pagamento.** Cancelar a venda não exige desfazer nada. Ao
  incluir um item, o disponível já desconta o que está no carrinho.
- **Extras:** formas de pagamento, desconto de até 50%, cancelamento da venda, alerta de
  reposição e relatório com ticket médio e valores por forma de pagamento.

As decisões estão detalhadas no documento de arquitetura (`docs/ARQUITETURA.md`).

## 4. Dificuldades e desafios técnicos

- **Entrada do usuário.** Com `scanf("%d")`, digitar uma letra deixa o caractere no buffer e causa
  um laço infinito. A solução foi ler sempre a linha inteira e só depois convertê-la, tratando
  também linha vazia, texto longo demais e fim da entrada (Ctrl+D).
- **Arredondamento de valores em reais.** A primeira ideia era usar `double` e arredondar a cada
  conta, mas as frações de centavo continuavam aparecendo em descontos e somas. Passar a guardar
  centavos inteiros resolveu o problema de vez. O arredondamento passou a existir só no cálculo
  do desconto e do ticket médio.
- **Mesmo produto incluído duas vezes na venda.** Sem cuidado, a soma das duas inclusões poderia
  passar do estoque. O item é somado na mesma linha do carrinho, e o disponível desconta o que já
  está nele.
- **Última linha sem quebra de linha.** Ao rodar o programa com um arquivo de entrada cuja última
  linha não terminava em `\n`, a resposta era tratada como "longa demais". O caso foi corrigido em
  `entrada.c` e ganhou um teste próprio.
- **Testes repetíveis.** Testar tudo à mão a cada mudança era lento e sujeito a esquecimentos. Por
  isso foram criados testes unitários das regras de negócio e um roteiro ponta a ponta automatizado
  (`make test`), executados também no GitHub Actions a cada push.

## 5. Testes

O roteiro completo está em `docs/ROTEIRO_DE_TESTES.md`. São **35 casos unitários** (218
verificações) e **12 cenários ponta a ponta**, incluindo os três casos de erro pedidos: estoque
insuficiente, código inexistente e valor pago menor que o total. Todos passam. O programa também
foi verificado com AddressSanitizer, UndefinedBehaviorSanitizer e Valgrind, sem erros nem
vazamentos de memória, com o analisador estático do Clang e com GCC e Clang tratando warnings
como erros.

## 6. Conclusão

O sistema atende a todos os requisitos do enunciado e aos bônus propostos. O principal aprendizado
foi o valor de separar as regras de negócio da interação com o usuário: essa separação permitiu
testar cada regra isoladamente e mudar a interface sem medo de quebrar o cálculo de uma venda.
