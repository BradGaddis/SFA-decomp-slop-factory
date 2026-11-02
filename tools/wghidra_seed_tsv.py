#!/usr/bin/env python3
"""Turn config/<ver>/symbols.txt into the TSV that wghidra_seed.java consumes.

Why this exists rather than reading the database: `symbols.txt` is the split's own
authority — every name, every function start, every size, in the section the address
belongs to — and the `map_symbol` table only carries 1,637 of the ~18,600 symbols (it
holds the externally visible ones). A Ghidra import that knows more names decompiles
better, because a named callee stops being `FUN_80012345` in the C and a named global
stops being `DAT_8021cf10` with a guessed type.

    python3 tools/wghidra_seed_tsv.py --out /var/tmp/w_ghidra/seed.tsv

Output: addr<TAB>kind<TAB>name<TAB>size, sorted by address, one row per address.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LINE = re.compile(r"^(\S+)\s*=\s*(\.[\w.]+):(0x[0-9A-Fa-f]+);"
                  r"(?:\s*//\s*type:(\w+))?(?:\s*size:(0x[0-9A-Fa-f]+))?")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--symbols", default=str(ROOT / "config" / "GF7E01" / "symbols.txt"))
    ap.add_argument("--out", required=True)
    a = ap.parse_args(argv)
    src = Path(a.symbols)
    if not src.is_file():
        print(f"seed_tsv: no {src}", file=sys.stderr)
        return 2
    # One row per address. A function name beats an object name beats a local label at the
    # same address, because the function name is the one the decompiler uses in the C.
    rank = {"function": 0, "object": 1, "label": 2, None: 3}
    best: dict[int, tuple[int, str, str, int]] = {}
    total = 0
    for line in src.read_text(errors="replace").splitlines():
        m = LINE.match(line.strip())
        if not m:
            continue
        name, _section, addr, kind, size = m.groups()
        total += 1
        if not name or name.startswith(".."):
            continue
        kind = kind or "object"
        if kind not in rank:
            continue
        a_ = int(addr, 16)
        r = rank[kind]
        s = int(size, 16) if size else 0
        cur = best.get(a_)
        if cur is None or r < cur[0]:
            best[a_] = (r, kind, name, s)
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    rows = sorted(best.items())
    with out.open("w") as fh:
        for addr, (_r, kind, name, size) in rows:
            fh.write(f"{addr}\t{kind}\t{name}\t{size}\n")
    fn = sum(1 for _a, v in rows if v[1] == "function")
    print(f"seed_tsv: {total} lines -> {len(rows)} addresses ({fn} functions) -> {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
