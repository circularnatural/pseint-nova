#!/bin/sh
# Compila PSeInt Nova sellando version (VERSION, SemVer), commit, fecha y hora.
set -e
R=$(cd "$(dirname "$0")" && pwd); SRC=$R/surface/linux/src
V=$(cat "$R/VERSION"); H=$(git -C "$R" rev-parse --short HEAD)
git -C "$R" diff --quiet HEAD || H=$H-dirty
D=$(date '+%d/%m/%Y %H:%M')
cat > "$SRC/wxPSeInt/nova_version.h" <<EOF
#define NOVA_VERSION "$V"
#define NOVA_COMMIT "$H"
#define NOVA_DATE "$D"
#define NOVA_LABEL "PSeInt Nova v$V (commit $H, $D)"
EOF
cd "$SRC"
rm -rf temp bin/bin
mkdir -p bin/bin
: > ../build.log
WXF="-O3 -DNDEBUG -std=c++17 -DwxDEBUG_LEVEL=0 \`wx-config --cppflags --unicode=yes --version=3.2\` -DWX3"
build() { m=$1; shift; make -C $m -f Makefile ARCH=lnx -j8 "$@" >> ../build.log 2>&1 || { echo "fallo $m"; grep -m10 -i 'error' ../build.log; exit 1; }; }
# interprete, exportadores y evaluador usan las opciones de sus Makefile
for m in pseint psexport hoewrap pseval psdrawE; do build $m; done
for m in wxPSeInt psterm; do build $m CXXFLAGS="$WXF -DFOR_WXPSEINT"; done
build psdraw3 CXXFLAGS="$WXF -D_USE_DF -Wno-narrowing"
echo "compilado: v$V $H $D"
