# Handoff (04/12/2026, 0.9.3) — PSeInt Nova

Alcance del proyecto: D-013 a D-016 en `governance/DECISION_LOG.md`. Compilar y estructura: `docs/DESARROLLO.md`. Las notas de sesiones anteriores quedan en el historial (`git log -p HANDOFF.md`).

## Estado

- Publicada: v0.9.3 desde `87a5f4d` (CI de Linux y Windows en verde, SHA-256 de los tres paquetes verificados). D-020.
- Instalada en `surface/linux/app` la 0.9.3 compilada en este equipo; respaldo `dist/app-antes-de-0.9.3.tar.gz`. No se abrió la ventana después de instalar.
- Fuentes en `src/`, empaquetado en `packaging/`. `surface/` quedó solo con cosas locales fuera de Git.
- La base `4827192` es idéntica al código oficial de PSeInt 20250314 (ver `docs/DIFERENCIAS.md`).
- Sin publicar ni instalar: `8443cc0`, que ofrece importar el perfil de PSeInt en el primer arranque (D-021); probado en pantalla virtual.
- Frases (D-019): el splash conserva "La misma esencia, con una interfaz renovada."; la de D-016 va en docs y GitHub.

## Pendiente

- D-037 (barra de PSDraw, ayudas de Comandos) y D-038 (panel Variables): subidos a `main`, sin release. Instalados el 04/12/2026 en `surface/linux/app` (respaldo `dist/app-antes-de-D-037.tar.gz`); sin abrir la ventana después.
- La barra de PSDraw de D-037 salía 1,6 veces más chica en Wayland escalado (psdraw3 corre en X11): corregido con `nova_x11.h` y `test_escala`, compilado en una copia. Instalado el 04/12/2026 (`754a1f9`, respaldo `dist/app-antes-de-escala-psdraw.tar.gz`); el usuario confirmó en su pantalla que los íconos coinciden (05/12/2026). La pantalla virtual solo X11 no reproduce este caso.

- Revisión de lo que `docs/DIFERENCIAS.md` dejaba sin registro: terminada (D-021 a D-034; D-033 y D-034 aprobadas en bloque). Sigue lo "sin verificar"; la próxima decisión es D-039.
- `main` subido a GitHub el 04/12/2026; sin release nuevo.
- Resto de la auditoría (notas locales, fuera del repo): `Para` con paso 0, guardado no atómico, actualizador que congela la ventana y no comprueba autoría.
- Carpetas locales viejas en `surface/` (`build/src*`, `pseint-home`, respaldos) y mover la app instalada: requiere permiso.
- `AUDITORIA-v0.8.0.md` y `PLAN-v0.9.md` son locales: no commitear (repo público) ni borrar sin permiso.

- Cartel `assert` al fallar el guardado: arreglado (D-035, B-10), visto en pantalla virtual; sin publicar ni instalar. La próxima decisión es D-039.
- CI de Linux en verde para `0bb4448`.
- Vistos en pantalla virtual el 04/12 (build de `08ace4c` en una copia): A-6 (intervalo real y Descartar), A-8 (png, bmp, jpg), A-10, A-13, A-14, I-4 y B-10. Sin caídas en `coredumpctl`. X-4 (maximizado) no se puede ver ahí: no hay gestor de ventanas.

## Fallos encontrados el 05/12/2026 (sin arreglar)

- Autoguardado: la pestaña recuperada queda como `<sin_titulo>**` (`nova_autosave.cpp` guarda el título de la pestaña con su `*`).
- Autoguardado: al Recuperar se borra la copia vieja en el acto; hasta el próximo ciclo (hasta 60 s) lo recuperado solo está en memoria.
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

## Pedido sin código: pestaña inferior y ajuste con doble clic (05/12/2026)

- Pestaña de la Ayuda Rápida abajo, siempre visible al estar cerrada, imitando las pestañas laterales originales (ícono y rótulo desde el inicio de la franja), encima de la barra de estado y sin romperla. Supuesto: franja solo bajo el editor (opción A; el usuario no respondió A/B). Base: variante horizontal de `mxPanelHelper` y pane propio; la X vuelve a la pestaña; sincronizar con `NovaSyncQuickHelp`.
- Doble clic sobre el borde de un panel lateral (Variables, Operadores y los demás): ensancharlo justo hasta que todo se lea, sin perder que se pueda angostar ni cerrar a pestaña. Reusar la lógica de `NovaDebugWidth` / `NovaFitDebugPanel`; el doble clic se puede enganchar como `OnPaneZoom` (`aui_manager.Bind`).
- Capturas del usuario (fuera del repo): `/home/circularnatural/.config/Claude/side-session-notes/local_cb822d03-a8ac-4e28-ab64-3bc992960a1a/` (`pestanas-izquierda.png`, `pestanas-derecha.png`, `paneles-abiertos.webp`).
- Instalar la etapa 1 en `surface/linux/app` está aprobado y sin hacer: la app estaba abierta. Copiar también `bin/imgs*/tools/*/ayuda_rapida.png`.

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
