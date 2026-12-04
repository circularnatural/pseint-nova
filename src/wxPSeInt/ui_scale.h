// Escalado de la interfaz (DPI de la pantalla x zoom elegido por el usuario).
#ifndef UI_SCALE_H
#define UI_SCALE_H
#include <algorithm>
#include <cstdlib>
#include <string>
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/font.h>
#include <wx/app.h>
#include <wx/utils.h>
#include <wx/window.h>
#include <wx/dcscreen.h>
#include <wx/display.h>
#include <wx/filename.h>
#include <wx/settings.h>
#include "ConfigManager.h"
#include "nova_x11.h"

#ifdef __WXGTK__
// en X11 el DPI real esta en Xft.dpi; wxScreenDC no lo refleja
extern "C" { struct _XDisplay; _XDisplay *XOpenDisplay(const char*); char *XGetDefault(_XDisplay*,const char*,const char*); int XCloseDisplay(_XDisplay*); }
extern "C" { struct _GdkDisplay; _GdkDisplay *gdk_display_get_default(void); const char *gdk_display_get_name(_GdkDisplay*); }
inline bool UiOnWayland() {
	_GdkDisplay *gd = gdk_display_get_default();
	const char *name = gd ? gdk_display_get_name(gd) : nullptr;
	return name && std::string(name).compare(0,7,"wayland")==0;
}
inline double UiXftDpi() {
	double dpi = 0;
	if (_XDisplay *d = XOpenDisplay(nullptr)) {
		if (const char *v = XGetDefault(d,"Xft","dpi")) dpi = atof(v);
		XCloseDisplay(d);
	}
	return dpi;
}
inline double UiReadDpi() {
	// en Wayland el compositor ya escala la ventana: usar Xft.dpi escalaria dos veces
	if (UiOnWayland()) return 96;
	double dpi = UiXftDpi();
	return dpi > 0 ? dpi : wxScreenDC().GetPPI().y;
}
#else
inline double UiReadDpi() { return wxScreenDC().GetPPI().y; }
inline bool UiOnWayland() { return false; }
inline double UiXftDpi() { return 0; }
#endif

inline double UiDpiFactor() {
	static const double f = UiReadDpi() / 96.0;
	return f > 0 ? f : 1.0;
}

// area util de la pantalla en uso: la de la ventana, o la del puntero si todavia no hay ventana
inline wxRect UiArea(const wxWindow *w = nullptr) {
	if (!w && wxTheApp) w = wxTheApp->GetTopWindow();
	int n = w ? wxDisplay::GetFromWindow(w) : wxDisplay::GetFromPoint(wxGetMousePosition());
	return wxDisplay(n==wxNOT_FOUND ? 0u : unsigned(n)).GetClientArea();
}

// zoom recomendado segun el alto util en medidas logicas (720p/1080p: 100, 1440p: 125, 4K sin escalar: 170)
inline long UiAutoZoom() {
	double h = UiArea().GetHeight() / UiDpiFactor();
	return h<1250 ? 100 : (h<1850 ? 125 : 170);
}

inline double UiFactor() { return UiDpiFactor() * config->ui_zoom / 100.0; }

inline int UiPx(int logical) { return int(logical * UiFactor() + 0.5); }

// Texto de menus, dialogos, paneles y ayuda: 9 pt x zoom x tamano de texto
inline double UiTextScale() { return config->ui_zoom / 100.0 * config->ui_text / 100.0; }
inline int UiTextPoints() { return int(9 * UiTextScale() + 0.5); }
inline int UiTextPx(double logical) { return int(logical * UiDpiFactor() * UiTextScale() + 0.5); }

