#!/bin/bash
run() { name=$1; unit=$2; src=$3; cc=$4; flags=$5;
  timeout 900 python3 tools/asm_side.py "$unit" "$src" --compiler "$cc" --flags "$flags" --context 0 > scratch/tmp/as_$name.txt 2>&1
  head -1 scratch/tmp/as_$name.txt >> scratch/tmp/summary208.txt
}
rm -f scratch/tmp/summary208.txt
run fn_11_31198 m8:fn_11_31198 scratch/work/w_lane208/fn_11_31198/b3334fb565.c GC/1.3.2 "-O4,p -sdata 0 -sdata2 0 -opt nocse -Cpp_exceptions off" &
run fn_8_93B4 m4:fn_8_93B4 scratch/work/w_lane208/fn_8_93B4/55407b0017.c GC/1.3 "-O4,p -sdata 0 -sdata2 0 -opt nocse -Cpp_exceptions off" &
run fn_18_47F0 mb10a:fn_18_47F0 scratch/work/w_lane208/fn_18_47F0/68e706eea7.c GC/1.3 "-O4,p -sdata 0 -sdata2 0 -Cpp_exceptions off" &
run fn_18_3C94 mb10a:fn_18_3C94 scratch/work/w_lane208/fn_18_3C94/b8183b576b.c GC/1.3 "-O4,p -sdata 0 -sdata2 0 -Cpp_exceptions off" &
run fn_8_47DA8 m4:fn_8_47DA8 scratch/work/w_lane208/fn_8_47DA8/4511ced388.c GC/1.3.2 "-O4,p -sdata 0 -sdata2 0 -Cpp_exceptions off" &
run fn_11_24CD0 m8:fn_11_24CD0 scratch/work/w_lane208/fn_11_24CD0/f6fd804943.c GC/3.0a3 "-O4,p -sdata 0 -sdata2 0 -Cpp_exceptions off" &
run e80021438 main:auto_fn_80021438_text scratch/work/w_lane208/auto_fn_80021438_text/9d84e2035a.cp GC/2.5 "-O3,p -Cpp_exceptions on" &
run e80093B80 main:auto_fn_80093B80_text scratch/work/w_lane208/auto_fn_80093B80_text/b7d53f9312.cp GC/2.6 "-O4,p -Cpp_exceptions on" &
run e8009ADB8 main:auto_fn_8009ADB8_text scratch/work/w_lane208/auto_fn_8009ADB8_text/d0739e50a5.cp GC/2.6 "-O4,p -Cpp_exceptions on" &
run e800507D0 main:auto_fn_800507D0_text scratch/work/w_lane208/auto_fn_800507D0_text/419edf94c2.c GC/3.0a3 "-O4,p -Cpp_exceptions on" &
run e8011E9A4 main:auto_fn_8011E9A4_text scratch/work/w_lane208/auto_fn_8011E9A4_text/5876264e3c.c GC/2.6 "-O4,p -opt nocse -Cpp_exceptions on" &
run e801218F0 main:auto_fn_801218F0_text scratch/work/w_lane208/auto_fn_801218F0_text/3d6e5d172a.cp GC/3.0a3 "-O3,p -Cpp_exceptions on" &
run fn801D08F0 main:fn_801D08F0 scratch/work/w_lane208/fn_801D08F0/b3003ed8a4.c GC/1.2.5n "-O4,p" &
run e80057844 main:auto_fn_80057844_text scratch/work/w_lane208/auto_fn_80057844_text/f585959d7c.c GC/1.3 "-O2,p -Cpp_exceptions on" &
wait
cat scratch/tmp/summary208.txt
