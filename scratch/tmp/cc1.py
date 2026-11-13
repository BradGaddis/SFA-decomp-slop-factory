import sys, subprocess
sys.path.insert(0, "tools")
from pathlib import Path
import match as M
src = Path(sys.argv[1]); comp = sys.argv[2]; flags = sys.argv[3].split()
obj = Path(sys.argv[4]) if len(sys.argv)>4 else Path("scratch/tmp/out.o")
ok, log = M.build(src, obj, comp, flags)
print("ok", ok, log[-800:] if not ok else "")
if ok:
    d = subprocess.run(["build/tools/binutils/powerpc-eabi-objdump","-d","-r","-M","no-show-raw-insn",str(obj)],capture_output=True,text=True)
    print(d.stdout)
