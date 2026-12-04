// Formatear algoritmo (menu Nova): mayusculas uniformes en las palabras clave.
// El pseudocodigo no distingue mayusculas, asi que esto nunca cambia lo que hace.
// No usa wxWidgets para poder probarse solo (test/nova).
#ifndef NOVA_FORMAT_H
#define NOVA_FORMAT_H
#include <set>
#include <string>
#include <vector>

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

inline std::wstring NovaLowerWord(std::wstring s) {
	for (wchar_t &c : s) c = NovaLower(c);
	return s;
}

// nombres que puso el usuario (en minusculas): declarados, leidos, asignados y de cabeceras
inline std::set<std::wstring> NovaNames(const std::wstring &code) {
	std::set<std::wstring> names;
	std::vector<std::wstring> t; // palabras y signos de la instruccion en curso
	auto is = [&t](size_t i, const wchar_t *s) { return i<t.size() && NovaLowerWord(t[i])==s; };
	auto add = [&](size_t i) { if (i<t.size() && NovaIsWord(t[i][0])) names.insert(NovaLowerWord(t[i])); };
	auto before = [&](size_t i) { // posicion de lo que recibe la asignacion, saltando los indices
		for (int depth=0; i-->0;) {
			if (t[i]==L"]" || t[i]==L")") depth++;
			else if (t[i]==L"[" || t[i]==L"(") depth--;
			else if (!depth) return i;
		}
		return t.size();
	};
	auto flush = [&]() {
		for (size_t i=1;i<t.size();i++)
			if (t[i]==L"<-" || t[i]==L":=" || t[i]==L"←" || (t[i]==L"=" && before(i)==0)) add(before(i));
		if (is(0,L"definir") || is(0,L"leer") || is(0,L"dimension") || is(0,L"redimensionar")) {
			for (size_t i=1;i<t.size() && !is(i,L"como");i++) add(i);
		} else if (is(0,L"para")) {
			if (is(1,L"cada")) { add(2); add(4); } else add(1);
		} else if (is(0,L"algoritmo") || is(0,L"proceso") || is(0,L"funcion") || is(0,L"subproceso") || is(0,L"subalgoritmo")) {
			for (size_t i=1;i<t.size();i++)
				if (is(i,L"como") || (is(i,L"por") && (is(i+1,L"referencia") || is(i+1,L"valor") || is(i+1,L"copia")))) i++;
				else add(i);
		}
		t.clear();
	};
	const size_t n = code.size();
	for (size_t i=0;i<n;) {
		const wchar_t c = code[i];
		if (c==L'\n' || c==L';') { flush(); i++; }
		else if (c==L'/' && i+1<n && code[i+1]==L'/') { while (i<n && code[i]!=L'\n') i++; }
		else if (c==L'"' || c==L'\'') {
			for (++i; i<n && code[i]!=L'\n' && code[i]!=L'"' && code[i]!=L'\''; ++i) {}
			if (i<n && code[i]!=L'\n') i++;
		} else if (NovaIsWord(c)) {
			const size_t from = i;
			while (i<n && NovaIsWord(code[i])) i++;
			t.push_back(code.substr(from,i-from));
		} else if (c==L' ' || c==L'\t' || c==L'\r') i++;
		else {
			const std::wstring two = code.substr(i,2);
			const size_t len = two==L"<-" || two==L":=" || two==L"<=" || two==L">=" ? 2 : 1;
			t.push_back(code.substr(i,len));
			i += len;
		}
	}
	flush();
	return names;
}

// devuelve la linea con las palabras clave escritas como en la ayuda; strings, comentarios y
// los nombres del usuario (names, ver NovaNames) quedan igual
inline std::wstring NovaFormatLine(std::wstring s, const std::set<std::wstring> &names = {}) {
	std::wstring prev; // palabra anterior: despues de Como, Con o Por va una palabra clave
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
		const std::wstring word = NovaLowerWord(s.substr(i,end-i));
		const bool own = names.count(word) && prev!=L"como" && prev!=L"con" && prev!=L"por";
		prev = word;
		if (own) { i = end; continue; }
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
