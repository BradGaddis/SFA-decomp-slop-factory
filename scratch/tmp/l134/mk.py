import sys, pathlib
sys.path.insert(0,"tools")
import match as M
src=pathlib.Path(sys.argv[1]); obj=pathlib.Path(sys.argv[2])
comp=sys.argv[3]; flags=sys.argv[4].split()
ok,log=M.build(src,obj,comp,flags)
print("ok",ok)
if not ok: print(log[-1500:])
