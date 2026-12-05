#!/bin/sh
# Arma dist/PSeInt-Nova-<version>-linux-x86_64.tar.gz compilando desde las fuentes del repo.
# Incluye wxWidgets y las bibliotecas que cambian entre distribuciones; GTK 3, OpenGL y el resto
# salen del sistema del usuario. Se compila en Debian 12; probar con probar-paquete-linux.sh.
set -e
R=$(cd "$(dirname "$0")/.." && pwd); A=$R/src/bin
"$R/build.sh"
N=PSeInt-Nova-$(cat "$R/VERSION")-linux-x86_64
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; D=$T/$N
mkdir -p "$D/bin" "$D/wxlib" "$R/dist"
for b in wxPSeInt psterm psdraw3 psdrawE pseint pseval psexport; do cp "$A/bin/$b" "$D/bin/"; done
for f in imgs imgs-hd help perfiles ejemplos creator.psz Inconsolata-Regular.ttf version icono.png; do cp -r "$A/$f" "$D/"; done
cp "$R/LICENSE" "$D/"; touch "$D/pseint.dir" "$D/nova-paquete"
for b in "$D"/bin/*; do ldd "$b"; done | awk '$1 ~ /^lib(wx|jpeg|pcre2-32|SM\.|ICE\.|notify|tiff|jbig|Lerc|deflate|webp|GLU\.|OpenGL\.|Xtst\.)/ && $3 ~ /^\// {print $3}' | sort -u | while read -r l; do cp -L "$l" "$D/wxlib/"; done
cat > "$D/pseint-nova" <<'L'
#!/bin/sh
D=$(dirname "$(readlink -f "$0")")
if grep -q '^use_dark_theme=0' "$HOME/.pseint/config-nova" 2>/dev/null; then T=Adwaita:light
elif [ -d /usr/share/themes/Breeze-Dark ]; then T=Breeze-Dark
else T=Adwaita:dark; fi
# sin "cd": asi los archivos pasados con ruta relativa se encuentran; la app se ubica sola
GTK_THEME=$T LD_LIBRARY_PATH="$D/wxlib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" exec "$D/bin/wxPSeInt" "$@"
L
chmod +x "$D/pseint-nova"
cp "$R/packaging/linux/install.sh" "$R/packaging/linux/uninstall.sh" "$D/"
# ultimo paso: la lista de archivos del programa, para desinstalar sin tocar los del usuario
(cd "$D" && { find . -type f -o -type l | sed 's|^\./||'; echo nova-archivos.txt; } | LC_ALL=C sort > nova-archivos.txt)
tar -C "$T" -czf "$R/dist/$N.tar.gz" "$N"
(cd "$R/dist" && sha256sum "$N.tar.gz" > "$N.tar.gz.sha256")
echo "$R/dist/$N.tar.gz"
