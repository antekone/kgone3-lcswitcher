#!/usr/bin/env bash

set -euo pipefail
set -x

x86_64-w64-mingw32-windres kgone3.rc -o kgone3.res -O coff -F pe-i386
x86_64-w64-mingw32-g++ -g -m32 kgone3.cpp stdafx.cpp nodes/lowercaseswitcher.cpp graphbox.cpp kgone3.res -o kgone3 -fpermissive -luser32 -lkernel32 -lgdi32 -D_DEBUG=1 -DDEBUG=1 -DNDEBUG=0
