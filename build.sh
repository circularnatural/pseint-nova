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
grep -q lgtk-3 "$SRC/configs/config.lnx" || sed -i 's/ -lX11/ -lX11 -lgtk-3 -lgobject-2.0/' "$SRC/configs/config.lnx"
grep -q lgdk-3 "$SRC/configs/config.lnx" || sed -i 's/ -lgtk-3/ -lgtk-3 -lgdk-3/' "$SRC/configs/config.lnx"
cd "$SRC"
mkdir -p bin/bin
for m in wxPSeInt psterm psdraw3; do make -C $m -f Makefile ARCH=lnx clean >/dev/null 2>&1 || true; done
rm -rf temp
: > ../build.log
for m in wxPSeInt psterm; do
	make -C $m -f Makefile ARCH=lnx -j8 CXXFLAGS="-O3 -DNDEBUG -std=c++17 -DwxDEBUG_LEVEL=0 -DFOR_WXPSEINT \`wx-config --cppflags --unicode=yes --version=3.2\` -DWX3" >> ../build.log 2>&1 || { grep -m10 'error' ../build.log; exit 1; }
done
make -C psdraw3 -f Makefile ARCH=lnx -j8 CXXFLAGS="-O3 -DNDEBUG -std=c++17 -DwxDEBUG_LEVEL=0 \`wx-config --cppflags --unicode=yes --version=3.2\` -DWX3 -D_USE_DF -Wno-narrowing" >> ../build.log 2>&1 || { grep -m10 'error' ../build.log; exit 1; }
echo "compilado: v$V $H $D"
