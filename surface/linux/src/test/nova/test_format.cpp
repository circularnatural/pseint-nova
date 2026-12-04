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
	// los nombres del usuario quedan como los escribio, aunque se parezcan a palabras clave
	auto g = [](const std::wstring &code) {
		const auto names = NovaNames(code);
		std::wstring out, line;
		for (wchar_t c : code+L"\n") {
			if (c!=L'\n') { line+=c; continue; }
			out += NovaFormatLine(line,names)+L"\n"; line.clear();
		}
		out.pop_back();
		return out;
	};
	assert(g(L"definir numero, texto como texto\nleer numero\nvalor <- numero; paso<-1\nescribir valor, texto, paso")
	    == L"Definir numero, texto Como Texto\nLeer numero\nvalor <- numero; paso<-1\nEscribir valor, texto, paso");
	assert(g(L"dimension cadena[3]\ncadena[1] <- 2\npara cada copia de cadena\nescribir copia")
	    == L"Dimension cadena[3]\ncadena[1] <- 2\nPara Cada copia De cadena\nEscribir copia");
	assert(g(L"funcion real <- doble(valor por referencia)\nreal = valor*2\nfinfuncion")
	    == L"Funcion real <- doble(valor Por Referencia)\nreal = valor*2\nFinFuncion");
	// la palabra clave se sigue corrigiendo donde no puede ser un nombre
	assert(g(L"leer paso\npara i<-1 hasta 9 con paso paso hacer") == L"Leer paso\nPara i<-1 Hasta 9 Con Paso paso Hacer");
	assert(g(L"si x = 1 entonces valor <- 2 // leer si\nescribir \"leer escribir\", valor")
	    == L"Si x = 1 Entonces valor <- 2 // leer si\nEscribir \"leer escribir\", valor");
	puts("format: ok");
}
