#include "mxArt.h"
#include "mxUtils.h"

#include <wx/dcmemory.h>
#include <wx/settings.h>
#include <wx/button.h>
#include <wx/msgdlg.h>
#include "ConfigManager.h"
#include "ui_scale.h"
#include <wx/textctrl.h>
#include <wx/sizer.h>
#include <iostream>
	
mxArt *bitmaps = NULL;

mxArt::mxArt(wxString img_dir) {
	
	wxString bpath  = DIR_PLUS_FILE_2(config->images_path,"bot",config->big_icons?"24":"16");
	buttons.ok      = new wxBitmap(UiBitmap(DIR_PLUS_FILE(bpath,_T("aceptar.png"))));
	buttons.cancel  = new wxBitmap(UiBitmap(DIR_PLUS_FILE(bpath,_T("cancelar.png"))));
	buttons.help    = new wxBitmap(UiBitmap(DIR_PLUS_FILE(bpath,_T("ayuda.png"))));
	buttons.find    = new wxBitmap(UiBitmap(DIR_PLUS_FILE(bpath,_T("buscar.png"))));
	buttons.replace = new wxBitmap(UiBitmap(DIR_PLUS_FILE(bpath,_T("remplazar.png"))));
	buttons.options = new wxBitmap(UiBitmap(DIR_PLUS_FILE(bpath,_T("opciones.png"))));
	buttons.load    = new wxBitmap(UiBitmap(DIR_PLUS_FILE(bpath,_T("abrir.png"))));
	buttons.save    = new wxBitmap(UiBitmap(DIR_PLUS_FILE(bpath,_T("guardar.png"))));
	buttons.eval    = new wxBitmap(UiBitmap(DIR_PLUS_FILE(bpath,_T("eval.png"))));
	
}


mxArt::~mxArt() {
	delete buttons.ok;
	delete buttons.cancel;
	delete buttons.help;
	delete buttons.replace;
	delete buttons.find;
	delete buttons.options;
	
//	delete icons.info;
//	delete icons.error;
//	delete icons.warning;
//	delete icons.question;
}
