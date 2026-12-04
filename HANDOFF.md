# Handoff (03/12/2026, 0.9.2 publicada) — PSeInt Nova

## Autocompletado y mayúsculas (04/12/2026, arreglo en `2e52c87` local, instalado en `app/bin`, sin push. El PSeInt original sin alterar hace lo mismo; el caso del usuario no se reprodujo)
- Si la variable aparece después en minúscula, la lista sugiere esa grafía y Enter reemplaza lo tipeado (`Leer Descuento` pasa a `Leer descuento`). Antes ganaba la última aparición; ahora la primera (mapa limpiado en cada análisis, `test/nova/test_grafia.sh`): `CaseMapFill` (`pseint/case_map.cpp`); sugiere `MakeCompletionFromIdentifiers` (`wxPSeInt/mxSource.cpp`).
- Al probar en pantalla virtual: poner `nova_update_check=0` en la config temporal y un `xdg-open` falso en PATH (el aviso de versión nueva más teclas abrió una app del sistema).

## Estado
- v0.9.2 publicada desde `97f928e` (6 archivos, CI linux y windows en verde, SHA-256 verificados). Reemplaza todo lo de abajo que diga "sin release". `app/bin` en `2e52c87` (respaldo `dist/app-antes-de-2e52c87.tar.gz`).
- **No probado:** Windows en ejecución, actualizador 0.9.1 a 0.9.2 desde la app.
- Sigue (D-011): B ordenar `BACKLOG.md` (typos y sugerencias ya salieron en 0.9.0), después C prueba chica de un reto.
- Para C: convertir ejercicios de cátedra a `.psz` empezando por Celsius a Kelvin, solo local; no publicar su texto sin permiso. `pseval` compara la salida completa exacta; formato en `surface/linux/src/pseval/formato_paquete.txt`.

# Handoff (03/12/2026, panel Paso a paso, en `origin/main`) — PSeInt Nova

## Panel Paso a paso (03/12/2026)
- Diseño pedido: plegado muestra el rótulo vertical; al abrirse (inicio o desplegado) se ve todo entero; después se puede angostar hasta el título, cortando etiquetas. No hay plegado automático al arrastrar.
- Visto en pantalla virtual: arrancar plegado y abrir, arrancar abierto, angostar, plegar con × y reabrir.
- Push autorizado, sin release (`VERSION` 0.9.1). `app/bin` en `46d16da` (respaldo `dist/app-antes-de-46d16da.tar.gz`); falta verlo en el equipo.
- **No probado:** − y + del panel tras este cambio, ventana chica, zoom de interfaz 150/170, tema claro, Windows.

# Handoff (03/12/2026, actualizador y barra, sin push) — PSeInt Nova

## Actualizador y botones (03/12/2026, D-010, sin push ni publicar)
- Actualizador (`393bf7b`): si la API falla, lee `releases/latest` y las notas del tag; notas sin `**`; Sí / No. Visto en pantalla virtual con la API simulada caída: aviso, instalación desde un paquete local armado a mano y reinicio.
- La 0.9.1 instalada no tiene estos arreglos: valen desde la versión que los publique.
- − y + de la letra del código en la barra de pestañas; fuera de la barra de herramientas A−, A+ y exportar diagrama (queda el disquete del diagrama, Archivo > Exportar y menú Nova). Visto en pantalla virtual: − , +, lista de pestañas y disquete.
- **No probado:** pestañas divididas (arrastrar), tema claro, zoom 150/170, Windows, camino con `wget`. `app/bin` actualizado a `36f7968` (respaldo `dist/app-antes-de-36f7968.tar.gz` y `*.prev`); falta verlo en el equipo. `VERSION` sigue en 0.9.1.
- `imgs*/letra_*` y `exportar_flujo.png` quedaron sin uso.

