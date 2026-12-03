#include <cstdio>
#include <cstdlib>
#include "../../wxPSeInt/nova_suggest.h"

static int fails = 0;
static void typo(const wchar_t *code, const wchar_t *expected) {
	std::wstring got;
	for (const NovaTypo &t : NovaFindTypos(code)) got += t.wrong + L">" + t.right + L";";
	if (got!=expected) { fails++; printf("FALLA: %ls\n  esperado [%ls] obtenido [%ls]\n", code, expected, got.c_str()); }
}

int main() {
	typo(L"Si a>1 Entonse", L"Entonse>Entonces;");
	typo(L"Si a>1 Entocnes", L"Entocnes>Entonces;");
	typo(L"\tEscrbir \"hola\";\nFinAlgoritm", L"Escrbir>Escribir;FinAlgoritm>FinAlgoritmo;");
	typo(L"Mientra x<3 Haccer", L"Mientra>Mientras;Haccer>Hacer;");
	typo(L"Si x=1 Entonces\n SiNo\n FinS", L"FinS>FinSi;");
	typo(L"Pra i<-1 Hasta 3 Hacer", L"");          // muy corta: no se adivina
	// nada de esto es un tipeo
	typo(L"Algoritmo uno\n Definir pasa, entrada Como Entero\n pasa<-1\n entrada = 2\nFinAlgoritmo", L"");
	typo(L"Definir Hasto Como Real\nLeer Hasto\nHasto", L"");
	typo(L"Escribir \"Entonse\" // Mientra", L"");
	typo(L"Funcion r <- Pares(n)\nFinFuncion\nPares(3)", L"");
	typo(L"Escribir Entonse", L"");
	typo(L"si A Entonces\nsino\nfinsi\nfin si\nde otro modo:", L"");
	if (NovaHint(117, L"").empty() || NovaHint(9999, L"").size()) { fails++; puts("FALLA: sugerencias por numero"); }
	if (NovaHint(32, L"\tSi a>1  ").find(L"Si a>1 Entonces")==std::wstring::npos) { fails++; puts("FALLA: linea corregida"); }
	if (fails) return 1;
	puts("sugerencias: ok");
}
