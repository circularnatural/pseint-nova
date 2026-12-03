<!-- Texto de la página de descargas. Reemplazar la sección "Cambios" en cada versión. -->
## ¿Qué archivo bajo?

| Tengo... | Archivo |
|---|---|
| 💻 PC o notebook con Windows | `...windows-x64.zip` |
| 📱 Equipo **Windows** con procesador ARM (no es Android, iPad ni iPhone) | `...windows-arm64.zip` |
| 🐧 Linux de 64 bits | `...linux-x86_64.tar.gz` |

Los `.sha256` sirven para verificar la descarga y los `Source code` son el código fuente: no hace falta bajarlos.

Windows: **Extraer todo** y abrir `wxPSeInt`. ¿Primera vez? [Tu primer algoritmo](https://github.com/circularnatural/pseint-nova/blob/main/docs/PRIMER-ALGORITMO.md).

## Cambios
- **Actualizaciones desde la app:** avisa cuando hay una versión nueva, muestra qué cambia y la instala. Si venís de la 0.8.0, esta vez todavía hay que bajarla a mano.
- Botones A- y A+ para agrandar o achicar la letra del código.
- La barra entra entera en ventanas de 800 px.
- Ya no pisa accesos ni archivos temporales del PSeInt original; "Zoom normal" vuelve al tamaño de tu pantalla.
- Al reiniciar por tema o tamaño se reabren también los algoritmos recién guardados.
- Linux: abre en Ubuntu 24.04 y Debian 13 sin instalar bibliotecas extra.
- Windows: icono propio y paquete nuevo para equipos ARM (experimental).
