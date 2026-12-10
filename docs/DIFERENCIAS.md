# Diferencias entre PSeInt Nova y PSeInt 20250314

Registro de lo que Nova cambia respecto del PSeInt de Pablo Novara. Se armó el 04/12/2026 leyendo `git diff 4827192` (código, scripts y configuración), no el changelog. Las fuentes que en ese commit estaban en `surface/linux/src` hoy están en `src/`.

**Regla (D-015):** todo cambio nuevo suma o actualiza su fila acá. `test/nova/test_diferencias.sh` falla si un archivo modificado no figura en el índice del final. El test controla archivos, no que cada cambio de conducta esté descripto: eso se revisa a mano.

## Cómo leerlo

- **Base de comparación:** el commit `4827192` de este repo, con PSeInt 20250314 sin cambios. El 04/12/2026 se comparó con `pseint-src-20250314.tgz` de SourceForge (SHA-256 `1132e4931ce6ce8b95c73ce3ca1406829f049bc0a3705dd88de51db2288eb527`): los 2546 archivos son idénticos; solo difiere una carpeta vacía (`bin/bin`).
- **Algoritmo:** si puede cambiar la ejecución o el resultado de un algoritmo. "No" significa que el código que ejecuta no cambió; no que se haya probado en todos los casos.
- **Versión:** primera versión publicada que lo incluye. "Sin publicar" = no está en ninguna descarga.
- **Verificación:** `test X` = test de `src/test/nova` (todos en verde el 04/12/2026, Linux). "Pantalla" = se anotó que se vio en una pantalla virtual. Nada se verificó en Windows en ejecución.

### Aprobación

| Código | Qué significa |
|---|---|
| `D-NNN` | Decisión registrada en `governance/DECISION_LOG.md` sobre ese cambio. |
| `Pedido` | Pedido del usuario anotado en el repo o su historial, sobre ese tema. |
| `General` | Solo lo cubre el pedido en bloque del 03/12/2026 ("Aplica todos los fixes y feats…", `PLAN-v0.9.md`, archivo local sin versionar). No hay aprobación de su comportamiento. |
| `Sin registro` | No se encontró pedido ni aprobación. |

Publicar una versión (D-007, D-008, D-011) no cuenta como aprobación de cada cambio.

## Lo que toca algoritmos o archivos del usuario

En el código que ejecuta algoritmos (`pseint`) cambian X-1 (cómo se muestran los nombres) y B-7 a B-9 (casos que hacían caer al intérprete). Pueden cambiar lo que se ejecuta, lo que se acepta o lo que queda escrito: X-1, X-2, A-2, A-3, A-4, A-7, A-9, A-10, B-1, B-6, B-7, B-8 y B-9.

## Corrección y cambio de comportamiento

