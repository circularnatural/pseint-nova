#!/bin/sh
# Todo archivo cambiado respecto de PSeInt original (4827192) figura en docs/DIFERENCIAS.md (D-015).
set -e
R=$(cd "$(dirname "$0")/../../../../.." && pwd); S=surface/linux/src
cd "$R"
git cat-file -e '4827192^{commit}' 2>/dev/null || { echo "diferencias: FALLA, falta el commit 4827192 (clonar con historial completo)"; exit 1; }
{ git diff --name-only --no-renames 4827192 -- $S surface/build build.sh
  git ls-files --others --exclude-standard -- $S surface/build; } | {
	n=0
	while read -r f; do
		case $f in
			surface/build/*.sh) [ -f "$f" ] || continue; k=$f ;; # los borrados eran de Nova, no del original
			surface/build/*) continue ;; # imagenes del empaquetado viejo de Nova, ya borradas
			$S/bin/imgs/*) k=bin/imgs/ ;;
			$S/bin/imgs-hd/*) k=bin/imgs-hd/ ;;
			$S/bin/perfiles/*) k=bin/perfiles/ ;;
			$S/test/nova/*) k=test/nova/ ;;
			$S/*) k=${f#$S/} ;;
			*) k=$f ;;
		esac
		grep -qF "| \`$k\` |" docs/DIFERENCIAS.md || { echo "diferencias: falta $k"; n=1; }
	done
	[ "$n" = 0 ] && echo "diferencias: ok"
}