## Estado actual: v0.9.1 publicada (03/12/2026)
- Release `v0.9.1` desde `f54433b` (6 archivos, CI en verde): idioma, barra, pestañas, menú Nova en submenús y splash de 2 s. `surface/linux/app` tiene el mismo código.
- **Reemplaza todo lo de abajo que diga "sin push" o "sin publicar".**
- Sin probar: Windows (compila, nadie lo ejecutó), cambio de idioma desde el menú, submenús Pruebas y errores y Preferencias, actualizador 0.9.0 a 0.9.1 desde la app.
- Pendiente del actualizador: límite de 60 consultas por hora por IP (falla en silencio), `**` crudos en las notas, pregunta de reinicio en orden No / Sí.
- Compilar con la app abierta desde `src/bin` rompe (NTFS): compilar en una copia.

## Menú Nova ordenado (03/12/2026, D-009)
Submenús Pruebas y errores, Apariencia y Preferencias (`8c31ac6`). Visto en pantalla virtual el menú y Apariencia; **no probado**: los otros submenús y sus opciones. La 0.9.1 se publica con este orden.

## Publicación v0.9.1 (03/12/2026, D-008)
Push y release de idioma, barra y pestañas. Reemplaza el "sin push" de abajo. `app/` sigue en `832a400` (mismo código, rotulado 0.9.0).

## Estado tras publicar v0.9.0 (03/12/2026)
- Release `v0.9.0` publicado desde `8522126` (CI Linux y Windows x64/ARM64 en verde). Los commits posteriores (idioma, barra, pestañas) están **sin push**.
- `surface/linux/app` actualizado a `832a400`; respaldo en `dist/app-antes-de-0.9.0.tar.gz` y `app/bin/*.prev`.
- Actualizador probado: 0.8.9 armada a mano bajó, verificó e instaló la 0.9.0 real (el JSON del release se leyó de un archivo local porque la API estaba en el límite). No probado: reinicio posterior, Windows.
- Pendiente: la API de GitHub sin clave permite 60 consultas por hora por IP y el aviso automático falla en silencio (aula con una sola IP); las notas salen con `**` crudos; la pregunta de reinicio del actualizador sigue en orden No / Sí.

## Idioma, barra y pestañas (03/12/2026, D-007, sin push)
`nova_lang.h` (`NovaT`), `NOVA_LANG` heredado por los otros programas. Auditoría de menús contra `surface/build/src-original`: lo nuevo está solo en Nova; en la barra quedó al final. Única diferencia en menús viejos: falta Configurar > "Actualizar accesos directos..." (quitado en D-005 porque pisaba los del PSeInt original).
**No probado:** cambiar el idioma desde el menú (reinicio), cajas de texto y selectores en inglés, diálogo de actualización en inglés, diagrama y ejercicios, Windows. Los selectores de GTK necesitan el paquete de idioma del sistema (acá no está el español: salen en inglés).
**Ojo al compilar:** `./build.sh` falla si hay un `wxPSeInt` abierto desde `src/bin` (NTFS deja `.fuse_hidden`), y antes borra los demás binarios.

## Publicación v0.9.0 (03/12/2026, D-007)
Push y release pedidos por el usuario. Notas en `docs/NOTAS-RELEASE.md`, historial en `CHANGELOG.md`. Reemplaza lo de abajo sobre publicar 0.8.1.

## Preguntas en español y splash (03/12/2026, sin push)
`NovaAsk` (`wxPSeInt/nova_ask.h`): Sí / No / Cancelar, en ese orden (`4eca0fd`). Splash de 3 s (`1f4a7e8`). Visto en pantalla virtual: la pregunta al cerrar un archivo y Escape. **No probado**: las demás preguntas, botones Sí y No, diagrama y editor de ejercicios, duración del splash, Windows. Siguen en inglés: diálogo de texto de preferencias (`mxConfig.cpp`), avisos de un solo botón y selectores de archivo.

## Funciones medianas de la auditoría (sin push ni publicar)
`main` local; `VERSION` sigue en 0.8.1 (vale el aviso de abajo sobre publicar: 0.8.1 probada = `6b557b4`).

