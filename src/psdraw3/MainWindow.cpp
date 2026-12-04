#include "../wxPSeInt/nova_ask.h"
#include <iostream>
#include <wx/sizer.h>
#include <wx/toolbar.h>
#include <wx/msgdlg.h>
#include <wx/settings.h>
#include "../wxPSeInt/string_conversions.h"
#include "MainWindow.h"
#include "ToolBar.h"
#include "Canvas.h"
#include "Global.h"
#include "Load.h"
#include "Events.h"
#include "Comm.h"
#include <wx/icon.h>
#include <wx/image.h>
#include <wx/filename.h>
#include <wx/display.h>

// misma medida que los iconos de la ventana principal
static int NovaToolSide() { return g_config.toolside>0 ? g_config.toolside : int(std::max(g_config.big_icons?28.0:22.0, 26*g_config.ui)+0.5); }

// icono de la barra: dibujo grande de imgs-hd reducido a la escala real de la pantalla
static wxBitmap NovaToolBitmap(const wxString &name, double scale) {
	wxString dir = g_constants.imgs_path.c_str(), hd = "imgs-hd/"+dir.Mid(5)+name;
	wxImage img;
	if (!wxFileName::FileExists(hd) || !img.LoadFile(hd,wxBITMAP_TYPE_PNG))
		return wxBitmap(dir+name,wxBITMAP_TYPE_PNG);
	if (wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE).GetLuminance()<0.5) { // tinta oscura: se aclara
		unsigned char *d = img.GetData();
		for (int i=0;i<img.GetWidth()*img.GetHeight();i++,d+=3)
			if (d[0]<70 && d[1]<85 && d[2]<110) { d[0]=203; d[1]=213; d[2]=225; }
			else if (d[2]>150 && d[0]<90 && d[1]<140) { d[0]=96; d[1]=175; d[2]=255; }
	}
	int side = int(NovaToolSide()*scale+0.5);
	img.Rescale(side,side,wxIMAGE_QUALITY_HIGH);
	return wxBitmap(img,-1,scale);
}

MainWindow *g_main_window = nullptr;

#ifdef __WXGTK__
extern "C" { struct _GtkSettings; _GtkSettings *gtk_settings_get_default(void); void g_object_set(void*, const char*, ...); }
extern "C" { struct _GdkScreen; _GdkScreen *gdk_screen_get_default(void); struct _GtkCssProvider; _GtkCssProvider *gtk_css_provider_new(void);
	int gtk_css_provider_load_from_data(_GtkCssProvider*, const char*, long, void*); void gtk_style_context_add_provider_for_screen(_GdkScreen*, void*, unsigned int); }
#endif
static void NovaApplyTheme() {
#ifdef __WXGTK__
	// mismo relleno de botones que la barra principal
	if (gdk_screen_get_default()) {
		_GtkCssProvider *css = gtk_css_provider_new();
		gtk_css_provider_load_from_data(css, "toolbar toolbutton button { padding: 3px 1px; min-width: 0; min-height: 0; }", -1, nullptr);
		gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), css, 600);
	}
	if (_GtkSettings *s = gtk_settings_get_default()) {
		bool dark = g_config.dark_theme;
		g_object_set(s, "gtk-theme-name", dark && wxFileName::DirExists("/usr/share/themes/Breeze-Dark") ? "Breeze-Dark" : "Adwaita", "gtk-application-prefer-dark-theme", dark?1:0, (const char*)nullptr);
		wxString font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFaceName();
		font << " " << int(9*g_config.ui*g_config.ui_text+0.5);
		g_object_set(s, "gtk-font-name", (const char*)font.utf8_str(), (const char*)nullptr);
	}
#endif
}

enum { MID_MAIN = wxID_HIGHEST, MID_ZOOM, MID_FULLSCREEN, MID_STYLE, MID_COMMENTS, MID_CROPLABEL, MID_COLORS, MID_SUB, MID_RUN, MID_DEBUG, MID_EXPORT, MID_CLOSE, MID_HELP };

BEGIN_EVENT_TABLE(MainWindow, wxFrame)
//	EVT_KEY_DOWN(MainWindow::OnChar) // no hace falta, los agarra directamente el canvas
#if defined(WIN32) || defined(WIN64)
	EVT_MOUSEWHEEL(MainWindow::OnMouseWheel)
#endif
	EVT_TOOL_ENTER(wxID_ANY,MainWindow::OnToolOver)
	EVT_TOOL(wxID_ANY,MainWindow::OnTool)
	EVT_CLOSE(MainWindow::OnClose)
	EVT_ACTIVATE(MainWindow::OnActivated)
END_EVENT_TABLE()

MainWindow::MainWindow(wxString title):wxFrame(nullptr,wxID_ANY,title,wxDefaultPosition,wxSize(g_view.win_w,g_view.win_h),wxDEFAULT_FRAME_STYLE) {
	
	int screen = wxDisplay::GetFromPoint(wxGetMousePosition());
	wxRect area = wxDisplay(screen==wxNOT_FOUND?0u:unsigned(screen)).GetClientArea();
	SetSize(std::min(g_view.win_w,area.width), std::min(g_view.win_h,area.height));
	
	wxIconBundle bundle;
	wxIcon icon24; icon24.CopyFromBitmap(wxBitmap("imgs/tools/24/flujo.png",wxBITMAP_TYPE_PNG)); bundle.AddIcon(icon24);
	wxIcon icon32; icon32.CopyFromBitmap(wxBitmap("imgs/tools/32/flujo.png",wxBITMAP_TYPE_PNG)); bundle.AddIcon(icon32);
	if (wxFileName::FileExists("icono.png")) { wxIcon nova; nova.CopyFromBitmap(wxBitmap("icono.png",wxBITMAP_TYPE_PNG)); bundle = wxIconBundle(nova); }
	SetIcons(bundle);
	
	g_main_window=this;
	NovaApplyTheme();
	wxSizer *sizer=new wxBoxSizer(wxVERTICAL);
	
	wxToolBar *toolbar = CreateToolBar(wxTB_HORIZONTAL|wxNO_BORDER|wxTB_FLAT,wxID_ANY);
	SetColors(toolbar->GetBackgroundColour(),
			  wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT));
	double sf = toolbar->GetContentScaleFactor();
	int side = NovaToolSide();
	toolbar->SetToolBitmapSize(wxSize(side,side));
