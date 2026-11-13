#!/bin/bash
ROOT=/var/home/brad/Projects/starfox-decomp-v5
C=$1; shift
exec $ROOT/tools/wibo_private.sh $ROOT/build/tools/compilers/$C/mwcceppc.exe \
 -nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto \
 -pragma "cats off" -pragma "warn_notinlined off" -maxerrors 1 -nosyspath -RTTI off -fp_contract on -str reuse \
 -multibyte -use_lmw_stmw on -DNDEBUG=1 -i $ROOT/include -i $ROOT/include/libc -i $ROOT/src -i $ROOT/src/sdk \
 -i $ROOT/src/sdk/gx -i $ROOT/build/GF7E01/include -lang=c "$@"
