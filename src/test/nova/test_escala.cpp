// medida de iconos que se le pasa a psdraw3, que siempre corre en X11
#include <cassert>
#include <cstdio>
#include "../../wxPSeInt/nova_x11.h"

int main() {
	assert(NovaToX11Px(48,true,153)==77);  // Wayland al 160%: unidades logicas a pixeles reales
	assert(NovaToX11Px(48,true,96)==48);
	assert(NovaToX11Px(48,true,0)==48);    // sin Xft.dpi: el compositor escala XWayland
	assert(NovaToX11Px(72,false,153)==72); // en X11 la medida ya incluye el DPI
	puts("escala: ok");
}
