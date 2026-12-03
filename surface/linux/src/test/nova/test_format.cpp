// formatear algoritmo: solo cambia mayusculas de palabras clave
#include <cassert>
#include <cstdio>
#include "../../wxPSeInt/nova_format.h"

int main() {
	auto f = [](const wchar_t *s) { return NovaFormatLine(s); };
	assert(f(L"algoritmo suma") == L"Algoritmo suma");
	assert(f(L"FINALGORITMO") == L"FinAlgoritmo");
	assert(f(L"\tsi a>0 entonces // si no, nada") == L"\tSi a>0 Entonces // si no, nada");
	assert(f(L"escribir \"si el total es \", Total;") == L"Escribir \"si el total es \", Total;");
	assert(f(L"escribir 'para', x") == L"Escribir 'para', x");
	assert(f(L"PARA i<-1 HASTA n CON PASO 1 HACER") == L"Para i<-1 Hasta n Con Paso 1 Hacer");
	assert(f(L"según op hacer") == L"Según op Hacer");
	assert(f(L"DEFINIR y, o, para_todo como LÓGICO") == L"Definir y, o, para_todo Como Lógico");
	assert(f(L"finsi") == L"FinSi");
	assert(f(L"sino") == L"SiNo");
	puts("format: ok");
}