- 7, autoguardado cada 60 s (`nova_autosave_secs`) en `~/.pseint/nova/autoguardado/<pid>`; ofrece Recuperar / Descartar / Más tarde. El original solo guardaba al fallar (se conserva). `885bc1f`.
- 2, Nova > Corregir palabras clave mal escritas (pregunta antes; solo primera palabra y Entonces/Hacer finales). `8ed9dbe`.
- 1, Nova > Sugerencias en los errores: se suma a la ayuda de error original. `fd811ae`.
- 6, entradas de prueba recordadas por ruta en `~/.pseint/nova-entradas`. El original ya predefinía y cargaba/guardaba a mano. Al reabrir queda tildado "Utilizar entrada predefinida" como se dejó. `234c12a`.
- 15, botón de barra y Nova > Exportar diagrama (usa la exportación original: svg, png, bmp, jpg). Se achicó el relleno de la barra para que entre en 800 px. `abe7aa9`.
- 13, Nova > Apariencia > Alto contraste (sobre claro u oscuro; reinicia). `ba272ab`.
- 16, figuras de Nassi-Shneiderman y de entrada/salida alternativa redibujadas al doble. Las líneas ya salían nítidas a escala 2: no se tocaron. `efe46a7`.
- 17, `surface/build/appimage.sh` (parte del `.tar.gz`); reiniciar reabre `$APPIMAGE`. `b92d98e`.
- 18, **ya existía**: `linux.yml` compila en Debian 12 y prueba en 3 imágenes. Sin cambios.
- 19, ya estaba.

Verificado en el último build: `./build.sh`, intérprete 195/195, `test/nova` (nuevo `test_suggest.cpp`). Cada función se vio en KWin virtual + Xwayland con HOME temporal.

### No probado
- Windows entero (nada compilado desde `cb07049`; hay `.cpp` nuevo: `nova_autosave.cpp`, y `ui_scale.h` usa `config` en `UiGtkTheme`, solo GTK).
- Compilar en Debian 12 y correr el CI con estos commits. Wayland real, GNOME.
- Autoguardado: intervalo real de 60 s, botones Descartar y Más tarde, dos instancias a la vez, apagarlo desde el menú, convivencia con la recuperación por fallo.
- Tipeos: Ctrl+Z tras corregir, algoritmos reales de cursada (falsos positivos). No detecta tipeos de menos de 4 letras.
- Sugerencias: en pantalla solo con el error 106 y tipeos; las pistas por número de error, solo en test unitario (y no cada número contra el intérprete).
- Entradas: Cancelar, "Guardar como" después de predefinir, apagar "Recordar", archivo renombrado (pierde las entradas).
- Exportar: png/bmp/jpg (se guardó svg), entrada del menú Nova, tema claro y zoom 150/170 de la barra.
- Alto contraste: activarlo y quitarlo desde el menú (reinicio), terminal y diagrama con el tema.
- Diagrama: hover real sobre la barra de figuras (en la pantalla virtual solo se expandió fijándola con Tab), arrastrar figuras nuevas, tema claro.
- AppImage: **montaje FUSE** (acá `fusermount` lo negó; se probó con `APPIMAGE_EXTRACT_AND_RUN=1`: abre, ejecuta, archivo relativo, reinicio por tema). El probado se compiló en este equipo, no en Debian 12, y no está en `dist/`. No está en el CI ni en README; no registra icono ni accesos en el sistema.
- Las funciones nuevas no están en `README.md` ni en las notas de release. `app/bin` no se tocó.

