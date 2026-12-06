#!/bin/sh
# install.sh y uninstall.sh sobre un paquete falso y un HOME temporal (D-040).
set -e
R=$(cd "$(dirname "$0")/../../.." && pwd); T=$(mktemp -d)
trap 'chmod -R u+w "$T"; rm -rf "$T"' EXIT
fallo() { echo "instalador: FALLA, $1"; exit 1; }
P=$T/paquete; mkdir -p "$P/bin" "$P/ejemplos"
cp "$R/packaging/linux/install.sh" "$R/packaging/linux/uninstall.sh" "$P/"
for f in pseint-nova pseint.dir nova-paquete icono.png bin/x ejemplos/uno.psc; do echo "$f" > "$P/$f"; done
(cd "$P" && { find . -type f | sed 's|^\./||'; echo nova-archivos.txt; } | LC_ALL=C sort > nova-archivos.txt)

nuevo() { # HOME limpio
	H=$T/$1; mkdir -p "$H"
	export HOME="$H" XDG_DATA_HOME="$H/.local/share" XDG_CONFIG_HOME="$H/.config"
	A=$XDG_DATA_HOME/pseint-nova; L=$H/.local/bin/pseint-nova
	E=$XDG_DATA_HOME/applications/pseint-nova.desktop; M=$XDG_DATA_HOME/mime/packages/pseint-nova.xml
}
instalar() { sh "$P/install.sh" "$@" >"$T/salida" 2>&1; }

nuevo defecto
instalar --yes || { cat "$T/salida"; fallo "instalacion por defecto"; }
[ -f "$A/nova-paquete" ] && [ -f "$A/ejemplos/uno.psc" ] || fallo "no copio el programa"
[ "$(readlink -f "$L")" = "$(readlink -f "$A/pseint-nova")" ] || fallo "enlace"
[ -f "$E" ] && [ ! -e "$M" ] || fallo "lanzador o asociacion sin pedirla"
instalar --yes || fallo "reinstalar encima"
instalar --yes --psc || fallo "con --psc"
[ -f "$M" ] && grep -q '^MimeType=text/x-pseint;' "$E" || fallo "asociacion"

nuevo preguntas
printf '\nn\nn\n' | sh "$P/install.sh" >"$T/salida" 2>&1 && fallo "cancelar tiene que dar error"
[ ! -e "$A" ] || fallo "cancelado y copio"
printf '%s\n\ns\n' "$H/otra" | sh "$P/install.sh" >"$T/salida" 2>&1 || fallo "instalar preguntando"
[ -f "$H/otra/nova-paquete" ] && [ ! -e "$M" ] || fallo "carpeta elegida"

nuevo rechazos
mkdir -p "$H/ajena" "$H/cerrada"; echo mio > "$H/ajena/mio"; chmod a-w "$H/cerrada"
for d in "$H/ajena" "$H" "$H/" / "$H/con=igual" "$P"; do
	instalar --yes --dir "$d" && fallo "acepto $d"
done
[ "$(id -u)" = 0 ] || { instalar --yes --dir "$H/cerrada/x" && fallo "acepto carpeta no escribible"; }
[ ! -e "$H/ajena/bin" ] && [ ! -e "$H/nova-paquete" ] && [ ! -e "$E" ] || fallo "rechazado y copio"

nuevo raros
D="$H/mis cosas ñ \$x \"y\" 100%"
instalar --yes --dir "$D" || { cat "$T/salida"; fallo "carpeta con caracteres raros"; }
[ -f "$D/bin/x" ] || fallo "no copio en carpeta rara"
if command -v desktop-file-validate >/dev/null; then desktop-file-validate "$E" || fallo "desktop invalido"; fi
grep -qF 'ñ \\$x \\"y\\" 100%%/pseint-nova" %F' "$E" || fallo "escapado de Exec"
sh "$D/uninstall.sh" --yes >"$T/salida" 2>&1 || fallo "desinstalar carpeta rara"
[ ! -e "$D" ] && [ ! -e "$E" ] && [ ! -L "$L" ] || fallo "quedaron restos"

nuevo ajeno
mkdir -p "$H/.local/bin"; ln -s /bin/true "$L"
instalar --yes || fallo "instalar con enlace ajeno"
[ "$(readlink "$L")" = /bin/true ] || fallo "piso un enlace ajeno"
sh "$A/uninstall.sh" --yes >/dev/null 2>&1 || fallo "desinstalar"
[ "$(readlink "$L")" = /bin/true ] || fallo "borro un enlace ajeno"

