// coloreo del pseudocodigo de la Ayuda Rapida (D-051): mismos roles que el editor
#include <cassert>
#include <cstdio>
#include <string>
#include "../../wxPSeInt/nova_highlight.h"

static bool has(const std::string &s, const std::string &part) { return s.find(part)!=std::string::npos; }
static int count(const std::string &s, const std::string &part) {
	int n = 0; for (size_t p = s.find(part); p!=std::string::npos; p = s.find(part,p+1)) n++; return n;
}

int main() {
	const NovaPalette pal = NovaBuiltinPalette(false,false);
	const std::string kw = "algoritmo finalgoritmo escribir leer si entonces sino finsi para hasta hacer finpara";
	const std::string fn = "raiz abs";
	const std::string kwc = std::string("<font color=\"") + pal.keyword + "\">";
	const std::string stc = std::string("<font color=\"") + pal.string + "\">";
	const std::string nuc = std::string("<font color=\"") + pal.number + "\">";
	const std::string coc = std::string("<font color=\"") + pal.comment + "\">";

	std::string h = NovaHighlight("Escribir \"Hola, Si\"", pal, kw, fn);
	assert(has(h, kwc+"<b>Escribir</b></font>"));        // palabra clave en negrita, como el editor
	assert(has(h, stc+"&quot;Hola, Si&quot;</font>") || has(h, stc+"\"Hola, Si\"</font>"));
	assert(count(h, kwc)==1);                             // "Si" dentro de la cadena no se colorea

	h = NovaHighlight("x <- 3.5 // Si no", pal, kw, fn);
	assert(has(h, kwc+"&lt;-</font>"));                   // operador escapado
	assert(has(h, nuc+"3.5</font>"));
	assert(has(h, coc+"<i>// Si no</i></font>"));         // comentario en cursiva, sin colorear adentro
	assert(count(h, "<b>")==0);

	h = NovaHighlight("y \xE2\x86\x90 raiz(x) & 'a<b'", pal, kw, fn);
	assert(has(h, kwc+"\xE2\x86\x90</font>"));            // flecha unicode
	assert(has(h, kwc+"raiz</font>"));                    // funcion: color de palabra clave, sin negrita
	assert(has(h, "&amp;"));
	assert(has(h, stc+"'a&lt;b'</font>"));

	h = NovaHighlight("SI x Entonces\n\tFinSi", pal, kw, fn);
	assert(has(h, "<b>SI</b>") && has(h, "<b>Entonces</b>") && has(h, "<b>FinSi</b>")); // sin importar mayusculas
	assert(has(h, "    ") && !has(h, "\t"));            // tabulador a cuatro espacios
	assert(has(h, "suma")==false);

	h = NovaHighlight("variable2 sino_x", pal, kw, fn);
	assert(count(h, kwc)==0);                             // palabras enteras, no prefijos
	puts("highlight: ok");
	return 0;
}
