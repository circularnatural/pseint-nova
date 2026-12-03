#include <memory>
#include <wx/button.h>
#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/dcclient.h>
#include <wx/graphics.h>
#include <wx/sizer.h>
#include <wx/textfile.h>

#include "mxAboutWindow.h"
#include "mxHtmlWindow.h"
#include "mxHelpWindow.h"
#include "mxSplashScreen.h"
#include "mxUtils.h"
#include "ConfigManager.h"
#include "ui_scale.h"
#include "version.h"
#include "nova_version.h"

mxAboutWindow *mxAboutWindow::the_about_win = NULL;

// la tarjeta se dibuja sin la franja de progreso del splash
static const int ABOUT_W = 640, ABOUT_CARD_H = 336, ABOUT_TEXT_H = 190;

static int AboutPx(double v) { return int(v*UiDpiFactor()+0.5); }

mxAboutWindow::mxAboutWindow(wxWindow *parent) 
	: wxDialog(parent, wxID_ANY, "Acerca de PSeInt Nova") 
{
	if (wxFileName::FileExists("icono.png")) m_icon.LoadFile("icono.png",wxBITMAP_TYPE_PNG);
	
	wxBoxSizer *mySizer = new wxBoxSizer(wxVERTICAL);
	
	wxPanel *card = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxSize(AboutPx(ABOUT_W),AboutPx(ABOUT_CARD_H)));
	card->SetMinSize(card->GetSize());
	card->Bind(wxEVT_PAINT, [this,card](wxPaintEvent &) {
		wxPaintDC dc(card);
		std::unique_ptr<wxGraphicsContext> gc(wxGraphicsContext::Create(dc));
		if (gc) NovaDrawCard(*gc, m_icon, 0);
	});
	mySizer->Add(card);
	
	html = new mxHtmlWindow(this, wxID_ANY, wxDefaultPosition, wxSize(AboutPx(ABOUT_W),AboutPx(ABOUT_TEXT_H)));
	html->SetStandardFonts(UiTextPoints(), UiFont().GetFaceName());
	html->SetBorders(AboutPx(16));
	mySizer->Add(html, wxSizerFlags().Proportion(1).Expand());
	
	wxBoxSizer *buttons = new wxBoxSizer(wxHORIZONTAL);
	auto button = [&](const wxString &label, std::function<void()> action) {
		wxButton *b = new wxButton(this, wxID_ANY, label);
		b->Bind(wxEVT_BUTTON, [action](wxCommandEvent &) { action(); });
		buttons->Add(b, wxSizerFlags().Border(wxRIGHT, AboutPx(8)));
	};
	button(_Z("Copiar información"), [this]() {
		if (wxTheClipboard->Open()) {
			wxTheClipboard->SetData(new wxTextDataObject(version_info));
			wxTheClipboard->Close();
		}
	});
	button("Repo de Nova", []() { wxLaunchDefaultBrowser("https://github.com/circularnatural/pseint-nova"); });
	button("Proyecto original", []() { wxLaunchDefaultBrowser("https://pseint.sourceforge.net"); });
	button("Licencia GPL", [this]() {
		if (!helpw) helpw = new mxHelpWindow();
		Close(); wxYield();
		helpw->ShowHelp("gpl.html");
	});
	buttons->AddStretchSpacer();
	wxButton *ok_button = new wxButton(this, wxID_OK, "Cerrar");
	ok_button->SetDefault(); 
	SetEscapeId(wxID_OK);
	buttons->Add(ok_button);
	mySizer->Add(buttons, wxSizerFlags().Expand().Border(wxALL, AboutPx(12)));
	
	Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { Destroy(); }, wxID_OK);
	Bind(wxEVT_CLOSE_WINDOW, [this](wxCloseEvent &) { Destroy(); });
	
	SetSizerAndFit(mySizer);
	CentreOnParent();
	html->SetPage(MakePageText(false));
	Show(); wxYield();
	html->SetPage(MakePageText(true));
}

wxString mxAboutWindow::MakePageText(bool full) {
	wxString text("<HTML><BODY>");
	text<<_Z("<B>PSeInt Nova</B> es una versión modificada de PSeInt, con interfaz propia.<BR>");
	text<<"<B>Autor de PSeInt Nova: Circular Natural</B>, 2026.<BR>";
	text<<_Z("PSeInt es obra de Pablo Novara, copyright 2003-2025. Software libre bajo licencia GPL.<BR><BR>");
	
	wxString base = "Base: PSeInt ";
	wxTextFile fil("version"); 
	if (fil.Exists()) {
		fil.Open();
		base<<fil.GetFirstLine();
		fil.Close();
	} else {
		base<<_Z("Error: No se pudo determinar.");
	}
	text<<base<<"<BR>" NOVA_LABEL;
	version_info = base + "\n" NOVA_LABEL "\n";
	
	if (full) { // consultar la version de cada componente lanza procesos: va despues de mostrar
		text<<"<BR><BR><B>Componentes (base PSeInt)</B><BR>";
		text<<"wxPSeInt "<<VERSION<<"-" ARCHITECTURE ARCH_EXTRA"<BR>";
		for (const wxString &exe : { config->pseint_command, config->psterm_command, config->psdraw3_command,
		                             config->psdrawe_command, config->psexport_command, config->pseval_command })
			text<<GetVersion(exe)<<"<BR>";
	}
	return text<<"</BODY></HTML>";
}

wxString mxAboutWindow::GetVersion (wxString exe) {
	wxString retval=utils->GetVersion(exe);
	version_info<<retval<<"\n";
	return retval;
}

void mxAboutWindow::Run (wxWindow *parent) {
	if (!the_about_win) the_about_win=new mxAboutWindow(parent);
	else the_about_win->Raise(); 
}

mxAboutWindow::~mxAboutWindow ( ) {
	the_about_win = NULL;
}
