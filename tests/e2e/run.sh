#!/bin/sh
# Testes ponta a ponta do PDV (roteiro de testes automatizado).
#
# Cada caso em tests/e2e/casos/ tem dois arquivos:
#   NN_nome.in        o que o operador digita, uma resposta por linha;
#   NN_nome.esperado  linhas que precisam aparecer na saída, NESTA ORDEM
#                     (cada uma pode ser só um trecho da linha da saída).
#
# O caso passa se o programa terminar com status 0 e todas as linhas
# esperadas aparecerem na ordem dada.
#
# Uso:  sh tests/e2e/run.sh [executavel]      (padrão: ./pdv)
#
# Variáveis de ambiente opcionais:
#   SAIDA     pasta onde as saídas obtidas são gravadas (padrão: build/e2e)
#   EXECUTOR  comando que envolve o executável, por exemplo:
#             EXECUTOR="valgrind --error-exitcode=99" sh tests/e2e/run.sh

set -u
cd "$(dirname "$0")/../.." || exit 1

BIN=${1:-./pdv}
CASOS=tests/e2e/casos
SAIDA=${SAIDA:-build/e2e}
EXECUTOR=${EXECUTOR:-}

if [ ! -x "$BIN" ]; then
    echo "Executavel $BIN nao encontrado. Rode 'make' antes."
    exit 1
fi

mkdir -p "$SAIDA"
passou=0
falhou=0

for entrada in "$CASOS"/*.in; do
    nome=$(basename "$entrada" .in)
    esperado="$CASOS/$nome.esperado"
    obtido="$SAIDA/$nome.out"

    # EXECUTOR fica sem aspas de propósito: pode conter vários argumentos.
    $EXECUTOR "$BIN" <"$entrada" >"$obtido" 2>&1
    status=$?

    if [ "$status" -ne 0 ]; then
        problema="o programa terminou com status $status"
    else
        # Procura as linhas esperadas, em ordem, dentro da saída obtida.
        problema=$(awk '
            NR == FNR { if ($0 != "") esperado[++total] = $0; next }
            proxima <= total && index($0, esperado[proxima]) { proxima++ }
            END {
                if (proxima <= total)
                    printf "linha %d do esperado nao apareceu (em ordem): %s",
                           proxima, esperado[proxima]
            }
        ' proxima=1 "$esperado" "$obtido")
    fi

    if [ -z "$problema" ]; then
        printf '  [PASSOU] %s\n' "$nome"
        passou=$((passou + 1))
    else
        printf '  [FALHOU] %s\n           %s\n           saida completa: %s\n' \
            "$nome" "$problema" "$obtido"
        falhou=$((falhou + 1))
    fi
done

echo
echo "Resultado: $passou passaram, $falhou falharam."
[ "$falhou" -eq 0 ]
