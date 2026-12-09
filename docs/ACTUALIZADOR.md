# Actualizador

Código: `src/wxPSeInt/nova_update*.{h,cpp}`. Pruebas: `sh src/test/nova/run.sh`.

## Qué hace

1. Al iniciar (si "Avisar versiones nuevas al iniciar" está activo) y desde Ayuda > Buscar actualizaciones, consulta `releases/latest` de `circularnatural/pseint-nova`. Si la API no responde (sin clave admite 60 consultas por hora por IP), lee la versión de la página `releases/latest` y las notas de `docs/NOTAS-RELEASE.md` en ese tag. Sin red, el chequeo automático no dice nada.
2. Si la versión es mayor, muestra lo que sigue a `## Cambios` en las notas del release y ofrece: actualizar, más tarde, omitir esa versión o no avisar más.
3. Descarga el paquete de la plataforma y su `.sha256`, verifica, descomprime en `.nova-update/` y mueve archivo por archivo. Lo reemplazado queda como `*.nova-old` (así se puede pisar un programa en ejecución, también en Windows) y se borra en el próximo arranque. Si algo falla, se deshace todo.
4. Ofrece reiniciar; antes pregunta por cambios sin guardar.

## Contrato que no debe cambiar entre versiones

- Etiqueta `vX.Y.Z`.
- Assets `PSeInt-Nova-X.Y.Z-<linux-x86_64.tar.gz|windows-x64.zip|windows-arm64.zip>` y el mismo nombre con `.sha256`.
- El paquete trae una sola carpeta con ese nombre, con `pseint.dir`, `nova-paquete` y el programa.
- Notas del release según `NOTAS-RELEASE.md`, publicadas tal como están en el commit etiquetado.
- Cada release tiene que traer las tres plataformas.

## Límites

- Los paquetes traen `nova-archivos.txt` (una ruta relativa por línea): los desinstaladores borran solo eso, y el actualizador la reemplaza con la de la versión nueva. En Linux `install.sh` guarda además `nova-instalados.txt`, que el actualizador no toca. Límite: un archivo agregado por una actualización y quitado por otra posterior queda en la carpeta.
- Después de actualizar desde la app, "Aplicaciones instaladas" de Windows sigue mostrando la versión con la que se instaló.
- Solo actualiza carpetas con la marca `nova-paquete` y escribibles; si no, abre la página de descargas.
- El `.sha256` sale del mismo release: detecta descargas dañadas, no un repositorio comprometido.
- No borra archivos que una versión nueva deje de usar, ni toca los que agregó el usuario.
- La carpeta conserva el nombre de la versión con la que se descargó.
- Linux necesita `curl` o `wget`, `tar` y `sha256sum`. Windows usa `curl`, `tar` y `certutil` de System32.
- Para probar contra una copia local: variables `NOVA_UPDATE_URL` (JSON del release), `NOVA_UPDATE_PAGE` (página `releases/latest`), `NOVA_UPDATE_NOTES` (base de las notas) y `NOVA_UPDATE_DOWNLOAD`.