| ID | Original | Nova | Algoritmo | Commit · versión | Verificación | Aprobación |
|---|---|---|---|---|---|---|
| X-1 | Para sugerir y para el diagrama usa la última forma en que se escribió cada nombre; el análisis en vivo no vacía la lista | Usa la primera forma y vacía la lista en cada análisis | No cambia resultados. Cambia mayúsculas en autocompletado y diagrama; editar en el diagrama podría reescribirlas (sin verificar) | `2e52c87` · 0.9.3 | test grafía; diagrama sin verificar | D-012 |
| X-2 | Configuración en `~/.pseint/config` | Archivo propio `config-nova`; el original no se toca. En el primer arranque, si hay una configuración del original, pregunta si traer su perfil y fuentes (0.9.4) | No. Con perfil distinto del que usabas, sí puede cambiar qué se acepta | `e71df5d` · 0.8.0 | Pantalla; primer arranque con y sin configuración previa (04/12) | D-021 |
| X-3 | Temporales en `~/.pseint` | Temporales en `~/.pseint/nova` | No | `b4b9f28` · 0.9.0 | Pantalla | D-005 |
| X-4 | Abre sin maximizar; iconos `imgs`; zoom fijo | Primer arranque maximizado, iconos `imgs-hd`, tamaño según la pantalla | No | `e71df5d`, `2d59671`, `49cf71d` · 0.8.0 y 0.9.0 | Escala vista por el usuario (v0.7.0); maximizado sin verificar | D-023 |
| X-5 | Paneles que se pueden dejar flotando | No flotan | No | `1df4de8` · 0.8.0 | Pantalla | Pedido (v0.7.0, "cinco pedidos", sin texto) |
| X-6 | Ctrl+rueda en el código: zoom del editor, no se recuerda | Zoom de a pasos que queda guardado | No | `49cf71d` · 0.9.0 | Pantalla (04/12): Ctrl+rueda agranda y queda guardado al salir | General |
| X-7 | Si al salir fallaba el guardado, la pestaña se cerraba igual | Cancela la salida | No | `85d9890` · 0.9.0 | Pantalla (04/12): con un guardado forzado a fallar, la salida se cancela; antes aparecía un `assert` (B-10) además del error de wx | General |
| X-8 | Preguntas con `wxMessageBox`: botones en inglés y Cancelar en el medio (GTK) | Diálogo propio Sí / No / Cancelar; también en diagrama y ejercicios | No | `4eca0fd`, `832a400` · 0.9.0 y 0.9.1 | Pantalla: pregunta al cerrar, Escape y pregunta al salir (04/12); el resto sin verificar | D-024 (el idioma inglés es D-007) |
| X-9 | Usa el idioma del sistema en diálogos GTK | Fija `LANGUAGE=es` (o `en`) para el programa y los que abre | No | `832a400` · 0.9.1 | Sin verificar | D-007 |
| X-10 | Tema GTK del sistema | Fija el tema (`Breeze-Dark` o `Adwaita`) y puede reabrirse al iniciar para aplicarlo | No | `e71df5d`, `b4b9f28`, `a95533f` · 0.8.0 y 0.9.0 | Sin Breeze: sin verificar | D-005 (respaldo sin Breeze); D-025 |
| X-11 | La ventana de ejecución abre con tamaño fijo | Escala con la letra y recuerda el tamaño (`~/.pseint/nova-psterm`) | No | `0d402e6` · 0.9.0 | Pantalla | General |
| X-12 | Títulos y mensajes "PSeInt"; error grave sin enlace | "PSeInt Nova"; el error grave pide contarlo en los issues; barra de estado con versión; ícono propio | No | `e71df5d`, `0d402e6` · 0.8.0 y 0.9.0 | Texto del error fatal sin verificar | D-026 |

## Quitado o reemplazado

| ID | Original | Nova | Algoritmo | Commit · versión | Verificación | Aprobación |
|---|---|---|---|---|---|---|
| Q-1 | Instala accesos directos (primer arranque y Configurar > "Actualizar accesos directos...") | Quitado: pisaba los del original | No | `b4b9f28` · 0.9.0 | Pantalla | D-005 |
| Q-2 | Busca actualizaciones de PSeInt al iniciar y desde Ayuda | Desactivado; Ayuda > Buscar actualizaciones consulta las de Nova (A-11). También se fue el aviso para Windows sobre antivirus | No | `e71df5d`, `85d9890`, `100eb82` · 0.8.0 y 0.9.0 | test actualizador | General |
| Q-3 | "Acerca de" con "Copyleft 2003-2025 por Pablo Novara", su correo, versiones por módulo, enlace "ver más" (`about.html`) y un huevo de pascua con 42 clics en el logo | Ventana nueva: acredita a Pablo Novara, GPL v2, enlaces; sin correo, "ver más" ni huevo de pascua; versiones en "Copiar detalles" | No | `25d2c10`, `1f40b92` · 0.8.0 | Pantalla (04/12): los dos enlaces web, Licencia y Copiar detalles; Cerrar y Copiar detalles probados el 05/12 | D-027 (la autoría "Circular Natural" es D-002) |
| Q-4 | Pantalla de inicio original (3 s) | Pantalla nueva de 2 s, con crédito a Pablo Novara y el lema "La misma esencia, con una interfaz renovada." | No | `3a30cd2` a `f54433b` · 0.9.1 | Aspecto visto por el usuario (v0.7.0); duración sin verificar | D-028 (el lema, D-019) |
| Q-5 | Ayuda con doble línea en cada página | Una sola línea | No | `f5c55d9` · 0.8.0 | Pantalla (índice, oscuro) | D-029 |

