#!/usr/bin/env python3
"""w_m89_5: invert every ternary in a candidate and score the variants.

`a ? b : c` emits `beq` to the *first* arm's fallthrough; retail frequently has the
opposite arm order (`bne` + `li` first), which is the same function written as
`a == 0 ? c : b`.  mwcc's arm layout follows the *source* operand order, not the
branch sense, so inverting the test is a source-level lever for a whole class of
"one branch is inverted" residuals.

    python3 tools/w_m89_5_tern.py --units units.json --jobs 4

units.json: [{"unit": "...", "src": "..."}]  Variants land in /var/tmp/w_m89_5/tern/.
Prints every variant that beats its input, and copies any 100% body to
/var/tmp/w_m89_5/s/<unit>.c.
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

WORK = Path("/var/tmp/w_m89_5/tern")
SAVE = Path("/var/tmp/w_m89_5/s")

INV = {"==": "!=", "!=": "==", ">": "<=", "<": ">=", ">=": "<", "<=": ">"}


def ternaries(text: str) -> list[tuple[int, int]]:
    """Span of each top-level `?`-expression: (qmark, colon)."""
    out = []
    for m in re.finditer(r"\?", text):
        i = m.start() - 1
        depth = 0
        while i >= 0:
            ch = text[i]
            if ch in ")]":
                depth += 1
            elif ch in "([":
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and ch in ";{}":
                break
            i -= 1
        start = i + 1
        # find matching colon at depth 0
        j = m.end()
        depth = 0
        colon = None
        while j < len(text):
            ch = text[j]
            if ch in "([":
                depth += 1
            elif ch in ")]":
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and ch == "?":
                depth += 1
            elif depth == 0 and ch == ":":
                if depth:
                    depth -= 1
                else:
                    colon = j
            elif depth == 0 and ch in ";,":
                break
            j += 1
        if colon:
            out.append((start, m.start(), colon))
    return out


def invert_cond(cond: str) -> str:
    c = cond.strip()
    for a, b in INV.items():
        pass
    m = re.match(r"^(.*?)\s*(==|!=|>=|<=|>|<)\s*(.*)$", c)
    if m and m.group(1) and m.group(3):
        op = m.group(2)
        return f"{m.group(1)} {INV[op]} {m.group(3)}"
    return f"!= ({c})"


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--min", type=float, default=0.0)
    a = ap.parse_args(argv)
    WORK.mkdir(parents=True, exist_ok=True)
    SAVE.mkdir(parents=True, exist_ok=True)
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    from concurrent.futures import ThreadPoolExecutor  # noqa: PLC0415

    entries = json.loads(Path(a.units).read_text())
    jobs = []
    for e in entries:
        src = Path(e["src"])
        if not src.exists():
            continue
        text = src.read_text()
        spans = ternaries(text)
        base = f"{e['unit'].replace(':', '__')}__"
        for k, (start, q, colon) in enumerate(spans):
            cond = text[start:q]
            lhs = text[q + 1:colon]
            rhs = text[colon + 1:]
            # find the end of the expression
            depth, end = 0, 0
            for i, ch in enumerate(rhs):
                if ch in "([":
                    depth += 1
                elif ch in ")]":
                    if depth == 0:
                        end = i
                        break
                    depth -= 1
                elif ch in ";," and depth == 0:
                    end = i
                    break
            else:
                end = len(rhs)
            body = rhs[:end]
            new = f"{invert_cond(cond)} ?{body} :{lhs}"
            out = WORK / f"{base}t{k}.c"
            out.write_text(text[:start] + new + text[colon + 1 + end:])
            jobs.append((e["unit"], e["src"], str(out), k))
    print(f"{len(jobs)} ternary variants from {len(entries)} files")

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
            print(f"{unit:22s} t{k} {bp:6.2f} -> {cp:6.2f}")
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
