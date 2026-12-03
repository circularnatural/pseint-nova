#include <memory>
#include <wx/button.h>
#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/dcclient.h>
#include <wx/filename.h>
#include <wx/graphics.h>
#include <wx/hyperlink.h>
#include <wx/sizer.h>
#include <wx/statline.h>
#include <wx/stattext.h>
#include <wx/textfile.h>

#include "mxAboutWindow.h"
#include "mxHelpWindow.h"
#include "mxSplashScreen.h"
#include "mxUtils.h"
#include "ConfigManager.h"
#include "ui_scale.h"
#include "version.h"
#include "nova_version.h"

mxAboutWindow *mxAboutWindow::the_about_win = NULL;

static const int ABOUT_W = 480; // medida logica, sigue al zoom de la interfaz

static wxString U(const char *s) { return wxString::FromUTF8(s); }

static wxString BaseVersion() {
	wxTextFile fil("version");
	return fil.Exists() && fil.Open() ? fil.GetFirstLine() : wxString("desconocida");
}

mxAboutWindow::mxAboutWindow(wxWindow *parent) 
	: wxDialog(parent, wxID_ANY, "Acerca de PSeInt Nova") 
{
	if (wxFileName::FileExists("icono.png")) m_icon.LoadFile("icono.png",wxBITMAP_TYPE_PNG);
	const int width = UiPx(ABOUT_W), pad = UiPx(24);
	const bool dark = config->use_dark_theme;
	const wxColour soft = dark ? wxColour(148,163,184) : wxColour(100,116,139);
	
	wxBoxSizer *main = new wxBoxSizer(wxVERTICAL);
	
	// cabecera: la misma tarjeta del splash, ajustada al ancho del dialogo
	wxPanel *card = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxSize(width, width*NOVA_HEADER_H/640));
	card->SetMinSize(card->GetSize());
	card->Bind(wxEVT_PAINT, [this,card](wxPaintEvent &) {
		wxPaintDC dc(card);
		std::unique_ptr<wxGraphicsContext> gc(wxGraphicsContext::Create(dc));
		if (!gc) return;
		double s = card->GetClientSize().x / (640*UiDpiFactor());
		gc->Scale(s,s);
		NovaDrawCard(*gc, m_icon, 0, true);
	});
	main->Add(card, wxSizerFlags().Expand());
	
	auto text = [&](const wxString &t, double points, const wxColour *color, bool bold, int top) {
		wxStaticText *st = new wxStaticText(this, wxID_ANY, t);
		wxFont f = UiFont();
		f.SetPixelSize(wxSize(0, UiTextPx(points)));
		if (bold) f.SetWeight(wxFONTWEIGHT_BOLD);
		st->SetFont(f);
		if (color) st->SetForegroundColour(*color);
		main->Add(st, wxSizerFlags().Center().Border(wxTOP, UiPx(top)));
		return st;
	};
	text(U("Versi\xc3\xb3n " NOVA_VERSION), 21, nullptr, true, 18);
	text(U("Compilaci\xc3\xb3n " NOVA_COMMIT " \xc2\xb7 " NOVA_DATE " \xc2\xb7 base PSeInt ") + BaseVersion(), 15, &soft, false, 4);
	
	main->Add(new wxStaticLine(this), wxSizerFlags().Expand().Border(wxLEFT|wxRIGHT, pad).Border(wxTOP, UiPx(16)));
	
	text(U("PSeInt es una creaci\xc3\xb3n de Pablo Novara."), 17, nullptr, false, 16);
	text(U("Dise\xc3\xb1o de interfaz Nova: Circular Natural."), 16, &soft, false, 6);
	text(U("Software libre bajo licencia GPL v2."), 16, &soft, false, 6);
	
	wxBoxSizer *links = new wxBoxSizer(wxHORIZONTAL);
	auto link = [&](const wxString &label, const wxString &url) {
		wxHyperlinkCtrl *l = new wxHyperlinkCtrl(this, wxID_ANY, label, url, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE|wxHL_ALIGN_CENTRE);
		wxFont f = UiFont(); f.SetPixelSize(wxSize(0, UiTextPx(16))); l->SetFont(f);
		wxColour c = dark ? wxColour(103,194,255) : wxColour(37,99,235);
		l->SetNormalColour(c); l->SetVisitedColour(c); l->SetHoverColour(c);
		links->Add(l, wxSizerFlags().Center().Border(wxLEFT|wxRIGHT, UiPx(10)));
		return l;
	};
	link(U("C\xc3\xb3""digo fuente"), "https://github.com/circularnatural/pseint-nova");
	link("PSeInt original", "https://pseint.sourceforge.net");
	link("Licencia", "gpl.html")->Bind(wxEVT_HYPERLINK, [this](wxHyperlinkEvent &) {
		if (!helpw) helpw = new mxHelpWindow();
		Close(); wxYield();
		helpw->ShowHelp("gpl.html");
	});
	main->Add(links, wxSizerFlags().Center().Border(wxTOP, UiPx(16)));
	
	wxBoxSizer *buttons = new wxBoxSizer(wxHORIZONTAL);
	wxButton *copy = new wxButton(this, wxID_ANY, U("Copiar detalles"));
	copy->Bind(wxEVT_BUTTON, [this,copy](wxCommandEvent &) {
		if (!wxTheClipboard->Open()) return;
		wxTheClipboard->SetData(new wxTextDataObject(VersionInfo()));
		wxTheClipboard->Close();
		copy->SetLabel(U("Copiado"));
	});
	wxButton *ok_button = new wxButton(this, wxID_OK, "Cerrar");
	buttons->Add(copy);
	buttons->AddStretchSpacer();
	buttons->Add(ok_button);
	main->Add(buttons, wxSizerFlags().Expand().Border(wxALL, pad));
	
	ok_button->SetDefault(); 
	SetEscapeId(wxID_OK);
	Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { Destroy(); }, wxID_OK);
	Bind(wxEVT_CLOSE_WINDOW, [this](wxCloseEvent &) { Destroy(); });
	
	SetSizerAndFit(main);
	CentreOnParent();
	ok_button->SetFocus();
	Show();
}

wxString mxAboutWindow::VersionInfo() {
	wxString info = "Base: PSeInt " + BaseVersion() + "\n" NOVA_LABEL "\n";
	info << "wxPSeInt " << VERSION << "-" ARCHITECTURE ARCH_EXTRA "\n";
	for (const wxString &exe : { config->pseint_command, config->psterm_command, config->psdraw3_command,
	                             config->psdrawe_command, config->psexport_command, config->pseval_command })
		info << utils->GetVersion(exe) << "\n";
	return info;
}

void mxAboutWindow::Run (wxWindow *parent) {
	if (!the_about_win) the_about_win=new mxAboutWindow(parent);
	else the_about_win->Raise(); 
}

mxAboutWindow::~mxAboutWindow ( ) {
	the_about_win = NULL;
}
