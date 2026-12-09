<!-- Texto de la página de descargas. Reemplazar la sección "Cambios" en cada versión. -->
PSeInt, con una interfaz más cómoda para quien empieza. Además, incluye algunas correcciones y ayudas puntuales. Edición no oficial, basada en PSeInt, de Pablo Novara (GPL v2).

## ¿Qué archivo bajo?

| Tengo... | Archivo |
|---|---|
| Linux de 64 bits | `...linux-x86_64.tar.gz` |

Los `.sha256` sirven para verificar la descarga y los `Source code` son el código fuente: no hace falta bajarlos.

Linux: descomprimí y corré `sh install.sh`, o abrí `pseint-nova` sin instalar. ¿Primera vez? [Tu primer algoritmo](https://github.com/circularnatural/pseint-nova/blob/main/docs/PRIMER-ALGORITMO.md).

## Cambios
- Ayuda Rápida: una ficha por instrucción (qué hace, cómo se escribe, ejemplo con su salida, error común y enlace al manual) para 12 instrucciones, con los botones de Comandos y con Shift+F1. Se abre y se cierra con un botón de la barra, desde el menú Nova o con una pestaña bajo el editor, y su título dice qué muestra.
- Linux: `install.sh` y `uninstall.sh` dentro del paquete instalan por usuario, sin permisos de administrador. Desinstalar no borra tu configuración ni tus archivos.
- Linux: la barra de tareas de KDE muestra el ícono de Nova y no el del PSeInt original.
- Doble clic en el borde de un panel lateral lo ensancha hasta que todo se lea.
- Una pestaña nueva ya no muestra las variables de la pestaña anterior.
- La barra del editor de diagramas usa el mismo tamaño de íconos que la principal; cada botón de Comandos explica su instrucción.
- Si no se puede guardar un archivo, ya no aparece un cartel técnico en inglés. En el primer arranque, si hay una configuración de PSeInt, Nova ofrece traer su perfil y fuentes.

Esta versión sale solo para Linux: para Windows sigue vigente la 0.9.3.

Desde la 0.9.3:
- Tres caídas heredadas del intérprete: una recursión sin fin ahora da el error "Demasiadas llamadas anidadas"; `Fin:Algoritmo` o `x:Proceso` muestran sus errores sin cerrarse; `Redimensionar` ya no lee fuera del arreglo.
- El autocompletado respeta cómo escribiste cada variable la primera vez.
- **Formatear algoritmo** ya no cambia las mayúsculas de tus variables aunque se llamen como una palabra clave.
- Linux: `pseint-nova` abre archivos indicados con ruta relativa.

Desde la 0.9.2:
- El panel Paso a paso se abre siempre mostrando todas sus etiquetas, al iniciar y al desplegarlo; después se puede angostar arrastrando su borde.
- La letra del código se achica y agranda con − y + en la barra de pestañas; se fueron A− y A+ de la barra de herramientas.
- Exportar el diagrama salió de la barra de herramientas: queda en la ventana del diagrama, en Archivo > Exportar y en el menú Nova.
- El aviso de versiones nuevas funciona aunque la API de GitHub rechace la consulta (muchas máquinas con la misma IP).
- Las notas de la actualización se ven sin marcas de formato.
- Las preguntas del actualizador salen en orden Sí / No.

Todo lo nuevo está en el menú **Nova**; lo de PSeInt sigue donde estaba.
