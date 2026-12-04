#ifndef MXSPLASHSCREEN_H
#define MXSPLASHSCREEN_H
#include <wx/frame.h>
#include <wx/bitmap.h>
#include <wx/timer.h>

/**
* @brief Ventana sin marco y siempre visible para mostrar un png como splash
**/
class mxSplashScreen : public wxFrame {
private:
	wxBitmap m_icon;
	wxLongLong m_start;
	wxTimer m_timer;
public:
	mxSplashScreen();
	void OnPaint(wxPaintEvent& WXUNUSED(evt));
	void OnMouse(wxMouseEvent &evt);
	void OnTimer(wxTimerEvent &evt); 
	void OnClose(wxCloseEvent &evt);
	void DestroyNow();
	void KeepAbove(wxWindow *parent);
	DECLARE_EVENT_TABLE();
};

extern mxSplashScreen *splash_screen;

class wxGraphicsContext;
// tarjeta de 640x360 (por el factor de DPI) que usan el splash y "Acerca de"
// header: solo la cabecera (icono, nombre y subtitulo), sin textos de version
const int NOVA_HEADER_H = 240;
void NovaDrawCard(wxGraphicsContext &gc, const wxBitmap &icon, double radius, bool header = false);

#endif

