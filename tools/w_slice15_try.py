#!/usr/bin/env python3
"""Variant sweep for one slice unit: apply labelled edits to one base source, compile, rank.

The finishing loop for a wave is "change one spelling, re-measure, look at the first differing
word". Doing that by hand is three shell commands per variant; this is one, and it returns the
best body so the next variant can build on it.

    python3 tools/w_slice15_try.py --unit main:fn_X --source /var/tmp/w_slice15/src/fn_X.c \
        --spec /var/tmp/w_slice15/spec.json --compiler GC/1.3 \
        --flags=-O4,p,-sdata,0,-sdata2,0 --jobs 3 --out /var/tmp/w_slice15/src/fn_X.best.c

Spec is a JSON list of variants, each
    {"label": "...", "edits": [["old text", "new text"], ...]}
or {"label": "...", "text": "<full source>"}.  Prints one JSON row per variant (pct, first_diff,
both instructions at the first difference) sorted best first, and a summary line. Exit 0 when
some variant is fully equal (all sections, relocations, symbols).
"""
from __future__ import annotations

import argparse
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

WORK = Path("/var/tmp/w_slice15/try")


def apply(base: str, var: dict) -> str | None:
    if "text" in var:
        return var["text"]
    text = base
    for old, new in var.get("edits", []):
        if old not in text:
            return None
        text = text.replace(old, new)
    return text


def run_one(unit: str, module: str, text: str, index: int, compiler: str,
            flags: list[str], retail: Path) -> dict:
    WORK.mkdir(parents=True, exist_ok=True)
    stem = unit.replace(":", "__")[:40]
    src = WORK / f"{stem}_{index:04d}.c"
    src.write_text(text)
    obj = WORK / f"{stem}_{index:04d}.o"
    ok, log, used = M.build_like_install(src, obj, compiler, flags, retail)
    if not ok:
        return {"index": index, "pct": 0.0, "build": False, "log": log[-400:]}
    for tool in ("jumptable_sym.py", "pool_sym.py"):
        t = ROOT / "tools" / tool
        if t.is_file():
            M.run([sys.executable, str(t), str(obj), str(retail)])
    r = M.score(module, unit, obj, retail=retail)
    row = {"index": index, "pct": r["pct"], "ok": r["ok"], "build": True,
           "reloc_equal": r.get("reloc_equal"), "sections": r.get("sections"),
           "flags": used, "src": str(src)}
    if not r["ok"]:
        d = D.diff(obj, retail, 2)
        row["size_match"] = d["size_match"]
        row["diff"] = d["first_differences"]
        row["reloc_deltas"] = d["relocation_deltas"][:2]
    return row


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source")
    ap.add_argument("--spec", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", nargs="*", default=["-O4,p", "-sdata", "0", "-sdata2", "0"])
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--out", default="")
    ap.add_argument("--quiet", action="store_true")
    # mwcc flags start with '-' and argparse would read them as options; collect the tokens
    # argparse did not recognise and treat them as flags (decl_permute does the same).
    a, unknown = ap.parse_known_args(argv)
    if unknown:
        a.flags = list(a.flags or []) + unknown

    module, _, unit = a.unit.rpartition(":")
    if not unit:
        module, unit = "main", a.unit
    retail = M.unit_paths(module, unit)["retail"]
    base = Path(a.source).read_text() if a.source else ""
    spec = json.loads(Path(a.spec).read_text())
    variants = []
    for var in spec:
        text = apply(base, var)
        if text is None:
            print(f"  SKIP {var.get('label')} (edit did not apply)", file=sys.stderr)
            continue
        variants.append((var.get("label", str(len(variants))), text))
    if not variants:
        print("no applicable variant", file=sys.stderr)
        return 1
    rows = []
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = [ex.submit(run_one, unit, module, t, i, a.compiler, list(a.flags), retail)
                for i, (_l, t) in enumerate(variants)]
        for f in futs:
            rows.append(f.result())
    for row, (label, _t) in zip(rows, variants):
        row["label"] = label
    rows.sort(key=lambda r: (-r["pct"], r["index"]))
    for r in rows:
        if a.quiet:
            print(f"{r['pct']:7.2f} {r.get('label','')} {r.get('src','')}")
        else:
            print(json.dumps(r))
    best = rows[0]
    if a.out:
        Path(a.out).write_text(variants[best["index"]][1])
    print(f"BEST {best['pct']:.2f} {best.get('label','')} -> {a.out or best.get('src','')}",
          file=sys.stderr)
    return 0 if best.get("ok") else 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
