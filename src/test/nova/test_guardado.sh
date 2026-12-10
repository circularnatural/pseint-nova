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
#include <sys/stat.h>
#include <unistd.h>
#include <wx/dir.h>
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
	f.Close();
	// atomico (D-049): reemplaza por renombre, sin dejar temporales, y respeta permisos y enlaces
	const wxString target = dir + "/b.psc", link = dir + "/enlace.psc";
	if (!NovaWriteFile(target, "viejo contenido", 15)) { fprintf(stderr, "guardado: no escribio b\n"); return 1; }
	chmod(target.utf8_str(), 0600);
	struct stat before; stat(target.utf8_str(), &before);
	if (symlink("b.psc", link.utf8_str())!=0) { fprintf(stderr, "guardado: no se pudo crear el enlace\n"); return 1; }
	if (!NovaWriteFile(link, "nuevo", 5)) { fprintf(stderr, "guardado: no escribio por el enlace\n"); return 1; }
	struct stat st;
	if (lstat(link.utf8_str(), &st)!=0 || !S_ISLNK(st.st_mode)) { fprintf(stderr, "guardado: el enlace dejo de ser enlace\n"); return 1; }
	if (stat(target.utf8_str(), &st)!=0 || st.st_ino==before.st_ino) { fprintf(stderr, "guardado: se escribio encima del archivo, no por renombre\n"); return 1; }
	if ((st.st_mode & 0777)!=0600) { fprintf(stderr, "guardado: cambiaron los permisos\n"); return 1; }
	wxFFile g(target, "r");
	if (g.Length()!=5) { fprintf(stderr, "guardado: contenido viejo tras reemplazar\n"); return 1; }
	g.Close();
	wxDir d(dir); wxString name; int n = 0;
	for (bool more = d.GetFirst(&name); more; more = d.GetNext(&name)) n++;
	if (n!=5) { /* t.cpp, t, a.psc, b.psc y el enlace */ fprintf(stderr, "guardado: quedaron temporales (%d archivos)\n", n); return 1; }
	puts("guardado: ok");
	return 0;
}
C
g++ -std=c++17 -Wall -I"$D/../../wxPSeInt" $(wx-config --version=3.2 --cxxflags base) "$T/t.cpp" -o "$T/t" $(wx-config --version=3.2 --libs base)
"$T/t" "$T"
