#!/bin/bash
# app\      = copia del PSeInt oficial (herramientas x64 intactas)
# app\gui\  = interfaz compilada para ARM64 con sus DLL (separadas: algunas se llaman igual)
export PATH=/clangarm64/bin:/usr/bin
cd /c/Dev/pseint-nitido
[ -d app ] || cp -r "/c/Program Files (x86)/PSeInt" app
rm -f app/unins000.*
mkdir -p app/gui
cp -f src/bin/wxPSeInt.exe app/gui/
ldd app/gui/wxPSeInt.exe >/dev/null
for i in 1 2 3 4 5 6 7 8; do
  for f in app/gui/*.exe app/gui/*.dll; do
    [ -f "$f" ] && objdump -p "$f" | awk '/DLL Name:/ {print $3}'
  done | sort -u | while read d; do [ -f "/clangarm64/bin/$d" ] && cp -f "/clangarm64/bin/$d" app/gui/; done
done
