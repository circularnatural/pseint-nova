// Paso de medidas a programas hijos que siempre corren en X11 (psdraw3: wxGLCanvas no anda en Wayland)
#ifndef NOVA_X11_H
#define NOVA_X11_H

// en Wayland las medidas del padre son logicas; en XWayland el hijo dibuja en pixeles y la escala esta en Xft.dpi
inline int NovaToX11Px(int px, bool parent_wayland, double xft_dpi) {
	return parent_wayland && xft_dpi>0 ? int(px*xft_dpi/96.0+0.5) : px;
}

#endif
