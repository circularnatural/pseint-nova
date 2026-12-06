// Doble clic en el borde de un panel lateral para ensancharlo. Sin wx, para poder probarlo solo.
#ifndef NOVA_PANELFIT_H
#define NOVA_PANELFIT_H
#include <algorithm>
#include <cstdlib>

// (x,y) cae sobre el borde que se arrastra: el que da al editor
inline bool NovaOnEdge(bool left_dock, int x, int y, int rx, int ry, int rw, int rh, int tol) {
	const int edge = left_dock ? rx+rw : rx;
	return y>=ry && y<ry+rh && std::abs(x-edge)<=tol;
}

// solo ensancha, y como mucho hasta media ventana
inline int NovaFitWidth(int current, int need, int frame_width) {
	return std::max(current, std::min(need, frame_width/2));
}

#endif
