// Titulo de la Ayuda Rapida segun lo que muestra. Sin wx, para poder probarlo solo.
#ifndef NOVA_QUICKHELP_H
#define NOVA_QUICKHELP_H
#include <string>

enum NovaQhKind { NOVA_QH_EMPTY, NOVA_QH_NAME, NOVA_QH_ERROR, NOVA_QH_SYNTAX, NOVA_QH_EXERCISE };

inline std::wstring NovaQhTitle(NovaQhKind kind, const std::wstring &detail, bool english) {
	const std::wstring base = english ? L"Quick help" : L"Ayuda Rápida";
	std::wstring what;
	if (kind==NOVA_QH_NAME) what = detail;
	else if (kind==NOVA_QH_ERROR) what = L"Error " + detail;
	else if (kind==NOVA_QH_SYNTAX) what = english ? L"Syntax errors" : L"Errores de sintaxis";
	else if (kind==NOVA_QH_EXERCISE) what = english ? L"Exercise" : L"Ejercicio";
	return what.empty() ? base : base + L" — " + what;
}

// la pestania de abajo reemplaza al panel mientras esta cerrado
inline bool NovaQhTabShown(bool panel_shown, bool presentation) { return !panel_shown && !presentation; }

#endif
