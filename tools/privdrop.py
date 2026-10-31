#!/usr/bin/env python3
"""Remove allocatable sections the retail unit does not own.

tools/pool_sym.py retargets *referenced* private pool entries and drops the
sections it emptied, but it returns early when no relocation touches the pool
(a unit can inline a constant away yet still emit the cold pool entry). Those
leftover sections would make the unit own data retail owns elsewhere, so they
are dropped here with objcopy, which also fixes the symbol table.
"""
import subprocess
import sys
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
import match as M

OBJCOPY = ROOT / "build/tools/binutils/powerpc-eabi-objcopy"


def main(cand: Path, retail: Path):
    keep = set(M.section_bytes(retail))
    drop = [n for n in M.section_bytes(cand) if n not in keep and n != ".text"]
    if not drop:
        return
    cmd = [str(OBJCOPY)]
    for n in drop:
        cmd += ["--remove-section", n]
    cmd += [str(cand)]
    p = subprocess.run(cmd, capture_output=True, text=True)
    if p.returncode:
        sys.exit(f"privdrop: {cand.name}: objcopy failed: {p.stderr.strip()}")


if __name__ == "__main__":
    main(Path(sys.argv[1]), Path(sys.argv[2]))
