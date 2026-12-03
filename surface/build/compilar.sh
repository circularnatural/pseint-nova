#!/bin/bash
export PATH=/clangarm64/bin:/usr/bin
export TMP="C:/Dev/MSYS2/tmp"
cd /c/Dev/pseint-nitido/src/wxPSeInt && mingw32-make -j8 -k -f Makefile ARCH=arm64 ../temp/arm64_release/wxpseint ../bin/wxPSeInt.exe
