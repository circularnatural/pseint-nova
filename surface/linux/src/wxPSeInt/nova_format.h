// Formatear algoritmo (menu Nova): mayusculas uniformes en las palabras clave.
// El pseudocodigo no distingue mayusculas, asi que esto nunca cambia lo que hace.
// No usa wxWidgets para poder probarse solo (test/nova).
#ifndef NOVA_FORMAT_H
#define NOVA_FORMAT_H
#include <string>

inline wchar_t NovaLower(wchar_t c) {
	if ((c>=L'A' && c<=L'Z') || (c>=0xC0 && c<=0xDE && c!=0xD7)) return c+32;
	return c;
}
inline wchar_t NovaUpper(wchar_t c) {
	if ((c>=L'a' && c<=L'z') || (c>=0xE0 && c<=0xFE && c!=0xF7)) return c-32;
	return c;
}
inline bool NovaIsWord(wchar_t c) {
	c = NovaLower(c);
	return (c>=L'a' && c<=L'z') || (c>=L'0' && c<=L'9') || c==L'_' || (c>=0xE0 && c<=0xFE && c!=0xF7);
}

// devuelve la linea con las palabras clave escritas como en la ayuda; strings y comentarios quedan igual
inline std::wstring NovaFormatLine(std::wstring s) {
	// "Y", "O" y "No" quedan afuera a proposito: suelen ser nombres de variables
	static const wchar_t *keys[] = {
		L"Algoritmo", L"FinAlgoritmo", L"Proceso", L"FinProceso", L"SubProceso", L"FinSubProceso",
		L"SubAlgoritmo", L"FinSubAlgoritmo", L"Funcion", L"FinFuncion", L"Fin",
		L"Si", L"Entonces", L"SiNo", L"FinSi", L"Segun", L"FinSegun", L"De", L"Otro", L"Modo", L"Caso", L"Opcion",
		L"Mientras", L"FinMientras", L"Hacer", L"Repetir", L"Hasta", L"Que",
		L"Para", L"FinPara", L"Con", L"Paso", L"Desde", L"Cada",
		L"Escribir", L"Imprimir", L"Mostrar", L"Leer", L"Sin", L"Saltar", L"Bajar",
		L"Definir", L"Como", L"Entero", L"Real", L"Numerico", L"Numero", L"Logico", L"Caracter", L"Texto", L"Cadena",
		L"Dimension", L"Redimensionar", L"Por", L"Referencia", L"Valor", L"Copia",
		L"Esperar", L"Tecla", L"Segundos", L"Milisegundos", L"Limpiar", L"Borrar", L"Pantalla",
		L"Verdadero", L"Falso" };
	const size_t n = s.size();
	for (size_t i=0;i<n;) {
		const wchar_t c = s[i];
		if (c==L'/' && i+1<n && s[i+1]==L'/') break;
		if (c==L'"' || c==L'\'') {
			for (++i; i<n && s[i]!=L'"' && s[i]!=L'\''; ++i) {}
			++i; continue;
		}
		if (!NovaIsWord(c)) { ++i; continue; }
		size_t end = i;
		while (end<n && NovaIsWord(s[end])) ++end;
		for (const wchar_t *key : keys) {
			size_t k = 0;
			for (; i+k<end && key[k]; ++k) {
				wchar_t a = NovaLower(s[i+k]);
				a = a==0xE1?L'a' : a==0xE9?L'e' : a==0xED?L'i' : a==0xF3?L'o' : a==0xFA?L'u' : a;
				if (a!=NovaLower(key[k])) break;
			}
			if (i+k!=end || key[k]) continue;
			for (k=0; key[k]; ++k) // se respetan los acentos que haya escrito el usuario
				s[i+k] = NovaUpper(key[k])==key[k] ? NovaUpper(s[i+k]) : NovaLower(s[i+k]);
			break;
		}
		i = end;
	}
	return s;
}
#endif
