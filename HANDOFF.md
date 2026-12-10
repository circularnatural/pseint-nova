# Handoff (09/12/2026, 0.9.4) — PSeInt Nova

Alcance del proyecto: D-013 a D-016 en `governance/DECISION_LOG.md`. Compilar y estructura: `docs/DESARROLLO.md`. Las notas de sesiones anteriores quedan en el historial (`git log -p HANDOFF.md`).

## Estado

- Publicada: v0.9.4 (solo Linux) desde `0de0352`, CI verde y SHA-256 verificado (09/12/2026). Trae la Ayuda Rápida con fichas (D-039 a D-043), `install.sh`/`uninstall.sh` (D-044) y el ícono/clase de ventana `pseint-nova` (D-045). Windows sigue en v0.9.3: el `setup.exe` no se probó en un Windows real (BACKLOG). Antes: v0.9.3 desde `87a5f4d` (D-020).
- Instalada en `surface/linux/app` el código de la 0.9.4 compilado en este equipo (no el paquete publicado); respaldos en `dist/`. En KDE la ventana abre con clase `pseint-nova` y el ícono nuevo; para eso se cambió `StartupWMClass` en `~/.local/share/applications/pseint.desktop` (el PSeInt original, fuera del repo) a `wxPSeInt-original`. Causa exacta del emparejamiento sin determinar (D-045).
- Fuentes en `src/`, empaquetado en `packaging/`. `surface/` quedó solo con cosas locales fuera de Git.
- La base `4827192` es idéntica al código oficial de PSeInt 20250314 (ver `docs/DIFERENCIAS.md`).
- Frases (D-019): el splash conserva "La misma esencia, con una interfaz renovada."; la de D-016 va en docs y GitHub.

## Pendiente

- D-048 (autoguardado: título sin `*` y copia inmediata al recuperar) y D-049 (guardado atómico): commiteados sin push, instalados el 09/12/2026 (respaldo `dist/wxPSeInt-antes-de-D-049`). Sin ver en pantalla.
- Ayuda Rápida en color (D-050 aprobado, D-051 implementado): commiteada sin push, instalada el 09/12/2026 (respaldo `dist/wxPSeInt-antes-de-D-051`). El usuario confirmó en pantalla que se ven bien (09/12/2026). Después, IA (D-041) con relevamiento en vivo.
- Decisiones abiertas: `Para` con paso 0 (bucle infinito, heredado del original), actualizador (bloquea la ventana durante la descarga; el SHA-256 viene del mismo origen, sin firma) y solución general del agrupado en KDE.

- D-047 (09/12/2026): Operadores y Funciones se ajusta al iniciar y al mostrarse (mismo ajuste que el doble clic). Pusheado; instalado en `surface/linux/app` (respaldo `dist/wxPSeInt-antes-de-D-047`). El usuario confirmó en pantalla que funciona (09/12/2026).
- D-046: imagen social `docs/img/social.png` pendiente de subir a mano en Settings → Social preview.

- D-037 (barra de PSDraw, ayudas de Comandos) y D-038 (panel Variables): subidos a `main`, sin release. Instalados el 04/12/2026 en `surface/linux/app` (respaldo `dist/app-antes-de-D-037.tar.gz`); sin abrir la ventana después.
- La barra de PSDraw de D-037 salía 1,6 veces más chica en Wayland escalado (psdraw3 corre en X11): corregido con `nova_x11.h` y `test_escala`, compilado en una copia. Instalado el 04/12/2026 (`754a1f9`, respaldo `dist/app-antes-de-escala-psdraw.tar.gz`); el usuario confirmó en su pantalla que los íconos coinciden (05/12/2026). La pantalla virtual solo X11 no reproduce este caso.

- Revisión de lo que `docs/DIFERENCIAS.md` dejaba sin registro: terminada (D-021 a D-034; D-033 y D-034 aprobadas en bloque). Sigue lo "sin verificar"; la próxima decisión es D-039.
- `main` en GitHub hasta `0de0352` (09/12/2026); la rama y el worktree `instaladores` se integraron y se borraron.
- Ayuda Rápida, fichas por instrucción (D-042, D-043, A-18): implementadas el 07/12/2026 (`ddec808`), publicadas en 0.9.4. Instaladas el 07/12/2026 en `surface/linux/app` (solo `bin/wxPSeInt`; respaldo `dist/app-antes-de-D-043.tar.gz`); el binario dice `e38d48a-dirty` porque se compiló en la copia del scratchpad con los fuentes de `ddec808`. Sin abrir la ventana después. Ver "Fichas por instrucción".
- IA en la Ayuda Rápida (D-041): elegida A, va después del contenido de D-039, opcional y apagada por defecto, solo pistas. Sin diseño ni proveedor elegidos.
- Resto de la auditoría (notas locales, fuera del repo): `Para` con paso 0, guardado no atómico, actualizador que congela la ventana y no comprueba autoría.
- Carpetas locales viejas en `surface/` (`build/src*`, `pseint-home`, respaldos) y mover la app instalada: requiere permiso.
- `AUDITORIA-v0.8.0.md` y `PLAN-v0.9.md` son locales: no commitear (repo público) ni borrar sin permiso.

