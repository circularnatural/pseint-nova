# Decision log

## D-001 — Versión para Windows postergada (03/12/2026)

Queda como "nice to have" para cuando Nova esté más pulida. Dónde compilar (GitHub Actions, Surface o cruzada) se decide al retomarlo.

## D-002 — Repo público (03/12/2026)

Se publica este repo con su historial, con la autoría "Circular Natural" y `LICENSE` (GPL v2) en la raíz. Se descartaron un repo limpio sin historial y dejarlo privado.

Estado al 03/12/2026: sin ejecutar, el repo sigue privado (el cambio de visibilidad fue rechazado).

## D-003 — Descargas portables para Linux y Windows (03/12/2026)

Pedido del usuario: la página de GitHub debe ofrecer ejecutables para Linux y Windows, idealmente portables. Retoma Windows, que D-001 había postergado. Linux: `.tar.gz` portable (`surface/build/paquete-linux.sh`). Windows: pendiente de definir dónde se compila.

## D-004 — Publicación y build de Windows (03/12/2026)

Elegida A: commit, push, release con el paquete portable de Linux y build portable de Windows x64 en GitHub Actions. Se descartaron publicar solo Linux y compilar en la Surface (ARM64).

## D-005 — Primeros arreglos de la auditoría v0.8.0 (03/12/2026)

Elegida A: arreglos 1 (accesos directos), 2 (temporales propios en `~/.pseint/nova`), 3 (tema oscuro sin Breeze) y 9 (Ctrl+0) de `AUDITORIA-v0.8.0.md`. Se descartaron hacer 1 a 8 de una vez y empezar por funciones nuevas.

Nota (03/12/2026, v0.8.1): D-002 ejecutada, el repo ya es público.

## D-006 — Descargar appimagetool para el AppImage (03/12/2026)

Aprobado: bajar `appimagetool-x86_64.AppImage` y `runtime-x86_64` de github.com/AppImage a una carpeta temporal fuera del repo y ejecutar appimagetool (`surface/build/appimage.sh`). Se descartó dejar la función 17 sin hacer.

## D-007 — Publicar como v0.9.0 y alcance del idioma (03/12/2026)

Pedido del usuario: sanear, commit, push y release con GitHub Actions antes de seguir. Supuesto: la versión es 0.9.0 (main ya tiene las funciones nuevas; 0.8.1 nunca se publicó). Idioma, elegida A: selector Español / English en Nova para diálogos y menú Nova, con español por defecto; se descartaron traducir toda la interfaz y solo los botones del sistema.

## D-008 — Publicar 0.9.1 (03/12/2026)

Elegida B: publicar ya idioma, barra y pestañas como v0.9.1. Se descartaron probarlo antes en el equipo y corregir primero el actualizador (límite de consultas, `**`, orden No / Sí).

## D-009 — Publicar 0.9.1 con el menú ordenado (03/12/2026)

Elegida A: publicar la 0.9.1 con el menú Nova en submenús. Se descartaron ajustar más el orden y publicar el menú anterior.

## D-010 — Botones de letra y exportar fuera de la barra (03/12/2026)

Pedido del usuario: − y + junto a las pestañas del código, como en los paneles; quitar A−, A+ y exportar diagrama de la barra de herramientas (exportar ya está en la ventana del diagrama). Se descartó sumar iconos repetidos.

## D-011 — Publicar 0.9.2, ordenar backlog y probar un reto (03/12/2026)

Elegido por el usuario, en este orden: A) publicar 0.9.2 (probada en su equipo), B) ordenar `BACKLOG.md`, C) prueba chica de un reto (función 5). 

## D-012 — Autocompletado con la primera grafía (04/12/2026)

Elegida B: se queda `2e52c87` (la sugerencia usa la forma en que se escribió la variable la primera vez) como mejora chica, aunque el PSeInt original hace otra cosa. Se descartó revertirlo.

## D-013 — Identidad de Nova (04/12/2026)

Elegida A: misma ejecucion que PSeInt, mejor experiencia; el editor puede mejorar y el lenguaje no cambia. Sin frases hechas: el nombre ya promete lo nuevo. Se descartaron volver a solo rediseno visual y cambiar el lenguaje. README sin editar todavia.

## D-014 — Regla de alcance de Nova (04/12/2026)

