# Instaladores Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** `install.sh` en el paquete de Linux y un `setup.exe` por arquitectura de Windows.

**Architecture:** Cada paquete lleva un manifiesto `nova-archivos.txt`. El actualizador lo reemplaza junto con el resto, así los desinstaladores borran solo archivos del programa, incluidos los que sumó una actualización.

**Tech Stack:** POSIX sh, Inno Setup (Pascal Script), GitHub Actions.

**Spec:** `docs/superpowers/specs/2026-12-05-instaladores-design.md`

## Global Constraints

- Por usuario, sin `sudo` ni administrador.
- Windows: `%LOCALAPPDATA%\Programs\PSeInt Nova`. Linux: `~/.local/share/pseint-nova`.
- Los `.zip` y `.tar.gz` conservan nombre y estructura (`docs/ACTUALIZADOR.md`).
- Asociación `.psc` opcional, desmarcada; en Linux por defecto no.
- Nunca borrar `~/.pseint`, `%USERPROFILE%\.pseint` ni archivos ajenos.
- Sin cambios en `src/wxPSeInt`.
- Textos en castellano. Stagear por nombre; sin push sin permiso.

## Review Focus

- Carpeta con espacios, tildes, `$` o comillas: instala y el lanzador abre, o se rechaza con mensaje.
- Carpeta elegida igual a `$HOME` o `/`: rechazada.
- Manifiesto ausente, con CRLF o con rutas `..` o absolutas: no se borra nada fuera de la carpeta.
- Otro `~/.local/bin/pseint-nova` ya existente (no es enlace propio): no se pisa ni se borra.
- Programa abierto al reinstalar o desinstalar: aviso, no instalación a medias.

---

### Task 1: Instalador de Linux

**Files:**
- Create: `packaging/linux/install.sh`, `packaging/linux/uninstall.sh`
- Modify: `packaging/paquete-linux.sh` (antes de `tar -czf`), `packaging/appimage.sh` (quitar los tres archivos nuevos del AppDir)
- Test: `src/test/nova/test_instalador.sh` (lo toma `run.sh`)

**Interfaces:**
- `sh install.sh [--dir RUTA] [--yes] [--psc]`. Sin `--yes` pregunta carpeta, asociación (`[s/N]`) y confirmación. Código distinto de 0 si rechaza o se cancela.
- `sh uninstall.sh [--yes]`, opera sobre su propia carpeta.
- `nova-archivos.txt`: una ruta relativa por línea, separador `/`, ordenada, incluye su propio nombre. Lo genera el empaquetado.
- Escribe `${XDG_DATA_HOME:-$HOME/.local/share}/applications/pseint-nova.desktop`, `~/.local/bin/pseint-nova` (enlace) y, con `--psc`, `mime/packages/pseint-nova.xml` (`text/x-pseint`, `*.psc`).

- [ ] **Step 1: Test que falla.** Arma un paquete falso en `mktemp -d` (los dos scripts, `pseint-nova`, `pseint.dir`, `nova-paquete`, `icono.png`, `bin/x`, manifiesto) y usa `HOME` temporal. Casos y aserciones:
  - instalación por defecto: existe `$HOME/.local/share/pseint-nova/nova-paquete`, el enlace resuelve ahí, hay `.desktop`, no hay xml;
  - `--psc`: hay xml;
  - reinstalar encima: código 0;
  - `--dir` con un archivo ajeno y sin `nova-paquete`, `--dir "$HOME"`, `--dir /`, carpeta no escribible: código distinto de 0 y nada copiado;
  - `--dir` con espacios, tildes y `$`: instala y el `.desktop` pasa `desktop-file-validate` si está disponible;
  - enlace ajeno previo: queda intacto;
  - desinstalar con `bin/x`, `mio.psc`, `ejemplos/mio.psc`, `x.nova-old`, `.nova-update/` y `$HOME/.pseint/config-nova`: se van los del manifiesto, `*.nova-old` y `.nova-update`; quedan los propios y la configuración;
  - un archivo agregado al manifiesto después de instalar (simula actualización) también se borra;
  - líneas `../fuera`, `/etc/x` y CRLF: `fuera` sigue existiendo;
  - sin manifiesto: código distinto de 0, nada borrado.
