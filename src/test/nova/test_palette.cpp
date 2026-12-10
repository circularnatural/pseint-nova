// paleta unica del editor y la Ayuda Rapida (D-051): los colores de cada tema son los del editor
#include <cassert>
#include <cstdio>
#include <cstring>
#include "../../wxPSeInt/nova_palette.h"

static bool eq(const char *a, const char *b) { return std::strcmp(a,b)==0; }

int main() {
	const NovaPalette light = NovaBuiltinPalette(false,false), dark = NovaBuiltinPalette(true,false);
	assert(eq(light.back,"#FFFFFF") && eq(light.fore,"#000000") && eq(light.keyword,"#000080"));
	assert(eq(light.string,"#006400") && eq(light.number,"#A0522D") && eq(light.comment,"#969696"));
	assert(eq(light.annot_fore,"#800000") && eq(light.annot_back,"#FAFAD7") && eq(light.alt_back,"#D3D3D3"));
	assert(eq(dark.back,"#333333") && eq(dark.fore,"#FAFAFA") && eq(dark.keyword,"#9999FA"));
	assert(eq(dark.string,"#99FA99") && eq(dark.number,"#FAFA99") && eq(dark.comment,"#999999"));
	assert(eq(dark.annot_fore,"#FA9999") && eq(dark.annot_back,"#454545") && eq(dark.highlight,"#335050"));
	const NovaPalette hc_dark = NovaBuiltinPalette(true,true), hc_light = NovaBuiltinPalette(false,true);
	assert(eq(hc_dark.back,"#000000") && eq(hc_dark.keyword,"#00FFFF") && eq(hc_dark.dimm,"#FFFFFF"));
	assert(eq(hc_light.keyword,"#00007F") && eq(hc_light.alt_back,"#FFE000") && eq(hc_light.annot_back,"#FFFFFF"));
	// los temas personalizados todavia no existen: se cae a la paleta incluida
	NovaPalette custom = dark;
	assert(!NovaLoadPalette("no-existe", custom) && eq(custom.keyword,dark.keyword));
	puts("paleta: ok");
	return 0;
}