// En tema oscuro la tinta azul-negra de los dibujos no se ve: se aclara al cargar
inline void UiDarken(wxImage &img, const wxString &path) {
	bool func = path.EndsWith("/funcion.png") && path.Contains("/inst/");
	bool para = path.EndsWith("/para.png") && path.Contains("/inst/");
	bool inst = path.Contains("/inst/"); // adentro de las figuras blancas el azul no se toca
	int w = img.GetWidth(), h = img.GetHeight();
	bool disco = path.EndsWith("/guardar_como.png"); // el circulo blanco del lapiz ensucia en oscuro
	unsigned char *d = img.GetData();
	for (int y=0;y<h;y++) for (int x=0;x<w;x++) {
		unsigned char *c = d+3*(y*w+x);
		if (disco && c[0]>120 && c[2]>120 && std::max(c[0],std::max(c[1],c[2]))-std::min(c[0],std::min(c[1],c[2]))<40) { c[0]=35; c[1]=38; c[2]=41; }
		else if (c[0]<70 && c[1]<85 && c[2]<110) { c[0]=203; c[1]=213; c[2]=225; }
		else if (c[0]>90 && c[0]<180 && c[1]<70 && c[2]<70) { c[0]=252; c[1]=129; c[2]=129; } // rojo oscuro
		else if (!inst && c[2]>150 && c[0]<90 && c[1]<140) { c[0]=96; c[1]=175; c[2]=255; } // azul
		else if (!inst && c[1]>110 && c[1]<190 && c[0]<60 && c[2]<110) { c[0]=74; c[1]=222; c[2]=128; } // verde
		// texto azul dibujado sobre el fondo (no dentro de una figura blanca)
		else if ((func || (para && x<w*42/100)) && c[2]>150 && c[0]<90 && c[1]<130) { c[0]=125; c[1]=180; c[2]=255; }
	}
}

// Breeze-Dark solo si esta instalado; si no, la variante oscura de Adwaita
inline bool UiHasBreeze() {
	return wxFileName::DirExists("/usr/share/themes/Breeze-Dark")
		|| wxFileName::DirExists(wxFileName::GetHomeDir()+"/.themes/Breeze-Dark")
		|| wxFileName::DirExists(wxFileName::GetHomeDir()+"/.local/share/themes/Breeze-Dark");
}

#ifdef __WXGTK__
extern "C" { struct _GtkSettings; _GtkSettings *gtk_settings_get_default(void); void g_object_set(void*, const char*, ...); }

extern "C" { struct _GdkScreen; _GdkScreen *gdk_screen_get_default(void); struct _GtkCssProvider; _GtkCssProvider *gtk_css_provider_new(void);
	int gtk_css_provider_load_from_data(_GtkCssProvider*, const char*, long, void*); void gtk_style_context_add_provider_for_screen(_GdkScreen*, void*, unsigned int); }
// menus, dialogos y paneles los dibuja GTK: se le pide la variante del tema para este programa
// valor de GTK_THEME: lo hereda el programa reiniciado, la terminal y el editor de diagramas
inline const char *UiGtkTheme(bool dark) {
	if (config->nova_contrast) return dark ? "HighContrastInverse" : "HighContrast";
	return !dark ? "Adwaita:light" : UiHasBreeze() ? "Breeze-Dark" : "Adwaita:dark";
}

inline void UiApplyTheme(bool dark) {

	// con el relleno de Adwaita los ultimos botones de la barra no entran en una ventana de 800 px
	static bool css_done = false;
	if (!css_done && gdk_screen_get_default()) {
		_GtkCssProvider *css = gtk_css_provider_new();
		gtk_css_provider_load_from_data(css, "toolbar toolbutton button { padding: 3px 1px; min-width: 0; min-height: 0; }", -1, nullptr);
		gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), css, 600); // prioridad "application"
		css_done = true;
	}
	if (_GtkSettings *s = gtk_settings_get_default()) {
		const char *name = config->nova_contrast ? UiGtkTheme(dark) : dark && UiHasBreeze() ? "Breeze-Dark" : "Adwaita";
		g_object_set(s, "gtk-theme-name", name, "gtk-application-prefer-dark-theme", dark?1:0, (const char*)nullptr);
		// menus, desplegables y dialogos usan la misma medida que los paneles
		wxString font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFaceName();
		font << " " << UiTextPoints();
		g_object_set(s, "gtk-font-name", (const char*)font.utf8_str(), (const char*)nullptr);
	}
}
#else
inline const char *UiGtkTheme(bool) { return ""; } // el tema por GTK_THEME es solo de GTK
inline void UiApplyTheme(bool) {}
#endif

