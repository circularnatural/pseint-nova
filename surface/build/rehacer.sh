#!/bin/bash
# Parte del codigo original, aplica los arreglos de compilacion ARM64 y despues el parche de escalado
set -e
export PATH=/clangarm64/bin:/usr/bin LC_ALL=C
cd /c/Dev/pseint-nitido
cp -f src-original/wxPSeInt/*.cpp src-original/wxPSeInt/*.h src/wxPSeInt/
cp -f src-original/pseint/*.cpp src-original/pseint/*.h src/pseint/
cd src/wxPSeInt
# wxWidgets de MSYS2 usa wxUSE_STL: hacen falta conversiones de texto explicitas
sed -i 's|^#define _W2S(wxstring) ((const char\*)w2s_cs.cWX2MB(wxstring))|#define _W2S(wxstring) ((const char*)wxString(wxstring).mb_str(w2s_cs))|' string_conversions.h
sed -i 's|er_init(temp_dir);|er_init(temp_dir.mb_str());|' ConfigManager.cpp
sed -i 's|new Logger(argv\[2\]);|new Logger(wxString(argv[2]).mb_str());|' Application.cpp
sed -i 's|#elif !defined(__WIN32__)|#else // tambien en Windows: el ejecutable puede estar en la subcarpeta gui|' Application.cpp
sed -i 's|wxArrayString img_files(LV_MAX+2,""); // +2 por proc y sub|wxArrayString img_files; img_files.Add("",LV_MAX+2); // +2 por proc y sub|' mxVarWindow.cpp
sed -i 's|cs.cWX2MB(s.Mid(i0,iN-i0));|cs.cWX2MB(s.Mid(i0,iN-i0).wc_str());|; s|const auto data = cs.cWX2MB(s);|const auto data = cs.cWX2MB(s.wc_str());|' mxSource.cpp
bash /c/Dev/pseint-nitido/parche.sh
rm -rf ../temp
bash /c/Dev/pseint-nitido/compilar.sh