Aprobado por el usuario, complementa D-013. Sí: que PSeInt se lea y se use mejor; arreglar caídas y errores comprobados. No: cambiar el lenguaje o los resultados, ni sumar funciones grandes "porque estaría bueno". Retos y lecciones quedan en pausa (deja sin efecto el paso C de D-011). En los textos: sin lemas ni frases hechas; se conservan créditos, GPL v2 y la nota de que se hizo con ayuda de IA. Presentación aprobada: "PSeInt Nova es PSeInt, de Pablo Novara, con la interfaz modernizada y algunas correcciones y mejoras chicas. Lo hice para estudiar con más comodidad. No es una versión oficial. Si tu cátedra pide PSeInt, comprobá tus entregas en el original."

## D-015 — Frase de presentación y registro de diferencias (04/12/2026)

Pedido del usuario (transmitido por la sesión de auditoría). Elegida la frase S: "PSeInt Nova es el PSeInt de Pablo Novara, con una interfaz más fácil de leer y algunas correcciones y ayudas chicas." Reemplaza la presentación de D-014; el resto de D-014 sigue. Las diferencias con el original se documentan taxativamente en `docs/DIFERENCIAS.md`: todo cambio nuevo suma o actualiza su fila, con su aprobación real ("sin registro" si no la hay). `test/nova/test_diferencias.sh` controla que ningún archivo modificado falte. El registro no aprueba nada de lo que lista.

Nota (04/12/2026): la frase S volvió a discusión (suena básica); queda provisional. El registro y su regla siguen en pie.

## D-016 — Frase de presentación aprobada (04/12/2026)

Aprobada por el usuario ("va", transmitido por la sesión de auditoría): "PSeInt, con una interfaz más cómoda para quien empieza." Cierra la nota de D-015 y reemplaza la frase S. En README y notas de release la sigue la aclaración de que además hay algunas correcciones y ayudas chicas. Banner: la frase y "Edición no oficial · basada en PSeInt, de Pablo Novara · GPL v2".

## D-017 — La frase de presentación no va dentro de la app (04/12/2026)

Decisión del usuario: "PSeInt, con una interfaz más cómoda para quien empieza" va solo en la documentación y la página de GitHub. El splash queda como estaba, sin cambios.

## D-018 — La frase también en el splash (04/12/2026)

El usuario vio que el splash ya tenia una frase y pidio reemplazarla por la aprobada. Reemplaza lo de D-017 sobre el splash.

## D-019 — Cada frase en su lugar (04/12/2026)

Elegida A: el splash conserva "La misma esencia, con una interfaz renovada." y "PSeInt, con una interfaz más cómoda para quien empieza." va en README, banner, notas y GitHub. Se descartaron intercambiarlas y juntarlas en el banner. Anula D-018.

## D-020 — Hacer los pendientes (04/12/2026)

Aprobado por el usuario ("hace todo lo que quedo", y las cuatro opciones marcadas): arreglar las tres caídas heredadas del intérprete (B-7 a B-9 de `docs/DIFERENCIAS.md`), publicar 0.9.3 e instalarla, comparar la base con el PSeInt oficial y reorganizar `surface/` sin borrar carpetas locales. Supuesto para la recursión: el corte depende de la pila disponible y no de un número fijo, para recortar lo menos posible.

## D-021 — Configuración propia con oferta de importar (04/12/2026)

Revisión de cambios sin aprobación, 1 de 14 (X-2). Elegida B: Nova sigue usando `config-nova` y no toca el original; en el primer arranque, si existe una configuración de PSeInt, pregunta si traer su perfil y fuentes. Si se dice que no, o no hay perfil que traer, aparece la bienvenida de siempre.

## D-022 — El perfil UTN queda como uno más (04/12/2026)

Revisión de cambios sin aprobación, 2 de 14 (A-10). El usuario: "dejale el logo, hay otras cosas cargadas con el logo, cargala como una mas". `UTN-TUPAD-Ingreso2026` queda sin cambios, con el logo, como los demás perfiles incluidos. Se descartaron quitar el logo, aclarar que no es oficial y sacarlo del paquete. Sigue sin contrastarse con una fuente de la cátedra.

## D-023 — La apariencia del primer arranque queda (04/12/2026)

Revisión de cambios sin aprobación, 3 de 14 (X-4). Elegida A: quedan el primer arranque maximizado, los iconos `imgs-hd` y el tamaño según la pantalla. Se descartaron abrir sin maximizar y volver a los iconos originales. El maximizado sigue sin verificar en pantalla.

## D-024 — Los carteles de pregunta propios quedan (04/12/2026)

Revisión de cambios sin aprobación, 4 de 14 (X-8). Elegida A: queda el diálogo propio Sí / No / Cancelar. Se descartaron volver al estándar y usarlo solo en Linux. En pantalla solo se verificaron la pregunta al cerrar y Escape; Windows sin ejecutar.

