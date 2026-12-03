#!/bin/sh
# Compara la salida del interprete con cada .out. Sale con 1 ante cualquier diferencia.
# Uso: sh runall.sh [ruta_a_pseint]
cd "$(dirname "$0")" || exit 1
P=${1:-../../bin/bin/pseint}
[ -x "$P" ] || { echo "no existe $P: compilar primero con ./build.sh"; exit 1; }
n=0; f=0
for a in *.psc; do
	t=${a%.psc}
	[ -f "$t.out" ] || continue
	n=$((n+1)); args=$(cat "$t.arg" 2>/dev/null)
	# $args va sin comillas a proposito: son varias opciones
	if ! "$P" --fortest --rawerrors --nouser --noinput $args "$a" | cmp -s - "$t.out"; then f=$((f+1)); echo "FALLA $t"; fi
done
echo "$n casos, $f fallas"
[ "$n" -gt 0 ] && [ "$f" -eq 0 ]