Los botones A−, A+ y "exportar diagrama" que se quitaron de la barra (`36f7968`, D-010) los había agregado Nova: respecto del original no se quitó ningún botón.

## Ayudas y funciones agregadas

Salvo que se indique, están en el menú **Nova**.

| ID | Original | Nova | Algoritmo | Commit · versión | Verificación | Aprobación |
|---|---|---|---|---|---|---|
| A-1 | No existe | Menú Nova, con submenús | No | `8c31ac6` · 0.9.1 | Pantalla; los cuatro submenús (04/12) | D-009 |
| A-2 | Ejemplos y comandos sueltos | 7 plantillas que crean un algoritmo nuevo | Sí: escribe código | `eed025e` · 0.9.0 | test plantillas (las ejecuta) | General |
| A-3 | Ctrl+I corrige sangrado | "Formatear algoritmo" (Ctrl+Shift+I): sangrado y mayúsculas de palabras clave | No debería cambiar resultados; reescribe el texto | `84981b1` · 0.9.0 (con el error de B-1) | test formato; deshacer en pantalla (04/12) | General |
| A-4 | No existe | "Corregir palabras clave mal escritas": propone y pregunta | Sí, si se acepta. Puede dar falsos positivos | `8ed9dbe` · 0.9.0 | test sugerencias; algoritmos reales de cursada sin verificar | General |
| A-5 | Explicación de cada error | Agrega "Sugerencia" (activado por defecto) | No | `fd811ae` · 0.9.0 | test sugerencias; no se contrastó cada número de error con el intérprete | General |
| A-6 | Recupera archivos solo si el programa falla | Además copia cada 60 s lo no guardado (activado por defecto) y ofrece Recuperar / Descartar | No | `885bc1f` · 0.9.0 | Pantalla (04/12): copia al intervalo real, oferta tras cierre forzado y Descartar; Recuperar y dos instancias probados el 05/12 (con dos fallos, ver HANDOFF) | General |
| A-7 | Entradas predefinidas que se cargan a mano y se pierden al cerrar | Se recuerdan por algoritmo en `~/.pseint/nova-entradas` y al reabrir quedan activadas (por defecto) | **Sí: `Leer` puede tomar los datos guardados sin preguntar** | `234c12a` · 0.9.0 | "Guardar como", apagar la opción y archivo renombrado sin verificar | General |
| A-8 | No existe | Exportar el diagrama como imagen desde el menú (usa la exportación original) | No | `abe7aa9`, `36f7968` · 0.9.0 y 0.9.2 | Pantalla (04/12): png, bmp, jpg y svg | D-010 (ubicación); función General |
| A-9 | Elegir perfil a mano | "Importar fuentes y perfil de PSeInt": lee la configuración original, no la modifica | Sí: cambia el perfil del lenguaje, con confirmación | `f580cdc` · 0.9.0 | Perfil personalizado sin verificar | General |
| A-10 | Perfiles incluidos | Suma `UTN-TUPAD-Ingreso2026` con su ícono (logo de UTN) | Solo si se elige ese perfil | `133d971` · 0.8.0 | Pantalla (04/12): figura en la lista con ícono y descripción; no está contrastado con una fuente de la cátedra | D-022 (queda como un perfil más, con el logo) |
| A-11 | Descarga manual (el original solo avisa) | **Consulta GitHub al iniciar (activado por defecto), descarga el paquete, comprueba SHA-256 y reemplaza los archivos del programa** | No; una versión nueva puede cambiar cosas | `100eb82`, `393bf7b` · 0.9.0 y 0.9.2 | test actualizador; 0.9.1 a 0.9.2 desde la app y Windows sin verificar. El SHA-256 sale del mismo release: no protege contra un repo comprometido | Pedido (actualizador) |
| A-12 | No existe | "Reportar un problema" y "Novedades" abren GitHub en el navegador | No | `0d402e6`, `832a400` · 0.9.0 y 0.9.1 | Pantalla (04/12): ambas piden abrir la dirección correcta (navegador simulado) | D-030 |
| A-13 | No existe | Modo presentación (Shift+F11) | No | `4973306` · 0.9.0 | Pantalla (04/12): ejecutar dentro del modo y salir | General |
| A-14 | Interfaz en español | Menú Nova, preguntas y selectores de archivo en inglés opcional | No | `832a400` · 0.9.1 | Pantalla (04/12): cambio a inglés desde el menú y reinicio; la pregunta de reinicio sale en inglés con botones Sí / No | D-007 |
| A-15 | La Ayuda Rápida se abre sola o con Shift+F1; su título no dice qué muestra | Botón al final de la barra y opción en el menú Nova para abrirla o cerrarla; título "Ayuda Rápida — <contenido>", que cambia solo con el contenido; texto de uso si está vacía (0.9.4) | No | pantalla (05/12): vacía, Función, el caso del título, error 106, Shift+F1, cierre con X, menú y botón, barra en 800 px; test ayuda rapida. Inglés, tema claro, ejercicio, resultados y modo presentación sin verificar | D-039 |
| A-16 | La Ayuda Rápida cerrada no deja nada a la vista | Pestaña inferior solo bajo el editor, visible mientras el panel está cerrado y oculta en modo presentación | No | 0.9.4 | Pantalla virtual (05/12); test `test/nova/test_quickhelp.cpp` | D-040 |
| A-17 | El ancho de los paneles laterales se ajusta solo arrastrando | Doble clic en el borde lo ensancha hasta que todo se lea (como mucho media ventana) | No | 0.9.4 | Pantalla virtual (05/12): Variables, Operadores y Paso a paso; test `test/nova/test_panelfit.cpp` | D-040 |
| A-18 | La Ayuda Rápida de una instrucción solo explica los marcadores de la plantilla o abre una página entera del manual | Ficha por instrucción: qué hace, cómo se escribe, ejemplo con su salida real, error común (con el perfil en que falla) y enlace al manual; 12 instrucciones, con los botones de Comandos y Shift+F1 | No | 0.9.4 | Test `test/nova/test_instructions.cpp` corre cada ejemplo y cada error con el intérprete en perfil estricto y flexible; pantalla virtual (07/12): Comandos y Shift+F1, tema claro y oscuro, enlace al manual, palabra sin ficha. Además, cada texto nuevo arranca desde arriba (antes conservaba el desplazamiento) | D-042, D-043 |
| A-19 | La Ayuda Rápida muestra el código en blanco y negro | Fichas en color: título con franja de acento, código coloreado como en el editor (palabras clave, funciones, operadores, cadenas, números, comentarios), salida con otro fondo y error común con los colores de las anotaciones de error; sigue el tema claro, oscuro o de alto contraste y se redibuja al cambiar el fondo del editor. El editor y la ayuda leen una sola paleta (`nova_palette.h`), preparada para temas personalizados (sin publicar) | No | test paleta, test highlight, test fichas; pantalla (09/12, usuario) | D-050, D-051 |

