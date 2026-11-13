import sys
from pathlib import Path
sys.path.insert(0,'tools')
import match as M
src, obj, comp = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3]
fl = [a for a in sys.argv[4:] if a]
ok, log = M.build(src, obj, mw_version=comp, extra=fl)
print(ok, log[-400:] if not ok else "")
