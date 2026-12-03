// Cruces de cierre, titulos de panel y pestanas a la escala de la interfaz
#ifndef UI_ART_H
#define UI_ART_H
#include <wx/aui/aui.h>
#include <cmath>
#include "ui_scale.h"
#include <map>

// Escala la letra de un panel y sus controles, partiendo siempre de la original
inline void UiZoomWindow(wxWindow *w, int percent) {
	static std::map<wxWindow*,wxFont> base;
	if (!base.count(w)) base[w] = w->GetFont();
	wxFont font = base[w];
	font.SetFractionalPointSize(font.GetFractionalPointSize()*percent/100.0);
	w->SetFont(font);
	for (wxWindow *child : w->GetChildren()) UiZoomWindow(child, percent);
	w->Layout();
	w->Refresh();
}

// Cruz con transparencia real (con mascara quedaba un borde de color)
inline wxBitmap UiCloseBitmap(const wxColour &colour) {
	static wxBitmap cache;
	static unsigned long cached = 0;
	if (cache.IsOk() && cached==colour.GetRGB()) return cache; // se pide en cada repintado
	int s = UiPx(16);
	double m = s/5.0, half = std::max(2.0, s/9.0)/2;
	wxImage img(s,s);
	img.SetRGB(wxRect(0,0,s,s), colour.Red(), colour.Green(), colour.Blue());
	img.InitAlpha();
	for (int y=0;y<s;y++) for (int x=0;x<s;x++) {
		double px = x+0.5, py = y+0.5, a = 0;
		if (px>=m && px<=s-m && py>=m && py<=s-m) {
			double d = std::min(std::abs(px-py), std::abs(px+py-s)) / 1.41421356;
			a = std::max(0.0, std::min(1.0, half+0.5-d));
		}
		img.SetAlpha(x,y,(unsigned char)(a*255));
	}
	cached = colour.GetRGB();
	return cache = wxBitmap(img);
}

// Flecha de la lista de pestanas: mismo trazo suave que la cruz de cierre
inline wxBitmap UiChevronBitmap(const wxColour &colour) {
	static wxBitmap cache;
	static unsigned long cached = 0;
	if (cache.IsOk() && cached==colour.GetRGB()) return cache;
	const int s = UiPx(16);
	const double half = std::max(2.0, s/9.0)/2, ax = s*0.22, ay = s*0.38, bx = s*0.5, by = s*0.66;
	wxImage img(s,s);
	img.SetRGB(wxRect(0,0,s,s), colour.Red(), colour.Green(), colour.Blue());
	img.InitAlpha();
	for (int y=0;y<s;y++) for (int x=0;x<s;x++) {
		const double px = std::min(x+0.5, s-x-0.5), py = y+0.5; // espejada en el eje vertical
		const double u = std::max(0.0, std::min(1.0, ((px-ax)*(bx-ax)+(py-ay)*(by-ay)) / ((bx-ax)*(bx-ax)+(by-ay)*(by-ay))));
		const double d = std::hypot(px-ax-u*(bx-ax), py-ay-u*(by-ay));
		img.SetAlpha(x,y,(unsigned char)(std::max(0.0, std::min(1.0, half+0.5-d))*255));
	}
	cached = colour.GetRGB();
	return cache = wxBitmap(img);
}

// Se impone en cada dibujo: al cambiar el tema, wx restaura sus cruces y fuentes chicas
#include <wx/control.h>

