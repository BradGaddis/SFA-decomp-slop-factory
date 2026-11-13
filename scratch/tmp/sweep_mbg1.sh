#!/bin/bash
src=$1
for c in $(ls build/tools/compilers/GC) $(ls build/tools/compilers/Wii); do
 for comp in GC/$c Wii/$c; do
  for fl in "-O4,s -sdata 0 -sdata2 0 -use_lmw_stmw off -func_align 8" "-O4,p -sdata 0 -sdata2 0 -use_lmw_stmw off"; do
    out=$(python3 tools/cc_show.py "$src" --unit mbg1:fn_20_8D00 --compiler "$comp" --flags "$fl" 2>/dev/null | grep -E "^ *[0-9a-f]+:")
    n=$(echo "$out" | grep -c ":")
    addi4=$(echo "$out" | grep -c "addi    r4,r31,856")
    [ "$n" -ge 70 ] && echo "$comp | $fl | words=$n addi_r4=$addi4"
  done
 done
done
