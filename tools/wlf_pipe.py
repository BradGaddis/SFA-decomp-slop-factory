#!/usr/bin/env python3
"""One pass for a candidate directory: score, extern-fix, re-score, verify, manifest.

The loop this replaces was five hand-run commands per seam (score the candidates,
pick each unit's best recipe, rebuild that object, rewrite the TU's data as externs,
re-score, then re-verify), and every rerun repeated the parts that had not changed.
This runs the whole pass and writes the installable set as a manifest plus the
residual classes, so the next seam is one command.

    python3 tools/wlf_pipe.py --dir /var/tmp/w_lenfirst/carved2
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import wlf_score as W  # noqa: E402
import wlf_extern as E  # noqa: E402


def best_recipes(db: Path, like: str) -> list[tuple[str, str, str, str]]:
    c = sqlite3.connect(db)
    return c.execute(
        "select unit, src, compiler, fs from wlf_score where built=1 "
        "and same=retail_words and words=retail_words and src like ? "
        "group by unit order by unit", (like,)).fetchall()


def extern_pass(db: Path, like: str, staged: Path, objdir: Path, fixed: Path) -> int:
    fixed.mkdir(parents=True, exist_ok=True)
    objdir.mkdir(parents=True, exist_ok=True)
    n = 0
    for unit, src, comp, fs in best_recipes(db, like):
        obj = objdir / f"{unit}.o"
        ok, _ = M.build(Path(src), obj, comp, W.FS_DEFAULT[fs])
        if not ok:
            continue
        E.main(["--src", src, "--unit", unit, "--obj", str(obj),
                "--out", str(fixed / f"{unit}{Path(src).suffix}")])
        n += 1
    return n


def installable(db: Path, like: str) -> list[dict]:
    c = sqlite3.connect(db)
    rows = c.execute(
        "select unit, src, compiler, fs from wlf_final where ok=1 and src like ? "
        "group by unit", (like,)).fetchall()
    return [{"unit": u, "src": s, "compiler": c_, "flags": W.FS_DEFAULT[f]}
            for u, s, c_, f in rows]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", required=True)
    ap.add_argument("--db", default=str(W.DB))
    ap.add_argument("--retail", default="/var/tmp/w_lenfirst/retail")
    ap.add_argument("--units", default="/var/tmp/w_lenfirst/slice.psv")
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--manifest", default="/var/tmp/w_lenfirst/manifest.json")
    ap.add_argument("--skip-extern", action="store_true")
    ap.add_argument("--obj", default="")
    args = ap.parse_args(argv)

    db = Path(args.db)
    tagged = str(Path(args.dir)) + "/%"
    if not args.obj:
        args.obj = f"/var/tmp/w_lenfirst/obj/{Path(args.dir).name}"

    def score(d):
        W.main(["score", "--dir", d, "--db", str(db), "--units", args.units,
                "--retail", args.retail, "--jobs", str(args.jobs),
                "--obj", args.obj])

    score(args.dir)
    W.main(["final", "--db", str(db), "--retail", args.retail,
            "--src-like", tagged])
    got = installable(db, tagged)

    if not args.skip_extern:
        fixed = Path(args.dir).with_name(Path(args.dir).name + "_fixed")
        n = extern_pass(db, tagged, Path(args.dir), Path(args.obj), fixed)
        print(f"extern pass rewrote {n} sources into {fixed}")
        score(str(fixed))
        W.main(["final", "--db", str(db), "--retail", args.retail,
                "--src-like", str(fixed) + "/%"])
        got += installable(db, str(fixed) + "/%")

    seen, merged = set(), []
    for e in sorted(got, key=lambda e: e["unit"]):
        if e["unit"] in seen:
            continue
        seen.add(e["unit"])
        merged.append(e)
    Path(args.manifest).write_text(json.dumps(merged, indent=1) + "\n")
    print(f"\n{len(merged)} units installable -> {args.manifest}")
    for e in merged:
        print(f"  {e['unit']:28s} {e['compiler']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
