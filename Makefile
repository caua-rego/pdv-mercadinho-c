# PDV de Mercadinho em C — PIF / CESAR School 2026.2
#
# Rode `make help` para ver os alvos disponíveis.
#
# Variáveis úteis na linha de comando:
#   CC=clang     escolhe o compilador (padrão: cc)
#   CFLAGS=...   otimização/depuração; os warnings são sempre adicionados
#   WERROR=1     transforma warnings em erros (usado no CI)

CC     ?= cc
CFLAGS ?= -O2
BUILD  ?= build
BIN    ?= pdv

WARNINGS := -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wstrict-prototypes \
            -Wmissing-prototypes -Wformat=2 -Wcast-qual -Wwrite-strings -Wundef -Wvla
ifeq ($(WERROR),1)
WARNINGS += -Werror
endif

override CFLAGS   += -std=c99 $(WARNINGS)
override CPPFLAGS += -MMD -MP

# Programa principal
SRC := $(wildcard src/*.c)
OBJ := $(SRC:src/%.c=$(BUILD)/src/%.o)

# Testes unitários: só os módulos de regras de negócio, sem entrada/saída
DOMINIO      := dinheiro estoque carrinho venda relatorio
DOMINIO_OBJ  := $(DOMINIO:%=$(BUILD)/src/%.o)
TESTE_SRC    := $(wildcard tests/unit/*.c)
TESTE_OBJ    := $(TESTE_SRC:tests/unit/%.c=$(BUILD)/tests/%.o)
TESTE_BIN    := $(BUILD)/testes_unitarios

SANITIZERS := -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined \
              -fno-sanitize-recover=all
VALGRIND   := valgrind --quiet --error-exitcode=99 --leak-check=full
ANALYZER   ?= clang
FORMATAR   := $(wildcard src/*.[ch] tests/unit/*.[ch])

.PHONY: all run test test-unit test-e2e sanitize memcheck analyze format clean help

all: $(BIN) ## compila o PDV (./pdv)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD)/src/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD)/tests/%.o: tests/unit/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) -Isrc $(CFLAGS) -c $< -o $@

$(TESTE_BIN): $(TESTE_OBJ) $(DOMINIO_OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

run: $(BIN) ## compila e executa o PDV
	./$(BIN)

test: test-unit test-e2e ## roda todos os testes

test-unit: $(TESTE_BIN) ## roda os testes unitários das regras de negócio
	./$(TESTE_BIN)

test-e2e: $(BIN) ## roda os testes ponta a ponta (roteiro de testes)
	SAIDA=$(BUILD)/e2e sh tests/e2e/run.sh ./$(BIN)

sanitize: ## roda todos os testes com AddressSanitizer e UndefinedBehaviorSanitizer
	$(MAKE) BUILD=$(BUILD)/sanitize BIN=$(BUILD)/sanitize/pdv \
	        CFLAGS="$(SANITIZERS)" LDFLAGS="$(SANITIZERS)" test

memcheck: $(BIN) $(TESTE_BIN) ## roda todos os testes sob o Valgrind (Linux)
	$(VALGRIND) ./$(TESTE_BIN)
	EXECUTOR="$(VALGRIND)" SAIDA=$(BUILD)/memcheck sh tests/e2e/run.sh ./$(BIN)

analyze: ## análise estática com o analisador do Clang
	$(ANALYZER) --analyze --analyzer-output text -Xclang -analyzer-werror \
	        -std=c99 -Isrc $(SRC) $(TESTE_SRC)

format: ## formata o código com clang-format
	clang-format -i $(FORMATAR)

clean: ## apaga os arquivos gerados
	rm -rf $(BUILD) $(BIN) $(BIN).exe

help: ## mostra esta ajuda
	@echo "Alvos disponíveis:"
	@grep -hE '^[a-z0-9-]+:.*## ' $(firstword $(MAKEFILE_LIST)) | \
	        awk 'BEGIN { FS = ":.*## " } { printf "  make %-10s %s\n", $$1, $$2 }'

-include $(OBJ:.o=.d) $(TESTE_OBJ:.o=.d)
