// Plantillas de ejercicios (menu Nova > Nuevo con plantilla). Cada una corre tal cual con
// cualquier perfil: define, inicializa y termina con ";" (test/nova lo comprueba).
// No usa wxWidgets para poder probarse solo. $A: Algoritmo/Proceso, $0 y $4: primer y ultimo indice.
#ifndef NOVA_TEMPLATES_H
#define NOVA_TEMPLATES_H
#include <string>

struct NovaTemplate { const char *menu, *name, *body; };

static const NovaTemplate NOVA_TEMPLATES[] = {
	{ "Entrada, proceso y salida", "secuencial",
		"$A secuencial\n"
		"\t// 1. Datos\n"
		"\tDefinir base, altura, area Como Real;\n"
		"\tEscribir \"Ingrese la base y la altura:\";\n"
		"\tLeer base, altura;\n"
		"\t// 2. Calculo\n"
		"\tarea <- base * altura;\n"
		"\t// 3. Resultado\n"
		"\tEscribir \"El area es \", area;\n"
		"Fin$A\n" },
	{ "Decisión (Si)", "decision",
		"$A decision\n"
		"\tDefinir numero Como Real;\n"
		"\tEscribir \"Ingrese un numero:\";\n"
		"\tLeer numero;\n"
		"\tSi numero >= 0 Entonces\n"
		"\t\tEscribir \"Es positivo o cero\";\n"
		"\tSiNo\n"
		"\t\tEscribir \"Es negativo\";\n"
		"\tFinSi\n"
		"Fin$A\n" },
	{ "Menú de opciones (Repetir y Según)", "menu_opciones",
		"$A menu_opciones\n"
		"\tDefinir opcion Como Entero;\n"
		"\tRepetir\n"
		"\t\tEscribir \"1. Saludar\";\n"
		"\t\tEscribir \"2. Salir\";\n"
		"\t\tLeer opcion;\n"
		"\t\tSegun opcion Hacer\n"
		"\t\t\t1:\n"
		"\t\t\t\tEscribir \"Hola\";\n"
		"\t\t\t2:\n"
		"\t\t\t\tEscribir \"Chau\";\n"
		"\t\t\tDe Otro Modo:\n"
		"\t\t\t\tEscribir \"Opcion no valida\";\n"
		"\t\tFinSegun\n"
		"\tHasta Que opcion = 2\n"
		"Fin$A\n" },
	{ "Validar un dato (Mientras)", "validacion",
		"$A validacion\n"
		"\tDefinir nota Como Real;\n"
		"\tEscribir \"Ingrese una nota de 1 a 10:\";\n"
		"\tLeer nota;\n"
		"\tMientras nota < 1 O nota > 10 Hacer\n"
		"\t\tEscribir \"Fuera de rango, ingrese otra:\";\n"
		"\t\tLeer nota;\n"
		"\tFinMientras\n"
		"\tEscribir \"Nota registrada: \", nota;\n"
		"Fin$A\n" },
	{ "Contador y acumulador (Para)", "acumulador",
		"$A acumulador\n"
		"\tDefinir i, cantidad Como Entero;\n"
		"\tDefinir valor, suma Como Real;\n"
		"\tsuma <- 0;\n"
		"\tEscribir \"Cuantos valores va a ingresar?\";\n"
		"\tLeer cantidad;\n"
		"\tPara i <- 1 Hasta cantidad Con Paso 1 Hacer\n"
		"\t\tEscribir \"Valor \", i, \":\";\n"
		"\t\tLeer valor;\n"
		"\t\tsuma <- suma + valor;\n"
		"\tFinPara\n"
		"\tEscribir \"La suma es \", suma;\n"
		"Fin$A\n" },
	{ "Arreglo (cargar y recorrer)", "arreglo",
		"$A arreglo\n"
		"\tDefinir numeros, mayor Como Real;\n"
		"\tDefinir i Como Entero;\n"
		"\tDimension numeros[5];\n"
		"\tPara i <- $0 Hasta $4 Con Paso 1 Hacer\n"
		"\t\tEscribir \"Ingrese un numero:\";\n"
		"\t\tLeer numeros[i];\n"
		"\tFinPara\n"
		"\tmayor <- numeros[$0];\n"
		"\tPara i <- $0 Hasta $4 Con Paso 1 Hacer\n"
		"\t\tSi numeros[i] > mayor Entonces\n"
		"\t\t\tmayor <- numeros[i];\n"
		"\t\tFinSi\n"
		"\tFinPara\n"
		"\tEscribir \"El mayor es \", mayor;\n"
		"Fin$A\n" },
	{ "Función propia", "con_funcion",
		"Funcion resultado <- Cuadrado(x)\n"
		"\tDefinir resultado Como Real;\n"
		"\tresultado <- x * x;\n"
		"FinFuncion\n"
		"\n"
		"$A con_funcion\n"
		"\tDefinir numero Como Real;\n"
		"\tEscribir \"Ingrese un numero:\";\n"
		"\tLeer numero;\n"
		"\tEscribir \"Su cuadrado es \", Cuadrado(numero);\n"
		"Fin$A\n" },
};
static const int NOVA_TEMPLATES_COUNT = sizeof(NOVA_TEMPLATES)/sizeof(NOVA_TEMPLATES[0]);

// texto de la plantilla en UTF-8 segun el perfil
inline std::string NovaTemplateText(int n, bool algoritmo, bool base_zero) {
	std::string s = NOVA_TEMPLATES[n].body;
	auto replace = [&s](const char *what, const char *with) {
		for (size_t p; (p=s.find(what))!=std::string::npos; ) s.replace(p, std::string(what).size(), with);
	};
	replace("$A", algoritmo ? "Algoritmo" : "Proceso");
	replace("$0", base_zero ? "0" : "1");
	replace("$4", base_zero ? "4" : "5");
	return s;
}
#endif
