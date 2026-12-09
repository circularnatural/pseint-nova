# Desarrollo

Notas técnicas. Las rutas son relativas a la raíz del repo. Nova parte de PSeInt 20250314 (GPL). Las fuentes están en `src/` y los scripts de empaquetado en `packaging/`.

- `src`: fuentes vivas, versionadas. El commit `4827192` es el árbol original de PSeInt 20250314; en ese commit estaba en `surface/linux/src`: `git diff 4827192:surface/linux/src HEAD:src` muestra los cambios de Nova.
- `src/bin`: recursos que van en los paquetes (ayuda, ejemplos, perfiles, iconos `imgs` e `imgs-hd`, `icono.png`).
- Fuera de Git: lo compilado (`src/bin/bin`, `src/temp`), la app instalada en este equipo (`surface/linux/app`) y la configuración personal.


Todo cambio respecto del original suma o actualiza su fila en [DIFERENCIAS.md](DIFERENCIAS.md) (D-015). El test que lo controla necesita el historial completo de Git.

## Linux

Requiere `g++`, `make` y `libwxgtk3.2-dev`. Desde la raíz del repo:

```bash
./build.sh
```

`build.sh` sella la versión (`VERSION`, SemVer), el commit y la fecha/hora en `nova_version.h` (se ven en el splash y en "Acerca de") y compila los siete módulos desde las fuentes. Los binarios quedan en `src/bin/bin`.

Paquete portable: `sh packaging/paquete-linux.sh` compila y deja el `.tar.gz` y su SHA-256 en `dist/`. El que se publica se compila en Debian 12 (como el CI) y se verifica en un contenedor limpio con `packaging/probar-paquete-linux.sh`.

Instalación (D-044): el paquete de Linux trae `install.sh` y `uninstall.sh` (fuentes en `packaging/linux/`, test `src/test/nova/test_instalador.sh`). `sh install.sh [--dir CARPETA] [--yes] [--psc]` instala por usuario, por defecto en `~/.local/share/pseint-nova`.

AppImage: `APPIMAGETOOL=... RUNTIME=... sh packaging/appimage.sh dist/<paquete>.tar.gz` (parte del paquete portable; `appimagetool` y `runtime-x86_64` se bajan de github.com/AppImage y no se versionan). No se actualiza solo desde la app.

Tests del intérprete (después de compilar): `sh src/test/interp/runall.sh`; los de Nova: `sh src/test/nova/run.sh`.

Iconos: se regeneran solo si cambian los generadores (`tema.png` no lo genera ningún script: no borrarlo). Requieren Python 3 con Pillow y la fuente DejaVu (`python3-pil`, `fonts-dejavu`):

```bash
python3 icono.py src/bin
```

```bash
python3 iconos_nova.py src/bin
```

Config: `~/.pseint/config-nova`.

`-DwxDEBUG_LEVEL=0` es necesario: sin él falla con las wx incluidas en PSeInt (`wxTheAssertHandler`).

## Texto y paneles

- Menú Nova > Apariencia > "Tamaño de la interfaz": escala todo (barra, íconos, comandos, paneles, menús y editor) vía `ui_zoom`: 100 / 125 / 150 / 170.
- Ayuda Rápida, Resultados, Prueba de Escritorio, Variables, Operadores y Paso a Paso: botones − + en la cabecera (`pane_zoom`); la Ayuda también con Ctrl + rueda.
- La búsqueda de actualizaciones de PSeInt está desactivada (pisaría este fork); Nova avisa de sus propias versiones ([actualizador](ACTUALIZADOR.md)).

Auditoría de la v0.5.0 (histórica): [`AUDITORIA-v0.5.0.md`](historico/AUDITORIA-v0.5.0.md).

Paquetes portables Windows x64 y ARM64: los arma GitHub Actions (`.github/workflows/windows.yml`, se dispara a mano o con push a `windows-build`) con `packaging/paquete-windows.sh`. El mismo workflow compila `packaging/nova.iss` (Inno Setup, un `setup.exe` por arquitectura) y lo prueba con `packaging/probar-setup-windows.ps1`, que instala y desinstala: no correrlo en un equipo con Nova instalado. Los instaladores van sin firma.
