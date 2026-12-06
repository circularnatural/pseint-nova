// doble clic en el borde de un panel lateral: donde se detecta y a que ancho queda
#include <cassert>
#include <cstdio>
#include "../../wxPSeInt/nova_panelfit.h"

int main() {
	// panel a la izquierda en x=[50,250), y=[40,540): el borde que se arrastra es el derecho
	assert(NovaOnEdge(true,252,100, 50,40,200,500, 6));
	assert(NovaOnEdge(true,247,100, 50,40,200,500, 6));
	assert(!NovaOnEdge(true,50,100, 50,40,200,500, 6));
	assert(!NovaOnEdge(true,150,100, 50,40,200,500, 6));
	assert(!NovaOnEdge(true,252,600, 50,40,200,500, 6));
	// panel a la derecha en x=[800,1000): el borde es el izquierdo
	assert(NovaOnEdge(false,797,100, 800,40,200,500, 6));
	assert(!NovaOnEdge(false,999,100, 800,40,200,500, 6));
	// se ensancha justo lo necesario, nunca se angosta ni pasa de media ventana
	assert(NovaFitWidth(100,180,1000)==180);
	assert(NovaFitWidth(300,180,1000)==300);
	assert(NovaFitWidth(100,900,1000)==500);
	assert(NovaFitWidth(600,900,1000)==600);
	puts("ajuste de paneles: ok");
}
