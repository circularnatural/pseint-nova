# Handoff (03/12/2026) — PSeInt Nova

Estado, compilación y arranque: `README.md`. Lanzador: `surface/linux/app/pseint-nova`
(`~/.local/share/applications/pseint-nova.desktop`, fijado en el panel KDE junto al original).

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

## Pedidos del usuario sin empezar (03/12/2026, en este orden)
1. Mejorar todo el diálogo "Acerca de" (`mxAboutWindow.cpp`) aprovechando el diseño del splash (`mxSplashScreen.cpp`, `OnPaint`).
2. Bug: arrastrar y soltar la pestaña "Lista de Variables" hace que se pierda. Investigar la causa (`mxPanelHelper`, `aui_manager` en `mxMainWindow.cpp`) antes de tocar.
3. Poder elegir el orden Variables / Operadores en la barra lateral al desplegarlos (menú Nova).
4. Mejorar el dibujador de diagramas de flujo (PSDraw: barra de iconos diminutos y viejos, barra de figuras). Fuentes en `surface/linux/src/psdraw3`; `build.sh` hoy no lo compila y `app/bin/psdraw3` es el binario original. Primero verificar que compile.
5. Modernizar los iconos de los menús (`imgs-hd/menu/16` y `24`): varios siguen siendo ampliaciones de los originales; además cargan a 1x (`mxUtils::AddItemToMenu`).

## v0.6.0 (03/12/2026)
Splash vectorial (6 s, tarjeta sobre el centro, frase nueva, también en "Acerca de") e iconos de la barra a resolución real: la app corre en Wayland nativo con escala 2 y los bitmaps 1x se estiraban. `imgs-hd/tools` quedó a 8x.
Reproducir sin capturar el escritorio: `GDK_BACKEND=x11 GDK_SCALE=2 ./bin/wxPSeInt` desde `surface/linux/app` y `import -window`.
Pendiente: confirmar en Wayland la altura del splash; los demás bitmaps (barras laterales, comandos, menús, paneles) siguen a 1x.

## Cómo trabajar
- Fuentes vivas: `surface/linux/src` (versionadas). `zoom-hd.patch` se regenera con
  `cd surface && for m in wxPSeInt psterm; do diff -ruN -x '*.o' -x '*.res' -x nova_version.h build/src-original/$m linux/src/$m; done > ../zoom-hd.patch`.
- Varios .cpp son Latin-1 con CRLF posible: editar por bytes.
- Compilar con `./build.sh` (hace clean).
- Instalar: cerrar el programa (`pgrep -x wxPSeInt`; capturar antes para no perder trabajo) y copiar `bin/bin/wxPSeInt` y `bin/bin/psterm` a `app/bin/`.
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
