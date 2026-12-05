#!/bin/sh
# Instala PSeInt Nova para el usuario actual, sin sudo (D-040).
# Uso: sh install.sh [--dir CARPETA] [--yes] [--psc]
set -e
S=$(dirname "$(readlink -f "$0")")
DATOS=${XDG_DATA_HOME:-$HOME/.local/share}
D='' SI='' PSC=''
error() { echo "install.sh: $*" >&2; exit 1; }
while [ $# -gt 0 ]; do
	case $1 in
		--dir) [ -n "$2" ] || error "falta la carpeta de --dir"; D=$2; shift ;;
		--yes) SI=1 ;;
		--psc) PSC=1 ;;
		*) error "uso: sh install.sh [--dir CARPETA] [--yes] [--psc]" ;;
	esac
	shift
done
[ -f "$S/nova-archivos.txt" ] || error "falta nova-archivos.txt: descomprimí el paquete completo."

DEF=$DATOS/pseint-nova
if [ -z "$D" ]; then
	D=$DEF
	if [ -z "$SI" ]; then
		printf 'Carpeta de instalación [%s]: ' "$DEF"; read -r r || error "cancelado."
		[ -z "$r" ] || D=$r
	fi
fi
# shellcheck disable=SC2088 # la tilde escrita a mano llega sin expandir
case $D in "~"|"~/"*) D=$HOME${D#"~"} ;; esac
D=$(readlink -m -- "$D")
case $D in *=*|*'
'*) error "la carpeta no puede tener '=' ni saltos de línea." ;; esac
[ "$D" != / ] && [ "$D" != "$(readlink -m -- "$HOME")" ] || error "elegí una carpeta propia para el programa, no $D."
[ "$D" != "$S" ] || error "esa es la carpeta del paquete; elegí otra."
if [ -e "$D" ] && [ ! -f "$D/nova-paquete" ]; then
	[ -d "$D" ] && [ -z "$(ls -A "$D")" ] || error "$D no está vacía y no es una instalación de PSeInt Nova."
fi
p=$D; while [ ! -e "$p" ]; do p=$(dirname "$p"); done
[ -d "$p" ] && [ -w "$p" ] || error "no se puede escribir en $D."

if [ -z "$SI" ]; then
	if [ -z "$PSC" ]; then
		printf '¿Abrir los archivos .psc con PSeInt Nova? [s/N]: '; read -r r || error "cancelado."
		case $r in s|S) PSC=1 ;; esac
	fi
	printf 'Se va a instalar en %s. ¿Continuar? [s/N]: ' "$D"; read -r r || error "cancelado."
	case $r in s|S) ;; *) error "cancelado." ;; esac
fi

# la desinstalacion de la version anterior borra solo lo suyo y avisa si el programa esta abierto
if [ -f "$D/nova-paquete" ] && [ -f "$D/nova-archivos.txt" ]; then
	sh "$S/uninstall.sh" --yes --solo-programa "$D" || error "no se pudo reemplazar la versión instalada."
fi
mkdir -p "$D"
tr -d '\r' < "$S/nova-archivos.txt" | while IFS= read -r f; do
	case /$f/ in //*|*/../*) continue ;; esac
	mkdir -p "$D/$(dirname "$f")"
	cp -p "$S/$f" "$D/$f"
done

L=$HOME/.local/bin/pseint-nova
if [ -L "$L" ] && [ -f "$(dirname "$(readlink -m "$L")")/nova-paquete" ] || { [ ! -e "$L" ] && [ ! -L "$L" ]; }; then
	mkdir -p "$HOME/.local/bin"; ln -sfn "$D/pseint-nova" "$L"
else
	echo "Aviso: $L ya existe y es de otra cosa; no se tocó."
fi

# Desktop Entry Specification: en Exec, comillas con \ delante de " ` $ \ ; despues se duplica cada \ ; % es %%
texto() { printf '%s' "$1" | sed 's/\\/\\\\/g'; }
exec_() { printf '%s' "$1" | sed -e 's/[\\"`$]/\\&/g' -e 's/\\/\\\\/g' -e 's/%/%%/g'; }
mkdir -p "$DATOS/applications"
{
	printf '[Desktop Entry]\nType=Application\nName=PSeInt Nova\nComment=Pseudocódigo para aprender a programar\n'
	printf 'Exec="%s" %%F\n' "$(exec_ "$D/pseint-nova")"
	printf 'Icon=%s\n' "$(texto "$D/icono.png")"
	printf 'Categories=Development;Education;\nTerminal=false\n'
	[ -z "$PSC" ] || printf 'MimeType=text/x-pseint;\n'
} > "$DATOS/applications/pseint-nova.desktop"

if [ -n "$PSC" ]; then
	mkdir -p "$DATOS/mime/packages"
	cat > "$DATOS/mime/packages/pseint-nova.xml" <<'X'
<?xml version="1.0" encoding="UTF-8"?>
<mime-info xmlns="http://www.freedesktop.org/standards/shared-mime-info">
	<mime-type type="text/x-pseint">
		<comment>Algoritmo de PSeInt</comment>
		<sub-class-of type="text/plain"/>
		<glob pattern="*.psc"/>
	</mime-type>
</mime-info>
X
	! command -v update-mime-database >/dev/null || update-mime-database "$DATOS/mime" || true
	! command -v xdg-mime >/dev/null || xdg-mime default pseint-nova.desktop text/x-pseint || true
fi
echo "PSeInt Nova quedó instalado en $D"
echo "Para desinstalar: sh \"$D/uninstall.sh\""