## Interfaz

| ID | Original | Nova | Algoritmo | Commit · versión | Verificación | Aprobación |
|---|---|---|---|---|---|---|
| I-1 | Tamaño fijo, iconos chicos | Toda la interfaz escala (menú "Tamaño de la interfaz", Ctrl++ / Ctrl+-), correcciones de doble escala en Wayland | No | `e71df5d`, `550600e`, `2d59671` · 0.8.0 | Vista por el usuario (v0.7.0); 150/170 en varios paneles sin verificar | Pedido (v0.7.0); "Zoom normal": D-005 |
| I-2 | Iconos originales | Iconos nuevos en barra, menús, paneles, comandos, ayuda y figuras; ícono de la aplicación | No | `25d2c10`, `77ad980`, `f74ceb8`, `efe46a7`, `d65199f` · 0.8.0 y 0.9.0 | Pantalla, parcial | Pedido (v0.7.0 iconos); figuras: General |
| I-3 | Tema según el sistema en el primer arranque | Claro / oscuro con botón al final de la barra y "Seguir al sistema" (se aplica al iniciar); reinicia reabriendo los archivos. El paquete de Linux arranca en oscuro (visto en el primer arranque, 04/12) | No | `e71df5d`, `a95533f`, `832a400` · 0.8.0 a 0.9.1 | Cambio de tema del escritorio sin verificar | D-031 (el primer arranque, D-025) |
| I-4 | No existe | Alto contraste | No | `ba272ab` · 0.9.0 | Pantalla (04/12): activado desde el menú; reinicia reabriendo el archivo guardado | General |
| I-5 | No existe | − y + por panel; − y + de la letra del código junto a las pestañas | No | `e71df5d`, `36f7968` · 0.8.0 y 0.9.2 | Pantalla; pestañas divididas sin verificar | D-010 (pestañas); D-032 (paneles) |
| I-6 | Variables y Operadores en orden fijo | Se puede elegir cuál va primero | No | `1df4de8` · 0.8.0 | Pantalla | Pedido (v0.7.0) |
| I-7 | Panel Paso a paso de ancho fijo, botones de ancho distinto | Se abre mostrando todas las etiquetas, se puede angostar; botones alineados | No | `95f2857`, `bbed067`, `8fa27c1`, `a69517d`, `46d16da` · 0.9.0 y 0.9.2 | Pantalla; ventana chica y tema claro sin verificar | Pedido (diseño del panel) |
| I-8 | Editor de diagramas sin escala | Escala, tema, iconos, lienzo completo en pantallas escaladas, título propio, no excede la pantalla | No | `f74ceb8`, `1f40b92` · 0.8.0 | La barra usa la misma medida de iconos que la principal (D-037, 0.9.4; en Wayland escalado salía más chica; corregido y confirmado por el usuario el 05/12). Insertar o mover figuras y Nassi-Shneiderman sin verificar | Pedido (diagrama) |
| I-9 | Ayuda con botones con marco, fondo claro | Ayuda rediseñada y oscura en tema oscuro; ayuda rápida con Ctrl+rueda | No | `f5c55d9`, `e71df5d` · 0.8.0 | Pantalla (índice, oscuro) | D-033 |
| I-10 | Barra de herramientas original | Más compacta para entrar en 800 px; lo de Nova al final | No | `d65199f`, `832a400` · 0.9.0 y 0.9.1 | Pantalla | General |
| I-11 | Los botones de Comandos muestran todos la misma explicación general | Cada botón explica su instrucción; la general queda sobre el título "Comandos" (0.9.4) | No | Pantalla (04/12): un botón y el título | D-037 |

