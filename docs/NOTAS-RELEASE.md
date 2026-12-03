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
- La pantalla de inicio dura 2 segundos.
- Menú **Nova** ordenado: lo de uso diario arriba y los ajustes en submenús (Pruebas y errores, Apariencia, Preferencias).
- **Idioma:** Nova > Preferencias > Idioma / Language (español por defecto, o inglés) cambia el menú Nova, las preguntas y los títulos de los selectores de archivo. El resto de la app sigue en español.
- Nova > Novedades de cada versión abre la lista de cambios.
- Los botones propios de Nova quedaron al final de la barra: los originales no se mueven.
- Botón de la lista de pestañas redibujado.

Desde la 0.9.0:
- **Plantillas** para empezar un algoritmo y **Formatear algoritmo** (Ctrl+Shift+I).
- **Ayuda con los errores:** sugerencias en cada error y corrector de palabras clave mal escritas.
- **Autoguardado** y recuperación de lo que no se guardó; **entradas de prueba** recordadas.
- **Para dar clase:** modo presentación, alto contraste, seguir el tema del sistema y exportar el diagrama como imagen.
- Importar fuentes y perfil del PSeInt original, y reportar un problema.
- Las preguntas salen en español, con Cancelar al final.
- Botones A- y A+, la barra entra en 800 px y la pantalla de inicio dura menos.
- **Actualizaciones desde la app:** avisa cuando hay una versión nueva, muestra qué cambia y la instala. Si venís de la 0.8.0, esta vez todavía hay que bajarla a mano.
- No pisa accesos ni archivos temporales del PSeInt original; "Zoom normal" vuelve al tamaño de tu pantalla.
- Linux: abre en Ubuntu 24.04 y Debian 13 sin instalar bibliotecas extra.
- Windows: icono propio y paquete nuevo para equipos ARM (experimental).

Todo lo nuevo está en el menú **Nova**; lo de PSeInt sigue donde estaba.
