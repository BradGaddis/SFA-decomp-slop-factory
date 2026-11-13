import sys, subprocess, pathlib, re
sys.path.insert(0,'tools')
import match as M
src=pathlib.Path(sys.argv[1]); out=pathlib.Path(sys.argv[2])
comp=sys.argv[3]; flags=sys.argv[4:]
ok,log=M.build(src,out,comp,flags)
if not ok:
    print("COMPILE FAIL"); print(log[-3000:]); sys.exit(1)
print("OK", out)
