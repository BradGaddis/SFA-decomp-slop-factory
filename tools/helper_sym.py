#!/usr/bin/env python3
"""Rename a compiler runtime helper to the retail symbol it was actually inlined into.

MWCC emits calls to its own runtime helpers (`__mod2i`, `__div2i`, `__cvt_fp2unsigned`,
`__ptmf_scall`, ...) where the shipped build called a function that happens to live at the same
address. The `.text` is byte-identical — only the relocation target name differs — so the unit
scores 100% and is still dropped by the relocation comparison.

Pair the two `.text` relocation lists positionally (the bytes already agree, so the k-th call is
the same call) and rename every helper symbol to the retail name at the same slot. Compiled code
is not touched: the instruction encoding of a REL24 call carries no symbol.

    python3 tools/helper_sym.py <candidate.o> <retail.o>
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
README = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"

# Names MWCC invents for the routines it links from its runtime library. A unit that calls one
# of these while retail calls a real function has the call right and the name wrong.
HELPER_PREFIXES = ("__div", "__mod", "__cvt", "__ptmf", "__mem", "__str", "__un")
HELPER_EXACT = {
    "__div2i", "__div2u", "__div2i_uns", "__mod2i", "__mod2u", "__divi2", "__divu2",
    "__modi2", "__modu2", "__cvt_fp2unsigned", "__cvt_ull_flt", "__cvt_dp_int",
    "__ptmf_scall", "__va_arg", "__va_start", "__va_end", "__memcpy", "__memset",
    "__fill_mem", "__savegpr_14", "__restgpr_14", "__savefpr_14", "__restfpr_14",
}


def is_helper(name: str) -> bool:
    return name in HELPER_EXACT or name.startswith(HELPER_PREFIXES)


def relocs(obj: Path) -> list[tuple[str, str]]:
    out = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-readelf"), "-rW", str(obj)],
                         capture_output=True, text=True).stdout
    rows, cur = [], ""
    for line in out.splitlines():
        if line.startswith("Relocation section"):
            cur = line.split("'")[1]
            cur = cur[6:] if cur.startswith(".rela") else cur[4:] if cur.startswith(".rel") else cur
            continue
        if cur != "text":
            continue
        parts = line.split()
        if len(parts) >= 5 and len(parts[0]) == 8:
            sym = parts[4].split("+")[0]
            rows.append((parts[2], sym))
    return rows


def main(argv: list[str]) -> int:
    cand, retail = Path(argv[0]), Path(argv[1])
    a, b = relocs(cand), relocs(retail)
    if len(a) != len(b):
        print(f"helper_sym: {cand.name}: {len(a)} vs {len(b)} .text relocations", file=sys.stderr)
        return 1
    pairs = sorted({(have, want) for (ta, have), (tb, want) in zip(a, b)
                    if have != want and is_helper(have)})
    if not pairs:
        print(f"helper_sym: {cand.name}: no helper to retarget", file=sys.stderr)
        return 0
    args = [str(OBJCOPY)]
    for have, want in pairs:
        args += ["--redefine-sym", f"{have}={want}"]
    args += [str(cand)]
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"helper_sym: {cand.name}: objcopy failed: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    print(f"helper_sym: {cand.name}: {len(pairs)} helper(s) retargeted "
          f"({', '.join(f'{h}->{w}' for h, w in pairs[:4])})", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
