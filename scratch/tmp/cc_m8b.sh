#!/bin/bash
cd /var/home/brad/Projects/starfox-decomp-v5
SRC="$1"; OUT="$2"; shift 2
cp "$SRC" "$OUT.c"
./build/tools/bin/wibo ./build/tools/compilers/${M8CC:-GC/1.3.2}/mwcceppc.exe \
  -nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off \
  "$@" -inline auto -pragma "cats off" -pragma "warn_notinlined off" -maxerrors 1 \
  -nosyspath -RTTI off -fp_contract on -str reuse -multibyte -use_lmw_stmw on -DNDEBUG=1 \
  -i include -i build/GF7E01/include -i include/libc -i src -i src/sdk -i src/sdk/gx \
  -i src/sdk/am -i src/sdk/ar -i src/sdk/ax -i src/sdk/axfx -i src/sdk/card -i src/sdk/demo \
  -i src/sdk/dsp -i src/sdk/dvd -i src/sdk/os -i src/sdk/perf -i src/sdk/si \
  -i src/sdk/syn -i src/sdk/vi -lang=c -c "$OUT.c" -o "$OUT.o" 2>&1 | grep -iE "error" | head -3
[ -f "$OUT.o" ] || exit 1
./build/tools/bin/dtk elf disasm "$OUT.o" "$OUT.s" >/dev/null 2>&1 || true
