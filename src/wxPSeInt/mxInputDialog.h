#ifndef MXINPUTDIALOG_H
#define MXINPUTDIALOG_H
#include <wx/dialog.h>

class wxCheckBox;
class wxTextCtrl;
class mxInputDialog : public wxDialog {
private:
	wxCheckBox *m_check_use, *m_check_partial;
	wxTextCtrl *m_values;
	wxString m_old_values;
protected:
public:
	mxInputDialog(wxWindow *parent);
	void Show();
	void OnCheckUse(wxCommandEvent &evt);
	void OnButtonOk(wxCommandEvent &evt);
	void OnButtonCancel(wxCommandEvent &evt);
	void OnButtonLoad(wxCommandEvent &evt);
	void OnButtonSave(wxCommandEvent &evt);
	bool HasInput();
	bool IsPartial();
	wxString GetInput();
	/// menu Nova: las entradas quedan guardadas por algoritmo (ruta del archivo) para repetirlas
	void Remember(const wxString &source_path);
	bool Restore(const wxString &source_path); ///< false si no habia nada guardado
	static bool Saved(const wxString &source_path);
	DECLARE_EVENT_TABLE();
};

#endif

