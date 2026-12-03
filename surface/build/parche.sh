#!/bin/bash
# Aplica los cambios de escalado sobre el codigo de wxPSeInt (se ejecuta una sola vez)
set -e
export LC_ALL=C
cd /c/Dev/pseint-nitido/src/wxPSeInt
grep -q ui_zoom ConfigManager.h && { echo "ya aplicado"; exit 0; }

inc() { sed -i "0,/^#include \"ConfigManager.h\"/s//#include \"ConfigManager.h\"\n#include \"ui_scale.h\"/" "$1"
        grep -q '"ui_scale.h"' "$1" || sed -i '0,/^#include .*/s//&\n#include "ui_scale.h"/' "$1"; }
for f in mxUtils.cpp mxArt.cpp mxDebugWindow.cpp mxExportPreview.cpp mxHelpWindow.cpp mxMainWindow.cpp mxPanelHelper.cpp mxVarWindow.cpp mxBitmapButton.cpp mxSource.cpp mxStatusBar.cpp; do inc $f; done

# Configuracion propia (no pisa la del PSeInt original) y nuevo valor ui_zoom
sed -i 's|DIR_PLUS_FILE(home_dir,"config")|DIR_PLUS_FILE(home_dir,"config-nitido")|' ConfigManager.cpp
sed -i 's|^\(\s*\)bool big_icons;|&\n\1long ui_zoom;|' ConfigManager.h
sed -i 's|^\(\s*\)big_icons = OSDep::GetDPI()>=120;|&\n\1ui_zoom = 125;|' ConfigManager.cpp
sed -i 's|^\(\s*\)fil.AddLine(wxString("big_icons=")<<big_icons);|&\n\1fil.AddLine(wxString("ui_zoom=")<<ui_zoom);|' ConfigManager.cpp
sed -i 's|^\(\s*\)else if (key=="big_icons") big_icons=utils->IsTrue(value);|&\n\1else if (key=="ui_zoom") { value.ToLong(\&ui_zoom); if (ui_zoom<70) ui_zoom=70; if (ui_zoom>170) ui_zoom=170; }|' ConfigManager.cpp

# Carga de imagenes escaladas
sed -i -E 's/new wxBitmap\((.*), *wxBITMAP_TYPE_PNG\)/new wxBitmap(UiBitmap(\1))/' mxArt.cpp mxUtils.cpp
sed -i -E 's/([^w])wxBitmap\((DIR_PLUS_FILE.*|filename|cfile), ?wxBITMAP_TYPE_PNG\)/\1UiBitmap(\2)/g' mxUtils.cpp mxExportPreview.cpp mxHelpWindow.cpp mxMainWindow.cpp mxVarWindow.cpp
sed -i -E 's/new UiBitmap\(/new wxBitmap(UiBitmap(/; /new wxBitmap\(UiBitmap\(cfile\)[^)]/s/new wxBitmap\(UiBitmap\(cfile\)/new wxBitmap(UiBitmap(cfile))/' mxUtils.cpp
sed -i -E 's/(bmp_[a-z_0-9]+ *)\((DIR_PLUS_FILE\([^)]*\)), ?wxBITMAP_TYPE_PNG\)/\1(UiBitmap(\2))/' mxDebugWindow.cpp
sed -i 's|bmp.LoadFile(bitmap,wxBITMAP_TYPE_PNG);|bmp = UiBitmap(bitmap);|' mxPanelHelper.cpp
sed -i 's|font(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT))$|font(UiFont())|' mxPanelHelper.cpp

# Barra de herramientas y listas de iconos
sed -i 's|toolbar->SetToolBitmapSize(wxSize(isize,isize));|toolbar->SetToolBitmapSize(wxSize(UiPx(isize),UiPx(isize)));|' mxMainWindow.cpp
sed -i 's|wxImageList(isize,isize, true, 2)|wxImageList(UiPx(isize),UiPx(isize), true, 2)|' mxMainWindow.cpp
sed -i 's|wxImageList(isize,isize,true,img_files.GetCount())|wxImageList(UiPx(isize),UiPx(isize),true,img_files.GetCount())|' mxVarWindow.cpp
sed -i 's|^\(\s*\)results_root = results_tree_ctrl->AddRoot.*|\1results_tree_ctrl->SetFont(UiFont());\n&|' mxMainWindow.cpp
sed -i 's|^\(\s*\)tree->AssignImageList(imglist);|&\n\1tree->SetFont(UiFont());|' mxVarWindow.cpp
sed -i 's|^\(\s*\)notebook = new wxAuiNotebook.*|&\n\1notebook->SetFont(UiFont());|' mxMainWindow.cpp

# Fuentes del editor y barra de estado
sed -i 's|wxFontInfo(config->wx_font_size)|wxFontInfo(UiPoints(config->wx_font_size))|' mxSource.cpp
sed -i 's|wxFontInfo(1+config->wx_font_size-((fontStyle&mxSOURCE_SMALLER)?1:0))|wxFontInfo(UiPoints(1+config->wx_font_size-((fontStyle\&mxSOURCE_SMALLER)?1:0)))|' mxSource.cpp
sed -i 's|float fs = config->wx_font_size;|float fs = UiPoints(config->wx_font_size);|' mxSource.cpp
sed -i 's|font = wxFont(config->wx_font_size,|font = wxFont(int(UiPoints(config->wx_font_size)),|' mxStatusBar.cpp

