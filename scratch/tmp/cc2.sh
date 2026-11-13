#!/bin/bash
# cc2.sh <src> <outbase> [compiler]
cd /var/home/brad/Projects/starfox-decomp-v5
SRC="$1"; OUT="$2"; CC="${3:-GC/2.6}"
cp "$SRC" "$OUT.cp"
./build/tools/bin/wibo "./build/tools/compilers/$CC/mwcceppc.exe" \
  -nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off \
  -O4,p -inline auto -pragma "cats off" -pragma "warn_notinlined off" -maxerrors 1 \
  -nosyspath -RTTI off -fp_contract on -str reuse -multibyte -use_lmw_stmw on \
  -i include -i build/GF7E01/include -i include/libc -i src -i src/sdk -i src/sdk/gx \
  -i src/sdk/am -i src/sdk/ar -i src/sdk/ax -i src/sdk/axfx -i src/sdk/card -i src/sdk/demo \
  -i src/sdk/dsp -i src/sdk/dvd -i src/sdk/gx -i src/sdk/os -i src/sdk/perf -i src/sdk/si \
  -i src/sdk/syn -i src/sdk/vi -DBUILD_VERSION=0 -DVERSION_GF7E01 -DNDEBUG=1 -lang=c++ \
  -Cpp_exceptions on -c "$OUT.cp" -o "$OUT.o" 2>&1 | grep -iE "error|warning: " | head -5
[ -f "$OUT.o" ] || exit 1
./build/tools/bin/dtk elf disasm "$OUT.o" "$OUT.s" >/dev/null 2>&1 || true