## D-025 — El tema de Nova queda (04/12/2026)

Revisión de cambios sin aprobación, 5 de 14 (X-10). Elegida A: Nova sigue fijando el tema (`Breeze-Dark` o `Adwaita`) y reabriéndose cuando hace falta. Se descartaron volver al tema del escritorio y que el primer arranque siga su claro u oscuro. El primer arranque sigue en I-3.

## D-026 — Nombre, ícono y error grave quedan (04/12/2026)

Revisión de cambios sin aprobación, 6 de 14 (X-12). Elegida A: quedan "PSeInt Nova" en títulos y mensajes, la versión en la barra de estado, el enlace a los issues de Nova en el error grave y el ícono propio. Se descartaron rediseñar el ícono y volver al nombre original. El texto del error grave sigue sin verificar.

## D-027 — La ventana Acerca de queda (04/12/2026)

Revisión de cambios sin aprobación, 7 de 14 (Q-3). Elegida A: queda la ventana de Nova, sin el correo de Pablo Novara, el enlace "ver más" ni el huevo de pascua, que no estaba anotado en el registro. Se descartaron sumar copyleft y correo, y volver a la original. Botones y enlaces sin verificar.

## D-028 — La pantalla de inicio de Nova queda (04/12/2026)

Revisión de cambios sin aprobación, 8 de 14 (Q-4). Elegida A: queda la pantalla de Nova de 2 segundos. Se descartaron volver a 3 segundos y a la imagen original. La duración sigue sin verificar.

## D-029 — La raya única de la ayuda queda (04/12/2026)

Revisión de cambios sin aprobación, 9 de 14 (Q-5). Elegida A: donde la ayuda original tiene doble raya, Nova muestra una. Se descartó volver a la doble.

## D-030 — Reportar un problema y Novedades quedan (04/12/2026)

Revisión de cambios sin aprobación, 10 de 14 (A-12). Elegida A: quedan las dos opciones del menú Nova. Se descartaron quitar Novedades y quitar ambas. El clic sigue sin verificar.

## D-031 — Las opciones de tema quedan (04/12/2026)

Revisión de cambios sin aprobación, 11 de 14 (I-3). Elegida A: quedan el botón de la barra, Tema Claro / Oscuro y "Seguir al sistema". Se descartaron quitar el botón y quitar "Seguir al sistema". El primer arranque en oscuro del paquete de Linux sigue lo ya elegido en D-025; sin verificar.

## D-032 — El zoom por panel queda (04/12/2026)

Revisión de cambios sin aprobación, 12 de 14 (I-5). Elegida A: quedan los botones − y + de los paneles. Se descartó quitarlos.

## D-033 — La ayuda rediseñada queda (04/12/2026)

Revisión de cambios sin aprobación, 13 de 14 (I-9). El usuario: "apruebo todas (recomendada)". Queda la ayuda rediseñada, oscura en tema oscuro y con zoom por Ctrl+rueda en la ayuda rápida. Aprobada en bloque, sin explicación individual previa. En pantalla solo se verificó el índice en oscuro.

## D-034 — Los ajustes de compilación quedan (04/12/2026)

Revisión de cambios sin aprobación, 14 de 14 (B-3). Mismo pedido que D-033. Quedan los ajustes para compilar con las wxWidgets actuales. Aprobada en bloque, sin explicación individual previa. Verificado: compila en CI.

## D-035 — Arreglar el assert al fallar el guardado (04/12/2026)

Elegida A: comprobar que el archivo se abrió antes de escribir, con test (`src/test/nova/test_guardado.sh`). Se descartó dejarlo solo anotado. Encontrado al verificar X-7 en pantalla virtual; el código venía del original.

## D-036 — Tono sobrio en las páginas de GitHub (04/12/2026)

El usuario pidió quitar la estrella por cliché, evitar expresiones que suenen infantiles y dar a todo GitHub un aspecto formal, amigable y sobrio. Los títulos del README usan ◆; se quitan los demás emojis y la estrella fugaz del banner; insignias planas en gris. Supuesto: el ícono de la app y la pantalla de inicio no cambian. Reemplaza la preferencia de 🌠 como símbolo en las páginas públicas.

Corrección del usuario (04/12/2026): la estrella del banner está bien; lo que sobraba era el emoji del título. El banner vuelve a como estaba y los títulos siguen con ◆.

Segunda corrección (04/12/2026): 🌠 va en el título "Hacia dónde va". Pendiente de elección: el emoji de "Por qué existe".

Elegido para "Por qué existe": 🪧 (opción 4, "quizá").

