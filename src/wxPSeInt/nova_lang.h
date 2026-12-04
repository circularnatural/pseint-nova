// Idioma de lo que agrega Nova y de los dialogos: espanol (por defecto) o ingles.
// Viaja en NOVA_LANG para que lo hereden el editor de diagramas y el de ejercicios.
#ifndef NOVA_LANG_H
#define NOVA_LANG_H
#include <wx/string.h>
#include <wx/utils.h>

inline bool NovaEnglish() {
	wxString v;
	return wxGetEnv("NOVA_LANG",&v) && v=="en";
}

inline wxString NovaT(const wxString &es, const wxString &en) { return NovaEnglish() ? en : es; }

#endif
