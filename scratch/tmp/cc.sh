#!/bin/bash
# usage: cc.sh <src> <out.o> [compiler]
set -e
SRC="$1"; OUT="$2"; CC="${3:-GC/2.6}"
cp "$SRC" "${OUT%.o}.cp"
./build/tools/bin/wibo "./build/tools/compilers/$CC/mwcceppc.exe" -O4,p -Cpp_exceptions on -Iinclude -Isrc -c "${OUT%.o}.cp" -o "$OUT" || exit 1
./build/tools/bin/dtk elf disasm "$OUT" "${OUT%.o}.s" >/dev/null 2>&1 || true