//	toolbar->AddTool(MID_SETTINGS,"",g_constants.imgs_path+"tb_settings.png");
	if (g_lang[LS_ENABLE_USER_FUNCTIONS]) {
		toolbar->AddTool(MID_SUB  ,"",NovaToolBitmap("tb_sub.png",sf));
		toolbar->AddSeparator();
	}
	toolbar->AddTool(MID_EXPORT ,"",NovaToolBitmap("tb_save.png",sf));
	toolbar->AddSeparator();
	toolbar->AddTool(MID_ZOOM ,"",NovaToolBitmap("tb_zoom.png",sf));
	toolbar->AddTool(MID_FULLSCREEN ,"",NovaToolBitmap("tb_fullscreen.png",sf));
	toolbar->AddSeparator();
	toolbar->AddTool(MID_STYLE ,"",NovaToolBitmap("tb_style.png",sf));
	toolbar->AddTool(MID_COMMENTS ,"",NovaToolBitmap("tb_comments.png",sf));
	toolbar->AddTool(MID_CROPLABEL ,"",NovaToolBitmap("tb_crop.png",sf));
	toolbar->AddTool(MID_COLORS,"",NovaToolBitmap("tb_colors.png",sf));
	toolbar->AddSeparator();
	toolbar->AddTool(MID_RUN  ,"",NovaToolBitmap("tb_run.png",sf));
	toolbar->AddTool(MID_DEBUG,"",NovaToolBitmap("tb_debug.png",sf));
	toolbar->AddSeparator();
	toolbar->AddTool(MID_HELP ,"",NovaToolBitmap("tb_help.png",sf));
	toolbar->AddTool(MID_CLOSE,"",NovaToolBitmap("tb_close.png",sf));
	toolbar->Realize();
	sizer->Add(new Canvas(this),wxSizerFlags().Expand().Proportion(1));
	g_config.px = g_canvas->GetContentScaleFactor();
	SetSizer(sizer);
	g_canvas->SetFocusFromKbd();
	Show();
}

void MainWindow::OnClose (wxCloseEvent & evt) {
	if (g_state.modified) AskForExit(); else evt.Skip();
}

//void MainWindow::SetAccelerators() {
//	wxAcceleratorEntry entries[15];
//	entries[0].Set(wxACCEL_CTRL, 'V', AID_PASTE);
//	wxAcceleratorTable accel(14, entries);
//	SetAcceleratorTable(accel);
//}

void MainWindow::OnMouseWheel (wxMouseEvent & event) {
	g_canvas->OnMouseWheel(event);
}

void MainWindow::ToggleFullScreen ( ) {
	bool fs = not g_main_window->IsFullScreen();
	g_main_window->ShowFullScreen(fs);
}

void MainWindow::AskForExit ( ) {
	int ans=NovaAsk(NovaT(_Z("Hay cambios sin aplicar al pseudocódigo.\n¿Aplicar los cambios antes de cerrar el editor?"),"There are changes not applied to the pseudocode.\nApply them before closing the editor?"),g_main_window->GetTitle(),wxYES_NO|wxCANCEL|wxICON_QUESTION,this);
	if (ans==wxYES) {
		Save(); SendUpdate(MO_SAVE); Salir(true);
	} else if (ans==wxNO) {
		Salir(true);
	} else {
		return;
	}
}

void MainWindow::OnToolOver (wxCommandEvent & event) {
	g_toolbar->SetSelection( MIDtoMO(event.GetSelection()) ); 
	g_canvas->Refresh();
}

void MainWindow::OnTool (wxCommandEvent & event) {
	ProcessMenu(MIDtoMO(event.GetId()));
}

int MainWindow::MIDtoMO (int mid) {
	switch(mid) {
	case MID_ZOOM: return MO_ZOOM_EXTEND;
	case MID_FULLSCREEN: return MO_TOGGLE_FULLSCREEN;
	case MID_CROPLABEL: return MO_CROP_LABELS;
	case MID_COMMENTS: return MO_TOGGLE_COMMENTS;
	case MID_STYLE: return MO_CHANGE_STYLE;
	case MID_COLORS: return MO_TOGGLE_COLORS;
	case MID_SUB: return MO_FUNCTIONS;
	case MID_RUN: return MO_RUN;
	case MID_DEBUG: return MO_DEBUG;
	case MID_EXPORT: return MO_EXPORT;
	case MID_CLOSE:return MO_CLOSE;
	case MID_HELP:return MO_HELP;
	default: return MO_NONE;
	}
}

void MainWindow::OnActivated(wxActivateEvent &event) {
	event.Skip();
	g_canvas->SetModifiers(0); // para que Alt+Tab no deje el Alt como apretado
}

