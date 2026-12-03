// plantillas: se sustituyen los marcadores y todas corren con perfiles estrictos y permisivos
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <unistd.h>
#include "../../wxPSeInt/nova_templates.h"

int main() {
	assert(NovaTemplateText(0,false,false).find("Proceso secuencial\n")==0);
	const char *pseint = "bin/bin/pseint";
	const bool run = access(pseint, X_OK)==0;
	char file[] = "/tmp/nova_tpl_XXXXXX"; close(mkstemp(file));
	const std::string strict = " --force_define_vars=1 --force_init_vars=1 --force_semicolon=1 --enable_user_functions=1 --word_operators=0 --lazy_syntax=0 --overload_equal=0";
	for (int base_zero=0; base_zero<2; ++base_zero) {
		for (int n=0; n<NOVA_TEMPLATES_COUNT; ++n) {
			const std::string text = NovaTemplateText(n,true,base_zero);
			assert(text.find('$')==std::string::npos);
			if (!run) continue;
			std::ofstream(file) << text;
			const std::string cmd = std::string(pseint) + " --fortest --nouser --noinput --rawerrors"
				" --input=2 --input=2 --input=2 --input=2 --input=2 --input=2" + strict
				+ " --base_zero_arrays=" + (base_zero?"1 ":"0 ") + file + " > " + file + ".out";
			const int status = system(cmd.c_str());
			std::ifstream fin(std::string(file)+".out");
			const std::string out((std::istreambuf_iterator<char>(fin)), std::istreambuf_iterator<char>());
			if (status || out.find("ERROR")!=std::string::npos || out.empty()) {
				printf("plantilla %s (base %d): %d\n%s\n", NOVA_TEMPLATES[n].name, base_zero, status, out.c_str());
				return 1;
			}
		}
	}
	unlink(file); unlink((std::string(file)+".out").c_str());
	puts(run ? "plantillas: ok (ejecutadas)" : "plantillas: ok (sin interprete compilado)");
}
