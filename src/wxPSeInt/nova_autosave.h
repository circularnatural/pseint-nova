#ifndef NOVA_AUTOSAVE_H
#define NOVA_AUTOSAVE_H
#include <wx/string.h>
class mxMainWindow;
class wxAuiNotebook;
void NovaAutosave(wxAuiNotebook *notebook); ///< copia los algoritmos sin guardar
void NovaAutosaveClear(); ///< borra las copias de esta ejecucion (salida normal)
void NovaAutosaveRecover(mxMainWindow *window, bool already_recovered);
/// titulo de la pestana sin el "*" de modificado (al recuperar, el editor lo vuelve a poner)
inline wxString NovaAutosaveTitle(wxString title) {
	while (!title.IsEmpty() && title.Last()=='*') title.RemoveLast();
	return title.IsEmpty() ? wxString("recuperado") : title;
}
#endif
