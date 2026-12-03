#include <wx/dcclient.h>
#include <wx/graphics.h>
#include <memory>
#include <wx/image.h>
#include <wx/filename.h>

#include "mxSplashScreen.h"
#include "ConfigManager.h"
#include "mxUtils.h"
#include "ui_scale.h"
#include "nova_version.h"

mxSplashScreen *splash_screen = nullptr;

static const int SPLASH_MS = 5000;

#ifdef __WXGTK__
extern "C" {
	struct _GtkWindow; struct _GtkWidget; struct _GdkScreen; struct _GdkVisual;
	void gtk_window_set_transient_for(_GtkWindow*, _GtkWindow*);
	void gtk_window_set_titlebar(_GtkWindow*, _GtkWidget*);
	_GtkWidget *gtk_fixed_new(void);
	void gtk_window_set_decorated(_GtkWindow*, int);
	void gtk_widget_set_app_paintable(_GtkWidget*, int);
	int gtk_widget_get_realized(_GtkWidget*);
	void gtk_widget_unrealize(_GtkWidget*);
	void gtk_widget_set_visual(_GtkWidget*, _GdkVisual*);
	_GdkScreen *gdk_screen_get_default(void);
	_GdkVisual *gdk_screen_get_rgba_visual(_GdkScreen*);
}
#endif

BEGIN_EVENT_TABLE(mxSplashScreen, wxFrame)
	EVT_PAINT(mxSplashScreen::OnPaint)
	EVT_TIMER(wxID_ANY,mxSplashScreen::OnTimer)
	EVT_LEFT_DOWN(mxSplashScreen::OnMouse)
	EVT_CLOSE(mxSplashScreen::OnClose)
END_EVENT_TABLE()

static int SplashPx(double v) { return int(v*UiDpiFactor()+0.5); }

mxSplashScreen::mxSplashScreen() : m_timer(this,wxID_ANY) {
	SetBackgroundStyle(wxBG_STYLE_TRANSPARENT);
	Create(nullptr,wxID_ANY,"Cargando PSeInt Nova...",wxDefaultPosition,wxDefaultSize,
	       wxNO_BORDER | wxSTAY_ON_TOP | wxFRAME_NO_TASKBAR);
	// sin este estilo extra, los dialogos que crea mxMainWindow en su constructor
	// (como el de buscar, o evaluar expresiones) no se van a ver en Windows (tampoco 
	// genera un error, solo no se muestran)... aunque no deberían tener nada que ver 
	// con esta ventana porque debería ser hijos de main_window, y esta se crea antes...
	// algo en wx no anda bien y cuando esta ventana se destruye se "destruyen" (en
	// realidad no se ejecuta el destructor, pero dejan de "funcionar") tambien
	// esos dialogos hijos de main_window
	SetExtraStyle(GetExtraStyle() | wxWS_EX_TRANSIENT);

	splash_screen = this;
#ifdef __WXGTK__
	// en Wayland wxNO_BORDER no alcanza: se pide sin barra de titulo y con canal alfa
	_GtkWidget *win = (_GtkWidget*)GetHandle();

	gtk_widget_set_app_paintable(win, 1);
	if (_GdkVisual *rgba = gdk_screen_get_rgba_visual(gdk_screen_get_default())) {
		if (gtk_widget_get_realized(win)) gtk_widget_unrealize(win);
		gtk_widget_set_visual(win, rgba);
	}
	// una barra de titulo vacia hace que KWin no agregue la suya
	if (gtk_widget_get_realized(win)) gtk_widget_unrealize(win);
	gtk_window_set_titlebar((_GtkWindow*)GetHandle(), gtk_fixed_new());
	gtk_window_set_decorated((_GtkWindow*)GetHandle(), 0);
#endif
	wxImage icon;
	if (wxFileName::FileExists("icono.png") && icon.LoadFile("icono.png",wxBITMAP_TYPE_PNG))
		m_icon = wxBitmap(icon);

	// En Wayland el programa no puede elegir la posicion: el margen transparente
	// de abajo hace que la tarjeta quede por encima del centro.
	int lift = IsTransparentBackgroundSupported() ? SplashPx(220) : 0;
	SetClientSize(SplashPx(640),SplashPx(360)+lift);
	if (config->IsFirstRun() or config->maximized) CenterOnScreen(); 
	else Move(config->pos_x+(config->size_x-SplashPx(640))/2,
			  config->pos_y +(config->size_y-SplashPx(360)-lift)/2 );

	Show(true);
	Update(); // Without this, you see a blank screen for an instant (from wxSplashScreen, for WIN32)
	wxYield();

	m_start = wxGetLocalTimeMillis();
	m_timer.Start(30);
}

