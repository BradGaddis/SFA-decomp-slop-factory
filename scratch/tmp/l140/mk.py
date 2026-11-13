import sys
from pathlib import Path
sys.path.insert(0,"tools")
import match as M
src=Path(sys.argv[1]); out=Path(sys.argv[2])
unit=sys.argv[3]; comp=sys.argv[4] if len(sys.argv)>4 else "GC/2.6"
flags=[f for f in sys.argv[5:]]
ok=M.build(src,out,comp,flags if flags else None)
print("ok",ok)