## Windows compilado (03/12/2026)
`windows-build` = `cb07049` en GitHub: x64 y ARM64 compilan (run 47142108086); zips con SHA-256 verificado, copiados a `dist/`. Incluyen las funciones chicas. **Nadie los ejecutó todavía.** Antes habían fallado en `5d3e0d0` por `nova_theme.h` (corregido).
El `.tar.gz` de `dist/` es de `0d402e6` (sin funciones chicas): rearmarlo en Debian 12 desde el commit que se publique. `6b557b4` (0.8.1 sin funciones) también compiló en Windows (run 47138603820).
Esto reemplaza lo de abajo que dice que Windows no se compiló y el paso 1 de "Publicar". `main` sigue sin push.

## Funciones chicas de la auditoría (después de v0.8.1, sin publicar)
**Ojo al publicar v0.8.1:** `main` ya tiene estas funciones y `VERSION` sigue en 0.8.1. Para publicar 0.8.1 tal como se probó, usar el commit `6b557b4` (no `HEAD`) para `windows-build` y para `main`; o subir la versión (0.9.0) y rearmar los paquetes. Decide el usuario. `dist/` es el build de `0d402e6`.

- 3, formatear: Nova > Formatear algoritmo (Ctrl+Shift+I). PSeInt solo corregía el sangrado (Ctrl+I). No toca "Y", "O", "No" (suelen ser variables). `84981b1`.
- 4, plantillas: Nova > Nuevo con plantilla (7). PSeInt tiene ejemplos y comandos sueltos, no plantillas. `eed025e`.
- 8, perfil en el primer arranque: **ya existe** en PSeInt (diálogo de bienvenida; `UTN-TUPAD-Ingreso2026` está en la lista). Sin cambios.
- 9, importar: Nova > Importar fuentes y perfil de PSeInt... (lee `~/.pseint/config`, no lo modifica). `f580cdc`.
- 12, tema: Nova > Apariencia > Seguir al sistema. PSeInt solo miraba el tema en el primer arranque. Se aplica al iniciar, no en vivo. `a95533f`.
- 14, presentación: Nova > Modo presentación (Shift+F11). PSeInt tenía pantalla completa (F11). `4973306`.

Probado (Linux, pantalla virtual, `./build.sh`): cada función en pantalla; plantillas ejecutadas con perfil estricto e índices 0 y 1; `test/nova` en verde; intérprete 195/195.

Sin probar: Windows (nada compilado; el tema usa el registro y el importado lee `%USERPROFILE%\pseint\config`), Wayland real, GNOME, el paquete portable, cambiar el tema del sistema entre claro y oscuro desde el escritorio real, ejecutar y paso a paso dentro del modo presentación, F11 durante la presentación, importar un perfil personalizado, formatear con deshacer (Ctrl+Z), plantillas distintas de "Función propia" en pantalla. Las funciones nuevas no están en `README.md` ni en las notas de release. `app/bin` no se tocó.

## Anterior

## Estado al 03/12/2026: v0.8.1 lista en local, falta publicar
`main` local sin push. `PLAN-v0.9.md` y `AUDITORIA-v0.8.0.md` siguen sin commitear (repo público). Push y release solo con autorización.

### Hecho (un commit por ítem)
- Paquete Linux: `wxlib` trae lo que faltaba; compilado en Debian 12 pasa `probar-paquete-linux.sh` en `ubuntu:24.04`, `debian:13` y `debian:12` (job `probar` en `linux.yml`). `dist/PSeInt-Nova-0.8.1-linux-x86_64.tar.gz` es ese build (commit `0d402e6`).
- Barra entera a 800 px (CSS de GTK en `ui_scale.h`).
- Windows ARM64 en la matriz de `windows.yml`.
- README para principiantes, `docs/PRIMER-ALGORITMO.md` (ejemplos corridos con el intérprete), formularios de issues, `docs/NOTAS-RELEASE.md`.
- Actualizador desde la app (`docs/ACTUALIZADOR.md`).
- `VERSION` 0.8.1. Limpieza: arreglos 8, 12, 13, 14, 16. Pulido 17-20. Función 20 (reportar un problema) y 19 (actualizador).
- Auditoría: 20 de 20 arreglos aplicados.