// se dibuja en vectores: queda nitido con cualquier escala. Lo comparten el splash y "Acerca de"
void NovaDrawCard(wxGraphicsContext &gc, const wxBitmap &icon, double radius) {
	bool dark = config->use_dark_theme;
	auto px = [](double v) { return v*UiDpiFactor(); };
	const double w = px(640), h = px(360), r = px(radius);
	wxColour top  = dark ? wxColour(17,24,39)    : wxColour(255,255,255);
	wxColour bot  = dark ? wxColour(30,27,75)    : wxColour(238,242,255);
	wxColour ink  = dark ? wxColour(248,250,252) : wxColour(15,23,42);
	wxColour soft = dark ? wxColour(165,180,210) : wxColour(71,85,105);
	wxColour cyan(34,211,238), violet(139,92,246);

	wxGraphicsPath card = gc.CreatePath();
	card.AddRoundedRectangle(0,0,w,h,r);
	gc.SetBrush(gc.CreateLinearGradientBrush(0,0,w,h,top,bot));
	gc.FillPath(card);
	gc.PushState();
	gc.Clip(0,0,w,h);

	// resplandor y motivo de diagrama de flujo
	gc.SetBrush(gc.CreateRadialGradientBrush(w-px(90),px(60),w-px(90),px(60),px(250),
	             wxColour(139,92,246,dark?95:55), wxColour(139,92,246,0)));
	gc.FillPath(card);
	gc.SetPen(wxPen(wxColour(125,160,255,dark?55:70), int(px(2)+0.5)));
	gc.SetBrush(*wxTRANSPARENT_BRUSH);
	const double cx = px(556);
	gc.DrawRoundedRectangle(cx-px(44),px(34),px(88),px(32),px(16));
	gc.StrokeLine(cx,px(66),cx,px(92));
	wxGraphicsPath rombo = gc.CreatePath();
	rombo.MoveToPoint(cx,px(92));
	rombo.AddLineToPoint(cx+px(48),px(122));
	rombo.AddLineToPoint(cx,px(152));
	rombo.AddLineToPoint(cx-px(48),px(122));
	rombo.CloseSubpath();
	gc.StrokePath(rombo);
	gc.StrokeLine(cx,px(152),cx,px(180));
	gc.DrawRoundedRectangle(cx-px(46),px(180),px(92),px(36),px(4));

	if (icon.IsOk()) gc.DrawBitmap(icon, px(44), px(62), px(132), px(132));

	auto text = [&](const wxString &t, double pixels, const wxColour &c, double x, double y, bool bold) {
		wxFont f(wxFontInfo(wxSize(0,int(px(pixels)+0.5))).Family(wxFONTFAMILY_SWISS));
		if (bold) f.MakeBold();
		gc.SetFont(f,c); gc.DrawText(t,x,y);
		double tw = 0, th = 0; gc.GetTextExtent(t,&tw,&th);
		return tw;
	};
	double tw = text("PSeInt ", 62, ink, px(204), px(70), true);
	text("Nova", 62, dark?cyan:wxColour(37,99,235), px(204)+tw, px(70), true);
	text(wxString::FromUTF8("Int\xc3\xa9rprete de pseudoc\xc3\xb3""digo en espa\xc3\xb1ol"), 20, soft, px(208), px(150), false);
	text(wxString::FromUTF8("La misma esencia, con una interfaz renovada."), 21, ink, px(44), px(232), false);

	text("v" NOVA_VERSION, 16, ink, px(44), px(280), true);
	text("commit " NOVA_COMMIT "  |  " NOVA_DATE, 13, soft, px(44), px(304), false);
	text("Basado en PSeInt, de Pablo Novara (GPL)", 13, soft, px(356), px(304), false);

	// estrella fugaz: Nova
	const double sx = px(452), sy = px(42);
	gc.SetPen(*wxTRANSPARENT_PEN);
	for (int i=0;i<3;i++) { // estela
		const double off = px((i-1)*7), len = px(i==1?104:70);
		wxGraphicsPath tail = gc.CreatePath();
		tail.MoveToPoint(sx+off*0.4, sy+off-px(2.5)); tail.AddLineToPoint(sx-len, sy+len*0.30+off);
		tail.AddLineToPoint(sx+off*0.4, sy+off+px(2.5)); tail.CloseSubpath();
		gc.SetBrush(gc.CreateLinearGradientBrush(sx,sy,sx-len,sy+len*0.30,wxColour(34,211,238,i==1?230:150),wxColour(139,92,246,0)));
		gc.FillPath(tail);
	}
	wxGraphicsPath estrella = gc.CreatePath();
	const double R = px(14), m = px(3.4);
	estrella.MoveToPoint(sx,sy-R); estrella.AddLineToPoint(sx+m,sy-m); estrella.AddLineToPoint(sx+R,sy);
	estrella.AddLineToPoint(sx+m,sy+m); estrella.AddLineToPoint(sx,sy+R); estrella.AddLineToPoint(sx-m,sy+m);
	estrella.AddLineToPoint(sx-R,sy); estrella.AddLineToPoint(sx-m,sy-m); estrella.CloseSubpath();
	gc.SetBrush(wxBrush(dark?wxColour(253,224,71):wxColour(245,158,11)));
	gc.FillPath(estrella);

	gc.PopState();
}