## D-037 — Barra de PSDraw y ayudas de Comandos (04/12/2026)

Pedido del usuario: la barra del diagrama respeta el tamaño y la lógica de la barra principal; cada botón de Comandos explica su función y la explicación general queda solo sobre el título "Comandos".

## D-038 — Variables limpias en una pestaña nueva (04/12/2026)

El usuario preguntó por qué quedaban variables viejas y pidió arreglarlo. Un archivo nuevo sin editar vacía el panel; al volver a otra pestaña se muestran las suyas. El comportamiento venía del original.

## D-039 — Ayuda Rápida por etapas (05/12/2026)

El usuario pidió que la Ayuda Rápida tenga título propio y sea más didáctica. Elegida A: por etapas (título y botón; después color y pestaña plegable; al final contenido). Se descartaron empezar por el contenido y rehacer el panel. El diseño de cada etapa requiere aprobación.

## D-040 — Pestaña inferior de la Ayuda Rápida y ajuste con doble clic (05/12/2026)

El usuario pidió las dos cosas con la opción A: la pestaña de abajo queda solo bajo el editor (capa 0 de AUI), visible mientras el panel está cerrado y oculta en modo presentación. El doble clic en el borde de un panel lateral solo lo ensancha, como mucho hasta media ventana; después se puede angostar. Se descartó la franja a todo el ancho.

## D-041 — IA en la Ayuda Rápida, después del contenido (07/12/2026)

El usuario preguntó si se le podía sumar IA a la Ayuda Rápida y eligió A: primero se termina el contenido estático por instrucción (D-039); después, una IA opcional, apagada por defecto, que solo da pistas y explica errores, nunca el algoritmo resuelto. Se descartaron sumarla ya con un modelo local (instalación pesada), con una API en la nube (clave, costo y código del alumno fuera de la máquina) y una IA que resuelva ejercicios (contraria al propósito didáctico). El proveedor y el diseño se deciden más adelante, con un relevamiento de opciones con datos en vivo.

## D-042 — Ayuda Rápida: el contenido antes que el color (07/12/2026)

La pestaña plegable de la etapa 2 de D-039 ya se hizo con D-040; quedaban el color y el contenido. El usuario eligió B: primero el contenido por instrucción (qué hace, cómo se escribe, ejemplo probado con el intérprete, error común), en un archivo propio de Nova, sin tocar los `.hlp` originales. El color va después. Se descartaron empezar por el color y hacer las dos cosas juntas. El diseño detallado de esta etapa requiere aprobación antes de implementar.

## D-043 — Fichas de la Ayuda Rápida en una tabla en código (07/12/2026)

El usuario aprobó el diseño del contenido por instrucción y eligió A: las fichas viven en `src/wxPSeInt/nova_instructions.h` (UTF-8), como `nova_templates.h`, y las prueba `test/nova` con el intérprete. Se descartaron un archivo de texto editable sin compilar (analizador, instalación y fallos en ejecución) y reescribir `comandos.hlp` (no se tocan los `.hlp` originales). El diseño aprobado está en `HANDOFF.md`.

## D-044 — Instaladores: Inno Setup y script (05/12/2026)

El usuario pidió instaladores para Linux, Windows x64 y Windows ARM64 que ayuden a elegir la ubicación. Elegida A: un `.exe` de Inno Setup por arquitectura de Windows e `install.sh` en el paquete de Linux. Se descartaron MSI con WiX, sumar un `.deb` y seguir solo con portables. El diseño requiere aprobación.

Numerada D-040 en su rama; renumerada D-044 al integrarla, porque `main` ya usaba D-040 (pestaña inferior de la Ayuda Rápida).

Aprobado el diseño (05/12/2026): `docs/superpowers/specs/2026-12-05-instaladores-design.md`.

## D-045 — Identificador propio de la ventana (09/12/2026)

La barra de KDE mostraba el ícono viejo porque Nova y el PSeInt original se anunciaban con la misma clase, `wxPSeInt`, y KDE tomaba la entrada del original. Elegida A: Nova usa `pseint-nova` (`SetClassName`, `gdk_set_program_class` y el nombre de programa de GLib en `OnInit`) y el `.desktop` que escribe `install.sh` trae `StartupWMClass=pseint-nova`. Se descartó solo quitar la clase del `.desktop` original (no corrige a otros equipos). Verificado con `kdotool`: la ventana pasa a `pseint-nova`; el ícono en la barra lo debe confirmar el usuario.

