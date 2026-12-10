// fichas de la Ayuda Rapida: se encuentran por clave, el HTML escapa el codigo y cada ejemplo
// y cada error comun se comportan como dice la ficha, con perfil estricto y flexible
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <unistd.h>
#include "../../wxPSeInt/nova_instructions.h"

static std::string Run(const char *pseint, const std::string &file, const char *prog, const char *input, bool strict, int &status) {
	std::ofstream(file) << prog;
	const std::string flags = strict ? " --force_define_vars=1 --force_init_vars=1 --force_semicolon=1 --enable_user_functions=1"
		" --word_operators=0 --lazy_syntax=0 --overload_equal=0" : "";
	const std::string cmd = std::string("timeout 2 ") + pseint + " --fortest --nouser --noinput --rawerrors"
		+ (*input ? std::string(" --input=") + input : std::string()) + flags + " " + file + " > " + file + ".out 2>&1";
	status = WEXITSTATUS(system(cmd.c_str()));
	std::ifstream fin(file+".out");
	std::string out((std::istreambuf_iterator<char>(fin)), std::istreambuf_iterator<char>());
	while (!out.empty() && (out.back()=='\n' || out.back()==' ')) out.pop_back();
	return out;
}

static bool Fails(const std::string &out, int status, const char *expect) {
	if (!strcmp(expect,"TIMEOUT")) return status==124;
	return status!=124 && out.find(expect)!=std::string::npos;
}

int main() {
	assert(NOVA_INSTRUCTIONS_COUNT==12);
	const char *found[] = { "escribir", "ESCRIBIR", "leer", "asignar", "definir", "dimension", "si - entonces - sino",
		"SEGUN", "según", "mientras", "REPETIR - HASTA QUE", "repetir - mientras que", "para", "para cada",
		"SUBPROCESO", "funcion", "función", "subalgoritmo" };
	for (const char *k : found) assert(NovaFindInstruction(k));
	assert(!NovaFindInstruction("xyz") && !NovaFindInstruction("") && !NovaFindInstruction("para cadax"));
	assert(!strcmp(NovaFindInstruction("PARA CADA")->name, "Para Cada"));
	assert(!strcmp(NovaFindInstruction("para")->name, "Para"));
	assert(!strcmp(NovaFindInstruction("SI - ENTONCES")->name, "Si"));

	const std::string html = NovaInstructionHtml(*NovaFindInstruction("asignar"));
	assert(html.find("Qué hace")!=std::string::npos && html.find("Error común")!=std::string::npos);
	assert(html.find("&lt;-")!=std::string::npos && html.find("<-")==std::string::npos);
	assert(html.find("href=\"asignacion.html\"")!=std::string::npos);
	// D-051: con los colores del tema que se le pase
	const NovaPalette dark = NovaBuiltinPalette(true,false);
	const std::string colored = NovaInstructionHtml(*NovaFindInstruction("asignar"), dark);
	assert(colored.find(std::string("bgcolor=\"")+dark.back+"\"")!=std::string::npos);
	assert(colored.find(std::string("color=\"")+dark.keyword+"\"")!=std::string::npos);
	assert(colored.find(std::string("bgcolor=\"")+dark.annot_back+"\"")!=std::string::npos);
	assert(colored.find("#000080")==std::string::npos); // nada del tema claro

	const char *pseint = "bin/bin/pseint";
	const bool run = access(pseint, X_OK)==0;
	char file[] = "/tmp/nova_ins_XXXXXX"; close(mkstemp(file));
	for (int n=0; n<NOVA_INSTRUCTIONS_COUNT; ++n) {
		const NovaInstruction &c = NOVA_INSTRUCTIONS[n];
		assert(*c.keys=='|' && *c.what && *c.syntax && *c.example && *c.output && *c.mistake && *c.mistake_note);
		assert(access((std::string("bin/help/")+c.manual).c_str(), R_OK)==0);
		if (!run) continue;
		for (int strict=0; strict<2; ++strict) {
			int status;
			std::string out = Run(pseint, file, c.example, c.input, strict, status);
			if (status || out!=c.output) { printf("%s (estricto %d): ejemplo dio %d\n%s\n", c.name, strict, status, out.c_str()); return 1; }
			out = Run(pseint, file, c.mistake, c.input, strict, status);
			const char *expect = strict ? c.fails_strict : c.fails_flexible;
			if (!Fails(out, status, expect)) { printf("%s (estricto %d): el error comun no dio %s\n%s\n", c.name, strict, expect, out.c_str()); return 1; }
		}
	}
	unlink(file); unlink((std::string(file)+".out").c_str());
	puts(run ? "fichas: ok (ejecutadas)" : "fichas: ok (sin interprete compilado)");
}
