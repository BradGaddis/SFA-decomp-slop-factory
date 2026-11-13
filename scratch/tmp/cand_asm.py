import sys, pathlib, subprocess
sys.path.insert(0,"tools")
import match as M
unit, src = sys.argv[1], sys.argv[2]
compiler = sys.argv[3] if len(sys.argv)>3 else "GC/1.3"
flags = sys.argv[4].split() if len(sys.argv)>4 else ["-O4,s","-sdata","0","-sdata2","0"]
mod, _, u = unit.partition(":") if ":" in unit else ("main","",unit)
obj = pathlib.Path("scratch/tmp/cand.o")
ok, log = M.build(pathlib.Path(src), obj, compiler, flags)
if not ok: print(log[-2000:]); sys.exit(1)
print(M.run([str(M.BIN/"powerpc-eabi-objdump"),"-d","--no-show-raw-insn","-j",".text",str(obj)]).stdout)