## Arreglos de la 0.9.3

| ID | Antes | Ahora | Algoritmo | Verificación | Aprobación |
|---|---|---|---|---|---|
| B-1 | "Formatear algoritmo" (de Nova) cambiaba las mayúsculas de variables llamadas como una palabra clave | Respeta los nombres del usuario | Solo el texto | `c2b9dc9` · 0.9.3 · test formato | Pedido (arreglo aprobado y commit del 04/12) |
| B-2 | El lanzador de Linux no abría rutas relativas | Las abre | No | `c2b9dc9` · 0.9.3 · test lanzador | Pedido (arreglo aprobado y commit del 04/12) |
| B-7 | Un subproceso que se llama sin fin cierra el intérprete (segmentation fault), sin mensaje | Error 335 "Demasiadas llamadas anidadas" poco antes de agotar la pila | Solo cuando antes se caía, y en un margen chico antes: en Linux con pila de 8 MB, el máximo de una función simple pasó de 2042 a unos 1960 niveles | 0.9.3 · test caídas; ventana de ejecución y Windows sin verificar | D-020 |
| B-8 | `Fin:Algoritmo` o `x:Proceso` hacen caer el análisis | Muestra los errores y termina normalmente (error 334 para la cabecera mal ubicada) | Solo se rechaza lo que antes se caía | 0.9.3 · test caídas | D-020 |
| B-9 | `Redimensionar` achicando un arreglo lee memoria fuera de rango y libera mal | Corregido | No debería cambiar resultados | 0.9.3 · `test/interp` 195/195 también con AddressSanitizer | D-020 |
| B-10 | Si no se puede abrir el archivo al guardar, escribe igual y aparece un `assert` de wx con botón "Stop" | Falla el guardado sin el `assert` (0.9.4) | No | test guardado; pantalla (04/12): solo el error de wx (en inglés), sin `assert`, y la pestaña sigue sin guardar | D-035 |
| B-11 | Una pestaña nueva sin editar deja a la vista las variables de la anterior | El panel queda vacío; al volver a otra pestaña se llena de nuevo (0.9.4) | No | pantalla (04/12): pestaña nueva y vuelta a la anterior | D-038 |
| B-13 | Autoguardado (A-6): la pestaña recuperada se llamaba `<sin_titulo>**` y, al Recuperar, la copia vieja se borraba en el acto: hasta el próximo ciclo (hasta 60 s) lo recuperado solo estaba en memoria | Título sin los `*` y copia inmediata de lo recuperado antes de borrar la vieja (sin publicar) | No | test autoguardado (título); la copia inmediata, por código, sin ver en pantalla | D-048 |
| B-14 | Guardar escribe directo sobre el archivo: un corte o un disco lleno a mitad de camino lo deja vacío o incompleto | Escribe un temporal al lado y lo renombra encima, con los mismos permisos; un enlace se resuelve y sigue siendo enlace; si la carpeta no deja escribir, guarda como antes (sin publicar) | No | test guardado (renombre, permisos, enlace, sin temporales) | D-049 |

