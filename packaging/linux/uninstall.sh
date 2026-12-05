#!/bin/sh
# Desinstala PSeInt Nova: borra lo que figura en nova-archivos.txt, no los archivos propios ni ~/.pseint.
# Uso: sh uninstall.sh [--yes]   (--solo-programa CARPETA lo usa install.sh al reinstalar)
set -e
D=$(dirname "$(readlink -f "$0")")
DATOS=${XDG_DATA_HOME:-$HOME/.local/share}
SI='' SOLO=''
error() { echo "uninstall.sh: $*" >&2; exit 1; }
while [ $# -gt 0 ]; do
	case $1 in
		--yes) SI=1 ;;
		--solo-programa) SOLO=1; D=$(readlink -f "$2"); shift ;;
		*) error "uso: sh uninstall.sh [--yes]" ;;
	esac
	shift
done
[ -f "$D/nova-paquete" ] && [ -f "$D/nova-archivos.txt" ] || error "$D no es una instalación completa; no se borra nada."
for e in /proc/[0-9]*/exe; do
	x=$(readlink "$e" 2>/dev/null) || continue
	case $x in "$D"/*) error "PSeInt Nova está abierto; cerralo y probá de nuevo." ;; esac
done
if [ -z "$SI" ]; then
	printf '¿Desinstalar PSeInt Nova de %s? [s/N]: ' "$D"; read -r r || error "cancelado."
	case $r in s|S) ;; *) error "cancelado." ;; esac
fi

# la lista se lee entera antes de borrar: ella misma y este script figuran
LISTA=$(tr -d '\r' < "$D/nova-archivos.txt")
printf '%s\n' "$LISTA" | while IFS= read -r f; do
	case /$f/ in //*|*/../*) continue ;; esac
	[ ! -d "$D/$f" ] || continue
	rm -f -- "$D/$f"
done
rm -rf -- "$D/.nova-update"
find "$D" -type f -name '*.nova-old' -exec rm -f {} +
find "$D" -mindepth 1 -depth -type d -empty -delete
[ -z "$SOLO" ] || exit 0
rmdir "$D" 2>/dev/null || echo "Quedaron archivos tuyos en $D"

L=$HOME/.local/bin/pseint-nova
if [ -L "$L" ] && [ "$(readlink -m "$L")" = "$D/pseint-nova" ]; then rm -f "$L"; fi
E=$DATOS/applications/pseint-nova.desktop
# el lanzador se borra solo si apunta a esta carpeta (Icon= se escapa como Exec: solo las \)
if [ -f "$E" ] && grep -qxF "Icon=$(printf '%s' "$D/icono.png" | sed 's/\\/\\\\/g')" "$E"; then
	rm -f "$E" "$DATOS/mime/packages/pseint-nova.xml"
	! command -v update-mime-database >/dev/null || [ ! -d "$DATOS/mime" ] || update-mime-database "$DATOS/mime" || true
fi
echo "PSeInt Nova desinstalado. Tu configuración sigue en ~/.pseint"
