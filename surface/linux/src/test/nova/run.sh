#!/bin/sh
set -e
D=$(dirname "$0"); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
g++ -std=c++17 -Wall -Wextra "$D/test_update.cpp" -o "$T/t"
"$T/t"