## Compilación y paquetes

| ID | Diferencia | Algoritmo | Commit · versión | Verificación | Aprobación |
|---|---|---|---|---|---|
| B-6 | Todos los programas, incluido el intérprete, se compilan de nuevo con `build.sh` (Linux) o MSYS2 (Windows): no son los binarios oficiales | No debería; **no se comparó contra el PSeInt oficial** | `e53f10e` · 0.9.0 | 195/195 casos de `test/interp` | General |
| B-3 | Ajustes para compilar con las wxWidgets actuales (conversiones de texto, `.mb_str()`, guardado, enlaces de GTK) | No | `e71df5d`, `947d70d`, `cb07049` · 0.8.0 y 0.9.0 | Compila en CI | D-034 |
| B-4 | Paquetes portables Linux x64 y Windows x64/ARM64 con wxWidgets incluido, sin firma; AppImage solo local | No | `7e80308`, `bde8d16`, `b5a936a`, `b92d98e` · 0.8.0 y 0.9.0 | Linux probado en contenedores; Windows sin ejecutar | D-003, D-004, D-006; ARM64: Pedido |
| B-5 | `runall.sh` ahora compara cada salida y falla si difiere | No | `2bfb655` · 0.9.0 | Corre en CI | General |
| B-12 | Instaladores por usuario: `install.sh` en Linux y `setup.exe` (Inno Setup, sin firma) en Windows x64 y ARM64; `.psc` solo si se pide (0.9.4 solo Linux; el `setup.exe` de Windows sigue sin publicar) | No | 0.9.4 | Linux: test instalador; Windows sin compilar ni ejecutar | D-044 |

