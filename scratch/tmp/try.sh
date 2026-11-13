#!/bin/bash
# try.sh <src.c> -> prints mismatch count
cd /var/home/brad/Projects/starfox-decomp-v5
SRC="$1"; B=$(basename "$SRC" .c)
cp "$SRC" scratch/tmp/$B.cp
./build/tools/bin/wibo ./build/tools/compilers/GC/2.6/mwcceppc.exe -O4,p -Cpp_exceptions on -Iinclude -Isrc -c scratch/tmp/$B.cp -o scratch/tmp/$B.o 2>&1 | grep -i "error" && exit 1
./build/tools/bin/dtk elf disasm scratch/tmp/$B.o scratch/tmp/$B.s >/dev/null 2>&1
python3 scratch/tmp/normdiff.py scratch/tmp/$B.s scratch/tmp/dtk_disasm_auto_fn_8003CB48_text.s | tail -1