### Probado
- Intérprete 195/195 y `test/nova` en Debian 12.
- KWin virtual: barra a 800 px (claro y oscuro); actualizador con releases falsos en disco (aviso, instalar, reiniciar, borrado de `.nova-old`, omitir, descarga corrupta, sin red en silencio, archivo propio conservado); ventana de ejecución escalada y tamaño recordado.
- El JSON real de `releases/latest` se lee bien.

### Sin probar
- **Windows entero**: no se compiló nada desde estos cambios (x64 ni ARM64). El actualizador en Windows (`curl`, `certutil`, `tar`, renombrar el exe) nunca corrió.
- Los workflows `linux.yml` (incluido `probar`) y la matriz de `windows.yml` nunca corrieron en GitHub.
- Actualizador contra una descarga real por HTTPS, rama `wget`, "No avisar más", "Buscar actualizaciones" desde el menú, reinicio con cambios sin guardar.
- Clic en "Reportar un problema", el texto del error fatal, dos monitores, botón A-, comillas en el nombre, primer arranque maximizado, Wayland real.

### Publicar (en este orden, con OK del usuario)
1. Push de `windows-build` (= `main`) y esperar los dos `.zip`. Si ARM64 falla, quitar su fila de `README.md` y `docs/NOTAS-RELEASE.md`.
2. Release `v0.8.1` con los 6 archivos (tres paquetes y sus `.sha256`) y las notas de `docs/NOTAS-RELEASE.md` (sin el comentario inicial).
3. Push de `main` junto con el release: el README ya habla de 0.8.1.
4. Pedir que alguien pruebe en Windows (x64 y la Surface). El actualizador recién se puede validar de punta a punta con la versión siguiente.
- 32 bits: no se hace (MSYS2 no mostró paquete de wxWidgets i686; Windows 11 no tiene 32 bits).

### Pendiente
- Funciones de la auditoría, en el orden de `PLAN-v0.9.md` (las B ya están): M 1, 2, 6, 7, 13, 15, 16, 17, 18; A 5, 10, 11 (diseñar y confirmar alcance). Antes de cada una, mirar si PSeInt ya la tiene.
- `app/bin` sigue en `b4b9f28` (hay un `wxPSeInt` del usuario abierto desde `app/`).
- `surface/build/src` y `src-original` (no versionados) quedaron como estaban.

## Auditoría v0.8.0 y arreglos 1, 2, 3, 9 (03/12/2026, D-005)
- Informe con 20 arreglos y 20 funciones: `AUDITORIA-v0.8.0.md` (sin commitear a propósito: el repo es **público** y describe fallos abiertos; decide el usuario).
- Hechos: sin instalador de accesos (primer arranque ni menú); temporales en `~/.pseint/nova`; tema oscuro cae a Adwaita si no hay Breeze-Dark; "Zoom normal" usa `UiAutoZoom()`.
- Ctrl+0 es el "zoom a la selección" original: se quitó ese atajo del texto del menú Nova.
- Verificado en KWin virtual + Xwayland propio: sin diálogo de accesos, carpeta creada, "Zoom normal" 150 -> 100 con reinicio.
- **Sin probar:** sistema sin Breeze-Dark, psdraw3, Ctrl++ y Ctrl+- con foco en el editor, Windows.
- Instalado en `app/bin` (commit `b4b9f28`); binarios anteriores en `app/bin/*.prev`. Falta ver en la app real: ejecutar un algoritmo y abrir el diagrama.
- **Sin hacer:** push, release v0.8.1, arreglos 4-8 y 10-20. El repo ya es público (D-002 ejecutada), aunque abajo diga lo contrario.

Estado, compilación y arranque: `docs/DESARROLLO.md`. Lanzador: `surface/linux/app/pseint-nova`
(`~/.local/share/applications/pseint-nova.desktop`, fijado en el panel KDE junto al original).

