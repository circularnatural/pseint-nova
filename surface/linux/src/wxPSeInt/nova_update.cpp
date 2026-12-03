// Actualizador de PSeInt Nova: consulta el ultimo release del repo, muestra los cambios, descarga el
// paquete de esta plataforma, verifica su SHA-256 y reemplaza los archivos. Usa curl (o wget), tar y
// sha256sum/certutil del sistema; los comandos corren dentro de una carpeta propia con nombres fijos.
#include "nova_lang.h"
#include "nova_ask.h"
#include <wx/wx.h>
#include <wx/process.h>
#include <wx/busyinfo.h>
#include <wx/ffile.h>
#include <wx/filename.h>
#include "nova_update.h"
#include "nova_update_core.h"
#include "nova_version.h"
#include "ConfigManager.h"
#include "mxMainWindow.h"
#include "ui_scale.h"

#define U8(s) wxString::FromUTF8(s)

namespace {

#if defined(__WXMSW__) && defined(__aarch64__)
const char *const PLATFORM = "windows-arm64", *const EXT = ".zip", *const PROGRAM = "wxPSeInt.exe";
#elif defined(__WXMSW__)
const char *const PLATFORM = "windows-x64", *const EXT = ".zip", *const PROGRAM = "wxPSeInt.exe";
#else
const char *const PLATFORM = "linux-x86_64", *const EXT = ".tar.gz", *const PROGRAM = "bin/wxPSeInt";
#endif

const wxString RELEASES = "https://github.com/circularnatural/pseint-nova/releases";
const wxString STAGE = ".nova-update";

// las variables permiten probar contra una copia local
wxString Setting(const char *var, const wxString &def) { wxString v; return wxGetEnv(var,&v) && !v.IsEmpty() ? v : def; }

std::filesystem::path Path(const wxString &s) {
#ifdef __WXMSW__
	return std::filesystem::path(s.ToStdWstring());
#else
	return std::filesystem::path(std::string(s.utf8_str()));
#endif
}

wxString SystemTool(const wxString &name) {
#ifdef __WXMSW__
	return wxGetOSDirectory() + "\\System32\\" + name + ".exe";
#else
	return name;
#endif
}

wxString DownloadCommand(bool wget, const wxString &url, const wxString &file, int seconds) {
	if (wget) return wxString::Format("wget -q -U PSeInt-Nova --timeout=%d -O %s %s", seconds, file, url);
	return wxString::Format("%s -fsSL -A PSeInt-Nova --connect-timeout 15 --max-time %d -o %s %s",
	                        SystemTool("curl"), seconds, file, url);
}

long RunIn(const wxString &dir, const wxString &command, int flags, wxProcess *process = nullptr) {
	wxExecuteEnv env; env.cwd = dir;
	wxLogNull quiet;
	return wxExecute(command, flags, process, &env);
}

bool Download(const wxString &dir, const wxString &url, const wxString &file) {
	if (RunIn(dir, DownloadCommand(false,url,file,600), wxEXEC_SYNC)==0) return true;
#ifndef __WXMSW__
	return RunIn(dir, DownloadCommand(true,url,file,60), wxEXEC_SYNC)==0;
#else
	return false;
#endif
}

std::string ReadAll(const wxString &file) {
	wxLogNull quiet;
	wxFFile f(file,"rb");
	if (!f.IsOpened() || f.Length()<=0 || f.Length()>4*1024*1024) return "";
	std::string data(size_t(f.Length()),'\0');
	data.resize(f.Read(&data[0],data.size()));
	return data;
}

// salida de un comando; corre dentro de dir para no tener que escapar rutas
std::string OutputIn(const wxString &dir, const wxString &command) {
	wxArrayString out, err;
	wxExecuteEnv env; env.cwd = dir;
	wxLogNull quiet;
	if (wxExecute(command, out, err, 0, &env)!=0) return "";
	std::string text;
	for (const wxString &line : out) { text += line.utf8_str(); text += "\n"; }
	return text;
}

bool CanSelfUpdate() {
	// solo los paquetes publicados traen la marca: una carpeta de desarrollo no se pisa
	return wxFileName::FileExists("nova-paquete") && wxFileName::IsDirWritable(wxGetCwd());
}

wxString Install(const wxString &version) { // devuelve el error, o vacio si quedo instalada
	const wxString root = wxGetCwd(), stage = root + wxFileName::GetPathSeparator() + STAGE;
	const wxString name = wxString("PSeInt-Nova-") + version + "-" + PLATFORM;
	const wxString url = Setting("NOVA_UPDATE_DOWNLOAD", RELEASES+"/download") + "/v" + version + "/" + name + EXT;
	std::error_code ec;
	std::filesystem::remove_all(Path(stage),ec);
	if (!std::filesystem::create_directory(Path(stage),ec)) return NovaT(U8("No se puede escribir en la carpeta del programa."),"The program folder is not writable.");
	auto fail = [&](const char *why, const char *en) { std::filesystem::remove_all(Path(stage),ec); return NovaT(U8(why),en); };
	wxBusyInfo info(NovaT(U8("Descargando e instalando la versión nueva..."),"Downloading and installing the new version..."), main_window);
	const wxString pkg = wxString("paquete") + EXT;
	if (!Download(stage,url,pkg) || !Download(stage,url+".sha256","paquete.sha256"))
		return fail("No se pudo descargar. Revisá la conexión y probá de nuevo.", "Download failed. Check your connection and try again.");
#ifdef __WXMSW__
	const std::string real = nova::FindSha256(OutputIn(stage, SystemTool("certutil")+" -hashfile "+pkg+" SHA256"));
#else
	const std::string real = nova::FindSha256(OutputIn(stage, "sha256sum "+pkg));
#endif
	const std::string expected = nova::FindSha256(ReadAll(stage+wxFileName::GetPathSeparator()+"paquete.sha256"));
	if (real.empty() || real!=expected) return fail("La descarga llegó dañada (no coincide la verificación SHA-256).", "The download is damaged (SHA-256 check failed).");
	if (RunIn(stage, SystemTool("tar")+" -xf "+pkg, wxEXEC_SYNC)!=0) return fail("No se pudo descomprimir la descarga.", "Could not unpack the download.");
	const std::filesystem::path fresh = Path(stage) / Path(name);
	if (!std::filesystem::exists(fresh/"pseint.dir",ec) || !std::filesystem::exists(fresh/PROGRAM,ec))
		return fail("El paquete descargado no tiene el programa.", "The downloaded package does not contain the program.");
	const std::string error = nova::SwapIn(fresh, Path(root));
	if (!error.empty()) return fail("No se pudieron reemplazar los archivos; quedó la versión anterior. Cerrá las ventanas de ejecución y del diagrama y probá de nuevo.", "Could not replace the files; the previous version remains. Close the run and flowchart windows and try again.");
	std::filesystem::remove_all(Path(stage),ec);
	return "";
}

void Offer(const wxString &version, const wxString &notes) {
	const bool self = CanSelfUpdate();
	wxDialog dlg(main_window, wxID_ANY, NovaT(U8("Actualización de PSeInt Nova"),"PSeInt Nova update"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER);
	wxBoxSizer *sizer = new wxBoxSizer(wxVERTICAL), *buttons = new wxBoxSizer(wxHORIZONTAL);
	sizer->Add(new wxStaticText(&dlg, wxID_ANY, NovaT(U8("Hay una versión nueva: "),"A new version is available: ")+version+NovaT(U8(" (tenés la ")," (you have ")+NOVA_VERSION+NovaT(U8(").\nQué cambia:"),").\nWhat changes (in Spanish):")), 0, wxALL, UiPx(10));
	sizer->Add(new wxTextCtrl(&dlg, wxID_ANY, notes, wxDefaultPosition, wxSize(UiPx(520),UiPx(240)), wxTE_MULTILINE|wxTE_READONLY|wxTE_BESTWRAP), 1, wxEXPAND|wxLEFT|wxRIGHT, UiPx(10));
	auto button = [&](int id, const wxString &label) {
		wxButton *b = new wxButton(&dlg, id, label);
		buttons->Add(b, 0, wxLEFT, UiPx(6));
		b->Bind(wxEVT_BUTTON, [&dlg,id](wxCommandEvent&) { dlg.EndModal(id); });
		return b;
	};
	button(wxID_NO, NovaT(U8("No avisar más"),"Don't notify again"));
	button(wxID_IGNORE, NovaT(U8("Omitir esta versión"),"Skip this version"));
	buttons->AddStretchSpacer();
	button(wxID_CANCEL, NovaT(U8("Más tarde"),"Later"));
	button(wxID_OK, self?NovaT("Actualizar ahora","Update now"):NovaT("Abrir la descarga","Open download page"))->SetDefault();
	sizer->Add(buttons, 0, wxEXPAND|wxALL, UiPx(10));
	dlg.SetSizerAndFit(sizer);
	dlg.SetEscapeId(wxID_CANCEL);
	dlg.CentreOnParent();
	const int choice = dlg.ShowModal();
	if (choice==wxID_NO) {
		config->nova_update_check = false; config->Save();
		wxMessageBox(NovaT(U8("No se va a avisar al iniciar. Podés reactivarlo en el menú Nova, o buscar a mano desde Ayuda."),"You won't be notified at startup. You can turn it back on in the Nova menu, or check from Help."), U8("PSeInt Nova"), wxOK|wxICON_INFORMATION, main_window);
	} else if (choice==wxID_IGNORE) {
		config->nova_update_skip = version; config->Save();
	} else if (choice==wxID_OK) {
		if (!self) { wxLaunchDefaultBrowser(RELEASES+"/latest"); return; }
		const wxString error = Install(version);
		if (!error.IsEmpty()) {
			if (NovaAsk(error+NovaT(U8("\n\n¿Abrir la página de descargas?"),"\n\nOpen the downloads page?"), NovaT(U8("No se actualizó"),"Not updated"), wxYES_NO|wxICON_WARNING, main_window)==wxYES)
				wxLaunchDefaultBrowser(RELEASES+"/latest");
		} else if (NovaAsk(NovaT(U8("Listo: se instaló la versión "),"Done: installed version ")+version+NovaT(U8(".\n¿Reiniciar ahora? Si hay cambios sin guardar, se pregunta antes."),".\nRestart now? You will be asked about unsaved changes first."), "PSeInt Nova", wxYES_NO|wxICON_QUESTION, main_window)==wxYES) {
			main_window->NovaRestart();
		}
	}
}

// Consulta en segundo plano. Primero la API; si no responde (sin clave da 60 consultas por hora por IP,
// poco para un aula), la pagina releases/latest y las notas del archivo de ese tag.
class CheckProcess : public wxProcess {
public:
	enum Step { API, PAGE, NOTES };
	static bool running;
	CheckProcess(bool manual, bool wget, Step step, const wxString &version) : m_manual(manual), m_wget(wget), m_step(step), m_version(version) { running = true; }
	static void Start(bool manual, bool wget=false, Step step=API, const wxString &version=wxString()) {
		wxString url;
		if (step==API) url = Setting("NOVA_UPDATE_URL", "https://api.github.com/repos/circularnatural/pseint-nova/releases/latest");
		else if (step==PAGE) url = Setting("NOVA_UPDATE_PAGE", RELEASES+"/latest");
		else url = Setting("NOVA_UPDATE_NOTES", "https://raw.githubusercontent.com/circularnatural/pseint-nova") + "/v" + version + "/docs/NOTAS-RELEASE.md";
		CheckProcess *p = new CheckProcess(manual,wget,step,version);
		if (wxFileExists(File())) wxRemoveFile(File()); // sin la guarda, wx muestra un error
		if (RunIn(config->temp_dir, DownloadCommand(wget,url,"nova-latest.txt",20), wxEXEC_ASYNC, p)<=0) { delete p; running = false; Failed(manual); }
	}
	void OnTerminate(int, int status) override {
		const bool manual = m_manual, wget = m_wget;
		const Step step = m_step;
		wxString version = m_version;
		delete this;
		running = false;
		if (!config || !main_window) return; // el programa se esta cerrando
		const std::string data = status==0 ? ReadAll(File()) : std::string();
		if (step==NOTES) { Show(version,data); return; }
		version = step==API ? nova::CleanVersion(nova::JsonString(data,"tag_name")) : nova::PageVersion(data);
		if (version.empty()) {
#ifndef __WXMSW__
			if (!wget) { Start(manual,true,step); return; } // sin curl
#endif
			if (step==API) Start(manual,false,PAGE); else Failed(manual);
			return;
		}
		if (!nova::IsNewer(std::string(version.utf8_str()),NOVA_VERSION)) {
			if (manual) wxMessageBox(NovaT(U8("Ya tenés la última versión ("),"You already have the latest version (")+NOVA_VERSION+U8(")."), U8("PSeInt Nova"), wxOK|wxICON_INFORMATION, main_window);
			return;
		}
		if (!manual && (!config->nova_update_check || config->nova_update_skip==version)) return;
		if (step==PAGE) Start(manual,wget,NOTES,version);
		else Show(version,nova::JsonString(data,"body"));
	}
private:
	static void Show(const wxString &version, const std::string &body) {
		wxString notes = U8(nova::Changes(nova::PlainText(body)).c_str());
		if (notes.IsEmpty()) notes = NovaT(U8("No se pudieron bajar las notas. Están en:\n"),"Could not download the notes. They are at:\n")+RELEASES;
		// fuera de OnTerminate: adentro, wx no detecta el fin de los programas que se lanzan despues
		main_window->CallAfter([version,notes]() { Offer(version,notes); });
	}
	static wxString File() { return config->temp_dir + wxFileName::GetPathSeparator() + "nova-latest.txt"; }
	static void Failed(bool manual) {
		if (manual) wxMessageBox(NovaT(U8("No se pudo consultar si hay versiones nuevas. Revisá la conexión.\n"),"Could not check for new versions. Check your connection.\n")+RELEASES, U8("PSeInt Nova"), wxOK|wxICON_WARNING, main_window);
	}
	bool m_manual, m_wget;
	Step m_step;
	wxString m_version;
};
bool CheckProcess::running = false;

}

void NovaCheckUpdates(bool manual) {
	if (!CheckProcess::running) CheckProcess::Start(manual);
}

void NovaCleanUpdate() {
	if (!wxFileName::FileExists("nova-paquete")) return;
	std::error_code ec;
	std::filesystem::remove_all(Path(wxGetCwd()+wxFileName::GetPathSeparator()+STAGE),ec);
	nova::CleanOld(Path(wxGetCwd()));
}
