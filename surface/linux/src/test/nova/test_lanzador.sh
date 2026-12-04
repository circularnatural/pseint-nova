#!/bin/sh
# El lanzador del paquete Linux no cambia de carpeta: las rutas relativas se tienen que encontrar.
set -e
R=$(cd "$(dirname "$0")/../../../../.." && pwd); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
mkdir -p "$T/paquete/bin" "$T/mios" "$T/home"; : > "$T/mios/algo.psc"
sed -n "/^cat > \"\$D\/pseint-nova\" <<'L'$/,/^L$/p" "$R/surface/build/paquete-linux.sh" | sed '1d;$d' > "$T/paquete/pseint-nova"
printf '#!/bin/sh\n[ -f "$1" ] || { echo "lanzador: no encuentra $1 desde $PWD"; exit 1; }\n' > "$T/paquete/bin/wxPSeInt"
chmod +x "$T/paquete/pseint-nova" "$T/paquete/bin/wxPSeInt"
cd "$T/mios"; HOME=$T/home "$T/paquete/pseint-nova" algo.psc
echo "lanzador: ok"
