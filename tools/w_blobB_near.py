#!/usr/bin/env python3
"""w_blobB_near.py - nearest already-matched m4 unit, with the lwfree blob elided.

The family's host code is drawn from a small set of idioms (vtable store, inline
base destructor chain, refcounted Pair release, allocator list splice, ...).  A
matched unit with the same idiom already shows the exact C spelling that survives
MWCC, so the cheapest path into a new unit is to find its nearest matched
neighbour and adapt that source instead of writing from nothing.

The inlined lwfree body is ~100 instructions in every member, and it dwarfs the
host in small units: without removing it every pair measures 90 % similar.  Both
sides are therefore cut down to their host code (everything outside every free
body found by w_blobB_shape's fingerprint) before comparing.

    python3 tools/w_blobB_near.py fn_8_1E710 ...
    python3 tools/w_blobB_near.py --all
    python3 tools/w_blobB_near.py --all --top 3 --json /var/tmp/w_blobB/near.json
"""
from __future__ import annotations

import difflib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from w_blobB_shape import blob_range  # noqa: E402

ASM = ROOT / "build/GF7E01/m4/asm"
SRC = ROOT / "src/GF7E01/m4"
DEFAULT_LIST = Path("/tmp/opencode/m4_half_b.json")

INSN = re.compile(r"/\* ([0-9A-F]{8}) ([0-9A-F]{8})  ([0-9A-F ]+) \*/\t(.*)")
MASK_SYM = re.compile(r"lbl_8_\w+|fn_[0-9A-Fa-f_]+|__files|abort|_savegpr_\d+|"
                      r"_restgpr_\d+|\.L_[0-9A-F]{8}|R_PPC_\w+|@[hl]a?\b")


def raw(path: Path) -> list[str]:
    return [m.group(4).strip() for m in INSN.finditer(path.read_text())]


def host(path: Path) -> list[str]:
    """Instructions with every inline-free body collapsed to one marker."""
    ins = raw(path)
    out: list[str] = []
    i = 0
    rng = blob_range(ins)
    while i < len(ins):
        r = blob_range(ins[i:]) if ins[i].startswith(("subi", "cmpwi", "cmplwi")) else None
        if r is not None:
            out.append("<<FREE>>")
            i += r[1]
            continue
        out.append(ins[i])
        i += 1
    return out


def norm(s: str) -> str:
    s = MASK_SYM.sub("S", s)
    s = re.sub(r"0x[0-9A-Fa-f]+", "N", s)
    s = re.sub(r"-?\b[0-9]+\b", "N", s)
    return re.sub(r"\br\d+\b", "R", s)


def stream(path: Path) -> list[str]:
    return [norm(s) for s in host(path)]


def main(argv: list[str]) -> int:
    top = 3
    if "--top" in argv:
        top = int(argv[argv.index("--top") + 1])
    targets = [a for a in argv if not a.startswith("--")
               and not a.isdigit()]
    if "--all" in argv or not targets:
        targets = json.loads(DEFAULT_LIST.read_text())
    pool = {}
    for p in sorted(ASM.glob("*.s")):
        if not (SRC / f"{p.stem}.cp").exists() and not (SRC / f"{p.stem}.c").exists():
            continue
        pool[p.stem] = stream(p)
    print(f"pool {len(pool)} matched units", file=sys.stderr)
    rows = []
    for unit in targets:
        t = stream(ASM / f"{unit}.s")
        scored = []
        for name, s in pool.items():
            if name == unit:
                continue
            sm = difflib.SequenceMatcher(a=t, b=s, autojunk=False)
            scored.append((sm.ratio(), name, sm))
        scored.sort(key=lambda x: -x[0])
        print(f"{unit} ({len(t)} host words)")
        for ratio, name, sm in scored[:top]:
            ops = [o for o in sm.get_opcodes() if o[0] != "equal"]
            diffw = sum(max(o[2] - o[1], o[4] - o[3]) for o in ops)
            print(f"   {ratio*100:5.1f}%  {name:14s} edits={len(ops):3d} "
                  f"words={diffw:4d} src={'cp' if (SRC / (name + '.cp')).exists() else 'c'}")
            rows.append({"unit": unit, "near": name, "ratio": round(ratio, 4),
                         "edits": len(ops), "words": diffw})
    if "--json" in argv:
        Path(argv[argv.index("--json") + 1]).write_text(json.dumps(rows, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
