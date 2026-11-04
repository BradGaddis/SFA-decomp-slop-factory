#!/usr/bin/env python3
"""Rank a list of units by how close they are to an addend/fold one-word fix.

Builds each recorded source at its recorded recipe (no post chain, so the compiler's
own output is what gets measured), then reports text size delta, differing word count
and how many retail .text relocations carry a non-zero addend.  That last number is
the class signature: `lbl_X+0x34` in the retail stream means the source spelled an
offset instead of declaring a sentinel.

    python3 tools/w_addend_triage.py /tmp/opencode/addend_class.json --out /var/tmp/w_addend/triage.json
"""
from __future__ import annotations

import argparse
import json
import sys
import traceback
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402


def one(row: dict) -> dict:
    unit = row["unit"]
    module, _, stem = unit.rpartition(":")
    src = Path(row["src"])
    res = dict(row)
    res["exists"] = src.is_file()
    if not res["exists"]:
        return res
    try:
        retail = M.unit_paths(module, stem)["retail"]
        out = Path("/var/tmp/w_addend/src") / f"{module}__{stem}.o"
        out.parent.mkdir(parents=True, exist_ok=True)
        ok, log = M.build(src, out, row["compiler"], row["flags"].split())
        if not ok:
            res["built"] = False
            res["error"] = log[-400:]
            return res
        res["built"] = True
        a = M.section_bytes(out).get(".text", b"")
        b = M.section_bytes(retail).get(".text", b"")
        res["cand_text"] = len(a)
        res["retail_text"] = len(b)
        n = min(len(a), len(b)) // 4
        bad = sum(1 for i in range(n) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4])
        res["words"] = n
        res["bad_words"] = bad
        res["pct_raw"] = round(100.0 * (n - bad) / n, 2) if n else 0.0
        rel = M.relocations(retail).get(".text", [])
        addends = []
        for r in rel:
            tail = r.rsplit(" ", 1)[-1] if isinstance(r, str) else ""
            body = r.split()[-1] if isinstance(r, str) else ""
            if "+" in body:
                addends.append(body)
        res["retail_relocs"] = len(rel)
        res["retail_addend_relocs"] = len(addends)
        res["addend_samples"] = addends[:6]
        res["sections_extra"] = sorted(
            k for k, v in M.section_bytes(out).items()
            if k.startswith(".") and v != M.section_bytes(retail).get(k))
    except Exception:
        res["built"] = False
        res["error"] = traceback.format_exc()[-400:]
    return res


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    ap.add_argument("--out", default="/var/tmp/w_addend/triage.json")
    ap.add_argument("--jobs", type=int, default=3)
    args = ap.parse_args(argv)
    rows = json.loads(Path(args.manifest).read_text())
    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        out = list(ex.map(one, rows))
    Path(args.out).write_text(json.dumps(out, indent=1))
    for r in out:
        if not r.get("built"):
            print(f"{r['unit']:<34s} BUILD-FAIL {r.get('pct')}%")
            continue
        print(f"{r['unit']:<34s} {r['cand_text']:>5d}/{r['retail_text']:>5d} "
              f"d={r['cand_text'] - r['retail_text']:+5d} bad={r['bad_words']:>4d}/{r['words']:<4d} "
              f"raw={r['pct_raw']:6.2f}% addends={r['retail_addend_relocs']}/{r['retail_relocs']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