- Cartel `assert` al fallar el guardado: arreglado (D-035, B-10), visto en pantalla virtual; sin publicar ni instalar. La próxima decisión es D-039.
- CI de Linux en verde para `0bb4448`.
- Vistos en pantalla virtual el 04/12 (build de `08ace4c` en una copia): A-6 (intervalo real y Descartar), A-8 (png, bmp, jpg), A-10, A-13, A-14, I-4 y B-10. Sin caídas en `coredumpctl`. X-4 (maximizado) no se puede ver ahí: no hay gestor de ventanas.

## Fallos encontrados el 05/12/2026 (sin arreglar)

- Ayuda Rápida, título equivocado: arreglado con la etapa 1 (A-15).
- Ayuda Rápida, etapa 1 (título, botón, menú, texto de uso): commiteada, sin push ni instalar; vista en pantalla virtual (05/12). Sin ver: inglés, tema claro, ejercicio, resultados sin errores y modo presentación. Faltan las etapas 2 y 3 (D-039).
- A-7 (entradas recordadas) sigue sin verificar.

## Ayuda Rápida: etapa 1 hecha (pedido del 05/12/2026), D-039: elegida A

Pedido: título propio que persista y diga qué muestra; color en el texto; evaluar pestaña que sube y baja como las laterales; botón en la barra principal; enriquecerla para que la app sea más didáctica. Sin código hasta que elija y apruebe el diseño (brainstorming).

- Propuesta A (recomendada), por etapas: 1) título "Ayuda Rápida — <contenido>" (arregla el fallo de arriba) y botón con estado al final de la barra, más entrada en menú Nova; 2) color al mostrar (en `mxHtmlWindow::SetPage`, claro y oscuro, sin tocar los `.hlp`) y pestaña inferior plegable; 3) contenido por instrucción (qué hace, cómo se escribe, ejemplo probado con el intérprete, error común), en archivo propio de Nova.
- B: empezar por el contenido. C: panel nuevo (no recomendada).
- Código: `QuickHelpPanelPolicy` en `mxMainWindow.cpp` (`CreateQuickHelp`, `Show*`, `ShowQuickHelp`), `mxHtmlWindow.cpp`, `mxPanelHelper.cpp` (hoy dibuja solo vertical), `CreateToolbars`, `HelpManager.cpp`, `NovaAddHint`; textos en `src/bin/help/{comandos,errores}.hlp` (Latin-1).
- Pantalla virtual: lista en el scratchpad de la sesión del 05/12 (temporal); la receta está en "Cómo trabajar".

### Diseño de la etapa 1 (aprobado el 05/12/2026; implementada el 05/12/2026)

- Título "Ayuda Rápida — <contenido>": nombre de la instrucción o palabra buscada, "Error N", "Errores de sintaxis" o "Ejercicio". Cambia solo cuando cambia el contenido y respeta el idioma inglés (`NovaT`).
- Botón con estado (abierto/cerrado) al final de la barra principal, después del de tema, y la misma opción en el menú Nova. La X del panel desmarca el botón. Ícono nuevo junto a los de Nova.
- Si se abre sin contenido, muestra una línea que explica cómo usarlo (Shift+F1, botones de Comandos, errores).
- Prueba: la composición del título en una función aparte con su `test/nova`; después, ver en pantalla virtual el caso reproducido y que la barra entre en 800 px.
- Fuera de esta etapa: color, pestaña, contenido, fallos del autoguardado.

## Fichas por instrucción de la Ayuda Rápida: implementadas (07/12/2026), D-042 y D-043

- Hecho: `nova_instructions.h` (12 fichas), `HelpManager::GetCard` usado por `GetCommandText`, Shift+F1 y el menú contextual; `ShowHelpText` vuelve arriba al cambiar de texto. Test `test_instructions.cpp` con el intérprete. Visto en pantalla virtual: Comandos, Shift+F1, tema claro y oscuro, enlace al manual, palabra sin ficha. Sin ver: inglés, zoom distinto de 150, Wayland real, perfil con arreglos desde 0.
- Repetir: la ficha muestra Hasta Que aunque el botón inserte Mientras Que (según perfil o Shift).
- Lo que sigue (D-039): color; después, IA opcional (D-041).

Diseño aprobado:

