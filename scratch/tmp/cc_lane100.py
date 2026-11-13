import sys
sys.path.insert(0,'tools')
from pathlib import Path
import match as M
src=Path(sys.argv[1]); obj=Path(sys.argv[2]); comp=sys.argv[3]
flags=sys.argv[4:]
ok,log=M.build(src,obj,comp,flags)
print("OK" if ok else "FAIL", log[-800:])
