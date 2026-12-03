#include "mxHtmlWindow.h"
#include <wx/msgdlg.h>
#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/menu.h>
#include "ui_scale.h"

BEGIN_EVENT_TABLE(mxHtmlWindow,wxHtmlWindow)
	EVT_RIGHT_DOWN(mxHtmlWindow::OnRightClick)
	EVT_MENU(wxID_COPY,mxHtmlWindow::OnCopy)
	EVT_MOUSEWHEEL(mxHtmlWindow::OnWheel)
END_EVENT_TABLE()
	


mxHtmlWindow::mxHtmlWindow(wxWindow *parent, wxWindowID id, wxPoint  pos, wxSize size): wxHtmlWindow (parent,id,pos,size ) {
	ApplyZoom();
}

void mxHtmlWindow::ApplyZoom() {
	SetStandardFonts(int(UiTextPoints()*UiPaneZoom("quick_html")/100.0+0.5), UiFont().GetFaceName());
}

void mxHtmlWindow::StepZoom(int steps) {
	UiStepPaneZoom("quick_html",steps);
	ApplyZoom();
}

void mxHtmlWindow::OnWheel(wxMouseEvent &evt) {
	if (evt.ControlDown() && evt.GetWheelRotation()) StepZoom(evt.GetWheelRotation()>0?1:-1);
	else evt.Skip();
}

// wxHtmlWindow no sigue el tema GTK: en oscuro se le imponen los colores en el <body>
bool mxHtmlWindow::SetPage(const wxString &source) {
	// la ayuda original encuadra cada pagina con dos reglas dobles: queda una sola
	wxString page = source;
	page.Replace("<HR>\r\n<HR>", "<HR>");
	page.Replace("<HR>\n<HR>", "<HR>");
	if (!config->use_dark_theme) return wxHtmlWindow::SetPage(page);
	const wxString body = "<body bgcolor=\"#202326\" text=\"#e2e8f0\" link=\"#60afff\">";
	wxString html = page, lower = page.Lower();
	int from = lower.Find("<body");
	if (from!=wxNOT_FOUND) {
		size_t to = lower.find('>', from);
		if (to!=wxString::npos) html.replace(from, to-from+1, body);
	} else html = body + html;
	SetBackgroundColour(wxColour(32,35,38));
	return wxHtmlWindow::SetPage(html);
}

void mxHtmlWindow::OnRightClick (wxMouseEvent & evt) {
	wxMenu menu; 
	menu.Append(wxID_COPY,"Copiar");
	PopupMenu(&menu);
}

void mxHtmlWindow::OnCopy (wxCommandEvent & evt) {
	if (SelectionToText()=="") SelectAll();
	wxTheClipboard->Open();
	wxTheClipboard->SetData(new wxTextDataObject(SelectionToText()));
	wxTheClipboard->Close();
}

