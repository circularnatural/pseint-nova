// Fichas por instruccion de la Ayuda Rapida (D-042, D-043): que hace, como se escribe, un ejemplo
// con su salida real y un error comun. test/nova corre cada ejemplo y cada error con el interprete,
// con perfil estricto y flexible. Sin wxWidgets, para poder probarse solo. Texto en UTF-8.
#ifndef NOVA_INSTRUCTIONS_H
#define NOVA_INSTRUCTIONS_H
#include <cstring>
#include <string>
#include "nova_highlight.h"

struct NovaInstruction {
	const char *keys;            // claves en minuscula entre barras: "|escribir|mostrar|"
	const char *name, *what, *syntax;
	const char *example, *input, *output; // input: valor para Leer; output: salida exacta del ejemplo
	const char *mistake, *mistake_note;
	const char *fails_strict, *fails_flexible; // que da el error: "SynError", "ExeError", "TIMEOUT" o un texto de su salida
	const char *manual;          // pagina de la ayuda completa
};

static const NovaInstruction NOVA_INSTRUCTIONS[] = {
	{ "|escribir|mostrar|imprimir|escritura|", "Escribir",
		"Muestra en pantalla textos y resultados. Cada Escribir termina en una línea nueva.",
		"Escribir expresión1, expresión2, ...;",
		"Algoritmo saludo\n\tDefinir nombre Como Cadena;\n\tnombre <- \"Ana\";\n\tEscribir \"Hola, \", nombre, \"!\";\n\tEscribir \"2 + 3 = \", 2 + 3;\nFinAlgoritmo\n",
		"", "Hola, Ana!\n2 + 3 = 5",
		"Algoritmo saludo\n\tDefinir nombre Como Cadena;\n\tnombre <- \"Ana\";\n\tEscribir \"Hola, \" nombre;\nFinAlgoritmo\n",
		"Falta la coma entre el texto y la variable. Con perfil estricto es un error de sintaxis; el flexible lo acepta y los escribe pegados.",
		"SynError", "Hola, Ana", "escritura.html" },
	{ "|leer|lectura|", "Leer",
		"Espera que el usuario escriba un valor y lo guarda en una variable.",
		"Leer variable1, variable2, ...;",
		"Algoritmo doble\n\tDefinir n Como Entero;\n\tEscribir \"Dame un entero:\";\n\tLeer n;\n\tEscribir \"El doble es \", n * 2;\nFinAlgoritmo\n",
		"7", "Dame un entero:\n> 7\nEl doble es 14",
		"Algoritmo doble\n\tEscribir \"Dame un entero:\";\n\tLeer n;\n\tEscribir \"El doble es \", n * 2;\nFinAlgoritmo\n",
		"Leer en una variable sin Definir. Con perfil estricto da error al ejecutar; el flexible la crea sola.",
		"ExeError", "El doble es 14", "lectura.html" },
	{ "|asignar|asignacion|asignación|", "Asignar",
		"Guarda en la variable de la izquierda el resultado de la expresión de la derecha. Lo que tenía antes se pierde.",
		"variable <- expresión;",
		"Algoritmo intercambio\n\tDefinir a, b, aux Como Entero;\n\ta <- 5;\n\tb <- 8;\n\taux <- a;\n\ta <- b;\n\tb <- aux;\n\tEscribir \"a = \", a, \", b = \", b;\nFinAlgoritmo\n",
		"", "a = 8, b = 5",
		"Algoritmo intercambio\n\tDefinir a Como Entero;\n\t5 <- a;\nFinAlgoritmo\n",
		"La flecha va hacia la variable: a la izquierda siempre va una variable, nunca un valor. Da error en cualquier perfil.",
		"SynError", "SynError", "asignacion.html" },
	{ "|definir|definicion|definición|como|", "Definir",
		"Crea variables y dice qué tipo de dato guardan: Entero, Real, Cadena (texto) o Logico (Verdadero o Falso).",
		"Definir variable1, variable2 Como Tipo;",
		"Algoritmo datos_socio\n\tDefinir nombre Como Cadena;\n\tDefinir altura Como Real;\n\tDefinir socio Como Logico;\n\tnombre <- \"Luis\";\n\taltura <- 1.75;\n\tsocio <- Verdadero;\n\tEscribir nombre, \" mide \", altura, \" m\";\n\tEscribir \"Socio: \", socio;\nFinAlgoritmo\n",
		"", "Luis mide 1.75 m\nSocio: VERDADERO",
		"Algoritmo datos_socio\n\tDefinir edad Como Entero;\n\tedad <- \"veinte\";\nFinAlgoritmo\n",
		"Guardar texto en una variable Entero. El tipo no cambia después de definirla: da error en cualquier perfil.",
		"SynError", "SynError", "definir.html" },
	{ "|dimension|dimensión|dimensionar|redimensionar|arreglo|arreglos|vector|vectores|matriz|matrices|", "Dimension",
		"Reserva lugar para varios valores bajo un mismo nombre (un arreglo). Cada uno se usa con su índice entre corchetes.",
		"Definir arreglo Como Tipo;\nDimension arreglo[tamaño];",
		"Algoritmo promedio_notas\n\tDefinir notas Como Real;\n\tDefinir i Como Entero;\n\tDimension notas[3];\n\tnotas[1] <- 7;\n\tnotas[2] <- 9;\n\tnotas[3] <- 8;\n\tPara i <- 1 Hasta 3 Hacer\n\t\tEscribir \"Nota \", i, \": \", notas[i];\n\tFinPara\nFinAlgoritmo\n",
		"", "Nota 1: 7\nNota 2: 9\nNota 3: 8",
		"Algoritmo promedio_notas\n\tDefinir notas Como Real;\n\tDimension notas[3];\n\tnotas[4] <- 6;\nFinAlgoritmo\n",
		"Usar un índice fuera del arreglo: con tamaño 3 no existe notas[4]. Da error al ejecutar. Si tu perfil cuenta desde 0, los índices van de 0 a 2.",
		"ExeError", "ExeError", "arreglos.html" },
	{ "|si|entonces|sino|finsi|", "Si",
		"Elige qué hacer según una condición: si es verdadera hace un grupo de acciones y, si no, el otro (SiNo es opcional).",
		"Si condición Entonces\n\tacciones\nSiNo\n\tacciones\nFinSi",
		"Algoritmo paridad\n\tDefinir n Como Entero;\n\tn <- 7;\n\tSi n % 2 = 0 Entonces\n\t\tEscribir n, \" es par\";\n\tSiNo\n\t\tEscribir n, \" es impar\";\n\tFinSi\nFinAlgoritmo\n",
		"", "7 es impar",
		"Algoritmo paridad\n\tDefinir n Como Entero;\n\tn <- 8;\n\tSi n % 2 = 0\n\t\tEscribir n, \" es par\";\n\tFinSi\nFinAlgoritmo\n",
		"Falta Entonces después de la condición. Con perfil estricto es un error de sintaxis; el flexible lo acepta.",
		"SynError", "8 es par", "si.html" },
	{ "|segun|según|opcion|opción|caso|finsegun|", "Según",
		"Elige entre varias opciones según el valor de una variable numérica. De Otro Modo cubre los valores que no están en la lista.",
		"Segun variable Hacer\n\tvalor1:\n\t\tacciones\n\tDe Otro Modo:\n\t\tacciones\nFinSegun",
		"Algoritmo dia\n\tDefinir d Como Entero;\n\td <- 2;\n\tSegun d Hacer\n\t\t1:\n\t\t\tEscribir \"Lunes\";\n\t\t2:\n\t\t\tEscribir \"Martes\";\n\t\tDe Otro Modo:\n\t\t\tEscribir \"Otro dia\";\n\tFinSegun\nFinAlgoritmo\n",
		"", "Martes",
		"Algoritmo dia\n\tDefinir d Como Entero;\n\td <- 2;\n\tSegun d Hacer\n\t\t1\n\t\t\tEscribir \"Lunes\";\n\tFinSegun\nFinAlgoritmo\n",
		"Faltan los dos puntos después del valor de la opción. Da error en cualquier perfil.",
		"SynError", "SynError", "segun.html" },
	{ "|mientras|finmientras|", "Mientras",
		"Repite un grupo de acciones mientras la condición sea verdadera. La revisa antes de cada vuelta, así que puede no repetir ninguna vez.",
		"Mientras condición Hacer\n\tacciones\nFinMientras",
		"Algoritmo cuenta_regresiva\n\tDefinir n Como Entero;\n\tn <- 3;\n\tMientras n > 0 Hacer\n\t\tEscribir n;\n\t\tn <- n - 1;\n\tFinMientras\n\tEscribir \"Despegue\";\nFinAlgoritmo\n",
		"", "3\n2\n1\nDespegue",
		"Algoritmo cuenta_regresiva\n\tDefinir n Como Entero;\n\tn <- 3;\n\tMientras n > 0 Hacer\n\t\tEscribir n;\n\tFinMientras\nFinAlgoritmo\n",
		"Nada cambia n dentro del bucle: la condición sigue siendo verdadera y no termina nunca.",
		"TIMEOUT", "TIMEOUT", "mientras.html" },
	{ "|repetir|que|", "Repetir",
		"Repite un grupo de acciones hasta que la condición sea verdadera. La revisa al final, así que lo hace al menos una vez.",
		"Repetir\n\tacciones\nHasta Que condición",
		"Algoritmo sumar_de_a_cuatro\n\tDefinir suma Como Entero;\n\tsuma <- 0;\n\tRepetir\n\t\tsuma <- suma + 4;\n\t\tEscribir suma;\n\tHasta Que suma >= 10\nFinAlgoritmo\n",
		"", "4\n8\n12",
		"Algoritmo sumar_de_a_cuatro\n\tDefinir suma Como Entero;\n\tsuma <- 0;\n\tRepetir\n\t\tsuma <- suma + 4;\n\tHasta Que suma = 10\nFinAlgoritmo\n",
		"suma pasa por 4, 8, 12... y nunca vale exactamente 10, así que no termina nunca. Con >= sí termina.",
		"TIMEOUT", "TIMEOUT", "repetir.html" },
	{ "|para|finpara|desde|paso|hasta|", "Para",
		"Repite un grupo de acciones una cantidad conocida de veces, con una variable que va de un valor inicial a uno final.",
		"Para variable <- inicio Hasta fin Con Paso paso Hacer\n\tacciones\nFinPara",
		"Algoritmo tabla_del_tres\n\tDefinir i Como Entero;\n\tPara i <- 1 Hasta 5 Con Paso 2 Hacer\n\t\tEscribir \"3 x \", i, \" = \", 3 * i;\n\tFinPara\nFinAlgoritmo\n",
		"", "3 x 1 = 3\n3 x 3 = 9\n3 x 5 = 15",
		"Algoritmo tabla_del_tres\n\tDefinir i Como Entero;\n\tPara i <- 1 Hasta 3\n\t\tEscribir i;\n\tFinPara\nFinAlgoritmo\n",
		"Falta Hacer al final de la línea. Con perfil estricto es un error de sintaxis; el flexible lo acepta.",
		"SynError", "3", "para.html" },
	{ "|para cada|cada|", "Para Cada",
		"Recorre un arreglo: en cada vuelta la variable toma el valor de un elemento, sin usar índices.",
		"Para Cada elemento De arreglo Hacer\n\tacciones\nFinPara",
		"Algoritmo sumar_precios\n\tDefinir precios, total, p Como Real;\n\tDimension precios[3];\n\tprecios[1] <- 100;\n\tprecios[2] <- 250;\n\tprecios[3] <- 50;\n\ttotal <- 0;\n\tPara Cada p De precios Hacer\n\t\ttotal <- total + p;\n\tFinPara\n\tEscribir \"Total: \", total;\nFinAlgoritmo\n",
		"", "Total: 400",
		"Algoritmo sumar_precios\n\tDefinir precios, total, p Como Real;\n\tDimension precios[3];\n\tprecios[1] <- 100;\n\tprecios[2] <- 250;\n\tprecios[3] <- 50;\n\ttotal <- 0;\n\tPara Cada p De precios Hacer\n\t\ttotal <- total + precios[p];\n\tFinPara\nFinAlgoritmo\n",
		"p ya es el valor del elemento, no su índice: precios[100] no existe. Da error al ejecutar.",
		"ExeError", "ExeError", "para.html" },
	{ "|subproceso|subprocesos|funcion|función|funciones|subalgoritmo|finfuncion|finsubproceso|finsubalgoritmo|", "Función",
		"Agrupa acciones con un nombre para usarlas varias veces. Puede recibir datos (argumentos) y devolver un resultado.",
		"Funcion resultado <- Nombre(argumentos)\n\tacciones\nFinFuncion",
		"Funcion r <- Cuadrado(x)\n\tDefinir r Como Real;\n\tr <- x * x;\nFinFuncion\n\nAlgoritmo usar_funcion\n\tEscribir \"4 al cuadrado es \", Cuadrado(4);\nFinAlgoritmo\n",
		"", "4 al cuadrado es 16",
		"Funcion r <- Cuadrado(x)\n\tDefinir r Como Real;\n\tEscribir x * x;\nFinFuncion\n\nAlgoritmo usar_funcion\n\tEscribir \"4 al cuadrado es \", Cuadrado(4);\nFinAlgoritmo\n",
		"Escribir no devuelve nada: la función tiene que asignar el resultado a r. Así el 16 aparece en medio de la línea y la función devuelve 0.",
		"es 16\n0", "es 16\n0", "subprocesos.html" },
};
static const int NOVA_INSTRUCTIONS_COUNT = sizeof(NOVA_INSTRUCTIONS)/sizeof(NOVA_INSTRUCTIONS[0]);

