#!/bin/sh
# Entradas que hacian caer al interprete (heredado de PSeInt). Uso: sh test_caidas.sh [ruta_a_pseint]
D=$(cd "$(dirname "$0")" && pwd); P=${1:-$D/../../bin/bin/pseint}
[ -x "$P" ] || { echo "caidas: no existe $P, compilar primero"; exit 1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; f=0
run() { "$P" --fortest --rawerrors --nouser --noinput "$T/a.psc" >"$T/out" 2>&1; r=$?; }
falla() { echo "caidas: FALLA $1 (codigo $r)"; f=1; }

for linea in 'Fin:Algoritmo' 'x:Proceso'; do
	printf '%s\n' "$linea" > "$T/a.psc"; run
	[ $r -lt 128 ] && grep -q 'Error' "$T/out" || falla "$linea"
done

printf 'Algoritmo a\n\tEscribir f(1);\nFinAlgoritmo\nFuncion r <- f(n)\n\tr <- f(n+1);\nFinFuncion\n' > "$T/a.psc"; run
[ $r -lt 128 ] && grep -q 'ExeError 335' "$T/out" || falla "recursion sin fin"

# una recursion con fin sigue dando el mismo resultado
printf 'Algoritmo a\n\tEscribir f(1000);\nFinAlgoritmo\nFuncion r <- f(n)\n\tSi n<=0 Entonces\n\t\tr <- 0;\n\tSiNo\n\t\tr <- 1+f(n-1);\n\tFinSi\nFinFuncion\n' > "$T/a.psc"; run
[ $r -eq 0 ] && [ "$(tail -n1 "$T/out")" = 1000 ] || falla "recursion de 1000 niveles"

[ $f -eq 0 ] && echo "caidas: ok"
exit $f
