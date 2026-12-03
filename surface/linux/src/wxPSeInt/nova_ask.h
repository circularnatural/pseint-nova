// Preguntas de PSeInt Nova: botones en espanol y en orden Si, No, Cancelar.
// wxMessageBox los muestra en ingles (no hay locale de wx) y con Cancelar en el medio (orden de GTK).
#ifndef NOVA_ASK_H
#define NOVA_ASK_H
#include <wx/artprov.h>
#include <wx/button.h>
#include <wx/dialog.h>
#include <wx/sizer.h>
#include <wx/statbmp.h>
#include <wx/stattext.h>

// mismos estilos y respuestas que wxMessageBox: wxYES_NO, wxCANCEL, wxICON_*; devuelve wxYES, wxNO o wxCANCEL
inline int NovaAsk(const wxString &message, const wxString &title, long style, wxWindow *parent,
                   const wxString &yes = wxString(), const wxString &no = wxString(), const wxString &cancel = wxString()) {
	wxDialog dialog(parent, wxID_ANY, title);
	wxBoxSizer *main = new wxBoxSizer(wxVERTICAL), *top = new wxBoxSizer(wxHORIZONTAL), *buttons = new wxBoxSizer(wxHORIZONTAL);
	const wxArtID art = (style&wxICON_ERROR) ? wxART_ERROR : (style&(wxICON_WARNING|wxICON_EXCLAMATION)) ? wxART_WARNING : wxART_QUESTION;
	top->Add(new wxStaticBitmap(&dialog, wxID_ANY, wxArtProvider::GetBitmap(art, wxART_MESSAGE_BOX)), 0, wxRIGHT, 16);
	wxStaticText *text = new wxStaticText(&dialog, wxID_ANY, wxEmptyString);
	text->SetLabelText(message); // un "&" del texto no es un atajo
	top->Add(text, 1, wxALIGN_CENTER_VERTICAL);
	main->Add(top, 1, wxEXPAND|wxALL, 16);
	buttons->AddStretchSpacer();
	auto add = [&](int id, const wxString &label, int result) {
		wxButton *b = new wxButton(&dialog, id, label);
		b->Bind(wxEVT_BUTTON, [&dialog,result](wxCommandEvent &) { dialog.EndModal(result); });
		buttons->Add(b, 0, wxLEFT, 8);
		return b;
	};
	wxButton *first = add(wxID_YES, yes.empty() ? wxString::FromUTF8("S\xc3\xad") : yes, wxYES);
	add(wxID_NO, no.empty() ? wxString("No") : no, wxNO);
	if (style&wxCANCEL) add(wxID_CANCEL, cancel.empty() ? wxString("Cancelar") : cancel, wxCANCEL);
	main->Add(buttons, 0, wxEXPAND|wxLEFT|wxRIGHT|wxBOTTOM, 16);
	dialog.SetEscapeId((style&wxCANCEL) ? wxID_CANCEL : wxID_NO);
	dialog.SetSizerAndFit(main);
	first->SetDefault();
	first->SetFocus();
	dialog.CentreOnParent();
	const int result = dialog.ShowModal();
	if (result==wxYES || result==wxNO || result==wxCANCEL) return result;
	return (style&wxCANCEL) ? wxCANCEL : wxNO; // cerrada desde el marco
}
#endif