// Las imagenes de imgs-hd estan guardadas a 4 veces su tamano logico (las de la barra, a 8)
inline wxBitmap UiBitmap(const wxString &path, double extra = 1.0, double device = 1.0) {
	wxImage img;
	if (!wxFileName::FileExists(path) || !img.LoadFile(path, wxBITMAP_TYPE_PNG)) return wxNullBitmap;
	double f = std::min(1.0, UiFactor() * extra / 4.0); // nunca ampliar: pixela
	wxString p = path; p.Replace("\\", "/");
	// estas carpetas estan a 8x: alcanzan para pantallas con escala 2
	bool hd8 = p.Contains("/tools/") || p.Contains("/inst/") || p.Contains("/panels/") || p.Contains("/paso/");
	if (hd8) f = UiFactor() * extra / 8.0;
	if (p.Contains("/menu/")) {
		f = UiDpiFactor() * 0.8 / 4.0; // la barra de menus la dibuja Windows y no tiene zoom
	} else if (p.Contains("/inst/")) {
		// los 9 botones de comandos tienen que entrar en el alto de la pantalla
		double max_h = UiArea().GetHeight() * 0.088;
		if (img.GetHeight() * f > max_h) f = max_h / img.GetHeight();
	}
	if (config->use_dark_theme && !p.Contains("/vars/")) UiDarken(img, p); // las etiquetas de variables ya traen su fondo
	f = std::min(1.0, f * device);
	img.Rescale(std::max(1, int(img.GetWidth() * f + 0.5)), std::max(1, int(img.GetHeight() * f + 0.5)), wxIMAGE_QUALITY_HIGH);
	// device>1: mas pixeles para el mismo tamano logico (pantallas escaladas en Wayland)
	return wxBitmap(img, -1, device);
}

// Fuente de la interfaz (9 pt) escalada
inline wxFont UiFont() {
	wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
	font.SetPixelSize(wxSize(0, UiTextPx(12)));
	return font;
}

// Zoom propio de cada panel (botones - + de su cabecera o Ctrl+rueda), en %
inline int UiPaneZoom(const wxString &name) {
	wxString all = ";" + config->pane_zoom, key = ";" + name + ":";
	int at = all.Find(key);
	long z = 100;
	if (at!=wxNOT_FOUND) all.Mid(at+key.Len()).BeforeFirst(';').ToLong(&z);
	return int(std::max(60L, std::min(250L, z)));
}

inline void UiStepPaneZoom(const wxString &name, int steps) {
	int z = std::max(60, std::min(250, UiPaneZoom(name) + 10*steps));
	wxString all = ";" + config->pane_zoom, key = ";" + name + ":";
	int at = all.Find(key);
	if (at!=wxNOT_FOUND) all = all.Left(at+1) + all.Mid(at+key.Len()).AfterFirst(';');
	config->pane_zoom = all.Mid(1) + name + ":" + wxString::Format("%d;",z);
}

// Las barras laterales (pestanas y panel de comandos) van mas grandes que el resto
constexpr double UI_SIDE = 1.5;
inline wxFont UiSideFont() {
	wxFont font = UiFont();
	font.SetPixelSize(wxSize(0, UiTextPx(12*UI_SIDE)));
	return font;
}

// Tamano en puntos de las fuentes del editor (Windows ya aplica el DPI)
inline double UiPoints(long points) { return points * config->ui_zoom / 100.0; }

#endif