class UiDockArt : public wxAuiDefaultDockArt {
	void Apply() {
		m_activeCloseBitmap = m_inactiveCloseBitmap = UiCloseBitmap(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
		m_captionFont = UiSideFont();
	}
public:
	struct Zoom { wxRect minus, plus; };
	std::map<wxString,Zoom> zoom; // por nombre de panel
	static bool HasZoom(const wxString &name) {
		return name=="quick_html" || name=="results_tree" || name=="desktop_test_panel" || name.StartsWith("zoom:");
	}
	std::map<wxWindow*,bool> zoomable; // paneles sin nombre fijo
	UiDockArt() {
		Apply();
		SetMetric(wxAUI_DOCKART_CAPTION_SIZE, UiPx(26));
		SetMetric(wxAUI_DOCKART_PANE_BUTTON_SIZE, UiPx(20));
	}
	void DrawCaption(wxDC &dc, wxWindow *w, const wxString &text, const wxRect &rect, wxAuiPaneInfo &pane) override {
		Apply();
		if (!HasZoom(pane.name) && !zoomable.count(pane.window)) { wxAuiDefaultDockArt::DrawCaption(dc,w,text,rect,pane); return; }
		// el titulo se recorta antes de llegar a los botones
		dc.SetFont(m_captionFont);
		int taken = ButtonsWidth(pane);
		wxAuiDefaultDockArt::DrawCaption(dc,w,wxEmptyString,rect,pane);
		wxString title = wxControl::Ellipsize(text,dc,wxELLIPSIZE_END,std::max(0,rect.width-taken-UiPx(6)));
		dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
		dc.DrawText(title, rect.x+UiPx(4), rect.y+(rect.height-dc.GetCharHeight())/2);
		int side = UiPx(20), used = (pane.HasCloseButton()?side:0) + (pane.HasMaximizeButton()?side:0) + UiPx(8);
		Zoom z;
		z.plus = wxRect(rect.GetRight()-used-side, rect.y+(rect.height-side)/2, side, side);
		z.minus = z.plus; z.minus.x -= side+UiPx(4);
		wxColour ink = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT);
		dc.SetPen(wxPen(ink, std::max(2,UiPx(2))));
		int arm = side/4;
		for (const wxRect &r : { z.minus, z.plus }) dc.DrawLine(r.x+r.width/2-arm, r.y+r.height/2, r.x+r.width/2+arm, r.y+r.height/2);
		dc.DrawLine(z.plus.x+side/2, z.plus.y+side/2-arm, z.plus.x+side/2, z.plus.y+side/2+arm);
		zoom[pane.name] = z;
	}
	// ancho de los botones de la cabecera: - + , maximizar y cerrar
	static int ButtonsWidth(const wxAuiPaneInfo &pane) {
		int side = UiPx(20);
		return 2*side + UiPx(12) + (pane.HasCloseButton()?side:0) + (pane.HasMaximizeButton()?side:0);
	}
	void DrawPaneButton(wxDC &dc, wxWindow *w, int button, int state, const wxRect &rect, wxAuiPaneInfo &pane) override {
		if (button!=wxAUI_BUTTON_CLOSE) { wxAuiDefaultDockArt::DrawPaneButton(dc,w,button,state,rect,pane); return; }
		wxBitmap x = UiCloseBitmap(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
		dc.DrawBitmap(x, rect.x+(rect.width-x.GetWidth())/2, rect.y+(rect.height-x.GetHeight())/2, true);
	}
};

class UiTabArt : public wxAuiGenericTabArt {
	void Apply() {
		m_activeCloseBmp = m_disabledCloseBmp = UiCloseBitmap(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT)); // "disabled" es la que se ve en reposo
		m_normalFont = m_selectedFont = m_measuringFont = UiSideFont();
		m_activeWindowListBmp = m_disabledWindowListBmp = UiChevronBitmap(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
	}
public:
	int minus_id = wxID_NONE, plus_id = wxID_NONE; // botones propios de la barra de pestanas
	wxAuiTabArt *Clone() override { return new UiTabArt(*this); }
	void DrawButton(wxDC &dc, wxWindow *w, const wxRect &in, int id, int state, int orientation, wxRect *out) override {
		Apply();
		if (id!=minus_id && id!=plus_id) { wxAuiGenericTabArt::DrawButton(dc,w,in,id,state,orientation,out); return; }
		// - y + iguales a los de las cabeceras de panel
		const int side = UiPx(20), arm = side/4;
		const wxRect r(orientation==wxLEFT ? in.x : in.x+in.width-side-UiPx(4), in.y+(in.height-side)/2, side, side);
		const int cx = r.x+side/2, cy = r.y+side/2;
		dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT), std::max(2,UiPx(2))));
		dc.DrawLine(cx-arm, cy, cx+arm, cy);
		if (id==plus_id) dc.DrawLine(cx, cy-arm, cx, cy+arm);
		*out = wxRect(r.x, in.y, side+UiPx(4), in.height);
	}
	void DrawTab(wxDC &dc, wxWindow *w, const wxAuiNotebookPage &page, const wxRect &in, int close_state, wxRect *out_tab, wxRect *out_button, int *extent) override {
		Apply();
		wxAuiGenericTabArt::DrawTab(dc,w,page,in,close_state,out_tab,out_button,extent);
	}
	wxSize GetTabSize(wxDC &dc, wxWindow *w, const wxString &caption, const wxBitmapBundle &bmp, bool active, int close_state, int *extent) override {
		Apply();
		return wxAuiGenericTabArt::GetTabSize(dc,w,caption,bmp,active,close_state,extent);
	}
};
#endif
