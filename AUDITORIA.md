# Auditoría de PSeInt Nova v0.5.0 (03/12/2026)

Alcance: `zoom-hd.patch`, `build.sh`, `icono.py`, lanzador, docs y capturas de la app. Las auditorías no incluyen correcciones.

## Mapa de escala y fuentes

| Zona | Quién fija el tamaño | Configurable desde |
|---|---|---|
| Menús, desplegables, diálogos | `gtk-font-name` (9 pt x `ui_zoom` x `ui_text`) | Nova > Texto de menus y paneles |
| Pestañas, cabeceras, barras laterales, comandos | `UiSideFont` (1,5x) | Nova (texto) y zoom de interfaz |
| Ayuda rápida, ayuda, Acerca de | `mxHtmlWindow` | Nova; − + o Ctrl+rueda (un solo valor compartido) |
| Resultados, prueba de escritorio, variables, operadores, paso a paso | fuente del panel x `pane_zoom` | − + de la cabecera |
| Barra de estado | 9 pt x zoom x texto | Nova |
| Editor | `wx_font_size` x `ui_zoom` | Nova > Fuentes; Ctrl+rueda |
| Ventana de ejecución | `term_font_size`; tamaño fijo 550x350 | Nova > Fuentes |
| Diagrama de flujo, ejercicios (`psdraw*`, `pseval`) | binarios originales | no |
| Subtítulos (11 pt fijo), backtrace y vista de exportación (sin zoom), diálogos de tamaño fijo | código original | no |

Los botones de comandos son imágenes: solo responden al zoom general. La barra lateral usa 1,5x respecto de menús: es la inconsistencia que queda.

## Verificado con captura

Título principal y de ejecución, ayuda rápida oscura con botones − +, zoom de ayuda leído de la configuración, "Acerca de", barra de estado. Las capturas se hicieron con otro `HOME` y, para ayuda, "Acerca de" y ejecución, con un binario temporal que las abre solo.

## Sin probar

Clic real en − +, Ctrl+rueda, submenú "Texto de menus y paneles" y su reinicio, zoom en resultados / variables / operadores / paso a paso / prueba de escritorio, tema claro, diálogos, diagrama de flujo, tecla F9.

## Hallazgos

- **Fuentes sin versionar:** `surface/` (190 MB) está ignorado y no hay remoto. Solo `zoom-hd.patch` respalda los cambios; imágenes `imgs-hd` y perfil UTN no están en Git.
- **Build no reproducible:** `build.sh` modifica `configs/config.lnx` con `sed` y el parche no lo incluye. El sello `-dirty` ignora cambios dentro de `surface/`.
- **Parche desactualizable a mano:** se regenera con un comando copiado de `HANDOFF.md`; nada comprueba que coincida con lo compilado.
- **Sin instalación en script:** copiar los binarios a `app/bin` es manual. `app/bin/psterm.orig` es el original.
- **Backend gráfico:** el lanzador no fija `GDK_BACKEND`; sin él la app corre en Wayland nativo, mientras el DPI se lee por X11 (`ui_scale.h`).
- **Reinicio al cambiar apariencia:** `OnConfigZoom` reabre solo archivos con nombre.
- **Zoom normal:** Ctrl+0 vuelve a 125, no al valor que se usa (150).
- **Ventana de ejecución:** 550x350 para letra de 20 pt; el texto queda apretado.
- **Marca incompleta:** `pseval`, `psdrawE`, el instalador de accesos (`mxIconInstaller.cpp`, crea un `.desktop` "PSeInt") y la ayuda HTML siguen diciendo PSeInt.
- **Actualizaciones:** la automática quedó apagada por defecto; "Buscar actualizaciones" del menú sigue apuntando al proyecto original, y una configuración vieja con `check_for_updates=1` la conserva.
- **`icono.py`:** depende de Pillow y DejaVu sin declararlo, y sobrescribe archivos en la app.
- **Zoom por panel:** `UiZoomWindow` guarda punteros en un mapa estático; riesgo bajo si un panel se destruye y se recrea.
- **Sin pruebas automáticas.**

## 10 mejoras priorizadas

| # | Mejora | Evidencia | Esfuerzo | Beneficio |
|---|---|---|---|---|
| 1 | Versionar las fuentes (árbol original + cambios) y un remoto privado | `.gitignore` = `surface/` | Medio | Evita perder el trabajo |
| 2 | `install.sh`: compilar, respaldar, instalar y regenerar el parche | pasos manuales en `HANDOFF.md` | Bajo | Menos errores |
| 3 | Probar a mano la lista "Sin probar" | sección anterior | Bajo | Confianza en lo entregado |
| 4 | Ventana de ejecución proporcional a su letra y que recuerde tamaño | captura 550x350 | Bajo | Uso diario |
| 5 | Fijar `GDK_BACKEND=x11` en el lanzador | `pseint-nova` | Bajo | Escala consistente |
| 6 | Diálogo "Apariencia" único en Nova: zoom, texto, fuentes, restablecer paneles, sin reiniciar al previsualizar | mapa de escala | Alto | Un solo lugar |
| 7 | Escalar los diálogos de tamaño fijo, subtítulos y vista de exportación | mapa de escala | Medio | Homogeneidad |
| 8 | Que Ctrl+0 y "Zoom normal" vuelvan al valor preferido y restablezcan `pane_zoom` | `OnConfigZoom` | Bajo | Previsibilidad |
| 9 | Compilar `psdrawE`, `psdraw3` y `pseval` con tema y marca | binarios originales | Alto | Coherencia visual |
| 10 | Quitar o redirigir "Buscar actualizaciones" y el instalador de accesos | `mxMainWindow.cpp`, `mxIconInstaller.cpp` | Bajo | Evita pisar el fork |
