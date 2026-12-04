#!/bin/sh
# Guardar donde no se puede abrir el archivo devuelve falso, sin assert de wx.
set -e
D=$(cd "$(dirname "$0")" && pwd); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cat > "$T/t.cpp" <<'C'
#include <wx/init.h>
#include <wx/log.h>
#include <wx/debug.h>
#include <cstdio>
#include <cstdlib>
#include "nova_write.h"
static void on_assert(const wxString&, int, const wxString&, const wxString &cond, const wxString&) {
	fprintf(stderr, "guardado: assert de wx: %s\n", (const char*)cond.utf8_str()); exit(1);
}
int main(int, char **argv) {
	wxInitializer init; wxLogNull quiet; wxSetAssertHandler(on_assert);
	const wxString dir = argv[1];
	if (NovaWriteFile(dir, "x", 1)) { fprintf(stderr, "guardado: un directorio dio bien\n"); return 1; }
	if (!NovaWriteFile(dir + "/a.psc", "hola", 4)) { fprintf(stderr, "guardado: no escribio\n"); return 1; }
	wxFFile f(dir + "/a.psc", "r");
	if (f.Length() != 4) { fprintf(stderr, "guardado: contenido incompleto\n"); return 1; }
	puts("guardado: ok");
	return 0;
}
C
g++ -std=c++17 -Wall -I"$D/../../wxPSeInt" $(wx-config --version=3.2 --cxxflags base) "$T/t.cpp" -o "$T/t" $(wx-config --version=3.2 --libs base)
"$T/t" "$T"