- [ ] **Step 2:** `sh src/test/nova/test_instalador.sh` → falla por script inexistente.
- [ ] **Step 3:** Escribir ambos scripts. Programa en uso: detectar por `/proc/*/exe` bajo la carpeta y abortar. `Exec=` e `Icon=` con ruta absoluta, escapados según la Desktop Entry Specification (verificarla, no de memoria).
- [ ] **Step 4:** En `paquete-linux.sh`, copiar los scripts y generar el manifiesto como último archivo.
- [ ] **Step 5:** `sh src/test/nova/run.sh` → código 0.
- [ ] **Step 6:** Commit `feat: add per-user Linux installer (D-040)`.

### Task 2: Instalador de Windows

**Files:**
- Create: `packaging/nova.iss`, `packaging/probar-setup-windows.ps1`
- Modify: `packaging/paquete-windows.sh` (manifiesto antes del `zip`), `.github/workflows/windows.yml`

**Interfaces:**
- Consumes: `nova-archivos.txt` (formato de Task 1) y la carpeta `dist/PSeInt-Nova-X-windows-<x64|arm64>`.
- `ISCC /DVersion=X /DArch=<x64|arm64> /DSource=<carpeta> packaging/nova.iss` → `dist/PSeInt-Nova-X-windows-<arch>-setup.exe`.

- [ ] **Step 1: Prueba que falla.** `probar-setup-windows.ps1 -Setup <exe>`: instala con `/VERYSILENT /SUPPRESSMSGBOXES /DIR=<temp con espacios>`; verifica `wxPSeInt.exe`, `nova-paquete`, acceso en menú Inicio y que `HKCU\Software\Classes\.psc` no cambió; agrega `mio.psc`, `nuevo.dll` (anotado en el manifiesto), `x.nova-old`; desinstala en silencio; queda solo `mio.psc`. Además: instalar sobre una carpeta con un archivo ajeno devuelve código distinto de 0.
- [ ] **Step 2:** `nova.iss`: `AppId` fijo, `PrivilegesRequired=lowest`, `DefaultDirName={localappdata}\Programs\PSeInt Nova`, idioma `Spanish.isl`, ícono `imgs\icon.ico`, tareas `desktopicon` y `psc` desmarcadas, `AppMutex` no disponible (la app no lo crea): usar `CloseApplications=yes`. `ArchitecturesAllowed`: `x64compatible` o `arm64`.
- [ ] **Step 3:** `[Code]`: rechazar carpeta no escribible o no vacía sin `nova-paquete` (también en modo silencioso, en `PrepareToInstall`); al desinstalar, borrar lo listado en el manifiesto con las mismas defensas de rutas, `*.nova-old`, `.nova-update` y carpetas que queden vacías.
- [ ] **Step 4:** En `windows.yml`: instalar Inno Setup (SUPUESTO: `choco install innosetup`; verificar en ambos runners), compilar, correr la prueba, generar `.sha256` y subir el `.exe`.
- [ ] **Step 5:** Commit `feat: add Windows installers (D-040)`.
- [ ] **Step 6:** Con permiso para push, correr el workflow `windows` y confirmar x64 y ARM64 en verde. Sin eso la tarea queda sin verificar.

### Task 3: Documentación

**Files:** Modify `README.md` (sección Descargar), `docs/DESARROLLO.md`, `docs/ACTUALIZADOR.md` (manifiesto; versión vieja en "Aplicaciones instaladas"), `docs/DIFERENCIAS.md`, `CHANGELOG.md`, `BACKLOG.md` (prueba en Windows real antes de publicar).

- [ ] **Step 1:** Documentar instalación, desinstalación y límites (sin firma). El README no ofrece los instaladores como descarga hasta que haya un release que los traiga.
- [ ] **Step 2:** `sh src/test/nova/run.sh` → código 0.
- [ ] **Step 3:** Commit `docs: describe the installers (D-040)`.
