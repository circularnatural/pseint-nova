// Ayuda con los errores (menu Nova): tipeos en palabras clave y una sugerencia concreta por error.
// No usa wxWidgets para poder probarse solo (test/nova). Los textos van con escapes \u.
#ifndef NOVA_SUGGEST_H
#define NOVA_SUGGEST_H
#include <algorithm>
#include <set>
#include <string>
#include <vector>
#include "nova_format.h"

struct NovaTypo { int line; size_t pos; std::wstring wrong, right; }; // line desde 0

inline std::wstring NovaKey(const std::wstring &s) { // minusculas y sin tildes
	std::wstring r;
	for (wchar_t c : s) {
		c = NovaLower(c);
		r += c==0xE1?L'a' : c==0xE9?L'e' : c==0xED?L'i' : c==0xF3?L'o' : c==0xFA?L'u' : c;
	}
	return r;
}

// distancia de edicion donde dos letras cambiadas de lugar cuentan como un solo error
inline int NovaDistance(const std::wstring &a, const std::wstring &b) {
	std::vector<std::vector<int>> d(a.size()+1, std::vector<int>(b.size()+1,0));
	for (size_t i=0;i<=a.size();i++) d[i][0] = int(i);
	for (size_t j=0;j<=b.size();j++) d[0][j] = int(j);
	for (size_t i=1;i<=a.size();i++)
		for (size_t j=1;j<=b.size();j++) {
			d[i][j] = std::min({d[i-1][j]+1, d[i][j-1]+1, d[i-1][j-1]+(a[i-1]!=b[j-1])});
			if (i>1 && j>1 && a[i-1]==b[j-2] && a[i-2]==b[j-1]) d[i][j] = std::min(d[i][j], d[i-2][j-2]+1);
		}
	return d[a.size()][b.size()];
}

struct NovaWord { size_t pos; std::wstring text; };
// palabras de una linea, salteando cadenas y comentarios
inline std::vector<NovaWord> NovaWords(const std::wstring &s) {
	std::vector<NovaWord> words;
	for (size_t i=0;i<s.size();) {
		if (s[i]==L'/' && i+1<s.size() && s[i+1]==L'/') break;
		if (s[i]==L'"' || s[i]==L'\'') {
			for (++i; i<s.size() && s[i]!=L'"' && s[i]!=L'\''; ++i) {}
			++i; continue;
		}
		if (!NovaIsWord(s[i])) { ++i; continue; }
		size_t end = i;
		while (end<s.size() && NovaIsWord(s[end])) ++end;
		words.push_back({i, s.substr(i,end-i)});
		i = end;
	}
	return words;
}