# Botones con imagen y texto: el recuadro se calcula segun el contenido (antes 200x100 fijo)
start=$(grep -n '^wxBitmap mxBitmapButton::GenerateButtonImage' mxBitmapButton.cpp | cut -d: -f1)
head -n $((start-1)) mxBitmapButton.cpp > mxBitmapButton.head
cat > mxBitmapButton.body <<'EOF'
wxBitmap mxBitmapButton::GenerateButtonImage(wxString text, wxBitmap *bmp) {
	wxColour back_color = wxSystemSettings::GetColour( wxSYS_COLOUR_BTNFACE );
	text.Replace("&","");
	wxFont font = UiFont();
	int tw = 0, th = 0;
	{
		wxBitmap probe(1,1); wxMemoryDC mdc(probe); mdc.SetFont(font);
		mdc.GetTextExtent(text,&tw,&th);
	}
	int gap = UiPx(6), bw = bmp->IsOk() ? bmp->GetWidth() : 0, bh = bmp->IsOk() ? bmp->GetHeight() : 0;
	wxBitmap full(bw+tw+3*gap, (bh>th?bh:th)+2, 24);
	{
		wxMemoryDC dc(full);
		dc.SetBackground(wxBrush(back_color));
		dc.Clear();
		if (bmp->IsOk()) dc.DrawBitmap(*bmp, gap, (full.GetHeight()-bh)/2, true);
		dc.SetFont(font);
		dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
		dc.DrawText(text, bw+2*gap, (full.GetHeight()-th)/2);
	}
	full.SetMask(new wxMask(full,back_color));
	return full;
}

EOF
cat mxBitmapButton.head mxBitmapButton.body > mxBitmapButton.cpp; rm mxBitmapButton.head mxBitmapButton.body

# Menu y atajos de zoom
sed -i 's|^\(\s*\)mxID_LAST,|\1mxID_CONFIG_ZOOM_IN,\n\1mxID_CONFIG_ZOOM_OUT,\n\1mxID_CONFIG_ZOOM_RESET,\n&|' ids.h
sed -i 's|^\(\s*\)void OnConfigBigIcons(wxCommandEvent &evt);|&\n\1void OnConfigZoom(wxCommandEvent \&evt);\n\1wxString m_restart_command; ///< si no esta vacio, se ejecuta al cerrar (cambio de zoom)|' mxMainWindow.h
sed -i 's|^\(\s*\)EVT_MENU(mxID_CONFIG_BIG_ICONS, mxMainWindow::OnConfigBigIcons)|&\n\1EVT_MENU(mxID_CONFIG_ZOOM_IN, mxMainWindow::OnConfigZoom)\n\1EVT_MENU(mxID_CONFIG_ZOOM_OUT, mxMainWindow::OnConfigZoom)\n\1EVT_MENU(mxID_CONFIG_ZOOM_RESET, mxMainWindow::OnConfigZoom)|' mxMainWindow.cpp
sed -i 's|^\(\s*\)cfg->AppendSubMenu(cfg_pres,_Z("Presentaci.n"));|&\n\1utils->AddItemToMenu(cfg,mxID_CONFIG_ZOOM_IN, "Acercar interfaz\\tCtrl++","","");\n\1utils->AddItemToMenu(cfg,mxID_CONFIG_ZOOM_OUT, "Alejar interfaz\\tCtrl+-","","");\n\1utils->AddItemToMenu(cfg,mxID_CONFIG_ZOOM_RESET, "Zoom normal\\tCtrl+0","","");\n\1cfg->AppendSeparator();|' mxMainWindow.cpp
sed -i '/^void mxMainWindow::OnClose/,/wxExit();/ s|^\(\s*\)config->Save();\r\?$|&\n\1if (!m_restart_command.IsEmpty()) { wxExecute(m_restart_command, wxEXEC_ASYNC); m_restart_command.Clear(); }|' mxMainWindow.cpp
cat > zoom.body <<'EOF'

void mxMainWindow::OnConfigZoom(wxCommandEvent &evt) {
	long old_zoom = config->ui_zoom, zoom = old_zoom;
	if (evt.GetId()==mxID_CONFIG_ZOOM_IN) zoom += 15;
	else if (evt.GetId()==mxID_CONFIG_ZOOM_OUT) zoom -= 15;
	else zoom = 125;
	if (zoom<70) zoom = 70;
	if (zoom>170) zoom = 170;
	if (zoom==old_zoom) return;
	// los paneles se arman al iniciar, asi que se reinicia reabriendo los archivos guardados
	wxString command = wxString("\"")+wxStandardPaths::Get().GetExecutablePath()+"\"";
	for (unsigned int i=0;i<notebook->GetPageCount();i++) {
		mxSource *source = (mxSource*)(notebook->GetPage(i));
		if (!source->sin_titulo) command << " \"" << source->filename << "\"";
	}
	config->ui_zoom = zoom;
	m_restart_command = command;
	Close();
	if (!m_restart_command.IsEmpty()) { // se cancelo el cierre
		m_restart_command.Clear();
		config->ui_zoom = old_zoom;
	}
}
EOF
cat mxMainWindow.cpp zoom.body > mxMainWindow.new; mv mxMainWindow.new mxMainWindow.cpp; rm zoom.body
sed -i '0,/^#include "ui_scale.h"/s//&\n#include <wx\/stdpaths.h>/' mxMainWindow.cpp
echo "parche aplicado"
