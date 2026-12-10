// Coloreo del pseudocodigo de la Ayuda Rapida (D-051) con los mismos roles y la misma paleta
// que el editor: palabras clave en negrita, funciones y operadores con su color, cadenas, numeros
// y comentarios. Devuelve HTML para wxHtmlWindow (solo <font>, <b>, <i>). Sin wxWidgets. UTF-8.
#ifndef NOVA_HIGHLIGHT_H
#define NOVA_HIGHLIGHT_H
#include <cctype>
#include <cstring>
#include <set>
#include <sstream>
#include <string>
#include "nova_palette.h"

inline std::string NovaHtmlEscape(const std::string &text) {
	std::string out;
	for (char c : text) {
		if (c=='<') out += "&lt;";
		else if (c=='>') out += "&gt;";
		else if (c=='&') out += "&amp;";
		else if (c=='\t') out += "    ";
		else out += c;
	}
	return out;
}

inline std::string NovaLower(std::string s) {
	for (char &c : s) c = std::tolower((unsigned char)c);
	return s;
}

inline std::set<std::string> NovaWordSet(const std::string &list) {
	std::set<std::string> words; std::istringstream in(list); std::string w;
	while (in>>w) words.insert(NovaLower(w));
	return words;
}

// keywords y functions: listas separadas por espacios, como las del perfil del lenguaje
inline std::string NovaHighlight(const std::string &code, const NovaPalette &pal, const std::string &keywords, const std::string &functions) {
	const std::set<std::string> kw = NovaWordSet(keywords), fn = NovaWordSet(functions);
	auto paint = [](const char *color, const std::string &html) { return std::string("<font color=\"") + color + "\">" + html + "</font>"; };
	auto is_word = [](unsigned char c) { return std::isalnum(c) || c=='_' || c>=0x80; };
	std::string out;
	size_t i = 0, n = code.size();
	while (i<n) {
		const unsigned char c = code[i];
		if (c=='/' && i+1<n && code[i+1]=='/') { // comentario hasta el fin de linea
			size_t e = code.find('\n', i); if (e==std::string::npos) e = n;
			out += paint(pal.comment, "<i>"+NovaHtmlEscape(code.substr(i,e-i))+"</i>"); i = e;
		} else if (c=='"' || c=='\'') { // cadena (sin cerrar: hasta el fin de linea)
			size_t e = i+1;
			while (e<n && code[e]!=char(c) && code[e]!='\n') e++;
			if (e<n && code[e]==char(c)) e++;
			out += paint(pal.string, NovaHtmlEscape(code.substr(i,e-i))); i = e;
		} else if (std::isdigit(c)) {
			size_t e = i;
			while (e<n && (std::isdigit((unsigned char)code[e]) || code[e]=='.')) e++;
			out += paint(pal.number, code.substr(i,e-i)); i = e;
		} else if (c==0xE2 && i+2<n && (unsigned char)code[i+1]>=0x86 && (unsigned char)code[i+1]<=0x89) { // flechas y comparadores unicode
			out += paint(pal.keyword, code.substr(i,3)); i += 3;
		} else if (is_word(c)) {
			size_t e = i;
			while (e<n && is_word((unsigned char)code[e]) && !((unsigned char)code[e]==0xE2)) e++;
			const std::string word = code.substr(i,e-i), low = NovaLower(word);
			if (kw.count(low)) out += paint(pal.keyword, "<b>"+word+"</b>");
			else if (fn.count(low)) out += paint(pal.keyword, word);
			else out += paint(pal.fore, word);
			i = e;
		} else if (std::strchr("+-*/^%=<>()[],;:&|~", c) && c) {
			size_t e = i+1;
			if (c=='<' && e<n && (code[e]=='-' || code[e]=='=' || code[e]=='>')) e++;
			else if ((c=='>' || c=='=') && e<n && code[e]=='=') e++;
			out += paint(pal.keyword, NovaHtmlEscape(code.substr(i,e-i))); i = e;
		} else {
			out += NovaHtmlEscape(std::string(1,char(c))); i++;
		}
	}
	return out;
}
#endif
