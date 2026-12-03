# Desarrollo

Notas técnicas. Las rutas son relativas a la raíz del repo. Paquete portable Linux: `sh surface/build/paquete-linux.sh` (deja el `.tar.gz` y su SHA-256 en `dist/`).

Mejoras de interfaz para PSeInt 20250314 (GPL), recuperadas de Surface (`C:\Dev\pseint-nitido`) el 02/12/2026.

- `zoom-hd.patch`: cambios sobre `wxPSeInt` y `psterm` (zoom con Ctrl +/-/0, imágenes en alta resolución, configuración propia `config-nova`).
- `surface/linux/src`: fuentes vivas, versionadas. El commit `4827192` es el árbol original de PSeInt 20250314; `git diff 4827192 -- surface/linux/src` muestra los cambios de Nova.
- También versionados: `surface/linux/app/imgs-hd`, `surface/extras` y `surface/build` (imágenes y scripts). Fuera de Git: la app armada, `build/src*` y la configuración personal.
- Un clon compila con `sh build.sh`, pero no trae la app armada (`surface/linux/app`).


## Linux

Requiere `libwxgtk3.2-dev`. Desde la raíz del repo:

```bash
./build.sh
```

`build.sh` sella la versión (`VERSION`, SemVer), el commit y la fecha/hora en `nova_version.h` (se ven en el splash y en "Acerca de") y agrega `-lgtk-3 -lgobject-2.0` a `configs/config.lnx`. Para publicar: subir `VERSION`, commitear, compilar e instalar (`bin/bin/wxPSeInt`, `bin/bin/psterm` y `bin/bin/psdraw3` a `app/bin/`). El icono de la app se regenera con `python3 icono.py surface/linux/app`; los de menús y del editor de diagramas, con `python3 iconos_nova.py surface/linux/app`.

`-DwxDEBUG_LEVEL=0` es necesario: sin él falla con las wx incluidas en PSeInt (`wxTheAssertHandler`).

App armada en `surface/linux/app` (copia del PSeInt instalado + binario + `imgs-hd` + perfiles de `src/bin/perfiles`); se abre con `./pseint`. Config: `~/.pseint/config-nova`.

Estado: compila y abre en Linux. Cruces y fuentes mayores, tema claro/oscuro y zoom (menú Nova > Apariencia; las funciones propias van en ese menú), botón de tema en la barra, iconos con contraste en oscuro, icono propio (`icono.py`).

Abrir con `surface/linux/app/pseint-nova` (menú: "PSeInt Nova"). Zoom actual: `ui_zoom=150`.
Probado: ejecución de un algoritmo (acción de F9). Sin probar: pulsar la tecla F9, clic en el botón o menú de tema, "Acerca de", atajos de zoom, paso a paso, diálogos y diagrama de flujo. La ventana de ejecución abre chica para su letra.

## Texto y paneles (v0.5.0)

- Menú Nova > "Tamaño de la interfaz": escala todo (barra, íconos, comandos, paneles, menús y editor) vía `ui_zoom`: 100 / 125 / 150 / 170.
- Ayuda Rápida, Resultados, Prueba de Escritorio, Variables, Operadores y Paso a Paso: botones − + en la cabecera (`pane_zoom`); la Ayuda también con Ctrl + rueda. Sin probar con clic real.
- Búsqueda automática de actualizaciones desactivada por defecto.

Auditoría y mejoras propuestas: [`AUDITORIA.md`](../AUDITORIA.md).

Paquete portable Windows x64: lo arma GitHub Actions (`.github/workflows/windows.yml`, se dispara a mano o con push a `windows-build`) con `surface/build/paquete-windows.sh`.
