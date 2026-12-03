// Pruebas de la logica del actualizador. Correr: sh test/nova/run.sh
#include <cassert>
#include <cstdio>
#include <fstream>
#include <sstream>
#include "../../wxPSeInt/nova_update_core.h"
namespace fs = std::filesystem;
using namespace nova;

static void put(const fs::path &p, const std::string &s) { fs::create_directories(p.parent_path()); std::ofstream(p) << s; }
static std::string get(const fs::path &p) { std::ifstream f(p); std::stringstream s; s << f.rdbuf(); return s.str(); }

int main() {
	// version: solo digitos y puntos, porque termina en rutas y URLs
	assert(CleanVersion("v0.8.1")=="0.8.1");
	assert(CleanVersion("1.0")=="1.0");
	assert(CleanVersion("v1.0/../../x").empty());
	assert(CleanVersion("").empty());
	assert(CleanVersion("v..").empty());
	assert(IsNewer("0.8.1","0.8.0"));
	assert(IsNewer("0.10.0","0.9.9"));
	assert(IsNewer("1.0","0.9.9"));
	assert(!IsNewer("0.8.0","0.8.0"));
	assert(!IsNewer("0.7.9","0.8.0"));
	assert(!IsNewer("","0.8.0"));

	std::string j = "{\"url\":\"x\",\"tag_name\": \"v0.9.0\",\"body\":\"## Cambios\\r\\n- uno \\\"dos\\\" \\u00f3 \\ud83c\\udf20 \\\\ fin\",\"x\":1}";
	assert(JsonString(j,"tag_name")=="v0.9.0");
	assert(JsonString(j,"body")=="## Cambios\n- uno \"dos\" \xc3\xb3 \xf0\x9f\x8c\xa0 \\ fin");
	assert(JsonString(j,"nada").empty());
	assert(JsonString("{\"body\":null,\"o\":\"p\"}","body").empty());
	assert(JsonString("{\"body\":\"sin cerrar","body").empty());
	assert(Changes("intro\n## Cambios\n- a\n")=="- a\n");
	assert(Changes("- sin titulo")=="- sin titulo");

	// sin API (limite de consultas): la version sale de la pagina releases/latest
	assert(PageVersion("<a href=\"/x/releases/tag/*name\"><meta property=\"og:url\" content=\"/o/r/releases/tag/v0.9.1\" />")=="0.9.1");
	assert(PageVersion("<meta property=\"og:url\" content=\"/o/r/releases\" />").empty());
	assert(PageVersion("").empty());

	// las notas se muestran en una caja de texto: sin marcas de markdown
	assert(PlainText("- **Idioma:** Nova > `A-` ver [la guia](https://x/y.md).\n")=="- Idioma: Nova > A- ver la guia.\n");
	assert(PlainText("[sin enlace] y 2*3")=="[sin enlace] y 2*3");

	const std::string h(64,'a');
	assert(FindSha256(h+"  PSeInt.tar.gz\n")==h);
	assert(FindSha256("SHA256 hash of f:\r\n"+std::string(64,'A')+"\r\nCertUtil: ok\r\n")==h);
	assert(FindSha256("aa aa\n").empty());
	assert(FindSha256("").empty());

	// reemplazo: pisa lo nuevo, conserva lo del usuario, y deshace todo si algo falla
	fs::path t = fs::temp_directory_path()/"nova-test-update";
	fs::remove_all(t);
	put(t/"app/bin/prog","viejo"); put(t/"app/mio.psc","mio");
	put(t/"new/bin/prog","nuevo"); put(t/"new/help/a.html","ayuda");
	assert(SwapIn(t/"new", t/"app").empty());
	assert(get(t/"app/bin/prog")=="nuevo");
	assert(get(t/"app/help/a.html")=="ayuda");
	assert(get(t/"app/mio.psc")=="mio");
	assert(get(t/"app/bin/prog.nova-old")=="viejo");
	CleanOld(t/"app");
	assert(!fs::exists(t/"app/bin/prog.nova-old"));
	assert(get(t/"app/bin/prog")=="nuevo");

	fs::remove_all(t);
	put(t/"app/a","viejo-a"); put(t/"app/z","no soy carpeta");
	put(t/"new/a","nuevo-a"); put(t/"new/c","nuevo-c"); put(t/"new/z/b","imposible");
	assert(!SwapIn(t/"new", t/"app").empty());
	assert(get(t/"app/a")=="viejo-a");
	assert(!fs::exists(t/"app/c"));
	assert(get(t/"app/z")=="no soy carpeta");
	fs::remove_all(t);
	puts("actualizador: todo ok");
}
