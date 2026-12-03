// tema "seguir al sistema": lectura de lo que informa cada escritorio
#include <cassert>
#include <cstdio>
#include "../../wxPSeInt/nova_theme.h"

int main() {
	assert(NovaParsePortal("(<<uint32 1>>,)\n")==1);
	assert(NovaParsePortal("(<<uint32 2>>,)\n")==0);
	assert(NovaParsePortal("(<<uint32 0>>,)\n")==-1); // sin preferencia
	assert(NovaParsePortal("")==-1);
	assert(NovaParseKde("[Colors:View]\nBackgroundNormal=255,255,255\n[Colors:Window]\nBackgroundNormal=32,35,38\n")==1);
	assert(NovaParseKde("[Colors:Window]\nBackgroundNormal=239,240,241\n")==0);
	assert(NovaParseKde("[General]\nName=x\n[Colors:View]\nBackgroundNormal=0,0,0\n")==-1);
	puts("tema: ok");
}
