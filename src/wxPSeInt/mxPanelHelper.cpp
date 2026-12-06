#include "mxPanelHelper.h"
#include "mxMainWindow.h"
#include <wx/settings.h>
#include <wx/dcclient.h>
#include "ConfigManager.h"
#include "ui_scale.h"

BEGIN_EVENT_TABLE(mxPanelHelper,wxPanel)
	EVT_ENTER_WINDOW(mxPanelHelper::OnEnter)
	EVT_LEAVE_WINDOW(mxPanelHelper::OnLeave)
	EVT_PAINT(mxPanelHelper::OnPaint)
	EVT_LEFT_DOWN(mxPanelHelper::OnClick)
END_EVENT_TABLE()
	
mxPanelHelper::mxPanelHelper(wxWindow *parent, wxWindowID id, wxString bitmap, wxString label, bool horizontal)
	: wxPanel(parent,wxID_ANY,wxDefaultPosition,wxDefaultSize),
	  font(UiSideFont())
{
	
//	if (config->big_icons) font.SetPointSize(font.GetPointSize()*1.4);
	this->label=label;
	mid=id; selected=false;
	this->horizontal=horizontal;
	
	// el icono de la franja sale de la barra (24 o 32): se lleva al tamanio de los laterales (16 o 24)
	const double extra = horizontal ? UI_SIDE*(config->big_icons?24./32:16./24) : UI_SIDE;
	bmp = UiBitmap(bitmap, extra, parent->GetContentScaleFactor());
	
	wxClientDC dc(this);
	dc.SetFont(font);
	wxSize text_size = dc.GetTextExtent(label);
	
	wxSize size ( int(bmp.GetScaledWidth())+6, int(bmp.GetScaledHeight())+8+text_size.GetWidth()+10 );
	text_x = (size.GetWidth()+text_size.GetHeight())/2;
#ifdef __WIN32__
	text_x+=2;
#endif
	
	if (horizontal) {
		size = wxSize( int(bmp.GetScaledWidth())+text_size.GetWidth()+16,
		               std::max(int(bmp.GetScaledHeight()),text_size.GetHeight())+6 );
		text_x = int(bmp.GetScaledWidth())+10;
	}
	SetMinSize(size);
	SetSize(size);
}

void mxPanelHelper::OnEnter(wxMouseEvent &evt) { 
	selected=true; Refresh(); 
}

void mxPanelHelper::OnLeave(wxMouseEvent &evt) { 
	selected=false; Refresh(); 
}

void mxPanelHelper::OnClick(wxMouseEvent &evt) {
	wxCommandEvent cmd(wxEVT_COMMAND_BUTTON_CLICKED,mid);
	main_window->GetEventHandler()->ProcessEvent(cmd);
}

void mxPanelHelper::OnPaint(wxPaintEvent &evt) {
	wxPaintDC dc(this);
	PrepareDC(dc);
	dc.SetBackground(wxSystemSettings::GetColour(selected?wxSYS_COLOUR_BTNHILIGHT:wxSYS_COLOUR_FRAMEBK));
	dc.Clear();
	dc.SetFont(font);
	dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
	if (horizontal) {
		const int h = GetClientSize().GetHeight();
		dc.DrawBitmap(bmp,4,(h-int(bmp.GetScaledHeight()))/2,true);
		dc.DrawText(label,text_x,(h-dc.GetTextExtent(label).GetHeight())/2);
		return;
	}
	dc.DrawBitmap(bmp,3,4,true);
	dc.DrawRotatedText(label,text_x,int(bmp.GetScaledHeight())+10,270);
}
