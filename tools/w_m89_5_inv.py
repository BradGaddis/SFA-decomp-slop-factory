#!/usr/bin/env python3
"""w_m89_5: swap `if` arms (and negate the test) for every `if/else` in a candidate.

Retail and candidate frequently hold the *same* two arms and differ only in which
one mwcc made the fall-through, which shows up as `bne` where the candidate has
`beq`.  The two sources are the same function:

    if (c) { A } else { B }      ==      if (!c) { B } else { A }

and mwcc lays the *first* arm out as the fall-through, so swapping the arms is the
source-level way to move the branch.  Same trick as `a ? b : c` -> `a == 0 ? c : b`.

    python3 tools/w_m89_5_inv.py --units units.json --jobs 4
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

WORK = Path("/var/tmp/w_m89_5/inv")
SAVE = Path("/var/tmp/w_m89_5/s")

NEG = {"==": "!=", "!=": "==", ">": "<=", "<": ">=", ">=": "<", "<=": ">"}


def negate(cond: str) -> str:
    c = cond.strip()
    m = re.match(r"^(.*?)\s*(==|!=|>=|<=|>|<)\s*(.*)$", c)
    if m and m.group(1).strip() and m.group(3).strip():
        return f"{m.group(1)} {NEG[m.group(2)]} {m.group(3)}"
    if c.startswith("!"):
        return c[1:].strip()
    return f"!({c})"


def blocks(text: str):
    """Yield (if_kw_pos, cond, then_body, else_body, end) for `if (...) A else B`."""
    for m in re.finditer(r"\bif\s*\(", text):
        i = m.end() - 1
        depth = 0
        j = i
        while j < len(text):
            ch = text[j]
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        cond = text[i + 1:j]
        k = j + 1
        while k < len(text) and text[k] in " \t":
            k += 1
        if k < len(text) and text[k] == "{":
            d = 0
            e = k
            while e < len(text):
                if text[e] == "{":
                    d += 1
                elif text[e] == "}":
                    d -= 1
                    if d == 0:
                        break
                e += 1
            then_body = text[k:e + 1]
            end_then = e + 1
        else:
            e = text.find(";", k)
            if e < 0:
                continue
            then_body = text[k:e + 1]
            end_then = e + 1
        rest = text[end_then:]
        m2 = re.match(r"\s*else\s*", rest)
        if not m2:
            continue
        k2 = end_then + m2.end()
        if text[k2] == "{":
            d = 0
            e2 = k2
            while e2 < len(text):
                if text[e2] == "{":
                    d += 1
                elif text[e2] == "}":
                    d -= 1
                    if d == 0:
                        break
                e2 += 1
            else_body = text[k2:e2 + 1]
            end_else = e2 + 1
        else:
            e2 = text.find(";", k2)
            if e2 < 0:
                continue
            else_body = text[k2:e2 + 1]
            end_else = e2 + 1
        yield (m.start(), m.end() - 1 - len(cond), cond, then_body, else_body,
               end_then, end_else)


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args(argv)
    WORK.mkdir(parents=True, exist_ok=True)
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    from concurrent.futures import ThreadPoolExecutor  # noqa: PLC0415

    jobs = []
    for e in json.loads(Path(a.units).read_text()):
        src = Path(e["src"])
        if not src.exists():
            continue
        text = src.read_text()
        base = e["unit"].replace(":", "__")
        for k, (pos, cpos, cond, tb, eb, et, ee) in enumerate(blocks(text)):
            new = (text[:cpos] + "(" + negate(cond) + ") " + eb + " else " + tb
                   + text[ee:])
            out = WORK / f"{base}__i{k}.c"
            out.write_text(new)
            jobs.append((e["unit"], str(src), str(out), k))
    print(f"{len(jobs)} if-swap variants")

    def run(j):
        unit, src, cand, k = j
        b = prepare_candidate(unit, src, None, None, "")
        c = prepare_candidate(unit, cand, None, None, "")
        bp = (b.get("score") or {}).get("pct") or 0.0 if b.get("built") else 0.0
        cp = (c.get("score") or {}).get("pct") or 0.0 if c.get("built") else 0.0
        return unit, k, bp, cp, cand

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(run, jobs))
    best = {}
    for unit, k, bp, cp, cand in res:
        if cp > bp:
            print(f"{unit:22s} i{k} {bp:6.2f} -> {cp:6.2f}")
        if cp > best.get(unit, (0.0, None))[0]:
            best[unit] = (cp, cand)
    for unit, (pct, cand) in best.items():
        if pct >= 100.0:
            name = unit.split(":")[1]
            (SAVE / f"{name}.c").write_text(Path(cand).read_text())
            print(f"EXACT {unit} -> {SAVE / (name + '.c')}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