- Hoy: los botones de Comandos muestran `comandos.hlp` (solo explica los marcadores de la plantilla) vía `HelpManager::GetCommandText`; Shift+F1 abre una página entera del manual vía `HelpManager::GetQuickHelp` (`mxMainWindow.cpp`, cerca de la línea 1075; botones cerca de 1133-1239). `HelpManager.cpp` y `mxMainWindow.cpp` son Latin-1: editarlos por bytes.
- Ficha: Qué hace · Cómo se escribe · Ejemplo (con su salida real) · Error común (diciendo en qué perfil falla) · enlace "Más en el manual" a la página de siempre. Título con `NovaQhTitle`.
- Aparece con los botones de Comandos y con Shift+F1; si la palabra no tiene ficha, se muestra lo de antes.
- 12 fichas: Escribir, Leer, Asignar, Definir, Dimensionar, Si, Según, Mientras, Repetir, Para, Para Cada, SubProceso/Función. Claves de búsqueda con y sin tilde, en minúscula.
- Tabla en `src/wxPSeInt/nova_instructions.h` (UTF-8, sin wxWidgets), al estilo de `nova_templates.h`; la composición del HTML en una función pura testeable.
- Test en `src/test/nova` (como `test_templates.cpp`): cada ejemplo corre con perfil estricto y flexible y su salida coincide con la de la ficha; cada error común falla de verdad en el perfil que declara (error de sintaxis, o corte por `timeout` si es un bucle infinito). Sin intérprete compilado, el test valida solo la estructura.
- Solo en castellano; el título se traduce con `NovaT` (el manual tampoco está en inglés).
- Muestras verificadas el 07/12/2026 con `bin/bin/pseint --fortest` compilado:
  - Escribir: `Escribir "Hola, ", nombre, "!";` da `Hola, Ana!`. Error común: sin coma (`Escribir "Hola, " nombre;`) da `SynError 54` en estricto, pero el flexible lo acepta.
  - Mientras: cuenta regresiva desde 3 da `3 2 1 Despegue`. Error común: no actualizar la variable, bucle infinito (corte por timeout, código 124).
- Verificación final: pantalla virtual (botón de Comandos y Shift+F1, tema claro y oscuro), sin instalar hasta que el usuario lo pida.

## Pestaña inferior y ajuste con doble clic (05/12/2026), D-040

- Instalado en `surface/linux/app` el 05/12/2026 desde `e38d48a`, junto con la etapa 1 de la Ayuda Rápida (respaldo `dist/app-antes-de-D-040.tar.gz`); sin abrir la ventana después. Las notas de más arriba sobre la etapa 1 sin instalar quedan superadas.
- Hechos: A-16 (pestaña bajo el editor) y A-17 (doble clic en el borde de un panel lateral). Vistos en pantalla virtual; sin push.
- Sin ver: tema claro, inglés, ejercicio, Prueba de Escritorio, zoom distinto de 150, Wayland real.
- El doble clic solo ensancha; Comandos ya abre con su ancho completo.

## No probado

- Windows en ejecución (incluido el actualizador).
- Actualizador 0.9.1 a 0.9.2 desde la app.
- Wayland real y GNOME para la mayoría de las funciones; montaje FUSE del AppImage.
- Panel Paso a paso con ventana chica, zoom 150/170 y tema claro; pestañas divididas.
- Deshacer tras formatear o corregir tipeos.

## Cómo trabajar

- Fuentes: `src/`. Cambios de Nova: `git diff 4827192:surface/linux/src HEAD:src`.
- Varios `.cpp` son Latin-1, a veces con CRLF: editar por bytes.
- `./build.sh` hace clean y falla si hay un `wxPSeInt` abierto desde `src/bin` (NTFS): compilar en una copia.
- Instalar: cerrar el programa y copiar `bin/bin/{wxPSeInt,psterm,psdraw3}` a `surface/linux/app/bin/` (también `pseint`, `psexport`, `pseval` y `psdrawE` si cambian).
- Pantalla virtual, antes de repetirla: ningún `dbus-run-session` con la configuración estándar. Usar `--config-file` con un conf propio sin `<standard_session_servicedirs/>` (en el de `kwin_wayland` y en el de la app). El 04/12 hubo 34 SIGABRT de `xdg-desktop-portal-kde` y `ksecretd` entre 14:50:15 y 14:51:47, coincidentes con esas pruebas (causa inferida). Verificar con `coredumpctl list --since "-5 min"`. Usar también un navegador simulado en `mimeapps.list`: un clic abrió la app real del manejador `https`.
- Pruebas en pantalla virtual: `nova_update_check=0` en una config temporal y un `xdg-open` falso en `PATH`.
- Receta que no dejó caídas: `kwin_wayland --virtual` bajo `dbus-run-session --config-file` propio, con `Xwayland :77` adentro y la app con otro bus igual. Entrada y capturas por XTEST. Sin gestor de ventanas, los diálogos de otro proceso necesitan `set_input_focus` antes de teclear, y el selector de archivos no responde al teclado sin eso.
- `src/bin/bin` puede estar desactualizado: `test/nova` contra binarios viejos da SIGSEGV en `test_caidas` (pasó el 04/12 a las 14:56). Compilar en una copia antes de correrlo.
- Push y release solo con autorización.
- Lo que PSeInt no tenía va en el menú Nova.
- Páginas públicas: tono formal, amigable y sobrio, sin emoji 🌠 en títulos ni expresiones infantiles; la estrella del banner se queda (D-036).
- D-036 (🪧 en "Por qué existe", 🌠 en "Hacia dónde va", ◆ en el resto) subido a `main` el 04/12/2026. Textos de los releases v0.9.0 a v0.9.3 actualizados el 04/12/2026 (v0.8.0 no lo necesitaba); originales en `dist/releases-antes-D-036/`.
