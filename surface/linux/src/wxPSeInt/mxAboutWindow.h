#ifndef MX_ABOUT_WINDOW_H
#define MX_ABOUT_WINDOW_H

#include <wx/dialog.h>
#include <wx/bitmap.h>

class mxHtmlWindow;

class mxAboutWindow : public wxDialog {
	wxString version_info;
	wxBitmap m_icon;
	mxHtmlWindow *html;
	wxString GetVersion(wxString exe);
	wxString MakePageText(bool full);
	static mxAboutWindow *the_about_win;
public:
	mxAboutWindow(wxWindow *parent);
	~mxAboutWindow();
	static void Run(wxWindow *parent);
};

#endif