## Pendiente de aprobación o verificación

**Sin registro de aprobación:** ninguna fila (revisión D-021 a D-034).

**Solo cubierto por el pedido en bloque (`General`):** X-6, X-7, X-11, Q-2, A-2 a A-9, A-13, I-2 (figuras), I-4, I-10, B-5, B-6.

**Sin verificar, en todo o en parte:** X-1, X-4, X-8, X-9, X-10, X-12, Q-3, Q-4, A-4 a A-7, A-9 a A-11, I-1 a I-3, I-5, I-7, I-8, B-6 y todo Windows en ejecución.

## Índice de archivos

Cada archivo cambiado respecto de `4827192` y las filas que lo explican. Rutas desde `src/`, salvo `build.sh` y `packaging/`.

| Archivo | Filas |
|---|---|
| `build.sh` | B-6 |
| `packaging/appimage.sh` | B-4, B-12 |
| `packaging/paquete-linux.sh` | B-4, B-2, B-12 |
| `packaging/paquete-windows.sh` | B-4, B-12 |
| `packaging/probar-paquete-linux.sh` | B-4, B-12 |
| `bin/icono.png` | X-12, I-2 |
| `bin/imgs/` | I-2, X-12 (íconos de la app; `letra_*` y `exportar_flujo` quedaron sin uso) |
| `bin/imgs-hd/` | I-2 |
| `bin/perfiles/` | A-10 |
| `configs/config.lnx` | B-3 |
| `configs/config.arm64` | B-4 |
| `configs/config.winci` | B-4 |
| `pseint/SynCheck.cpp` | X-1, B-8 |
| `pseint/Evaluar.cpp` | B-7 |
| `pseint/new_memoria.h` | B-9 |
| `pseint/case_map.cpp` | X-1 |
| `pseval/Makefile.common` | X-8 |
| `pseval/mxCreatorWindow.cpp` | X-8 |
| `psterm/Makefile` | B-3 |
| `psterm/mxConsole.cpp` | X-12 |
| `psterm/mxFrame.cpp` | X-11, X-12 |
| `psdraw3/Application.cpp` | I-8 |
| `psdraw3/EntityEditorDraw.cpp` | I-8 |
| `psdraw3/Events.cpp` | I-8 |
| `psdraw3/Global.cpp` | I-8 |
| `psdraw3/Global.h` | I-8 |
| `psdraw3/MainWindow.cpp` | I-8, X-8, X-10 |
| `psdraw3/Makefile.common` | I-8 |
| `psdraw3/ProcessSelector.cpp` | I-8 |
| `psdraw3/ShapesBar.cpp` | I-8 |
| `psdraw3/StatusBar.cpp` | I-8 |
| `psdraw3/Text.cpp` | I-8 |
| `psdraw3/Trash.cpp` | I-8 |
| `psdraw3/glRenderer.cpp` | I-8 |
| `wxPSeInt/Application.cpp` | X-10, X-9, Q-1, Q-2, A-6, A-11 |
| `wxPSeInt/Application.h` | X-10 |
| `wxPSeInt/ConfigManager.cpp` | X-2, X-3, X-4, X-11, A-9 |
| `wxPSeInt/ConfigManager.h` | X-2, A-9 |
| `wxPSeInt/HelpManager.cpp` | A-18, A-19 |
| `wxPSeInt/HelpManager.h` | A-18 |
| `wxPSeInt/Makefile.common` | B-3 |
| `wxPSeInt/error_recovery.cpp` | X-12 |
| `wxPSeInt/ids.h` | A-1, A-16 |
| `wxPSeInt/mxAboutWindow.cpp` | Q-3 |
| `wxPSeInt/mxAboutWindow.h` | Q-3 |
| `wxPSeInt/mxArt.cpp` | I-1 |
| `wxPSeInt/mxBitmapButton.cpp` | I-1, I-7 |
| `wxPSeInt/mxBitmapButton.h` | I-7 |
| `wxPSeInt/mxConfig.cpp` | A-14, X-8 |
| `wxPSeInt/mxDebugWindow.cpp` | I-1, I-7 |
| `wxPSeInt/mxDesktopTestGrid.cpp` | X-8 |
| `wxPSeInt/mxExportPreview.cpp` | I-1 |
| `wxPSeInt/mxHelpWindow.cpp` | I-9 |
| `wxPSeInt/mxHtmlWindow.cpp` | I-9, Q-5 |
| `wxPSeInt/mxHtmlWindow.h` | I-9 |
| `wxPSeInt/mxInputDialog.cpp` | A-7, A-14 |
| `wxPSeInt/mxInputDialog.h` | A-7 |
| `wxPSeInt/mxMainWindow.cpp` | A-1 a A-19, I-1 a I-7, I-10, X-5, X-7, X-8, Q-1, Q-2 |
| `wxPSeInt/mxMainWindow.h` | A-1, A-15 a A-17, A-19, B-13 |
| `wxPSeInt/mxPanelHelper.cpp` | I-1, A-16 |
| `wxPSeInt/mxPanelHelper.h` | A-16 |
| `wxPSeInt/mxProcess.cpp` | I-8, A-7, A-14 |
| `wxPSeInt/mxSource.cpp` | I-1, I-4, X-6, B-3, A-6, B-10, A-18, A-19 |
| `wxPSeInt/mxSource.h` | A-6 |
| `wxPSeInt/mxSplashScreen.cpp` | Q-4 |
| `wxPSeInt/mxSplashScreen.h` | Q-4 |
| `wxPSeInt/mxStatusBar.cpp` | X-12, I-1 |
| `wxPSeInt/mxUpdatesChecker.cpp` | X-8 |
| `wxPSeInt/mxUtils.cpp` | I-1, I-2 |
| `wxPSeInt/mxVarWindow.cpp` | I-1, B-3 |
| `wxPSeInt/mxWelcome.cpp` | X-12 |
| `wxPSeInt/string_conversions.h` | B-3 |
| `wxPSeInt/nova_ask.h` | X-8 |
| `wxPSeInt/nova_write.h` | B-10, B-14 |
| `wxPSeInt/nova_x11.h` | I-8 |
| `wxPSeInt/nova_autosave.cpp` | A-6, B-13 |
| `wxPSeInt/nova_autosave.h` | A-6, B-13 |
| `wxPSeInt/nova_format.h` | A-3, B-1 |
| `wxPSeInt/nova_lang.h` | A-14 |
| `wxPSeInt/nova_highlight.h` | A-19 |
| `wxPSeInt/nova_instructions.h` | A-18, A-19 |
| `wxPSeInt/nova_palette.h` | A-19 |
| `wxPSeInt/nova_panelfit.h` | A-17 |
| `wxPSeInt/nova_quickhelp.h` | A-15, A-16 |
| `wxPSeInt/nova_suggest.h` | A-4, A-5 |
| `wxPSeInt/nova_templates.h` | A-2 |
| `wxPSeInt/nova_theme.h` | X-10, I-3 |
| `wxPSeInt/nova_update.cpp` | A-11 |
| `wxPSeInt/nova_update.h` | A-11 |
| `wxPSeInt/nova_update_core.h` | A-11 |
| `wxPSeInt/ui_art.h` | I-5, I-1 |
| `wxPSeInt/ui_scale.h` | I-1, I-3, X-10 |
| `test/interp/run.sh` | B-5 (solo permisos) |
| `test/interp/runall.sh` | B-5 |
| `test/nova/` | tests de Nova |
