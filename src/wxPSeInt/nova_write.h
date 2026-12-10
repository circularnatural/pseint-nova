// Escritura del algoritmo en disco, aparte de mxSource para poder probarla.
#ifndef NOVA_WRITE_H
#define NOVA_WRITE_H
#include <wx/ffile.h>
#include <wx/filefn.h>
#include <wx/filename.h>
#include <wx/log.h>
#include <wx/utils.h>
#ifdef __UNIX__
#include <sys/stat.h>
#include <unistd.h>
#endif

inline bool NovaWriteDirect(const wxString &fname, const char *data, size_t len) {
	wxFFile file(fname, "w");
	if (!file.IsOpened()) return false; // wx ya avisa; escribir igual disparaba un assert
	bool write_ok = file.Write(data, len);
	write_ok = file.Flush() && write_ok;
	return file.Close() && write_ok;
}

// D-049: se escribe un temporal al lado y se renombra encima; un corte o un disco lleno a mitad
// de camino deja el archivo anterior intacto. Un enlace se resuelve antes, para no reemplazarlo.
inline bool NovaWriteFile(const wxString &fname, const char *data, size_t len, int depth = 0) {
#ifdef __UNIX__
	struct stat st;
	if (lstat(fname.fn_str(), &st)==0 && S_ISLNK(st.st_mode)) {
		char buf[4096]; const ssize_t n = readlink(fname.fn_str(), buf, sizeof(buf)-1);
		if (n<=0 || depth>8) return NovaWriteDirect(fname, data, len);
		buf[n] = 0; wxFileName link(wxString(buf, wxConvFile));
		if (!link.IsAbsolute()) link.MakeAbsolute(wxFileName(fname).GetPath());
		return NovaWriteFile(link.GetFullPath(), data, len, depth+1);
	}
#endif
	if (wxFileName::DirExists(fname)) return NovaWriteDirect(fname, data, len); // falla como antes
	const wxString tmp = fname + wxString::Format(".nova-%lu.tmp", wxGetProcessId());
	bool tmp_ok;
	{ wxLogNull quiet; tmp_ok = NovaWriteDirect(tmp, data, len); } // si falla, el aviso lo da el intento directo
	if (!tmp_ok) {
		{ wxLogNull quiet; wxRemoveFile(tmp); }
		return NovaWriteDirect(fname, data, len); // carpeta sin permiso de escritura: como antes
	}
#ifdef __UNIX__
	if (stat(fname.fn_str(), &st)==0) chmod(tmp.fn_str(), st.st_mode & 07777);
#endif
	bool renamed;
	{ wxLogNull quiet; renamed = wxRenameFile(tmp, fname, true); }
	if (!renamed) { { wxLogNull quiet; wxRemoveFile(tmp); } return NovaWriteDirect(fname, data, len); }
	return true;
}
#endif
