#ifndef NOVA_AUTOSAVE_H
#define NOVA_AUTOSAVE_H
class mxMainWindow;
class wxAuiNotebook;
void NovaAutosave(wxAuiNotebook *notebook); ///< copia los algoritmos sin guardar
void NovaAutosaveClear(); ///< borra las copias de esta ejecucion (salida normal)
void NovaAutosaveRecover(mxMainWindow *window, bool already_recovered);
#endif
