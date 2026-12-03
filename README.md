# pseint-ui

Mejoras de interfaz para PSeInt 20250314 (GPL), recuperadas de Surface (`C:\Dev\pseint-nitido`) el 02/12/2026.

- `zoom-hd.patch`: cambios sobre `wxPSeInt` (zoom con Ctrl +/-/0, imágenes en alta resolución, configuración propia `config-nitido`).
- `surface/`: copia de origen, sin versionar (fuentes, scripts, imágenes, perfil UTN, iconos).


## Linux (vivobook, 02/12/2026)

Requiere `libwxgtk3.2-dev`. Sobre una copia de `surface/build/src` en `surface/linux/src`:

```bash
make -C wxPSeInt -f Makefile ARCH=lnx CXXFLAGS="-O3 -DNDEBUG -std=c++17 -DwxDEBUG_LEVEL=0 -DFOR_WXPSEINT \`wx-config --cppflags --unicode=yes --version=3.2\` -DWX3"
```

`-DwxDEBUG_LEVEL=0` es necesario: sin él falla con las wx incluidas en PSeInt (`wxTheAssertHandler`).

App armada en `surface/linux/app` (copia del PSeInt instalado + binario + `imgs-hd` + perfil UTN); se abre con `./pseint`. Config: `~/.pseint/config-nitido`.

Estado: compila y abre; escala corregida con el DPI real (`Xft.dpi`) y barra de estado legible en oscuro. Sin probar: zoom Ctrl +/-/0, ejecución, diálogos. Chicos todavía: pestaña del editor y título del panel Comandos. Barras laterales con texto 1,5x (`UI_SIDE` en `ui_scale.h`).