void mxSplashScreen::OnPaint(wxPaintEvent& WXUNUSED(evt)) {
	wxPaintDC dc(this);
	std::unique_ptr<wxGraphicsContext> gc(wxGraphicsContext::Create(dc));
	if (!gc) return;
	gc->SetCompositionMode(wxCOMPOSITION_SOURCE);
	gc->SetBrush(wxBrush(wxColour(0,0,0,0)));
	gc->DrawRectangle(0,0,GetClientSize().x,GetClientSize().y);
	gc->SetCompositionMode(wxCOMPOSITION_OVER);
	NovaDrawCard(*gc, m_icon, 22);

	auto px = [](double v) { return v*UiDpiFactor(); };
	const double w = px(640), h = px(360);
	wxColour cyan(34,211,238), violet(139,92,246);
	// progreso
	double p = std::min(1.0, (wxGetLocalTimeMillis()-m_start).ToDouble()/SPLASH_MS);
	gc->SetPen(*wxTRANSPARENT_PEN);
	gc->SetBrush(wxBrush(wxColour(125,160,255,45)));
	const double bx = px(44), bw = w-2*bx, by = h-px(18), bh = px(5);
	gc->DrawRoundedRectangle(bx,by,bw,bh,bh/2);
	gc->SetBrush(gc->CreateLinearGradientBrush(bx,0,bx+bw,0,cyan,violet));
	gc->DrawRoundedRectangle(bx,by,std::max(bh,bw*p),bh,bh/2);
}

void mxSplashScreen::OnTimer(wxTimerEvent &evt) {
	if (wxGetLocalTimeMillis()-m_start >= SPLASH_MS) DestroyNow();
	else Refresh(false);
}

// En Wayland STAY_ON_TOP se ignora: como ventana hija queda sobre la principal
void mxSplashScreen::KeepAbove(wxWindow *parent) {
#ifdef __WXGTK__
	gtk_window_set_transient_for((_GtkWindow*)GetHandle(), (_GtkWindow*)parent->GetHandle());
#endif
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

