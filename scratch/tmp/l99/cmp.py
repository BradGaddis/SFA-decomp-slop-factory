import sys; sys.path.insert(0,'tools')
import match as M
from pathlib import Path
src=Path(sys.argv[1]); cc=sys.argv[2]; flags=sys.argv[3].split() if sys.argv[3] else []
unit=sys.argv[4]
obj=Path('scratch/tmp/l99/'+src.stem+'.o')
ok,log=M.build(src,obj,cc,flags)
if not ok: print("FAIL",log[-300:]); sys.exit(1)
a=M.section_map(obj).get('.text',(None,0,b''))[2]
b=M.section_map(Path('build/GF7E01/obj/%s.o'%unit)).get('.text',(None,0,b''))[2]
n=min(len(a),len(b))
# first differing word index
d=None
for i in range(0,n,4):
    if a[i:i+4]!=b[i:i+4]: d=i; break
words=len(a)//4; rwords=len(b)//4
print(f"{src.name}: cand {len(a)}B retail {len(b)}B firstdiff=0x{d if d is not None else -1:03x}")
if d is not None:
    import struct
    for i in range(max(0,d-8),min(len(a),d+16),4):
        rw=b[i:i+4]; cw=a[i:i+4]
        print(f"  {i:03x} R {rw.hex()} {'=' if rw==cw else '!'} C {cw.hex()}")
