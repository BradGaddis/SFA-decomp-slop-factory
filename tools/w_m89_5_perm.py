#!/usr/bin/env python3
"""w_m89_5: statement/declaration order search for one REL unit, scored like the installer.

    python3 tools/w_m89_5_perm.py m8:fn_11_4C04 /var/tmp/w_m89_5/s/fn_11_4C04.c
    python3 tools/w_m89_5_perm.py m8:... src.c --runs 0,1 --jobs 4
    python3 tools/w_m89_5_perm.py m8:... src.c --decls

The unit is split into the leading declaration block and the top-level statement runs
inside the function; each run of simple statements (no control keywords, no `#`) is
permuted.  Scoring goes through handlers.lanes.prepare_candidate, so the module's
addressing flags and post chain are applied exactly as at install time.  Best
candidates are written under --work and the winner is printed.

This is the search a human would otherwise do by hand: mwcc's store order and
register colouring follow the *statement* order, so an independent run of statements
that already has the right instructions can be closed by reordering alone.
"""
from __future__ import annotations

import argparse
import itertools
import json
import sys
from concurrent.futures import ProcessPoolExecutor  # noqa: F401
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

CTRL = ("if", "for", "while", "switch", "else", "do", "return", "break", "continue",
        "goto", "case", "default")


def statements(lines, lo, hi):
    """Top-level statement spans in lines[lo..hi] (brace-balanced)."""
    out, i, depth = [], lo, 0
    while i <= hi:
        s = lines[i].strip()
        if not s:
            i += 1
            continue
        start = i
        d = 0
        while i <= hi:
            d += lines[i].count("{") - lines[i].count("}")
            i += 1
            if d <= 0 and lines[i - 1].rstrip().endswith((";", "}")):
                break
        out.append((start, i - 1, "\n".join(lines[start:i])))
    return out


def simple(stmt: str) -> bool:
    t = stmt.strip()
    if t.startswith(CTRL) or "#" in t:
        return False
    return True


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--runs", default="")
    ap.add_argument("--decls", action="store_true")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--max", type=int, default=720)
    ap.add_argument("--work", default="/var/tmp/w_m89_5/perm")
    ap.add_argument("--top", type=int, default=5)
    a = ap.parse_args(argv)
    work = Path(a.work)
    work.mkdir(parents=True, exist_ok=True)
    src = Path(a.src)
    lines = src.read_text().splitlines()

    # function body: from the first line with '{' at column 0-ish after the signature
    start = None
    for i, l in enumerate(lines):
        if not l[:1].isspace() and "(" in l and ";" not in l:
            start = i
            break
    if start is None:
        print("no function")
        return 1
    depth, end = 0, None
    for j in range(start, len(lines)):
        depth += lines[j].count("{") - lines[j].count("}")
        if "{" in lines[j] and depth == 0:
            end = j
            break
    body_lo, body_hi = start + 1, (end or len(lines)) - 1

    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    def sc(text, tag):
        p = work / f"{tag}.c"
        p.write_text(text + "\n")
        out = prepare_candidate(a.unit, str(p), None, None, "")
        if not out.get("built"):
            return -1.0, p
        return round(out["score"].get("pct") or 0.0, 2), p

    base, _ = sc("\n".join(lines), "base")
    print(f"baseline pct {base}")

    variants = []
    if a.decls:
        # leading declaration block
        i = body_lo
        while i <= body_hi and not lines[i].strip():
            i += 1
        decls = []
        while i <= body_hi:
            s = lines[i].strip()
            if s.endswith(";") and not s.startswith(CTRL) and "(" not in s.split("=")[0]:
                decls.append((i, i))
                i += 1
                continue
            if s.endswith(";") and not s.startswith(CTRL):
                decls.append((i, i))
                i += 1
                continue
            break
        if decls:
            dlo, dhi = decls[0][0], decls[-1][0]
            block = lines[dlo:dhi + 1]
            if len(block) <= 7:
                for k, perm in enumerate(itertools.permutations(block)):
                    if k >= a.max:
                        break
                    variants.append(("decl%03d" % k, lines[:dlo] + list(perm) + lines[dhi + 1:]))

    stmts = statements(lines, body_lo, body_hi)
    runs, cur = [], []
    for (lo, hi, txt) in stmts:
        if simple(txt):
            cur.append((lo, hi))
        else:
            if len(cur) > 1:
                runs.append(cur)
            cur = []
    if len(cur) > 1:
        runs.append(cur)
    want = [int(x) for x in a.runs.split(",")] if a.runs else range(len(runs))
    for ri in want:
        if ri >= len(runs):
            continue
        run = runs[ri]
        span_lo, span_hi = run[0][0], run[-1][1]
        chunks = ["\n".join(lines[lo:hi + 1]) for (lo, hi) in run]
        n = len(chunks)
        if n <= 6:
            orders = itertools.permutations(range(n))
        else:
            orders = itertools.chain(
                [tuple(range(n))],
                [tuple(j if j != i else i + 1 for j in range(n)) for i in range(n - 1)])
        for k, order in enumerate(orders):
            if k >= a.max:
                break
            variants.append((f"r{ri}_{k:03d}",
                             lines[:span_lo] + "\n".join(chunks[j] for j in order).splitlines()
                             + lines[span_hi + 1:]))
    print(f"{len(runs)} runs, {len(variants)} variants")

    from concurrent.futures import ThreadPoolExecutor  # noqa: PLC0415

    def job(v):
        tag, ls = v
        return sc("\n".join(ls), tag)[0], tag

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(job, variants, chunksize=2))
    res.sort(key=lambda r: -r[0])
    for pct, tag in res[:a.top]:
        print(f"  {pct:7.2f}  {tag}  {work / (tag + '.c')}")
    if res and res[0][0] > base:
        import shutil  # noqa: PLC0415
        shutil.copy(work / (res[0][1] + ".c"), work / "best.c")
        print(f"best -> {work / 'best.c'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
