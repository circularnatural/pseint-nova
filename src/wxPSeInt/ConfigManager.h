#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H
#include <wx/string.h>
#include <wx/arrstr.h>
#include "../pseint/LangSettings.h"

#define DEFAULT_PROFILE "Flexible"
#define CUSTOM_PROFILE "<Personalizado>"

class ConfigManager {
public:
	bool use_dark_theme; ///< esquema de colores para el resaltado de sintaxis, true=fondo negro, false=fondo blanco
	bool use_dark_psdraw; ///< esquema de colores de psdraw, true=fondo negro, false=fondo blanco
	bool use_dark_psterm; ///< esquema de colores de psterm, true=fondo negro, false=fondo blanco
	wxString GetTermCommand(); ///< terminal a usar si no se usa la propia (en GNU/Linux, hay que probar algunas para ver cual hay instalada)
	
	int version; ///< version del archivo de configuración que se leyó al inicializar
	int comm_port;
	int debug_port;
	bool fixed_port;
	bool check_for_updates;
	bool nova_theme_system; ///< el tema claro u oscuro sigue al del sistema
	bool nova_update_check; ///< avisar al iniciar si hay una version nueva de Nova
	long nova_autosave_secs; ///< cada cuanto copiar los algoritmos sin guardar, 0 nunca
	bool nova_hints; ///< agregar una sugerencia concreta a la explicacion de cada error
	bool nova_keep_inputs; ///< recordar por algoritmo las entradas predefinidas
	bool nova_contrast; ///< tema de alto contraste, sobre claro u oscuro
	wxString nova_update_skip; ///< version que se pidio no volver a avisar
	wxString nova_lang; ///< idioma de dialogos y menu Nova: es o en
	long last_update_check;
	wxString pseint_dir;
	wxString home_dir;
	wxString filename;
	wxArrayString last_files;
	wxString images_path;
	wxString pseint_command;
	wxString psterm_command;
	wxString psdrawe_command;
	wxString psdraw3_command;
	wxString psexport_command;
	wxString pseval_command;
	wxString updatem_command;
	wxString last_dir;
	wxString temp_dir;
	wxString help_dir;
	wxString examples_dir;
	wxString profiles_dir;
	wxString proxy;
	
private:
	LangSettings lang;
public:
	bool LoadListedProfile(wxString name);
	bool LoadProfileFromFile(wxString path);
	wxString OriginalConfigFile() const; ///< configuracion del PSeInt original (Nova usa otro archivo)
	bool ImportOriginal(bool *got_profile=nullptr); ///< copia de ahi las fuentes y el perfil del lenguaje, nada mas
	bool SetProfile(LangSettings a_lang);
	const LangSettings &GetLang() { return lang; }
	LangSettings &GetWritableLang() { return lang; }
	
	bool reorganize_for_debug; ///< si reacomoda o no las ventanas al lanzar la ejecución paso a paso
	bool animate_gui; ///< si al mostrar u ocultar los paneles laterales lo hace con una animación (true) o de forma instantanea (false)
	bool use_colors;
	bool shape_colors; ///< usar diferentes colores de fondo para las distintas estructuras de control
	bool psdraw_nocrop; ///< no cortar labels largos en el diagrama (por defecto remplaza "xxxxxxxxxx" por "xxx...")
	bool show_vars;
	bool show_opers;
	bool unicode_opers;
	bool show_commands;
	bool show_debug_panel;
	bool auto_quickhelp;
	bool autocomp;
	bool highlight_blocks;
	bool autoclose;
	bool calltip_helps;
	bool rt_syntax;
	bool rt_annotate;
	bool smart_indent;
	bool big_icons;
	long ui_zoom;
	wxString pane_zoom; // zoom propio de cada panel: "nombre:porcentaje;"
	long code_zoom; // puntos que se suman a la letra del codigo (botones y Ctrl+ruedita)
	bool opers_first; // barra lateral: Operadores antes que Variables
	long ui_text; // tamano del texto de menus y paneles, en % (sobre ui_zoom)
	long wx_font_size, print_font_size, term_font_size;
	wxString wx_font_name, term_font_name;
	int tabw;
	int size_x, size_y;
	int pos_x, pos_y;
	int stepstep_tspeed; ///< velocidad para la ejecucion paso a paso (posicion del scroll, no tiempo para el interprete)
	bool maximized;
	
	ConfigManager(wxString apath);
	void LoadDefaults();
	void Read();
	void Save();
	~ConfigManager();
	
	int GetCommPort();
	int GetDebugPort();
	
	void Log() const;
	
	bool IsFirstRun() const { return version==0; }
	
};

extern ConfigManager *config;
#define cfg_lang config->GetLang()

// para probar como seria la interfaz sin el result tree (usando el marcado de errores sobre el código y el panel de ayuda rápida para la información adicional)
#define _avoid_results_tree config->rt_syntax

#endif

