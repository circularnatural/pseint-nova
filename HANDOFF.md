# Handoff (03/12/2026, v0.7.0) — PSeInt Nova

## Relevo 03/12/2026: v0.8.1 en preparación
Fuentes del trabajo: `PLAN-v0.9.md` y `AUDITORIA-v0.8.0.md` (sin commitear, repo público). `main` local sin push; `VERSION` sigue en 0.8.0. Push y release solo con autorización.

### Hecho y commiteado
- Auditoría 4, 5, 6, 15: `build.sh` compila los 7 módulos; los paquetes salen de `surface/linux/src/bin` (ahí están ahora `imgs-hd` e `icono.png`).
- 7: `.github/workflows/linux.yml` (Debian 12 + `test/interp/runall.sh`, 195/195). El workflow nunca corrió en GitHub.
- 10 y 11. Además: iconos de Paso a paso alineados; botones A- / A+ para la letra del código (`code_zoom`, compartido con Ctrl+ruedita); primer arranque maximizado.

### Probado (KWin virtual, paquete portable, escala 1)
Abrir, ejecutar, diagrama (F7), reinicio por tema que reabre un archivo recién guardado con espacios, A+, persistencia de la letra, alineación.
**Sin probar:** botón A-, "Buscar actualizaciones" (clic), comillas en el nombre, primer arranque maximizado, Wayland real, Windows.

### Pendiente, en este orden
1. **Paquete Linux:** compilado en Debian 12 no resuelve en Ubuntu 24.04 `libjpeg.so.62`, `libpcre2-32`, `libSM`, `libnotify` (en Debian 13, las tres sin libjpeg; en imágenes mínimas, parte puede venir con un escritorio). Incluir en `wxlib` las dependencias necesarias y probar en contenedores `ubuntu:24.04` y `debian:13`.
2. En tema claro con ventana de 800 px la barra se desborda (queda bajo una flecha).
3. **Windows ARM64** (pedido: probar en una Surface): MSYS2 `CLANGARM64` tiene `wxwidgets3.2-msw` (visto en packages.msys2.org). Matriz en `windows.yml` (`windows-11-arm`), nombre `-windows-arm64.zip`. Compilar requiere push de la rama `windows-build`: pedir autorización. La x64 también corre emulada en Windows 11 ARM. Smart App Control bloqueó antes un exe sin firma en la Surface.
   **32 bits:** no recomendado (la búsqueda de `mingw-w64-i686-wxwidgets` en MSYS2 no devuelve paquetes; Windows 11 no tiene 32 bits). Falta comunicárselo al usuario como cierre.
4. **Web de GitHub para principiantes** (pedido): README que invite a aprender, guía de primer algoritmo (verificarlo con el intérprete), plantillas de issues, y texto de la página de descargas que explique cada archivo (incluidos `.sha256` y "Source code"). A prueba de distraídos: "PC con Windows 11" separado de "ARM (tablets y otros equipos Windows ARM)"; aclarar que no es Android ni iPad. Preparar local; publicar requiere OK.
5. **Actualizador** (pedido): el menú y un chequeo al iniciar consultan los releases de nuestro repo; diálogo con changelog visible y opciones actualizar, omitir esa versión y no avisar más. Que actualice directamente desde la app, de forma canónica y estable entre versiones. Diseñarlo antes (`brainstorming`): API de GitHub `releases/latest`, comparación SemVer con `NOVA_VERSION`, nombres de asset fijos por plataforma, verificación SHA-256, reemplazo que no rompa si falla (en Windows no se puede pisar el exe en ejecución), sin perder trabajo, sin red = silencio. Cubre la función 19.
6. Subir a 0.8.1 y proponer el release.
7. Limpieza: 8, 12, 13, 14 (queda borrar `surface/build/imgs-hd`), 16 (documentado; falta verificar los generadores). Pulido 17-20.
8. Funciones de la auditoría (plan, puntos 4-6).

### Cuidado
- `app/bin` NO tiene estos cambios (sigue en `b4b9f28`) y el lanzador instalado usa `app/`. Puede haber un `wxPSeInt` del usuario abierto: no cerrarlo.
- `dist/PSeInt-Nova-0.8.0-linux-x86_64.tar.gz` local fue sobrescrito por builds de hoy; el publicado en GitHub no cambió. Subir `VERSION` antes de volver a empaquetar.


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
- Fuentes vivas: `surface/linux/src` (versionadas). `zoom-hd.patch` se regenera con
  `cd surface && for m in wxPSeInt psterm psdraw3; do diff -ruN -x '*.o' -x '*.res' -x nova_version.h build/src-original/$m linux/src/$m; done > ../zoom-hd.patch`.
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
