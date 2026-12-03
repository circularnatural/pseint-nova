#!/bin/sh
set -e
D=$(dirname "$0"); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for src in "$D"/test_*.cpp; do
	g++ -std=c++17 -Wall -Wextra "$src" -o "$T/t"
	"$T/t"
done
