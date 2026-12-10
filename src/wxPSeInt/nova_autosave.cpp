// Autoguardado (menu Nova): cada tanto se copian los algoritmos sin guardar a
// <temporales>/autoguardado/<pid>/. Al salir bien se borra; si queda una carpeta de un proceso
// que ya no existe, al iniciar se ofrece recuperarla. Nunca toca los archivos del usuario.
#include <vector>
#include <wx/dir.h>
#include <wx/ffile.h>
#include <wx/filename.h>
#include <wx/log.h>
#include <wx/menu.h>
#include <wx/process.h>
#include <wx/textfile.h>
#include <wx/utils.h>
#include <wx/aui/auibook.h>
#include "nova_ask.h"
#include "nova_autosave.h"
#include "ConfigManager.h"
#include "error_recovery.h"
#include "mxMainWindow.h"
#include "mxSource.h"
#include "mxUtils.h"
#include "string_conversions.h"

static wxString NovaAutosaveRoot() { return DIR_PLUS_FILE(config->temp_dir,"autoguardado"); }
static wxString NovaAutosaveDir() {
	return DIR_PLUS_FILE(NovaAutosaveRoot(), wxString::Format("%lu",wxGetProcessId()));
}

static bool NovaAlive(long pid) {
#ifdef __linux__
	wxFFile comm;
	wxLogNull quiet;
	const wxString path = wxString::Format("/proc/%ld/comm",pid);
	if (!wxFileName::FileExists(path) || !comm.Open(path,"r")) return false;
	char name[32] = {0};
	comm.Read(name, sizeof(name)-1); // los de /proc informan tamano 0
	return wxString(name).StartsWith("wxPSeInt"); // el pid pudo reusarlo otro programa
#else
	return wxProcess::Exists(pid);
#endif
}

void NovaAutosave(wxAuiNotebook *notebook) {
	if (!notebook) return;
	const wxString dir = NovaAutosaveDir();
	int n = 0;
	for (size_t i=0;i<notebook->GetPageCount();i++) {
		mxSource *source = (mxSource*)notebook->GetPage(i);
		if (!source->GetModify() || source->IsExample()) continue;
		if (!wxFileName::DirExists(dir) && !wxFileName::Mkdir(dir,0700,wxPATH_MKDIR_FULL)) return;
		const wxString base = DIR_PLUS_FILE(dir, wxString::Format("%d",n));
		// primero a un temporal: un corte a mitad de camino no arruina la copia anterior
		if (!source->WriteCopy(base+".tmp") || !wxRenameFile(base+".tmp", base+".psc", true)) continue;
		wxFFile meta(base+".txt","w");
		meta.Write(notebook->GetPageText(i)+"\n", wxConvUTF8);
		n++;
	}
	for (;;n++) { // copias de algoritmos que ya se guardaron o cerraron
		const wxString base = DIR_PLUS_FILE(dir, wxString::Format("%d",n));
		if (!wxFileName::FileExists(base+".psc")) break;
		wxRemoveFile(base+".psc");
		wxRemoveFile(base+".txt");
	}
}

void NovaAutosaveClear() {
	const wxString dir = NovaAutosaveDir();
	if (wxFileName::DirExists(dir)) wxFileName::Rmdir(dir, wxPATH_RMDIR_RECURSIVE);
}

void NovaAutosaveRecover(mxMainWindow *window, bool already_recovered) {
	std::vector<wxString> dead;
	{
		wxDir root;
		if (!wxFileName::DirExists(NovaAutosaveRoot()) || !root.Open(NovaAutosaveRoot())) return;
		wxString name;
		for (bool more=root.GetFirst(&name,"",wxDIR_DIRS); more; more=root.GetNext(&name)) {
			long pid;
			if (name.ToLong(&pid) && pid!=long(wxGetProcessId()) && !NovaAlive(pid))
				dead.push_back(DIR_PLUS_FILE(NovaAutosaveRoot(),name));
		}
	}
	std::vector<wxString> copies;
	for (const wxString &dir : dead)
		for (int n=0;;n++) {
			const wxString base = DIR_PLUS_FILE(dir, wxString::Format("%d",n));
			if (!wxFileName::FileExists(base+".psc")) break;
			copies.push_back(base);
		}
	if (!copies.empty() && !already_recovered) {
		const int answer = NovaAsk(wxString::Format(NovaT(wxString::FromUTF8(
			"La vez anterior PSeInt Nova no se cerr\xc3\xb3 bien y quedaron %d algoritmo(s) sin guardar,"
			" copiados autom\xc3\xa1ticamente."),
			"PSeInt Nova did not close properly last time and %d unsaved algorithm(s) were left, copied automatically."), int(copies.size())), NovaT("PSeInt Nova - Autoguardado","PSeInt Nova - Autosave"), wxYES_NO|wxCANCEL|wxICON_QUESTION, window,
			NovaT("Recuperar","Recover"), NovaT("Descartar","Discard"), NovaT(wxString::FromUTF8("M\xc3\xa1s tarde"),"Later"));
		if (answer==wxCANCEL) return;
		if (answer==wxYES)
			for (const wxString &base : copies) {
				wxString title;
				wxTextFile meta(base+".txt");
				if (meta.Exists() && meta.Open(wxConvUTF8) && meta.GetLineCount()) title = meta.GetFirstLine();
				title = NovaAutosaveTitle(title);
				mxSource *source = window->NewProgram(title);
				source->LoadFile(base+".psc");
				source->sin_titulo = true;
				source->SetModified(true);
				source->Analyze();
			}
	}
	// lo recuperado se copia ya a la carpeta de esta ejecucion: si no, hasta el proximo ciclo solo estaria en memoria
	if (!copies.empty()) NovaAutosave(window->GetNotebook());
	// si ya actuo la recuperacion por fallo, estas copias estarian repetidas
	for (const wxString &dir : dead) wxFileName::Rmdir(dir, wxPATH_RMDIR_RECURSIVE);
}
