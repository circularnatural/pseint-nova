#!/bin/sh
# Correr como root en un contenedor limpio (ubuntu:24.04, debian:13): sh probar-paquete-linux.sh paquete.tar.gz
# Instala solo lo que trae cualquier escritorio y falla si a algun binario le falta una biblioteca.
set -e
apt-get update -qq
G=libgtk-3-0t64; apt-cache show "$G" >/dev/null 2>&1 || G=libgtk-3-0
DEBIAN_FRONTEND=noninteractive apt-get install -y -qq --no-install-recommends "$G" libgl1 >/dev/null
T=$(mktemp -d); tar -C "$T" -xzf "$1"; D=$(echo "$T"/*)
M=$(for f in "$D"/bin/* "$D"/wxlib/*; do LD_LIBRARY_PATH="$D/wxlib" ldd "$f"; done | grep 'not found' | sort -u)
if [ -n "$M" ]; then echo "faltan bibliotecas:"; echo "$M"; exit 1; fi
printf 'Algoritmo p\n\tEscribir "ok"\nFinAlgoritmo\n' > "$T/p.psc"
LD_LIBRARY_PATH="$D/wxlib" "$D/bin/pseint" --nouser "$T/p.psc" | grep -q ok
HOME=$T/casa sh "$D/install.sh" --yes >/dev/null
I=$T/casa/.local/share/pseint-nova
LD_LIBRARY_PATH="$I/wxlib" "$I/bin/pseint" --nouser "$T/p.psc" | grep -q ok
HOME=$T/casa sh "$I/uninstall.sh" --yes >/dev/null
[ ! -e "$I" ] || { echo "la desinstalacion dejo restos"; exit 1; }
echo "paquete correcto"
