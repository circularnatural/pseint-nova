// Paleta de colores por tema, compartida por el editor (mxSource::SetColours) y la Ayuda Rapida
// (D-051). Sin wxWidgets, para poder probarla sola. Los valores son los del editor de siempre.
#ifndef NOVA_PALETTE_H
#define NOVA_PALETTE_H

struct NovaPalette {
	const char *back, *fore, *dimm;          // fondo, texto (identificadores) y texto atenuado
	const char *keyword, *string, *number;   // palabras clave y operadores, cadenas, numeros
	const char *comment, *comment2;          // comentario comun y especial
	const char *alt_fore, *alt_back;         // numeros de linea; seleccion y cadena sin cerrar
	const char *highlight;                   // palabra clave con error
	const char *annot_fore, *annot_back;     // anotaciones de error bajo una linea
};

inline NovaPalette NovaBuiltinPalette(bool dark, bool contrast) {
	if (contrast) // fondo y texto a tope; nada en gris
		return dark ? NovaPalette{ "#000000","#FFFFFF","#FFFFFF", "#00FFFF","#00FF00","#FFFF00", "#D0D0D0","#7FFF7F",
		                           "#FFFFFF","#00457F", "#7F0000", "#FFB0B0","#000000" }
		            : NovaPalette{ "#FFFFFF","#000000","#000000", "#00007F","#004B00","#7F2A00", "#303030","#0000B0",
		                           "#000000","#FFE000", "#FFB0B0", "#7F0000","#FFFFFF" };
	return dark ? NovaPalette{ "#333333","#FAFAFA","#888888", "#9999FA","#99FA99","#FAFA99", "#999999","#33FA33",
	                           "#999999","#606060", "#335050", "#FA9999","#454545" }
	            : NovaPalette{ "#FFFFFF","#000000","#888888", "#000080","#006400","#A0522D", "#969696","#5050FF",
	                           "#969696","#D3D3D3", "#AACCFF", "#800000","#FAFAD7" };
}

// Punto de entrada para temas personalizados, todavia sin implementar: un tema seria un archivo
// ~/.pseint/temas/<nombre>.ini con una clave por rol (back=#RRGGBB, keyword=..., etc.) que
// completa 'palette' a partir de la paleta incluida. Hoy no carga nada y deja 'palette' como esta.
inline bool NovaLoadPalette(const char *name, NovaPalette &palette) { (void)name; (void)palette; return false; }

#endif
