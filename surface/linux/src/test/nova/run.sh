#!/bin/sh
set -e
D=$(cd "$(dirname "$0")" && pwd); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cd "$D/../.." # test_templates busca el interprete compilado
for src in "$D"/test_*.cpp; do
	g++ -std=c++17 -Wall -Wextra "$src" -o "$T/t"
	"$T/t"
done
for t in "$D"/test_*.sh; do
	sh "$t"
done