// key: lo que busca Shift+F1 o el rotulo de un boton de Comandos ("SI - ENTONCES"), en cualquier mayuscula
inline const NovaInstruction *NovaFindInstruction(std::string key) {
	for (size_t i=0; i<key.size(); ++i) {
		unsigned char ch = key[i];
		if (ch>='A' && ch<='Z') key[i] = ch+32;
		else if (ch==0xC3 && i+1<key.size()) { // Á..Þ en UTF-8, salvo el signo de multiplicar
			unsigned char next = key[i+1];
			if (next>=0x80 && next<=0x9E && next!=0x97) key[i+1] = next+0x20;
			++i;
		}
	}
	if (key.empty()) return nullptr;
	const std::string wanted = "|" + key + "|";
	for (int n=0; n<NOVA_INSTRUCTIONS_COUNT; ++n)
		if (strstr(NOVA_INSTRUCTIONS[n].keys, wanted.c_str())) return &NOVA_INSTRUCTIONS[n];
	const size_t dash = key.find(" - ");
	return dash==std::string::npos ? nullptr : NovaFindInstruction(key.substr(0,dash));
}

// lista de palabras clave para cuando no hay un perfil a mano (tests); la app pasa la del perfil
static const char *NOVA_DEFAULT_KEYWORDS = "algoritmo finalgoritmo proceso finproceso subproceso finsubproceso funcion finfuncion"
	" escribir leer definir como entero real logico caracter texto cadena numero numerico dimension"
	" si entonces sino finsi segun hacer de otro modo finsegun mientras finmientras repetir hasta que"
	" para con paso finpara cada por valor referencia y o no mod verdadero falso";
