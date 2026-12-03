# Desarrollo

Notas técnicas. Las rutas son relativas a la raíz del repo. Paquete portable Linux: `sh surface/build/paquete-linux.sh` (deja el `.tar.gz` y su SHA-256 en `dist/`).

Mejoras de interfaz para PSeInt 20250314 (GPL), recuperadas de Surface (`C:\Dev\pseint-nitido`) el 02/12/2026.

- `surface/linux/src`: fuentes vivas, versionadas. El commit `4827192` es el árbol original de PSeInt 20250314; `git diff 4827192 -- surface/linux/src` muestra los cambios de Nova.
- `surface/linux/src/bin`: recursos que van en los paquetes (ayuda, ejemplos, perfiles, iconos `imgs` e `imgs-hd`, `icono.png`).
- Fuera de Git: lo compilado (`src/bin/bin`, `src/temp`), la app instalada (`surface/linux/app`) y la configuración personal.


## Linux

Requiere `g++`, `make` y `libwxgtk3.2-dev`. Desde la raíz del repo:

```bash
./build.sh
```

`build.sh` sella la versión (`VERSION`, SemVer), el commit y la fecha/hora en `nova_version.h` (se ven en el splash y en "Acerca de") y compila los siete módulos desde las fuentes. Los binarios quedan en `surface/linux/src/bin/bin`.

Paquete portable: `sh surface/build/paquete-linux.sh` compila y deja el `.tar.gz` y su SHA-256 en `dist/`. El que se publica se compila en Debian 12 (como el CI) y se verifica en un contenedor limpio con `surface/build/probar-paquete-linux.sh`.

AppImage: `APPIMAGETOOL=... RUNTIME=... sh surface/build/appimage.sh dist/<paquete>.tar.gz` (parte del paquete portable; `appimagetool` y `runtime-x86_64` se bajan de github.com/AppImage y no se versionan). No se actualiza solo desde la app.

Tests del intérprete (después de compilar): `sh surface/linux/src/test/interp/runall.sh`; los de las funciones Nova: `sh surface/linux/src/test/nova/run.sh`.

Iconos: se regeneran solo si cambian los generadores (`tema.png` no lo genera ningún script: no borrarlo). Requieren Python 3 con Pillow y la fuente DejaVu (`python3-pil`, `fonts-dejavu`):

```bash
python3 icono.py surface/linux/src/bin
```

```bash
python3 iconos_nova.py surface/linux/src/bin
```

Config: `~/.pseint/config-nova`.

`-DwxDEBUG_LEVEL=0` es necesario: sin él falla con las wx incluidas en PSeInt (`wxTheAssertHandler`).

## Texto y paneles (v0.5.0)

- Menú Nova > Apariencia > "Tamaño de la interfaz": escala todo (barra, íconos, comandos, paneles, menús y editor) vía `ui_zoom`: 100 / 125 / 150 / 170.
- Ayuda Rápida, Resultados, Prueba de Escritorio, Variables, Operadores y Paso a Paso: botones − + en la cabecera (`pane_zoom`); la Ayuda también con Ctrl + rueda. Sin probar con clic real.
- Búsqueda automática de actualizaciones desactivada por defecto.

Auditoría de la v0.5.0 (histórica): [`AUDITORIA-v0.5.0.md`](historico/AUDITORIA-v0.5.0.md).

Paquetes portables Windows x64 y ARM64: los arma GitHub Actions (`.github/workflows/windows.yml`, se dispara a mano o con push a `windows-build`) con `surface/build/paquete-windows.sh`.