## Ayuda (03/12/2026)
- Ventana de ayuda con el rediseño Nova: iconos planos (`iconos_nova.py`, `imgs-hd/ayuda`), botones sin marco, índice y ventana escalados, una sola regla arriba y abajo de cada página. Probada en display virtual (tema oscuro, página índice). **Sin probar:** tema claro, Wayland real, clic en los botones.

## v0.8.0 (03/12/2026)
- **Diagrama de flujo (botón y F7):** causa raíz: el lanzador usaba `./pseint`, que antepone `app/lib` (wx viejas del PSeInt oficial) y `psdraw3` (compilado contra las del sistema) moría con `symbol lookup error`. `pseint-nova` ahora ejecuta `bin/wxPSeInt`; copiarlo a `app/` si se rearma la app. `app/lib` quedó sin uso (todos los binarios resuelven con las del sistema; exportar imagen con `psdrawE` sin probar).
- PSDraw recibe `--uizoom`/`--uitext`: barra, ventana, panel de figuras, pestaña lateral nueva (`iconos_nova.py`), papelera, texto de estado, líneas, tema GTK y título.
- "Acerca de" rediseñado (cabecera compacta, enlaces, crédito discreto). Splash sin el margen que lo corría hacia arriba.
- Reinicio por tema/tamaño: reabre aunque se haya reinstalado el binario.
- Probado en KWin virtual + Xwayland propio con XTEST, escala 1 y PSDraw a escala 2. **Sin probar:** Wayland real (centrado del splash incluido), arrastrar figuras y papelera, Nassi-Shneiderman, enlaces y "Copiar detalles".
- Pendiente menor: figuras `shapes_ns`/`shapes_alt` con dibujo viejo.
- Push solo con autorización (5+ commits locales; repo privado).

## v0.7.1 (03/12/2026)
- "Acerca de": autor Circular Natural y botón "Repo de Nova". `LICENSE` (GPL v2) en la raíz.
- Perfil `UTN-TUPAD-Ingreso2026` incluido en `src/bin/perfiles`, con el icono de UTN.
- Instalado en `app/bin` (copiar a un temporal y `mv`: no hace falta cerrar el programa; el cambio se ve al reabrir).
- **Sin ver en pantalla:** "Acerca de" nuevo y el perfil en la lista.
- Repo privado; D-002 (publicarlo) sin ejecutar: el cambio de visibilidad fue rechazado. Hasta entonces el botón al repo da 404 a terceros.
- Push solo con autorización.

## Hecho (03/12/2026, v0.1.0)
Ejecución probada, iconos de variables, config `config-nova`, versionado (`build.sh`), splash nuevo, botón de tema.

## v0.6.3 (03/12/2026)
- Doble escala en Wayland corregida (`UiReadDpi` devuelve 96; Xft.dpi solo en X11). Splash 5 s.
- Zoom por defecto según alto útil lógico (`UiAutoZoom`): <1250 100, <1850 125, resto 170. Instalación sin config usa `imgs-hd` (antes `imgs`: iconos de 1 px).
- Nova > Apariencia > Restablecer apariencia (tamaño, tema oscuro, iconos, zoom de paneles; reinicia).
- Cabeceras con − + recortan el título y los paneles tienen ancho mínimo.
- Capturas sin config en KWin virtual + Xwayland a 720p, 1080p y 4K (script de la sesión, no versionado).
- **Sin probar:** clic en "Restablecer apariencia", splash y escala en Wayland real, 1440p y 4K con escala del sistema.

## v0.6.1 (03/12/2026)
Splash sin barra de título en Wayland (titlebar GTK vacío + visual con alfa), frase "La misma esencia, con una interfaz renovada." (también en "Acerca de"), comandos, paso a paso y pestañas laterales a resolución real (`imgs-hd` a 8x en tools, inst, panels, paso). `build.sh` enlaza `-lgdk-3`.
Verificado: capturas en X11 a escala 2 y protocolo Wayland (`request_mode(1)`, `WAYLAND_DEBUG=1`). **Sin ver en pantalla:** transparencia del margen y altura del splash.

