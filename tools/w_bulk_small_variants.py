#!/usr/bin/env python3
"""w_bulk_small_variants: measure every spelling in a directory against ONE unit.

This is the construct-probing loop: a cluster is closed by finding the spelling that changes
the residual shape, so the unit of work is "N spellings of the same function, ranked". Each
variant is measured under the unit's registered recipe and, with `--ladder`, under the small
recipe ladder this image uses; the best cell per variant is what is reported.

    python3 tools/w_bulk_small_variants.py --unit mbg0:fn_19_7E60 --dir scratch/work/w_bulk_small/mbg

Rows go to `w_bulk_small` with `src_key` = the variant file name, so a later pass can see
which spelling was tried without recompiling it.
"""
from __future__ import annotations

import argparse
import os
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

WORK = ROOT / "scratch" / "work" / "w_bulk_small"

LADDER = [
    ("GC/2.6", "-O4,p"), ("GC/1.3", "-O4,p"), ("GC/1.2.5n", "-O4,p"),
    ("GC/1.3.2", "-O4,p"), ("GC/1.3", "-O3,p"), ("GC/1.3", "-O2,p"),
]


def _permutations(src: Path, out: Path, cap: int) -> list[Path]:
    """Every ordering of the leading simple declaration block.

    The residual "MWCC puts every temp one register lower than retail" is a *direction*
    difference (retail assigns r30,r29,r28,r27 downward, MWCC r27,r28,r29,r30 upward), which is
    exactly what the declaration order changes: MWCC walks the declarations when it hands out
    callee-saved registers. So the whole permutation group is the construct, not one guess.
    """
    import itertools
    import re
    text = src.read_text()
    pat = re.compile(r"^((?:[ \t]*(?:unsigned |signed )?[A-Za-z_][A-Za-z0-9_]*[ \t*]+"
                     r"[A-Za-z_][A-Za-z0-9_]*(?:\[[^\]]*\])?[ \t]*;[ \t]*\n)+)", re.M)
    m = pat.search(text)
    if not m:
        return []
    block = m.group(1)
    lines = [ln for ln in block.splitlines(keepends=True) if ln.strip()]
    if len(lines) < 2 or len(lines) > 8:
        return []
    out.mkdir(parents=True, exist_ok=True)
    made = []
    for i, perm in enumerate(itertools.permutations(lines)):
        if i >= cap:
            break
        body = text[: m.start(1)] + "".join(perm) + text[m.end(1):]
        p = out / f"{src.stem}-p{i:03d}{src.suffix}"
        p.write_text(body)
        made.append(p)
    return made


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--dir", required=True)
    ap.add_argument("--ladder", action="store_true")
    ap.add_argument("--permute-decls", action="store_true",
                    help="also measure every permutation of the leading declaration block")
    ap.add_argument("--perm-cap", type=int, default=120)
    ap.add_argument("--jobs", type=int, default=6)
    a = ap.parse_args()
    d = Path(a.dir)
    files = sorted(d.glob("*.c")) + sorted(d.glob("*.cp"))
    if a.permute_decls and files:
        files = files + _permutations(files[0], d / "perm", a.perm_cap)
    if not files:
        print(f"no variants in {d}")
        return 1
    import w_bulk_small as B
    import match as M
    import w_small2_registry as R
    from unit_sections import parse_flags
    comp0, flags0 = R.home(a.unit)
    recipes = [(comp0, list(flags0))]
    if a.ladder:
        recipes += [(c, parse_flags(f)) for c, f in LADDER]
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.makedirs(os.environ["MWCC_TMP"], exist_ok=True)
    jobs = [(str(f), c, fl) for f in files for c, fl in recipes]
    from concurrent.futures import ProcessPoolExecutor
    t0 = time.time()
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        rows = list(pool.map(_one, [(a.unit, j) for j in jobs], chunksize=1))
    best: dict[str, dict] = {}
    for r in rows:
        k = Path(r["src_file"]).name
        if k not in best or (r.get("text_pct") or 0) > (best[k].get("text_pct") or 0):
            best[k] = r
    for k, r in sorted(best.items(), key=lambda kv: -(kv[1].get("text_pct") or 0)):
        tag = "INSTALL" if r.get("installable") else "       "
        print(f"{tag} {k:<28} {r.get('text_pct') or 0:>6.2f}%  "
              f"{r.get('cand_words')}/{r.get('retail_words')}  {r.get('compiler')} "
              f"{' '.join(r.get('flags') or [])}  {r.get('sig')}")
        if r.get("error"):
            print(f"          {r['error'][-300:].replace(chr(10), ' ')}")
        elif r.get("sig") != "PASS" and r.get("first_diff"):
            print(f"          {r['first_diff'][:150]}")
    print(f"\n{sum(1 for r in best.values() if r.get('installable'))} installable "
          f"of {len(best)} variant(s) in {time.time() - t0:.0f}s")
    return 0


def _one(args) -> dict:
    unit, job = args
    src_file, comp, flags = job
    import w_bulk_small as B
    r = B.measure(unit, src_file, comp, flags, obj_tag=Path(src_file).stem[:24])
    r["src_file"] = src_file
    B._store([r], Path(src_file).name, unit.rpartition(":")[0], 0)
    return r


if __name__ == "__main__":
    raise SystemExit(main())
