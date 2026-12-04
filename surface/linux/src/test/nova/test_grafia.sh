#!/bin/sh
# el analisis en vivo informa cada variable como se escribio la primera vez (Definir)
set -e
P=$(cd "$(dirname "$0")/../.." && pwd)/bin/bin/pseint
fin='<!{[END_OF_INPUT]}!>'
out=$(printf '%s\n' 'Algoritmo a' 'Definir Descuento Como Real' 'Leer descuento' 'FinAlgoritmo' "$fin" \
	'Algoritmo a' 'Definir DESCUENTO Como Real' 'Leer descuento' 'FinAlgoritmo' "$fin" | timeout 5 "$P" --forrealtimesyntax 2>/dev/null || true)
vars=$(printf '%s\n' "$out" | grep -ia '^descuento ' | cut -d' ' -f1 | tr '\n' ' ')
[ "$vars" = "Descuento DESCUENTO " ] || { echo "grafia: FALLA, informo: $vars"; exit 1; }
echo "grafia: ok"