## v0.7.0 (03/12/2026): los cinco pedidos pendientes
- **Validado por el usuario (03/12/2026):** la escala y el splash "se ven bien" en su pantalla con v0.7.0. No confirmó uno por uno el resto de lo marcado "Sin probar".
- "Acerca de" con la tarjeta del splash (`NovaDrawCard`), estrella fugaz y botones.
- Soltar la cabecera de un panel lo dejaba flotante e inalcanzable y sin pestaña: se quitó `wxAUI_MGR_ALLOW_FLOATING`.
- Nova > Barra lateral: Variables u Operadores primero (`opers_first`, sin reiniciar).
- PSDraw: se compila con `build.sh`; lienzo completo con escala 2 (glViewport); barra y figuras de `imgs-hd/flow`. Binario original en `app/bin/psdraw3.orig`.
- Iconos de menús y de PSDraw: `python3 iconos_nova.py surface/linux/app`. Los menús GTK reciben 1x y 2x juntos.
- Probado en KWin virtual + Xwayland propio (`-noreset`, `Xft.dpi: 96`) con clics XTEST. **Sin probar:** Wayland real, edición dentro de PSDraw (insertar o mover figuras), diagramas Nassi-Shneiderman, clic en "Restablecer apariencia" y botones de "Acerca de".
- Pendiente menor: las líneas de PSDraw miden 1 px físico a escala 2; variantes `shapes_ns`/`shapes_alt` y pestaña retraída siguen con el dibujo viejo; los menús solo muestran iconos si GTK tiene `gtk-menu-images=true`.
- Preferencia del usuario: 🌠 como símbolo de Nova (el icono de la app no se cambió).

## v0.6.0 (03/12/2026)
Splash vectorial (6 s, tarjeta sobre el centro, frase nueva, también en "Acerca de") e iconos de la barra a resolución real: la app corre en Wayland nativo con escala 2 y los bitmaps 1x se estiraban. `imgs-hd/tools` quedó a 8x.
Reproducir sin capturar el escritorio: `GDK_BACKEND=x11 GDK_SCALE=2 ./bin/wxPSeInt` desde `surface/linux/app` y `import -window`.
Pendiente: confirmar en Wayland la altura del splash; los demás bitmaps (barras laterales, comandos, menús, paneles) siguen a 1x.

## Cómo trabajar
- Fuentes vivas: `surface/linux/src` (versionadas). Cambios de Nova: `git diff 4827192 -- surface/linux/src`.
- Varios .cpp son Latin-1 con CRLF posible: editar por bytes.
- Compilar con `./build.sh` (hace clean).
- Instalar: cerrar el programa (`pgrep -x wxPSeInt`; capturar antes para no perder trabajo) y copiar `bin/bin/wxPSeInt`, `bin/bin/psterm` y `bin/bin/psdraw3` a `app/bin/`.
- Capturas: `xwininfo -root -tree | grep -F '"PSeInt Nova"'` y `import -window <id>`. No hay xdotool.

## Otros pendientes
Versionar bien `surface/`; probar paso a paso, diálogos, diagrama de flujo, Ctrl +/-/0;
flechas azules de Escribir/Leer con poco contraste en oscuro.

Pendiente nuevo: ventana de ejecución (psterm) abre chica (550x350) para su letra.

Convención: toda función que PSeInt original no tenía va en el menú **Nova** (v0.2.0).

## v0.5.0 (03/12/2026)
Título "PSeInt Nova", texto homogéneo (Nova > Texto de menus y paneles), botones − + por panel, ayuda oscura, "Acerca de" nuevo, actualizaciones automáticas apagadas.
Instalado en `surface/linux/app`. Pendientes, lo no probado y 10 mejoras: `AUDITORIA.md`.
Remoto privado: https://github.com/circularnatural/pseint-nova (`origin`, rama `main`). Push solo con autorización.
