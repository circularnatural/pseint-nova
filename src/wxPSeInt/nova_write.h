// Escritura del algoritmo en disco, aparte de mxSource para poder probarla.
#ifndef NOVA_WRITE_H
#define NOVA_WRITE_H
#include <wx/ffile.h>

inline bool NovaWriteFile(const wxString &fname, const char *data, size_t len) {
	wxFFile file(fname, "w");
	if (!file.IsOpened()) return false; // wx ya avisa; escribir igual disparaba un assert
	bool write_ok = file.Write(data, len);
	file.Flush(); file.Close();
	return write_ok;
}
#endif
