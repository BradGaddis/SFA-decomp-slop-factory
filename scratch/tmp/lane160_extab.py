#!/usr/bin/env python3
"""Compile one source and dump the extab/extabindex sections it owns (lane160 testing)."""
import sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
from elftools.elf.elffile import ELFFile  # noqa: E402

src = Path(sys.argv[1])
compiler = sys.argv[2] if len(sys.argv) > 2 else "GC/2.6"
flags = [a for a in sys.argv[3:]]
obj = Path("/tmp/opencode/lane160_extab.o")
ok, log = M.build(src, obj, compiler, flags)
print("build ok:", ok)
if not ok:
    print(log[:3000])
    sys.exit(1)
f = open(obj, "rb")
e = ELFFile(f)
for s in e.iter_sections():
    if s.name.startswith(".text") or s.name in ("extab", "extabindex", ".text"):
        print(f"[{s.name}] size={s['sh_size']:#x} data={s.data()[:64].hex()}")
print("sections:", [s.name for s in e.iter_sections() if s['sh_flags'] & 2 or s.name in ('extab','extabindex')])
