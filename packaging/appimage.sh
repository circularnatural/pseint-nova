#!/bin/sh
# Convierte el paquete portable (.tar.gz de paquete-linux.sh) en un AppImage, en dist/.
# Uso: APPIMAGETOOL=ruta RUNTIME=ruta sh packaging/appimage.sh dist/PSeInt-Nova-X-linux-x86_64.tar.gz
# appimagetool (github.com/AppImage/appimagetool) y runtime-x86_64 (AppImage/type2-runtime)
# no se versionan. Para publicar, partir del paquete compilado en Debian 12.
set -e
R=$(cd "$(dirname "$0")/.." && pwd)
: "${APPIMAGETOOL:?falta APPIMAGETOOL}" "${RUNTIME:?falta RUNTIME}"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; D=$T/PSeInt-Nova.AppDir
mkdir -p "$D" "$R/dist"
tar -C "$D" --strip-components=1 -xzf "$1"
rm "$D/install.sh" "$D/uninstall.sh" "$D/nova-archivos.txt"
rm "$D/nova-paquete" "$D/pseint-nova" # sin la marca no intenta actualizarse a si mismo (es de solo lectura)
cp "$D/icono.png" "$D/pseint-nova.png"
cat > "$D/pseint-nova.desktop" <<'L'
[Desktop Entry]
Type=Application
Name=PSeInt Nova
Comment=Pseudocodigo para aprender a programar
Exec=pseint-nova %F
Icon=pseint-nova
Categories=Development;Education;
MimeType=text/x-pseint;
Terminal=false
L
cat > "$D/AppRun" <<'L'
#!/bin/sh
# sin "cd": asi los archivos pasados con ruta relativa se encuentran
D=$(dirname "$(readlink -f "$0")")
if grep -q '^use_dark_theme=0' "$HOME/.pseint/config-nova" 2>/dev/null; then T=Adwaita:light
elif [ -d /usr/share/themes/Breeze-Dark ]; then T=Breeze-Dark
else T=Adwaita:dark; fi
GTK_THEME=$T LD_LIBRARY_PATH="$D/wxlib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" exec "$D/bin/wxPSeInt" "$@"
L
chmod +x "$D/AppRun"
N=$(basename "$1" .tar.gz).AppImage
ARCH=x86_64 "$APPIMAGETOOL" --appimage-extract-and-run --no-appstream --runtime-file "$RUNTIME" "$D" "$R/dist/$N"
(cd "$R/dist" && sha256sum "$N" > "$N.sha256")
echo "$R/dist/$N"
