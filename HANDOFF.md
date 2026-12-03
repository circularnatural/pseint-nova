# Handoff (03/12/2026) — PSeInt Nova

Estado, compilación y arranque: `README.md`. Lanzador: `surface/linux/app/pseint-nova`
(`~/.local/share/applications/pseint-nova.desktop`, fijado en el panel KDE junto al original).

## Pedido en curso (sin empezar)
1. Probar F9 (ejecutar un algoritmo).
2. Redibujar los demás iconos del panel de variables (`'A'`, `42`, `V/F`, `¿?`, error y combinados) con el estilo de `icono.py`.
3. Renombrar la configuración `~/.pseint/config-nitido` a `config-nova` (está en `ConfigManager.cpp` y en el lanzador; migrar el archivo existente) y recompilar.
4. Versionado: SemVer, hash de commit, fecha y hora visibles en la app.
5. Splash más grande, moderno y atractivo.
6. Botón en la barra de herramientas para alternar claro/oscuro (reusar `mxID_CONFIG_THEME`).

## Cómo trabajar
- Fuentes vivas: `surface/linux/src/wxPSeInt` (sin versionar). `zoom-hd.patch` se regenera con
  `cd surface && diff -ruN -x '*.o' -x '*.res' build/src-original/wxPSeInt linux/src/wxPSeInt > ../zoom-hd.patch`.
- Varios .cpp son Latin-1 con CRLF posible: editar por bytes.
- Compilar con el comando del README, tras `make ... clean` (los cambios en .h no recompilan solos).
- Instalar: cerrar el programa (`pgrep -x wxPSeInt`; capturar antes para no perder trabajo) y copiar `bin/bin/wxPSeInt` a `app/bin/`.
- Capturas: `xwininfo -root -tree | grep -F '"PSeInt"'` y `import -window <id>`. No hay xdotool.

## Otros pendientes
Versionar bien `surface/`; probar paso a paso, diálogos, diagrama de flujo, Ctrl +/-/0;
flechas azules de Escribir/Leer con poco contraste en oscuro. Sin remoto ni push.
