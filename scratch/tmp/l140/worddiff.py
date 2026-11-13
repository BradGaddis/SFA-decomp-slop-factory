import struct,sys
from pathlib import Path
sys.path.insert(0,"tools")
from w_jt5_reg_alias import Elf
a=Elf(Path(sys.argv[1])); b=Elf(Path(sys.argv[2]))
_,at=a.section(".text"); _,bt=b.section(".text")
na=at["size"]//4; nb=bt["size"]//4
aw=struct.unpack(f">{na}I",bytes(a.raw[at["offset"]:at["offset"]+at["size"]]))
bw=struct.unpack(f">{nb}I",bytes(b.raw[bt["offset"]:bt["offset"]+bt["size"]]))
n=max(na,nb)
for i in range(n):
    x=f"{aw[i]:08X}" if i<na else "--------"
    y=f"{bw[i]:08X}" if i<nb else "--------"
    m=" " if x==y else "*"
    print(f"{m}{i:3d} {i*4:04X} {x} {y}")
print("sizes",na,nb)
