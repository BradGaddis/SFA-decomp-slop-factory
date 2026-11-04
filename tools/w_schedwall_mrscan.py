#!/usr/bin/env python3
"""Find every retail object that emits `li rN,0` followed by `mr rM,rN`.

The `constant-propagation` wall is a fold in the opposite direction from the usual one:
retail keeps a register copy of a known-zero variable (`li r28,0 ; mr r30,r28`) where the
candidate re-materialises the constant (`li r30,0`).  Before guessing at source spellings,
count how often retail does this at all and look at the sources that already match while
containing the pattern - the C that produces it is then evidence, not a hypothesis.

    python3 tools/w_schedwall_mrscan.py --jobs 3 --out /var/tmp/w_schedwall/mrscan.json
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

BUILD = ROOT / "build" / "GF7E01"

_LI = re.compile(r"^li (r\d+), (-?\d+)$")
_MR = re.compile(r"^mr (r\d+), (r\d+)$")


def objs() -> list[tuple[str, Path]]:
    out = []
    for p in sorted(BUILD.glob("obj/*.o")):
        out.append(("main", p))
    for mod in sorted(d for d in BUILD.iterdir() if d.is_dir() and d.name != "obj"):
        for p in sorted((mod / "obj").glob("*.o")):
            out.append((mod.name, p))
    return out


def scan(item: tuple[str, Path], window: int = 4) -> list[dict]:
    module, path = item
    try:
        text = M.section_bytes(path).get(".text", b"")
    except Exception:
        return []
    ins = insn_list(text)
    hits = []
    for i, s in enumerate(ins):
        m = _LI.match(s)
        if not m or m.group(2) != "0":
            continue
        src = m.group(1)
        for j in range(i + 1, min(len(ins), i + 1 + window)):
            mm = _MR.match(ins[j])
            if mm and mm.group(2) == src:
                hits.append({"unit": path.stem, "module": module, "at": i * 4,
                             "gap": j - i, "dst": mm.group(1),
                             "li": ins[i], "mr": ins[j]})
                break
    return hits


_CS = None


def insn_list(code: bytes) -> list[str]:
    global _CS
    if _CS is None:
        from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs

        _CS = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
        _CS.detail = False
        _CS.skipdata = True
    return [f"{i.mnemonic} {i.op_str}".strip() for i in _CS.disasm(code, 0)]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--out", default="")
    ap.add_argument("--window", type=int, default=4)
    a = ap.parse_args(argv)
    items = objs()
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        results = list(ex.map(lambda it: scan(it, a.window), items))
    rows = [h for r in results for h in r]
    rows.sort(key=lambda r: (r["module"], r["unit"]))
    print(f"{len(rows)} li/mr pairs in {len({r['unit'] for r in rows})} units of {len(items)} objects")
    for r in rows[:60]:
        print(f"  {r['module']}:{r['unit']:<28} 0x{r['at']:04X} gap {r['gap']}  {r['li']} ; {r['mr']}")
    if a.out:
        Path(a.out).write_text(json.dumps(rows, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
