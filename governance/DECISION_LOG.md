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
