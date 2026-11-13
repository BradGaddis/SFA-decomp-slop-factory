import sys
from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
sys.path.insert(0,"tools")
import match as M
from pathlib import Path
b=M.section_bytes(Path(sys.argv[1])) or {}
t=b.get(".text",b"")
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
md.skipdata=True
for i in md.disasm(t,0):
    print("%04x: %-9s %s" % (i.address,i.mnemonic,(i.op_str if i.id else ".".ljust(0))))
