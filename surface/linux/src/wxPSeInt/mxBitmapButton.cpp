#include <wx/dcmemory.h>
#include <wx/settings.h>
#include "mxBitmapButton.h"
#include "mxUtils.h"
#include "ConfigManager.h"
#include "ui_scale.h"

#if defined(__APPLE__) || defined(__WIN32__)
wxColour *mxBitmapButton::background_colour = NULL;
#endif

mxBitmapButton::mxBitmapButton(wxWindow *parent, wxWindowID id, wxBitmap *abmp, wxString atext, wxSize size) : wxBitmapButton(parent,id,mxBitmapButton::GenerateButtonImage(atext,abmp),wxDefaultPosition,size) {
	bmp = abmp;
	text = atext;
}

wxBitmap mxBitmapButton::GenerateButtonImage(wxString text, wxBitmap *bmp, wxString widest) {
	wxColour back_color = wxSystemSettings::GetColour( wxSYS_COLOUR_BTNFACE );
	text.Replace("&","");
	wxFont font = UiSideFont();
	int tw = 0, th = 0;
	{
		wxBitmap probe(1,1); wxMemoryDC mdc(probe); mdc.SetFont(font);
		mdc.GetTextExtent(text,&tw,&th);
		int ww = 0, wh = 0;
		if (!widest.IsEmpty()) mdc.GetTextExtent(widest,&ww,&wh);
		if (ww>tw) tw = ww;
	}
	int gap = UiPx(6), bw = bmp->IsOk() ? int(bmp->GetScaledWidth()) : 0, bh = bmp->IsOk() ? int(bmp->GetScaledHeight()) : 0;
	double scale = bmp->IsOk() ? bmp->GetScaleFactor() : 1.0;
	wxBitmap full;
	full.CreateScaled(bw+tw+3*gap, (bh>th?bh:th)+2, 24, scale);
	{
		wxMemoryDC dc(full);
		dc.SetBackground(wxBrush(back_color));
		dc.Clear();
		if (bmp->IsOk()) dc.DrawBitmap(*bmp, gap, (int(full.GetScaledHeight())-bh)/2, true);
		dc.SetFont(font);
		dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
		dc.DrawText(text, bw+2*gap, (int(full.GetScaledHeight())-th)/2);
	}
	full.SetMask(new wxMask(full,back_color));
	return full;
}

