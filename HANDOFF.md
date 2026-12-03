# Handoff (03/12/2026) — PSeInt Nova

Estado, compilación y arranque: `README.md`. Lanzador: `surface/linux/app/pseint-nova`
(`~/.local/share/applications/pseint-nova.desktop`, fijado en el panel KDE junto al original).

## Hecho (03/12/2026, v0.1.0)
Ejecución probada, iconos de variables, config `config-nova`, versionado (`build.sh`), splash nuevo, botón de tema.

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
