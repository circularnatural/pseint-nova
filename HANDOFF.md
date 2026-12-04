# Handoff (04/12/2026) — PSeInt Nova

Alcance del proyecto: D-013 a D-016 en `governance/DECISION_LOG.md`. Compilar y estructura: `docs/DESARROLLO.md`. Las notas de sesiones anteriores quedan en el historial (`git log -p HANDOFF.md`).

## Estado

- Publicada: v0.9.2 desde `97f928e` (CI de Linux y Windows en verde, SHA-256 verificados).
- 04/12: commit y push pedidos por el usuario: `2e52c87` (grafía, D-012), `c2b9dc9` (formatear y rutas relativas) y la documentación (D-012 a D-019, `docs/DIFERENCIAS.md`). Sin release: la v0.9.2 publicada no los tiene.
- GitHub: descripción, topics (`pseint`, `pseudocodigo`, `algoritmos`, `educacion`, `wxwidgets`) y primera línea de las notas de v0.9.2 con la frase de D-016. Descripción anterior: "PSeInt Nova: fork de interfaz de PSeInt (GPL)".
- Frases (D-019): el splash conserva "La misma esencia, con una interfaz renovada."; la de D-016 va en docs y GitHub.
- `surface/linux/app` (instalada) tiene `2e52c87`; respaldo `dist/app-antes-de-2e52c87.tar.gz`.

## Pendiente

- Auditoría: caídas heredadas del intérprete (`Fin:Algoritmo`, recursión sin fin, `Redimensionar`). Detalle en notas locales, fuera del repo.
- Decidir sobre lo que `docs/DIFERENCIAS.md` deja sin registro de aprobación o sin verificar.
- Comparar la base `4827192` con una descarga oficial de PSeInt 20250314 (requiere permiso para descargar).
- Reorganizar `surface/`: propuesta sin aprobar.
- `AUDITORIA-v0.8.0.md` y `PLAN-v0.9.md` son locales: no commitear (repo público) ni borrar sin permiso.

## No probado

- Windows en ejecución (incluido el actualizador).
- Actualizador 0.9.1 a 0.9.2 desde la app.
- Wayland real y GNOME para la mayoría de las funciones; montaje FUSE del AppImage.
- Panel Paso a paso con ventana chica, zoom 150/170 y tema claro; pestañas divididas.
- Cambio de idioma desde el menú; autoguardado a intervalo real; deshacer tras formatear o corregir tipeos.

## Cómo trabajar

- Fuentes: `surface/linux/src`. Cambios de Nova: `git diff 4827192 -- surface/linux/src`.
- Varios `.cpp` son Latin-1, a veces con CRLF: editar por bytes.
- `./build.sh` hace clean y falla si hay un `wxPSeInt` abierto desde `src/bin` (NTFS): compilar en una copia.
- Instalar: cerrar el programa y copiar `bin/bin/{wxPSeInt,psterm,psdraw3}` a `surface/linux/app/bin/`.
- Pruebas en pantalla virtual: `nova_update_check=0` en una config temporal y un `xdg-open` falso en `PATH`.
- Push y release solo con autorización.
- Lo que PSeInt no tenía va en el menú Nova.
- Preferencia del usuario: 🌠 como símbolo de Nova.
