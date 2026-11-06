# PDV de Mercadinho em C — PIF / CESAR School 2026.2
#
# Rode `make help` para ver os alvos disponíveis.
#
# Variáveis úteis na linha de comando:
#   CC=clang     escolhe o compilador (padrão: cc)
#   CFLAGS=...   otimização/depuração; os warnings são sempre adicionados
#   WERROR=1     transforma warnings em erros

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

.PHONY: all run clean help

all: $(BIN) ## compila o PDV (./pdv)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD)/src/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: $(BIN) ## compila e executa o PDV
	./$(BIN)

clean: ## apaga os arquivos gerados
	rm -rf $(BUILD) $(BIN) $(BIN).exe

help: ## mostra esta ajuda
	@echo "Alvos disponíveis:"
	@grep -hE '^[a-z0-9-]+:.*## ' $(firstword $(MAKEFILE_LIST)) | \
	        awk 'BEGIN { FS = ":.*## " } { printf "  make %-10s %s\n", $$1, $$2 }'

-include $(OBJ:.o=.d)
