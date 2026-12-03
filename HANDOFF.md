# Handoff (03/12/2026, v0.7.0) — PSeInt Nova

Estado, compilación y arranque: `README.md`. Lanzador: `surface/linux/app/pseint-nova`
(`~/.local/share/applications/pseint-nova.desktop`, fijado en el panel KDE junto al original).

## Pendiente abierto (03/12/2026): editor de diagramas (PSDraw)
Pedido del usuario: "el botón del diagrama de flujo parece no abrir / andar"; "no respeta la lógica del rediseño: interfaz chica, íconos no sé si son los modernos"; "revisá todas las mejoras que hicimos a la GUI y trasladalas ahí".
- Botón: barra "Dibujar Diagrama de Flujo" / Archivo > F7 -> `mxMainWindow::OnFileEditFlow` -> `mxProcess::DrawAndEdit` -> `app/bin/psdraw3`. **Causa no identificada.** Hipótesis sin probar: si ya hay un PSDraw conectado solo manda `raise`, que en Wayland puede no traerlo al frente.
- `psdraw3` suelto abre y sigue vivo en X11 y Wayland. Captura X11 a escala 1 (800x600): barra con íconos nuevos; pestaña lateral "comandos y estructuras" con dibujo viejo. No se probó el clic desde Nova (no hay xdotool; hay python Xlib para XTEST).
- `app/bin/psdraw3.orig` no arranca (symbol lookup error): no sirve como respaldo.
- Mejoras de Nova a revisar en PSDraw: escala HiDPI y `ui_zoom`/`ui_text`, fuentes, tema claro/oscuro, íconos (`iconos_nova.py`, `imgs-hd/flow`), variantes `shapes_ns`/`shapes_alt`, líneas de 1 px, título y marca, "Acerca de"/ayuda. Referencia: `git diff 4827192 -- surface/linux/src/wxPSeInt` (`ui_scale.h`, `ui_art.h`).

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
