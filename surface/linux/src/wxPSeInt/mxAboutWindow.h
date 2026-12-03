#ifndef MX_ABOUT_WINDOW_H
#define MX_ABOUT_WINDOW_H

#include <wx/dialog.h>
#include <wx/bitmap.h>

class mxAboutWindow : public wxDialog {
	wxBitmap m_icon;
	wxString VersionInfo(); ///< lo que copia "Copiar informacion"
	static mxAboutWindow *the_about_win;
public:
	mxAboutWindow(wxWindow *parent);
	~mxAboutWindow();
	static void Run(wxWindow *parent);
};

#endif
