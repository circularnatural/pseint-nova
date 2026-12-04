#!/bin/sh
# Todo archivo cambiado respecto de PSeInt original (4827192) figura en docs/DIFERENCIAS.md (D-015).
set -e
R=$(cd "$(dirname "$0")/../../.." && pwd); O=4827192:surface/linux/src # ahi estaban las fuentes
cd "$R"
git cat-file -e "$O" 2>/dev/null || { echo "diferencias: FALLA, falta el commit 4827192 (clonar con historial completo)"; exit 1; }
{ { git diff --name-only --no-renames "$O" HEAD:src
    git diff --name-only --no-renames --relative=src HEAD -- src
    git ls-files --others --exclude-standard -- src | sed 's|^src/||'; } | sort -u | sed 's|^|src/|'
  ls build.sh packaging/*.sh; } | {
	n=0
	while read -r f; do
		case $f in
			src/bin/imgs/*) k=bin/imgs/ ;;
			src/bin/imgs-hd/*) k=bin/imgs-hd/ ;;
			src/bin/perfiles/*) k=bin/perfiles/ ;;
			src/test/nova/*) k=test/nova/ ;;
			src/*) k=${f#src/} ;;
			*) k=$f ;;
		esac
		grep -qF "| \`$k\` |" docs/DIFERENCIAS.md || { echo "diferencias: falta $k"; n=1; }
	done
	[ "$n" = 0 ] && echo "diferencias: ok"
}
