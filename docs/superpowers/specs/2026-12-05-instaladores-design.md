# Instaladores (D-044)

Estado: aprobado el 05/12/2026, sin código.

## Intención

Que instalar Nova no exija descomprimir a mano ni decidir dónde dejarlo, sin perder la actualización desde la app.

Fuera de alcance: MSI, `.deb`/`.rpm`, instalación para todos los usuarios, firma de código, winget, cambios en el actualizador o en el programa.

## Enfoques

- A (elegido): Inno Setup + `install.sh`. Simple y por usuario; no es MSI.
- B: MSI con WiX. Sirve para despliegue en aulas; su registro de archivos choca con el actualizador, que los reemplaza por su cuenta.
- C: A más `.deb`. Integra mejor en Debian/Ubuntu; pide administrador y no se actualiza solo.

## Restricciones

- El actualizador exige carpeta escribible con `nova-paquete`.
- Los `.zip` y `.tar.gz` actuales siguen publicándose con el mismo nombre y estructura (`docs/ACTUALIZADOR.md`). Los instaladores se suman.
- Los instaladores se arman con el mismo contenido que esos paquetes.

## Windows

- `PSeInt-Nova-X.Y.Z-windows-<x64|arm64>-setup.exe` y su `.sha256`, desde `packaging/nova.iss`.
- Por usuario, sin administrador. Carpeta propuesta: `%LOCALAPPDATA%\Programs\PSeInt Nova`; se puede cambiar.
- Rechaza una carpeta no escribible y una carpeta con contenido que no sea una instalación de Nova.
- Menú Inicio siempre; escritorio opcional. Asociación `.psc` opcional y desmarcada.
- Asistente en castellano.
- El de ARM64 solo instala en ARM64.
- Desinstalar quita los archivos del programa, incluidos los que haya agregado una actualización y los `*.nova-old`. No borra `%USERPROFILE%\.pseint` ni archivos propios del usuario.

## Linux

- `install.sh` dentro del `.tar.gz`: descomprimir y correr `sh install.sh`.
- Pregunta la carpeta, con `~/.local/share/pseint-nova` por defecto, y confirma antes de copiar. Mismo rechazo que en Windows.
- Crea el lanzador `.desktop` con ícono, el enlace `~/.local/bin/pseint-nova` y, si se acepta (por defecto no), la asociación `.psc`.
- Deja `uninstall.sh`, que no borra `~/.pseint` ni archivos propios.
- Sin `sudo`. El AppImage no cambia.

## Reinstalar

Correr un instalador sobre una instalación existente la actualiza en el lugar. Un portable ya descomprimido no se migra ni se borra.

## Límites aceptados

- Sin firma: SmartScreen o Smart App Control pueden bloquear el `.exe`.
- Después de actualizar desde la app, la versión que muestra "Aplicaciones instaladas" de Windows queda vieja.

## Terminado

- CI genera ambos `.exe` e instala y desinstala en silencio en x64 y ARM64, verificando archivos.
- Test de `install.sh` y `uninstall.sh` con un `HOME` temporal, incluido que no borre archivos ajenos.
- Antes de publicarlos en un release: una prueba en un Windows real.

## A criterio de quien implemente

Cómo obtener el compilador de Inno Setup en CI y cómo listar los archivos a desinstalar.