static const char *NOVA_DEFAULT_FUNCTIONS = "raiz rc abs ln exp sen cos tan asen acos atan trunc redon azar aleatorio"
	" longitud subcadena concatenar convertiranumero convertiratexto mayusculas minusculas";

// bloque de codigo con el fondo y los colores del editor (wxHtmlWindow: sin CSS)
inline std::string NovaCodeBlock(const char *code, const char *back, const NovaPalette &pal, const std::string &kw, const std::string &fn) {
	std::string text(code);
	while (!text.empty() && text.back()=='\n') text.pop_back();
	return std::string("<table width=\"100%\" cellspacing=\"0\" cellpadding=\"8\"><tr><td bgcolor=\"") + back + "\"><pre>"
		+ NovaHighlight(text, pal, kw, fn) + "</pre></td></tr></table>";
}

inline std::string NovaSectionTitle(const char *title, const NovaPalette &pal) {
	return std::string("<p><font color=\"") + pal.keyword + "\"><b>" + title + "</b></font></p>";
}

// ficha con los colores del tema: titulo con franja de acento, codigo como en el editor,
// salida como en la terminal y error comun con los colores de las anotaciones de error (D-051)
inline std::string NovaInstructionHtml(const NovaInstruction &c, const NovaPalette &pal = NovaBuiltinPalette(false,false),
		const std::string &kw = NOVA_DEFAULT_KEYWORDS, const std::string &fn = NOVA_DEFAULT_FUNCTIONS) {
	std::string out = std::string("<table width=\"100%\" cellspacing=\"0\" cellpadding=\"6\"><tr>")
		+ "<td width=\"6\" bgcolor=\"" + pal.keyword + "\"></td>"
		+ "<td><font size=\"+2\" color=\"" + pal.keyword + "\"><b>" + c.name + "</b></font></td></tr></table>";
	out += NovaSectionTitle("Qué hace", pal) + "<p>" + c.what + "</p>";
	out += NovaSectionTitle("Cómo se escribe", pal) + NovaCodeBlock(c.syntax, pal.back, pal, kw, fn);
	out += NovaSectionTitle("Ejemplo", pal) + NovaCodeBlock(c.example, pal.back, pal, kw, fn);
	std::string output(c.output);
	while (!output.empty() && output.back()=='\n') output.pop_back();
	out += NovaSectionTitle("Salida", pal) + "<table width=\"100%\" cellspacing=\"0\" cellpadding=\"8\"><tr><td bgcolor=\""
		+ pal.alt_back + "\"><pre><font color=\"" + pal.fore + "\">" + NovaHtmlEscape(output) + "</font></pre></td></tr></table>";
	out += std::string("<p><font color=\"") + pal.annot_fore + "\"><b>Error común</b></font></p>"
		+ NovaCodeBlock(c.mistake, pal.annot_back, pal, kw, fn)
		+ "<p><font color=\"" + pal.annot_fore + "\"><i>" + c.mistake_note + "</i></font></p>";
	out += std::string("<p><a href=\"") + c.manual + "\"><font color=\"" + pal.keyword + "\">Más en el manual</font></a></p>";
	return out;
}

#endif
