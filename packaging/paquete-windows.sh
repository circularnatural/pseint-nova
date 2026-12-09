#!/bin/sh
# En MSYS2 UCRT64 (x64) o CLANGARM64 (ARM64): compila y arma el .zip portable en dist/.
# En ARM64, gcc y windres son los alias de clang (paquetes gcc-compat y llvm-tools).
set -e
R=$(cd "$(dirname "$0")/.." && pwd); SRC=$R/src
V=$(cat "$R/VERSION"); H=$(git -C "$R" rev-parse --short HEAD); D=$(date '+%d/%m/%Y %H:%M')
printf '#define NOVA_VERSION "%s"\n#define NOVA_COMMIT "%s"\n#define NOVA_DATE "%s"\n#define NOVA_LABEL "PSeInt Nova v%s (commit %s, %s)"\n' "$V" "$H" "$D" "$V" "$H" "$D" > "$SRC/wxPSeInt/nova_version.h"
WXCFG=$(command -v wx-config-3.2 || command -v wx-config)
mkdir -p "$SRC/bin" "$R/dist"
for m in pseint psexport hoewrap wxPSeInt pseval psterm psdraw3 psdrawE; do
	echo "== $m"
	make -C "$SRC/$m" -f Makefile ARCH=winci WXCFG="$WXCFG" -j4
done
case $MSYSTEM in CLANGARM64) A=arm64 ;; *) A=x64 ;; esac
N=PSeInt-Nova-$V-windows-$A; P=$R/dist/$N
rm -rf "$P" "$P.zip"; mkdir -p "$P"
for b in wxPSeInt pseint psexport pseval psterm psdraw3 psdrawE; do cp "$SRC/bin/$b.exe" "$P/"; done
for f in help ejemplos perfiles imgs imgs-hd creator.psz Inconsolata-Regular.ttf icono.png; do cp -r "$SRC/bin/$f" "$P/"; done
cp "$R/LICENSE" "$P/"; echo 20250314 > "$P/version"; touch "$P/pseint.dir" "$P/nova-paquete"
for b in "$P"/*.exe; do ldd "$b"; done | awk -v p="$MSYSTEM_PREFIX/bin/" 'index($3,p)==1 {print $3}' | sort -u | while read -r l; do cp "$l" "$P/"; done
# ultimo paso antes del zip: la lista de archivos del programa, para desinstalar sin tocar los del usuario
(cd "$P" && { find . -type f | sed 's|^\./||'; echo nova-archivos.txt; } | LC_ALL=C sort > nova-archivos.txt)
(cd "$R/dist" && zip -qr "$N.zip" "$N" && sha256sum "$N.zip" > "$N.zip.sha256")
