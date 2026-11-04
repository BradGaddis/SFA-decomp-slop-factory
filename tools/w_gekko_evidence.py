#!/usr/bin/env python3
"""Per-unit evidence for the non-C instruction class (w_gekko wave).

For every unit whose retail listing contains an instruction that MWCC cannot be
coaxed into emitting from C, print the exact occurrences (file offset, unit
offset, encoding, mnemonic) so the asm-origin list the operator receives is
actionable, and so the C-reconstructible split can be decided mechanically.

MWCC *does* have inline intrinsics for the cache-control and barrier
instructions -- measured with GC/1.3:

    __dcbz(p,0)  -> dcbz    0,r3        __sync()   -> hwsync
    __dcbi(p,0)  -> (no; lib call)      __isync()  -> isync
    __dcbt(p,0)  -> dcbtct  0,r3        __eieio()  -> eieio
    __dcbf/__dcbst/__icbi also inline.

There is no intrinsic for mfspr/mtspr/mftb/mtmsr/mfmsr/mfsr/mtsr/rfi, and none
for the paired-single arithmetic mnemonics (ps_mul, ps_madd, ps_sum0,
ps_merge00, ps_mr, ...).  Those bodies are asm-origin.

    python3 tools/w_gekko_evidence.py                # classify every unit
    python3 tools/w_gekko_evidence.py --json
    python3 tools/w_gekko_evidence.py --unit main:fn_801BBC70
"""
from __future__ import annotations

import argparse
import importlib.util
import json
import re
import sqlite3
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
ASM = ROOT / "build" / "GF7E01"

_spec = importlib.util.spec_from_file_location(
    "w_gekko_slice", ROOT / "tools" / "w_gekko_slice.py")
_slice = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(_slice)

# Inline-able from C via an MWCC intrinsic (measured).
CACHE_OK = {"dcbz", "dcbt", "dcbtst", "dcbf", "dcbst", "icbi", "sync", "isync",
            "eieio", "lwbrx", "lhbrx", "stwbrx", "sthbrx"}
# No C spelling at all.  `__dcbi` is *not* an intrinsic (measured: it compiles to
# a call to a library symbol named __dcbi, not to the instruction).
NO_C_SPR = {"mfspr", "mtspr", "mftb", "mttb", "mfmsr", "mtmsr", "mfsr", "mtsr",
            "mtsrin", "mfsrin", "rfi", "tlbsync", "tlbie", "tlbiel", "dccci",
            "iccci", "dcbi"}
NO_C_PS = re.compile(
    r"^ps_(mul|madd|msub|nmadd|nmsub|add|sub|sum0|sum1|sel|merge00|merge01|"
    r"merge10|merge11|neg|abs|res|rsqrte|cmpo|cmpu|div|muls0|madds0|muls1|"
    r"madds1|mr|swap|nabs|muls0s|rv|rsqrte|cmpo)$")

LINE_RE = re.compile(r"^\s*/\*\s*([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+"
                     r"([0-9A-Fa-f]{2}(?:\s[0-9A-Fa-f]{2}){3})\s*\*/\s*(\S+)(.*)$")


def classify(mnemonic: str) -> str | None:
    """Return 'ps', 'spr', 'cache' or None for an instruction mnemonic."""
    m = mnemonic.lower()
    if NO_C_PS.match(m):
        return "ps"
    if m in NO_C_SPR:
        return "spr"
    if m in CACHE_OK:
        return "cache"
    return None


def occurrences(path: Path) -> tuple[list[dict], Counter]:
    out: list[dict] = []
    tally: Counter = Counter()
    text = path.read_text(errors="replace")
    for line in text.splitlines():
        m = LINE_RE.match(line)
        if not m:
            continue
        addr, off, enc, mnem, rest = m.groups()
        kind = classify(mnem)
        if kind is None:
            continue
        tally[f"{kind}:{mnem}"] += 1
        out.append({"addr": int(addr, 16), "off": int(off, 16),
                    "enc": enc, "mnemonic": mnem,
                    "operands": rest.strip()[:48], "kind": kind})
    return out, tally


def db_state() -> dict[tuple[str, str], tuple[str, int]]:
    out = {}
    try:
        conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
        for mod, name, status, size in conn.execute(
                "SELECT module, name, status, text_size FROM unit"):
            out[(mod, name)] = (status, size)
        conn.close()
    except sqlite3.Error:
        pass
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--unit", default="")
    ap.add_argument("--open", action="store_true")
    a = ap.parse_args(argv)
    states = db_state()
    queued = _slice.queue_state()

    rows = []
    for mod in _slice.modules():
        for unit, path in _slice.units_in_asm(mod).items():
            occ, tally = occurrences(path)
            if not occ:
                continue
            key = (mod, unit)
            status, size = states.get(key, ("absent", 0))
            kinds = {k.split(":")[0] for k in tally}
            if "ps" in kinds or "spr" in kinds:
                verdict = "asm-origin"
            elif "cache" in kinds:
                verdict = "c-intrinsic"
            else:
                verdict = "c-reconstructible"
            rows.append({
                "unit": f"{mod}:{unit}", "module": mod, "name": unit,
                "status": status, "text_size": size,
                "queued": queued.get(f"{mod}:{unit}"),
                "installed": key in states and states[key][0] == "matched",
                "verdict": verdict,
                "counts": dict(tally), "n": len(occ),
                "evidence": occ,
            })
    rows.sort(key=lambda r: (r["verdict"], -r["n"]))
    if a.unit:
        mod, _, name = a.unit.rpartition(":")
        rows = [r for r in rows if r["module"] == (mod or "main") and r["name"] == name]
    if a.open:
        rows = [r for r in rows if not r["installed"] and not r["queued"]]
    if a.json:
        print(json.dumps(rows, indent=1))
        return 0
    for verdict in ("c-intrinsic", "c-reconstructible", "asm-origin"):
        sel = [r for r in rows if r["verdict"] == verdict]
        op = [r for r in sel if not r["installed"] and not r["queued"]]
        print(f"{verdict}: {len(sel)} units"
              f"  (open {len(op)}, bytes {sum(r['text_size'] for r in op)})")
        for r in op:
            print(f"  {r['unit']:<32} {r['status']:<10} {r['text_size']:>6}"
                  f"  n={r['n']:<4} {r['counts']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
