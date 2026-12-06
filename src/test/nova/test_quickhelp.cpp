// titulo de la Ayuda Rapida: dice que esta mostrando, en el idioma elegido
#include <cassert>
#include <cstdio>
#include "../../wxPSeInt/nova_quickhelp.h"

int main() {
	assert(NovaQhTitle(NOVA_QH_EMPTY,L"",false)==L"Ayuda Rápida");
	assert(NovaQhTitle(NOVA_QH_EMPTY,L"",true)==L"Quick help");
	assert(NovaQhTitle(NOVA_QH_NAME,L"ASIGNAR",false)==L"Ayuda Rápida — ASIGNAR");
	assert(NovaQhTitle(NOVA_QH_NAME,L"mientras",true)==L"Quick help — mientras");
	assert(NovaQhTitle(NOVA_QH_ERROR,L"117",false)==L"Ayuda Rápida — Error 117");
	assert(NovaQhTitle(NOVA_QH_SYNTAX,L"",false)==L"Ayuda Rápida — Errores de sintaxis");
	assert(NovaQhTitle(NOVA_QH_SYNTAX,L"",true)==L"Quick help — Syntax errors");
	assert(NovaQhTitle(NOVA_QH_EXERCISE,L"",false)==L"Ayuda Rápida — Ejercicio");
	assert(NovaQhTitle(NOVA_QH_EXERCISE,L"",true)==L"Quick help — Exercise");
	// la pestania de abajo se ve cuando el panel esta cerrado, salvo en modo presentacion
	assert(NovaQhTabShown(false,false));
	assert(!NovaQhTabShown(true,false));
	assert(!NovaQhTabShown(false,true));
	puts("ayuda rapida: ok");
}
