# Cambios de PSeInt Nova

## Sin publicar

- Ayuda Rápida en color: cada ficha muestra el código con los mismos colores que el editor (palabras clave, funciones, cadenas, números y comentarios), en tema claro, oscuro o de alto contraste, con la salida y el error común destacados.
- Guardar ya no puede dejar un algoritmo vacío o a medias si se corta la luz o se llena el disco: se escribe aparte y se reemplaza al final.
- Autoguardado: un algoritmo recuperado conserva su nombre sin asteriscos de más y queda copiado de nuevo en el momento, sin esperar al próximo ciclo.

## 0.9.4 (09/12/2026)

- La Ayuda Rápida de 12 instrucciones (Escribir, Leer, Asignar, Definir, Dimension, Si, Según, Mientras, Repetir, Para, Para Cada y Función) muestra una ficha: qué hace, cómo se escribe, un ejemplo con su salida, un error común y un enlace al manual. Aparece con los botones de Comandos y con Shift+F1.
- Cada texto nuevo de la Ayuda Rápida arranca desde arriba, aunque el anterior hubiera quedado desplazado.
- Cuando la Ayuda Rápida está cerrada queda una pestaña abajo del editor para abrirla, como las pestañas de los costados.
- Doble clic en el borde de un panel lateral lo ensancha hasta que todo se lea.
- Linux: la barra de tareas de KDE muestra el ícono de Nova y no el del PSeInt original instalado al lado.
- Instalación por usuario, sin permisos de administrador: `install.sh` dentro del paquete de Linux y un instalador `setup.exe` para Windows x64 y ARM64 (todavía sin probar). Desinstalar no borra tu configuración ni tus archivos.
- La Ayuda Rápida se abre y se cierra con un botón de la barra o desde el menú Nova, y su título dice qué está mostrando. El título ya no cambia a "Errores de Sintaxis" mientras muestra la ayuda de una instrucción.
- Una pestaña nueva ya no muestra las variables de la pestaña anterior.

- La barra del editor de diagramas usa el mismo tamaño de íconos que la barra principal.
- Cada botón del panel Comandos explica su instrucción; la explicación general aparece sobre el título.

- Si no se puede guardar un archivo, ya no aparece un cartel técnico en inglés además del aviso de error.
- En el primer arranque, si ya hay una configuración de PSeInt en el equipo, Nova pregunta si traer su perfil del lenguaje y sus fuentes.

## 0.9.3 (04/12/2026)

- Tres caídas heredadas del intérprete: una recursión sin fin ahora da el error "Demasiadas llamadas anidadas"; `Fin:Algoritmo` o `x:Proceso` muestran sus errores sin cerrarse; `Redimensionar` ya no lee fuera del arreglo.
- El autocompletado respeta cómo escribiste cada variable la primera vez: una aparición posterior en minúscula ya no cambia la sugerencia.
- **Formatear algoritmo** ya no cambia las mayúsculas de tus variables aunque se llamen como una palabra clave (`numero`, `valor`, `texto`, `paso`).
- Linux: `pseint-nova` abre archivos indicados con ruta relativa a la carpeta donde estás.

## 0.9.2 (03/12/2026)

- El panel Paso a paso se abre siempre mostrando todas sus etiquetas, al iniciar y al desplegarlo; después se puede angostar arrastrando su borde.
- La letra del código se achica y agranda con − y + en la barra de pestañas; se fueron A− y A+ de la barra de herramientas.
- Exportar el diagrama salió de la barra de herramientas: queda en la ventana del diagrama, en Archivo > Exportar y en el menú Nova.
- El aviso de versiones nuevas funciona aunque la API de GitHub rechace la consulta (muchas máquinas con la misma IP).
- Las notas de la actualización se ven sin marcas de formato.
- Las preguntas del actualizador salen en orden Sí / No.

## 0.9.1 (03/12/2026)

- La pantalla de inicio dura 2 segundos.
- Menú **Nova** ordenado: lo de uso diario arriba y los ajustes en submenús (Pruebas y errores, Apariencia, Preferencias).
- **Idioma:** Nova > Preferencias > Idioma / Language (español por defecto, o inglés) cambia el menú Nova, las preguntas y los títulos de los selectores de archivo. El resto de la app sigue en español.
- Nova > Novedades de cada versión abre la lista de cambios.
- Los botones propios de Nova quedaron al final de la barra: los originales no se mueven.
- Botón de la lista de pestañas redibujado.

## 0.9.0 (03/12/2026)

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

## 0.8.0 (03/12/2026)

Primera versión publicada: [notas](https://github.com/circularnatural/pseint-nova/releases/tag/v0.8.0).