Seguimiento (09/12/2026): no alcanzó. Faltaba regenerar `icon48.png` (`icono.py` no incluía 48 y el ícono de la ventana seguía siendo el del original), y KDE seguía agrupando la ventana con `pseint.desktop` del PSeInt original aunque la clase ya era `pseint-nova`: con su `StartupWMClass` cambiado a `wxPSeInt-original` quedó un solo ítem en la barra. Causa exacta del emparejamiento sin determinar (el proceso y el nombre de instancia siguen siendo `wxPSeInt`); una solución general sería renombrar el binario.

## D-046 — Actualización del GitHub (09/12/2026)

Pedido del usuario: actualizar el GitHub, auditarlo, hacerlo más atractivo y proponer mejoras para ejecutarlas. Hechos: README con insignias vivas (versión, descargas, CI de Linux), sección de ayudas para quien empieza, descarga corregida (la 0.9.4 es solo Linux: Windows enlaza a la 0.9.3), instalación con `install.sh` y preguntas frecuentes; `LICENSE` pasa al texto canónico de la GPL v2 para que GitHub la reconozca; `CONTRIBUTING.md`, `SECURITY.md`, plantilla de pull request y `issue config`; temas del repo; imagen social en `docs/img/social.png` (se sube a mano en Settings). Se descartaron Discussions y un sitio con GitHub Pages (más mantenimiento que valor para el tamaño actual) y fotos nuevas de la ventana. Tono sobrio de D-036.

## D-047 — Operadores se ajusta al iniciar (09/12/2026)

Pedido del usuario: que al iniciar el panel Operadores y Funciones tome el ancho necesario para leer todas sus etiquetas, sin impedir angostarlo después. Se reusa el ajuste del doble clic de D-040 (`NovaFitSidePanel`: solo ensancha y como mucho hasta media ventana) al iniciar y al volver a mostrar el panel. Compilado, tests de Nova en verde e instalado en `surface/linux/app`; falta verlo en pantalla.

Confirmado por el usuario en pantalla (09/12/2026): funciona bien.

## D-048 — Arreglos del autoguardado (09/12/2026)

Pedido del usuario ("hace todo" sobre los pendientes). Los dos fallos del 05/12: el título guardado incluía el `*` de modificado y al recuperar se sumaba otro (`<sin_titulo>**`); se quita con `NovaAutosaveTitle` (test `test_autosave.sh`). Al Recuperar se borraba la copia vieja en el acto; ahora lo recuperado se copia a la carpeta de esta ejecución antes de borrarla. Supuesto: con Descartar o Más tarde el comportamiento no cambia. La copia inmediata no se vio en pantalla.

## D-049 — Guardado atómico (09/12/2026)

Resto de la auditoría, verificado vigente: `NovaWriteFile` abría el archivo con "w" y escribía encima. Ahora escribe `<archivo>.nova-<pid>.tmp` y lo renombra encima, copiando los permisos; un enlace simbólico se resuelve para no reemplazarlo; si la carpeta no deja crear el temporal, guarda directo como antes. Test `test_guardado.sh` (cambio de inodo, permisos, enlace y sin temporales). Supuesto: en Windows no se copian permisos ni se resuelven enlaces.

## D-050 — Ayuda Rápida en color: diseño aprobado (09/12/2026)

El usuario aprobó ("Sí, implementalo") la propuesta `docs/superpowers/specs/2026-12-09-ayuda-rapida-color-design.md`: paleta única `NovaPalette` compartida con el editor, código coloreado como en el editor, ficha nueva, redibujo al cambiar de tema y temas personalizados a futuro (solo el punto de entrada). Prioridad pedida: que quede colorida, atractiva y moderna, con los colores de PSeInt para cada elemento.

## D-051 — Ayuda Rápida en color, implementada (09/12/2026)

Implementa D-050. `nova_palette.h`: `NovaPalette` y `NovaBuiltinPalette(oscuro, contraste)` con los valores de siempre del editor; `mxSource::SetColours` lee de ahí (ningún color cambia). `NovaLoadPalette` queda como punto de entrada para temas personalizados (`~/.pseint/temas/<nombre>.ini`), sin implementar. `nova_highlight.h`: coloreo con las palabras clave y funciones del perfil. Ficha nueva en `NovaInstructionHtml`: franja de acento, código con el fondo del editor, salida con el fondo alternativo, error común con los colores de las anotaciones. El cambio de tema de la app reinicia la ventana, así que la ficha sale con el tema nuevo; el cambio de fondo solo del editor redibuja la ficha abierta. Tests `test_palette`, `test_highlight` y `test_instructions` ampliado. Falta verlo en pantalla.

Confirmado por el usuario en pantalla (09/12/2026): las fichas se ven bien.
