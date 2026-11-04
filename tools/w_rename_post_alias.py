#!/usr/bin/env python3
"""Point a unit's references at the split's *pool* symbol names, which C cannot spell.

dtk names a constant-pool entry `@153` in `symbols.txt` (a `data:string` object at
`.data:0x80263DB8`) and emits the object-level relocation symbol as `@153_80263DB8`. The
SDK-derived source references the same address through a name it can spell -
`lbl_80263DB8` - so the object is byte-exact and every section matches, yet the k-th
relocation names a different symbol and the unit cannot install.

`tools/link_alias.py` solves the general case but deliberately skips `@`-prefixed targets
(`if not re.match(r"^(?:__)?[A-Za-z_]\\w*$", sym_b): continue`), and a C identifier cannot
start with `@` anyway, so there is no source spelling to rename to. The rename has to
happen on the object - and it has to be a *registered* post, not a one-off, because every
build recompiles the source. That is exactly what a manifest post is for.

    python3 tools/w_rename_post_alias.py <candidate.o> <retail.o>

Idempotent: a second run finds every name already equal and does nothing.
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import mwcomment  # noqa: E402

BIN = ROOT / "build" / "tools" / "binutils"
POOL = re.compile(r"^@(\d+)_([0-9A-Fa-f]{8})$")


def relocations(obj: Path) -> list[tuple[str, str, str]]:
    """[(section, offset, symbol)] for every relocation, in file order."""
    out = subprocess.run([str(BIN / "powerpc-eabi-readelf"), "-rW", str(obj)],
                         capture_output=True, text=True).stdout
    cur, rows = "", []
    for line in out.splitlines():
        if line.startswith("Relocation section"):
            cur = line.split("'")[1]
            cur = cur[6:] if cur.startswith(".rela") else cur[4:]
            continue
        parts = line.split()
        if len(parts) >= 5 and len(parts[0]) == 8:
            rows.append((cur, parts[0].lower(), parts[4].split("+")[0]))
    return rows


def defined(obj: Path) -> set[str]:
    out = subprocess.run([str(BIN / "powerpc-eabi-nm"), "--defined-only", str(obj)],
                         capture_output=True, text=True).stdout
    return {ln.split()[2] for ln in out.splitlines() if len(ln.split()) >= 3}


def main(argv: list[str]) -> int:
    if len(argv) < 2:
        print("usage: w_rename_post_alias.py <candidate.o> <retail.o>", file=sys.stderr)
        return 1
    cand, retail = Path(argv[0]), Path(argv[1])
    if not cand.is_file() or not retail.is_file():
        print(f"w_rename_post_alias: missing object ({cand} / {retail})", file=sys.stderr)
        return 1
    a, b = relocations(cand), relocations(retail)
    if len(a) != len(b):
        return 0                      # shapes differ: the body is not the same function yet
    own = defined(cand)
    pairs: dict[str, str] = {}
    for (sa, oa, na), (sb, ob, nb) in zip(a, b):
        if sa != sb or oa != ob or na == nb:
            continue
        if not POOL.match(nb) or na in own or nb in pairs.values():
            continue
        pairs[na] = nb
    if not pairs:
        return 0
    args = [str(BIN / "powerpc-eabi-objcopy")]
    for old, new in sorted(pairs.items()):
        args += ["--redefine-sym", f"{old}={new}"]
    args.append(str(cand))
    snap = mwcomment.snapshot(cand)
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"w_rename_post_alias: {cand.name}: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    # MWCC's `.comment` is indexed by symbol number and mwldeppc reads it: after objcopy
    # rebuilds the symbol table it must be re-derived or extabindex can differ.
    mwcomment.resync(snap, cand)
    print(f"w_rename_post_alias: {cand.name}: {len(pairs)} pool reference(s) retargeted "
          f"({', '.join(f'{o}->{n}' for o, n in list(pairs.items())[:3])})", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