inline std::vector<NovaTypo> NovaFindTypos(const std::wstring &code) {
	static const wchar_t *starts[] = { L"Algoritmo", L"FinAlgoritmo", L"Proceso", L"FinProceso", L"SubProceso",
		L"FinSubProceso", L"SubAlgoritmo", L"FinSubAlgoritmo", L"Funcion", L"FinFuncion", L"Entonces", L"SiNo",
		L"FinSi", L"Segun", L"FinSegun", L"Mientras", L"FinMientras", L"Repetir", L"Para", L"FinPara",
		L"Escribir", L"Imprimir", L"Mostrar", L"Leer", L"Definir", L"Dimension", L"Esperar", L"Limpiar", L"Borrar", L"Hasta" };
	static const wchar_t *ends[] = { L"Entonces", L"Hacer" };
	static const std::set<std::wstring> valid = { L"algoritmo", L"finalgoritmo", L"proceso", L"finproceso",
		L"subproceso", L"finsubproceso", L"subalgoritmo", L"finsubalgoritmo", L"funcion", L"finfuncion", L"fin",
		L"si", L"entonces", L"sino", L"finsi", L"segun", L"finsegun", L"mientras", L"finmientras", L"hacer",
		L"repetir", L"hasta", L"para", L"finpara", L"escribir", L"imprimir", L"mostrar", L"leer", L"definir",
		L"dimension", L"redimensionar", L"redimension", L"esperar", L"limpiar", L"borrar", L"caso", L"opcion",
		L"de", L"con", L"sin", L"entero", L"real", L"logico", L"caracter", L"texto", L"cadena", L"numero",
		L"numerico", L"verdadero", L"falso", L"pantalla", L"que" };

	std::vector<std::wstring> lines(1);
	for (wchar_t c : code) {
		if (c==L'\n') lines.emplace_back();
		else if (c!=L'\r') lines.back() += c;
	}

	// nombres propios del algoritmo: nunca son tipeos
	std::set<std::wstring> own;
	for (const std::wstring &line : lines) {
		const std::vector<NovaWord> w = NovaWords(line);
		if (w.empty()) continue;
		const std::wstring first = NovaKey(w[0].text);
		if (first==L"definir" || first==L"leer" || first==L"para" || first==L"dimension" || first==L"funcion" ||
		    first==L"subproceso" || first==L"subalgoritmo" || first==L"algoritmo" || first==L"proceso")
			for (size_t i=1;i<w.size();i++) own.insert(NovaKey(w[i].text));
		for (const NovaWord &word : w) { // lo que recibe una asignacion
			size_t p = word.pos+word.text.size();
			while (p<line.size() && (line[p]==L' ' || line[p]==L'\t')) p++;
			if (p<line.size() && (line[p]==L'[' || line[p]==L'(' || line[p]==L'=' || line[p]==0x2190 ||
			    line.compare(p,2,L"<-")==0 || line.compare(p,2,L":=")==0))
				own.insert(NovaKey(word.text));
		}
	}

	std::vector<NovaTypo> typos;
	for (size_t n=0;n<lines.size();n++) {
		const std::vector<NovaWord> w = NovaWords(lines[n]);
		auto check = [&](const NovaWord &word, const wchar_t *const *keys, size_t count) {
			const std::wstring k = NovaKey(word.text);
			if (k.size()<4 || valid.count(k) || own.count(k)) return;
			const wchar_t *best = nullptr; int best_d = 99;
			for (size_t i=0;i<count;i++) {
				const std::wstring key = NovaKey(keys[i]);
				const int d = NovaDistance(k,key);
				// dos errores solo en palabras largas; en las de 4 letras no se adivina
				const int max = key.size()>=8 && k[0]==key[0] ? 2 : key.size()>=5 ? 1 : 0;
				if (d<=max && d<best_d) { best = keys[i]; best_d = d; }
			}
			if (best) typos.push_back({int(n), word.pos, word.text, best});
		};
		if (w.empty()) continue;
		check(w.front(), starts, sizeof(starts)/sizeof(*starts));
		const std::wstring first = NovaKey(w.front().text);
		// "Entonces" y "Hacer" solo cierran lineas que arrancan con Si, Mientras, Para o Segun
		const bool opens = first==L"si" || NovaDistance(first,L"mientras")<=1 || first==L"para" || NovaDistance(first,L"segun")<=1;
		if (w.size()>1 && opens) check(w.back(), ends, 2);
	}
	return typos;
}

// que hacer ante los errores mas comunes; line es la linea marcada. Vacio si no hay nada util que agregar
inline std::wstring NovaHint(int num, const std::wstring &line) {
	std::wstring code = line.substr(0, line.find(L"//"));
	const size_t a = code.find_first_not_of(L" \t"), b = code.find_last_not_of(L" \t\r\n");
	code = a==std::wstring::npos ? L"" : code.substr(a, b-a+1);
	auto add = [&code](const wchar_t *end) { return code.empty() ? std::wstring() : L"\nPruebá: " + code + end; };
	switch (num) {
	case 2: return L"Ese SiNo no tiene un Si abierto. Revisá que arriba haya Si ... Entonces y que no lo hayas cerrado antes.";
	case 32: return L"Falta Entonces después de la condición." + add(L" Entonces");
	case 35: return L"Sobra un paréntesis o corchete de cierre: contalos de a pares.";
	case 36: return L"Falta cerrar un paréntesis o corchete: contalos de a pares.";
	case 37: return L"Falta la comilla que cierra el texto.";
	case 38: case 45: return L"Falta el punto y coma al final de la instrucción." + add(L";");
	case 71: case 97: case 102: return L"Falta Hacer al final de la línea." + add(L" Hacer");
	case 72: case 85: return L"Para guardar un valor en una variable se usa <-, por ejemplo: total <- 0";
	case 99: case 106: return L"Esa línea no se reconoce. Revisá que la primera palabra esté bien escrita.";
	case 107: return L"Hay un FinSegun sin un Segun abierto.";
	case 108: return L"Hay un FinPara sin un Para abierto.";
	case 109: return L"Hay un FinMientras sin un Mientras abierto.";
	case 110: return L"Hay un FinSi sin un Si abierto.";
	case 113: return L"Entre Entonces y SiNo (o FinSi) tiene que haber al menos una instrucción.";
	case 114: return L"Agregá FinPara donde termina lo que se repite.";
	case 115: return L"Agregá Hasta Que <condición> al final de lo que se repite.";
	case 116: return L"Agregá FinMientras donde termina lo que se repite.";
	case 117: return L"Agregá FinSi donde termina el Si.";
	case 118: return L"Agregá FinSegun después de la última opción.";
	case 119: return L"Falta cerrar el algoritmo: agregá FinAlgoritmo (o FinFuncion) al final.";
	case 324: return L"Falta Es o Como antes del tipo, por ejemplo: Definir edad Como Entero";
	}
	return L"";
}
#endif
