// Tema "seguir al sistema" (menu Nova): 1 oscuro, 0 claro, -1 no se sabe.
// No usa wxWidgets para poder probarse solo (test/nova).
#ifndef NOVA_THEME_H
#define NOVA_THEME_H
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>

// respuesta del portal freedesktop (KDE, GNOME y otros): 1 oscuro, 2 claro, 0 sin preferencia
inline int NovaParsePortal(const std::string &out) {
	return out.find("uint32 1")!=std::string::npos ? 1 : out.find("uint32 2")!=std::string::npos ? 0 : -1;
}

// ~/.config/kdeglobals: color de fondo de las ventanas
inline int NovaParseKde(const std::string &text) {
	size_t p = text.find("[Colors:Window]");
	if (p==std::string::npos) return -1;
	const size_t end = text.find("\n[",p), key = text.find("\nBackgroundNormal=",p);
	if (key==std::string::npos || key>end) return -1;
	int r, g, b;
	if (sscanf(text.c_str()+key+18, "%d,%d,%d", &r, &g, &b)!=3) return -1;
	return r+g+b < 3*128 ? 1 : 0;
}

#ifndef _WIN32
inline std::string NovaRead(const char *command) {
	std::string out;
	if (FILE *f = popen(command,"r")) {
		char buf[256];
		while (fgets(buf,sizeof(buf),f)) out += buf;
		pclose(f);
	}
	return out;
}

inline int NovaSystemDark() {
	int dark = NovaParsePortal(NovaRead("gdbus call --session --timeout 2 --dest org.freedesktop.portal.Desktop"
		" --object-path /org/freedesktop/portal/desktop --method org.freedesktop.portal.Settings.Read"
		" org.freedesktop.appearance color-scheme 2>/dev/null"));
	if (dark!=-1) return dark;
	const char *home = getenv("HOME");
	std::ifstream fin(std::string(home?home:"")+"/.config/kdeglobals");
	dark = NovaParseKde(std::string(std::istreambuf_iterator<char>(fin), std::istreambuf_iterator<char>()));
	if (dark!=-1) return dark;
	const std::string gtk = NovaRead("gsettings get org.gnome.desktop.interface gtk-theme 2>/dev/null");
	return gtk.empty() ? -1 : (gtk.find("dark")!=std::string::npos || gtk.find("Dark")!=std::string::npos);
}
#else
#include <wx/wx.h> // registry.h no compila si no va antes
#include <wx/msw/registry.h>
inline int NovaSystemDark() {
	wxRegKey key(wxRegKey::HKCU, "Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize");
	long light = 1;
	if (!key.Exists() || !key.QueryValue("AppsUseLightTheme",&light)) return -1;
	return light ? 0 : 1;
}
#endif
#endif
