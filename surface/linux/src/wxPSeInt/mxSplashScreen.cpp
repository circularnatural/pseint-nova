#include <wx/dcclient.h>
#include <wx/dcmemory.h>
#include <wx/dcgraph.h>
#include <wx/image.h>
#include <wx/filename.h>

#include "mxSplashScreen.h"
#include "ConfigManager.h"
#include "mxUtils.h"
#include "ui_scale.h"
#include "nova_version.h"

mxSplashScreen *splash_screen = nullptr;

BEGIN_EVENT_TABLE(mxSplashScreen, wxFrame)
	EVT_PAINT(mxSplashScreen::OnPaint)
	EVT_TIMER(wxID_ANY,mxSplashScreen::OnTimer)
	EVT_LEFT_DOWN(mxSplashScreen::OnMouse)
	EVT_CLOSE(mxSplashScreen::OnClose)
END_EVENT_TABLE()

// Se dibuja por codigo, a la escala de la pantalla (independiente del zoom)
static wxBitmap DrawSplash(bool dark) {
	auto px = [](int v) { return int(v*UiDpiFactor()+0.5); };
	int w = px(640), h = px(360);
	wxBitmap bmp(w,h,24);
	{
		wxMemoryDC mem(bmp);
		wxGCDC dc(mem);
		wxColour back = dark ? wxColour(24,32,44) : wxColour(248,250,252);
		wxColour ink  = dark ? wxColour(248,250,252) : wxColour(15,23,42);
		wxColour soft = dark ? wxColour(148,163,184) : wxColour(71,85,105);
		wxColour blue(37,99,235);
		dc.GradientFillLinear(wxRect(0,0,w,h), back, back.ChangeLightness(dark?108:96), wxSOUTH);
		dc.SetPen(*wxTRANSPARENT_PEN);
		dc.SetBrush(wxBrush(blue));
		dc.DrawRectangle(0,h-px(8),w,px(8));
		wxImage icon;
		if (wxFileName::FileExists("icono.png") && icon.LoadFile("icono.png",wxBITMAP_TYPE_PNG))
			dc.DrawBitmap(wxBitmap(icon.Rescale(px(160),px(160),wxIMAGE_QUALITY_HIGH)), px(48), px(72), true);
		auto text = [&](const wxString &t, int pixels, const wxColour &c, int x, int y, bool bold) {
			wxFont f(wxFontInfo(wxSize(0,px(pixels))).Family(wxFONTFAMILY_SWISS));
			if (bold) f.MakeBold();
			dc.SetFont(f); dc.SetTextForeground(c); dc.DrawText(t,x,y);
		};
		text("PSeInt", 66, ink, px(244), px(70), true);
		text("Nova", 66, dark?wxColour(96,175,255):blue, px(244), px(144), true);
		text(wxString::FromUTF8("Pseudoc\xc3\xb3" "digo claro y legible"), 20, soft, px(248), px(232), false);
		text("v" NOVA_VERSION, 18, ink, px(48), px(286), true);
		text("commit " NOVA_COMMIT "  |  " NOVA_DATE, 15, soft, px(48), px(314), false);
		text("Basado en PSeInt (GPL)", 15, soft, px(448), px(314), false);
	}
	return bmp;
}

mxSplashScreen::mxSplashScreen() : 
	wxFrame(nullptr,wxID_ANY,_T("Cargando PSeInt Nova..."),wxDefaultPosition,wxDefaultSize, wxNO_BORDER | wxSTAY_ON_TOP | wxFRAME_NO_TASKBAR),
	m_timer(this->GetEventHandler(),wxID_ANY)
{
	// sin este estilo extra, los dialogos que crea mxMainWindow en su constructor
	// (como el de buscar, o evaluar expresiones) no se van a ver en Windows (tampoco 
	// genera un error, solo no se muestran)... aunque no deberían tener nada que ver 
	// con esta ventana porque debería ser hijos de main_window, y esta se crea antes...
	// algo en wx no anda bien y cuando esta ventana se destruye se "destruyen" (en
	// realidad no se ejecuta el destructor, pero dejan de "funcionar") tambien
	// esos dialogos hijos de main_window
	SetExtraStyle(GetExtraStyle() | wxWS_EX_TRANSIENT);

	splash_screen = this;
	
	m_bmp = DrawSplash(config->use_dark_theme);
	SetSize(m_bmp.GetWidth(),m_bmp.GetHeight());
	if (config->IsFirstRun() or config->maximized) CenterOnScreen(); 
	else Move(config->pos_x+(config->size_x-m_bmp.GetWidth() )/2,
			  config->pos_y +(config->size_y-m_bmp.GetHeight())/2 );
	
	
	Show(true);
	Update(); // Without this, you see a blank screen for an instant (from wxSplashScreen, for WIN32)
	wxYield();
	
	m_timer.Start(3000,true);
}

void mxSplashScreen::OnPaint(wxPaintEvent& WXUNUSED(evt)) {
	wxPaintDC dc(this);
	PrepareDC(dc);
	dc.DrawBitmap(m_bmp, 0, 0, true);
}

void mxSplashScreen::OnTimer(wxTimerEvent &evt) {
	DestroyNow();
}

void mxSplashScreen::OnMouse(wxMouseEvent &evt) {
	DestroyNow();
}

void mxSplashScreen::OnClose(wxCloseEvent &evt) {
	DestroyNow();
}

void mxSplashScreen::DestroyNow ( ) {
	m_timer.Stop();
	Destroy();
	splash_screen = nullptr;
}

