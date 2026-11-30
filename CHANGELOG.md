# Changelog

Todas as mudanças relevantes do projeto são registradas aqui. O formato segue o
[Keep a Changelog](https://keepachangelog.com/pt-BR/1.1.0/) e o projeto usa
[Versionamento Semântico](https://semver.org/lang/pt-BR/).

## [1.0.0] - 2026-11-30

Primeira versão entregue.

### Adicionado

- Menu principal em laço com as sete opções do enunciado.
- Cadastro de produtos com validação de código, nome, preço e quantidade.
- Entrada de mercadorias, listagem com destaque de estoque baixo e consulta por código.
- Venda com carrinho de até 20 itens, controle do estoque disponível, total e troco.
- Relatório do dia com vendas, unidades, total arrecadado, ticket médio e produto mais vendido.
- Formas de pagamento (dinheiro, débito, crédito e PIX) e cancelamento da venda.
- Desconto percentual de até 50% com arredondamento ao centavo.
- Alerta de reposição ao fim da venda.
- Valores monetários em centavos inteiros, com entrada por vírgula ou ponto e saída `1.234,56`.
- Leitura validada de todas as entradas, com nova pergunta em caso de erro.
- 35 testes unitários e 12 cenários ponta a ponta.
- Alvos `make` para sanitizers, Valgrind, análise estática e formatação.
- Integração contínua no GitHub Actions com GCC e Clang em Linux e macOS.
- Documentação: README, arquitetura e decisões técnicas, roteiro de testes e relatório.

[1.0.0]: https://github.com/caua-rego/pdv-mercadinho-c/releases/tag/v1.0.0
