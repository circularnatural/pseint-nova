#!/bin/sh
# El titulo guardado de una pestana modificada no arrastra su "*" al recuperarla (D-048).
set -e
D=$(cd "$(dirname "$0")" && pwd); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cat > "$T/t.cpp" <<'C'
#include <cstdio>
#include <wx/string.h>
#include "nova_autosave.h"
static int fails = 0;
static void check(const char *in, const char *want) {
	const wxString got = NovaAutosaveTitle(in);
	if (got != want) { fprintf(stderr, "autoguardado: '%s' dio '%s', se esperaba '%s'\n", in, (const char*)got.utf8_str(), want); fails++; }
}
int main() {
	check("<sin_titulo>*", "<sin_titulo>");
	check("<sin_titulo>**", "<sin_titulo>");
	check("notas.psc*", "notas.psc");
	check("notas.psc", "notas.psc");
	check("*", "recuperado");
	check("", "recuperado");
	if (fails) return 1;
	puts("autoguardado: ok");
	return 0;
}
C
g++ -std=c++17 -Wall -I"$D/../../wxPSeInt" $(wx-config --version=3.2 --cxxflags base) "$T/t.cpp" -o "$T/t" $(wx-config --version=3.2 --libs base)
"$T/t"