nuevo borrado
instalar --yes --psc || fallo "instalar"
mkdir -p "$A/.nova-update" "$H/.pseint"; echo c > "$H/.pseint/config-nova"; echo f > "$A/../fuera"
for f in mio.psc ejemplos/mio.psc x.nova-old bin/x.nova-old .nova-update/p nuevo.so; do echo y > "$A/$f"; done
printf 'nuevo.so\r\n../fuera\n%s\n' "$H/.pseint/config-nova" >> "$A/nova-archivos.txt" # como tras actualizar
sh "$A/uninstall.sh" </dev/null >/dev/null 2>&1 && fallo "desinstalo sin confirmar"
sh "$A/uninstall.sh" --yes >"$T/salida" 2>&1 || { cat "$T/salida"; fallo "desinstalar"; }
for f in bin x.nova-old .nova-update nuevo.so nova-paquete ejemplos/uno.psc uninstall.sh; do [ ! -e "$A/$f" ] || fallo "quedo $f"; done
[ -f "$A/mio.psc" ] && [ -f "$A/ejemplos/mio.psc" ] || fallo "borro archivos propios"
[ -f "$XDG_DATA_HOME/fuera" ] && [ -f "$H/.pseint/config-nova" ] || fallo "borro fuera de la carpeta"
[ ! -e "$E" ] && [ ! -e "$M" ] && [ ! -L "$L" ] || fallo "quedo el lanzador"

nuevo cortada # una copia que falla a mitad se puede reintentar y desinstalar
if [ "$(id -u)" != 0 ]; then
	chmod a-r "$P/ejemplos/uno.psc"
	instalar --yes && fallo "no aviso la copia fallida"
	chmod u+r,go+r "$P/ejemplos/uno.psc"
	instalar --yes || { cat "$T/salida"; fallo "no se pudo reintentar"; }
	chmod a-r "$P/ejemplos/uno.psc"
	instalar --yes && fallo "no aviso la reinstalacion fallida"
	chmod u+r,go+r "$P/ejemplos/uno.psc"
	sh "$A/uninstall.sh" --yes >/dev/null 2>&1 || fallo "no se pudo desinstalar tras una reinstalacion cortada"
	[ ! -e "$A" ] || fallo "restos tras reinstalacion cortada"
fi

nuevo actualizado # el actualizador REEMPLAZA la lista: lo que la version nueva ya no trae igual se borra
instalar --yes || fallo "instalar"
grep -vx 'bin/x' "$P/nova-archivos.txt" > "$A/nova-archivos.txt"
sh "$A/uninstall.sh" --yes >/dev/null 2>&1 || fallo "desinstalar"
[ ! -e "$A" ] || fallo "huerfano tras actualizar"

nuevo menos # reinstalar un paquete que trae un archivo menos lo quita
instalar --yes || fallo "instalar"
cp -r "$P" "$T/paquete2"; rm "$T/paquete2/bin/x"; sed -i '/^bin\/x$/d' "$T/paquete2/nova-archivos.txt"
sh "$T/paquete2/install.sh" --yes >/dev/null 2>&1 || fallo "reinstalar"
[ ! -e "$A/bin/x" ] || fallo "quedo un archivo viejo"

nuevo enlazada # una carpeta del programa cambiada por un enlace: no se borra a traves de el
instalar --yes || fallo "instalar"
mkdir "$H/misejemplos"; echo mio > "$H/misejemplos/uno.psc"
rm -r "$A/ejemplos"; ln -s "$H/misejemplos" "$A/ejemplos"
sh "$A/uninstall.sh" --yes >/dev/null 2>&1 || fallo "desinstalar"
[ -f "$H/misejemplos/uno.psc" ] || fallo "borro a traves de un enlace"

nuevo sinlista
instalar --yes || fallo "instalar"
rm "$A/nova-archivos.txt"
sh "$A/uninstall.sh" --yes >/dev/null 2>&1 && fallo "desinstalo sin lista"
[ -f "$A/bin/x" ] || fallo "borro sin lista"

nuevo abierto
instalar --yes || fallo "instalar"
cp "$(readlink -f /bin/sh)" "$A/bin/ocupado"; "$A/bin/ocupado" -c "sleep 30; :" & PID=$!; sleep 1
instalar --yes && { kill $PID; fallo "reinstalo con el programa abierto"; }
sh "$A/uninstall.sh" --yes >/dev/null 2>&1 && { kill $PID; fallo "desinstalo con el programa abierto"; }
rm "$A/nova-archivos.txt" "$A/uninstall.sh" # portable anterior a la lista
instalar --yes && { kill $PID; fallo "copio sobre un portable abierto"; }
[ ! -e "$A/uninstall.sh" ] || { kill $PID; fallo "copia a medias sobre un portable abierto"; }
kill $PID
echo "instalador: ok"
