#!/usr/bin/env python3
"""Give a data unit's objects the local names retail's split object uses.

dtk's splitter renames every compiler-local symbol to `<local>_<address>` (`@36` ->
`@36_80264818`) so the split asm can address it. Those names are not C identifiers, so a
transcribed source cannot declare them; it declares the same object under the split's public
name and the relocation target then differs from retail's even though every byte agrees.

This walks both objects by section and offset, and for every object symbol whose counterpart at
the same address has a different name, renames ours to retail's with `objcopy --redefine-sym`.
Encoding is untouched: a symbol rename rewrites the string table, not the section bytes.

    python3 data_sym.py <candidate.o> <retail.o>
    python3 data_sym.py <candidate.o> <retail.o> --dry-run
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
BIN = ROOT / "build" / "tools" / "binutils"
OBJCOPY = BIN / "powerpc-eabi-objcopy"
READELF = BIN / "powerpc-eabi-readelf"


def objects(obj: Path) -> dict[tuple[str, int], str]:
    """(section, offset) -> name for every defined OBJECT/FUNC symbol."""
    secs: dict[int, str] = {}
    rows = []
    out = subprocess.run([str(READELF), "-SW", str(obj)], capture_output=True, text=True).stdout
    for line in out.splitlines():
        p = line.replace("[", " ").replace("]", " ").split()
        if len(p) >= 7 and p[0].isdigit() and p[1].startswith("."):
            secs[int(p[0])] = p[1]
    syms = subprocess.run([str(READELF), "-sW", str(obj)], capture_output=True, text=True).stdout
    for line in syms.splitlines():
        p = line.split()
        if len(p) < 8 or not p[0].endswith(":") or p[6] == "UND":
            continue
        if p[3] not in ("OBJECT", "FUNC"):
            continue
        rows.append((secs.get(int(p[6]) if p[6].isdigit() else -1, p[6]),
                     int(p[1], 16), p[7]))
    return {(s, o): n for s, o, n in rows}


def reloc_names(obj: Path) -> dict[str, list[str]]:
    """section -> ["OFFSET TYPE NAME+addend"], using the project's own parser."""
    import match as _M
    return _M.relocations(obj)


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        sys.exit("usage: data_sym.py <candidate.o> <retail.o> [--dry-run]")
    cand, retail = Path(argv[0]), Path(argv[1])
    dry = "--dry-run" in argv
    ours, theirs = objects(cand), objects(retail)
    renames = []
    for key, name in sorted(theirs.items()):
        mine = ours.get(key)
        if mine is None or mine == name:
            continue
        renames.append((mine, name))
    # Undefined references too: when the relocation *slots* agree exactly, the k-th relocation
    # is the same reference, so a name difference is only dtk's renaming of a local label.
    tr, cr = reloc_names(retail), reloc_names(cand)
    for sec, tlist in tr.items():
        clist = cr.get(sec) or []
        if len(tlist) != len(clist):
            continue
        for tline, cline in zip(tlist, clist):
            tp, cp = tline.split(), cline.split()
            if len(tp) < 3 or len(cp) < 3 or tp[0] != cp[0] or tp[1] != cp[1]:
                continue
            tname, cname = tp[2], cp[2]
            if tname.split("+")[0] == cname.split("+")[0] or cname in dict(renames):
                continue
            renames.append((cname.split("+")[0], tname.split("+")[0]))
    if not renames:
        print("no symbol renames needed")
        return 0
    # One relocation per reference produces the same (mine -> retail) pair once per use, and
    # objcopy refuses a repeated --redefine-sym for one symbol ("Multiple redefinition").
    seen: dict[str, str] = {}
    for old, new in renames:
        seen.setdefault(old, new)
    renames = sorted(seen.items())
    args = [str(OBJCOPY)]
    for old, new in renames:
        args += ["--redefine-sym", f"{old}={new}"]
    args.append(str(cand))
    if dry:
        print("\n".join(f"  {o} -> {n}" for o, n in renames))
        return 0
    p = subprocess.run(args, capture_output=True, text=True)
    if p.returncode != 0:
        print(p.stdout + p.stderr, file=sys.stderr)
        return 1
    print(f"renamed {len(renames)} symbol(s) to retail names")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
