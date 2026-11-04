#!/usr/bin/env python3
"""Classify the "no C compiler emits this" instruction class for the w_gekko wave.

Scans build/GF7E01/<module>/asm/*.s for PowerPC instructions that MWCC never
emits from C, plus paired-single mnemonics, and reports each hit unit with:
  - its DB status (asm / needs-body / matched)
  - whether the install queue already holds it
  - a per-instruction tally so a unit can be judged C-reconstructible vs
    asm-origin without opening the file.

    python3 tools/w_gekko_slice.py --json          # full classification
    python3 tools/w_gekko_slice.py                 # summary
    python3 tools/w_gekko_slice.py --unit m8:fn_11_3A530
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
QUEUE = ROOT / "build" / "scratch" / "queue"
ASM = ROOT / "build" / "GF7E01"

# Paired-single: only ever written by hand or by a compiler with a PS vector
# extension.  MWCC for Gekko does emit these for `f32x2`-style code via
# <dolphin/mtx/vec.h> intrinsics, so they are *evidence*, not proof.
PS_RE = re.compile(r"^\s*(ps_[a-z0-9]+|psq_[a-z0-9]+)\b")
# A `psq_l`/`psq_st` pair is what MWCC itself emits for a callee-saved float
# register: measured with GC/1.3, saving f30/f31 in a float-heavy function gives
#     stfd f31,0x30(r1) ; psq_st f31,0x28(r1),0,0
# (the second word of the 8-byte fpr slot).  A *two-float struct copy* does NOT
# produce psq_l/psq_st -- measured, it is lwz/lwz/stw/stw.  So `psq_l`/`psq_st`
# alone is evidence of nothing but "this function saves float registers".
# Only real paired-single *arithmetic* (ps_mul, ps_madd, ps_sum0, ps_merge00,
# ps_sub, ps_add ...) has no C spelling; that is counted separately.
PS_ARITH_RE = re.compile(r"^\s*ps_(mul|madd|msub|nmadd|nmsub|add|sub|sum0|sum1|sel|merge00|merge01|merge10|merge11|neg|abs|res|rsqrte|cmpo|cmpu|div|muls0|madds0|muls1|madds1)\b")
# SPR / cache / privileged: the SDK C code spells these as intrinsics
# (__mfspr, __dcbz ...) or in asm-only SDK files.
SPR_RE = re.compile(r"^\s*(mtspr|mfspr|mftb|mttb|mtmsr|mfsr|mtsr|rfi|dccci|iccci)\b")
CACHE_RE = re.compile(r"^\s*(dcbi|dcbz|dcbf|dcbst|dcbt|dcbtst|icbi)\b")


def units_in_asm(module: str) -> dict[str, Path]:
    d = ASM / module / "asm"
    if module == "main":
        d = ASM / "asm"
    if not d.is_dir():
        return {}
    return {p.stem: p for p in d.glob("*.s")}


def modules() -> list[str]:
    out = []
    for p in sorted(ASM.iterdir()):
        if p.is_dir() and (p / "asm").is_dir():
            out.append("main" if p.name == "GF7E01" else p.name)
    # main lives directly under build/GF7E01/asm
    if (ASM / "asm").is_dir() and "main" not in out:
        out.append("main")
    return out


def db_state() -> dict[tuple[str, str], tuple[str, int]]:
    out: dict[tuple[str, str], tuple[str, int]] = {}
    try:
        conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
        for mod, name, status, size in conn.execute(
                "SELECT module, name, status, text_size FROM unit"):
            out[(mod, name)] = (status, size)
        conn.close()
    except sqlite3.Error:
        pass
    return out


def queue_state() -> dict[str, str]:
    seen: dict[str, str] = {}
    for path in sorted(QUEUE.glob("pending/*.json")):
        try:
            entries = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        for e in entries:
            unit = e.get("unit", "")
            module, _, name = unit.rpartition(":")
            if not name:
                module, name = e.get("module", "main"), unit
            seen[f"{module or 'main'}:{name}"] = path.stem
    return seen


def scan(path: Path) -> Counter:
    hits: Counter = Counter()
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return hits
    for line in text.splitlines():
        # dtk listings prefix every instruction with a `/* addr words */` comment.
        body = line.split("*/", 1)[1] if "*/" in line else line
        body = body.split("/*", 1)[0]
        if not body.strip() or body.lstrip().startswith((".", "#", "*")):
            continue
        m = PS_ARITH_RE.match(body)
        if m:
            hits["ps_" + m.group(1)] += 1
            continue
        m = PS_RE.match(body)
        if m:
            hits[m.group(1)] += 1
            continue
        m = SPR_RE.match(body)
        if m:
            hits[m.group(1)] += 1
            continue
        m = CACHE_RE.match(body)
        if m:
            hits[m.group(1)] += 1
    return hits


def build() -> list[dict]:
    states = db_state()
    queued = queue_state()
    matched = {k for k, v in states.items() if v[0] == "matched"}
    rows: list[dict] = []
    for mod in modules():
        for unit, path in units_in_asm(mod).items():
            hits = scan(path)
            if not hits:
                continue
            key = (mod, unit)
            status, size = states.get(key, ("unknown", 0))
            rows.append({
                "unit": f"{mod}:{unit}",
                "module": mod,
                "name": unit,
                "status": status,
                "text_size": size,
                "queued": queued.get(f"{mod}:{unit}"),
                "installed": key in matched,
                "hits": dict(hits),
                "ps": sum(v for k, v in hits.items() if k.startswith("ps_")),
                "psmem": sum(v for k, v in hits.items() if k.startswith("psq_")),
                "asm_only": sum(v for k, v in hits.items() if not k.startswith("ps")),
                "bytes": path.stat().st_size,
            })
    rows.sort(key=lambda r: (r["installed"], r["status"] != "asm", -r["text_size"]))
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--unit", default="")
    ap.add_argument("--open", action="store_true", help="only not-installed, not-queued")
    a = ap.parse_args(argv)
    rows = build()
    if a.unit:
        mod, _, name = a.unit.rpartition(":")
        rows = [r for r in rows if r["module"] == (mod or "main") and r["name"] == name]
    if a.open:
        rows = [r for r in rows if not r["installed"] and not r["queued"]]
    if a.json:
        print(json.dumps(rows, indent=1))
        return 0
    open_rows = [r for r in rows if not r["installed"] and not r["queued"]]
    pure = [r for r in open_rows if r["ps"] == 0 and r["asm_only"] == 0]
    susp = [r for r in open_rows if r["ps"] or r["asm_only"]]
    print(f"units with non-C instructions: {len(rows)}")
    print(f"  installed: {sum(1 for r in rows if r['installed'])}")
    print(f"  queued:    {sum(1 for r in rows if r['queued'] and not r['installed'])}")
    print(f"  open:      {len(open_rows)}  bytes={sum(r['text_size'] for r in open_rows)}")
    print(f"    pure psq_l/psq_st only (ordinary C): {len(pure)}"
          f"  bytes={sum(r['text_size'] for r in pure)}")
    print(f"    real ps arithmetic or SPR/cache:     {len(susp)}"
          f"  bytes={sum(r['text_size'] for r in susp)}")
    by_mod: Counter = Counter(r["module"] for r in susp)
    print("  suspicious by module: " + " ".join(f"{m}={n}" for m, n in by_mod.most_common()))
    print("  suspicious units:")
    for r in sorted(susp, key=lambda r: r["unit"]):
        print(f"    {r['unit']:<28} {r['status']:<10} {r['text_size']:>6}"
              f"  ps={r['ps']:<3} spr={r['asm_only']:<3} {r['hits']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
