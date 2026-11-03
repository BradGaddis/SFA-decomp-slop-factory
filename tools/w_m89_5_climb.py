#!/usr/bin/env python3
"""w_m89_5: hill-climb a candidate body's statement/declaration order against retail.

    python3 tools/w_m89_5_climb.py m8:fn_11_4C04 /var/tmp/w_m89_5/s/fn_11_4C04.c --iters 400
    python3 tools/w_m89_5_climb.py --batch units.json --jobs 3 --iters 600

Why this exists: for a body whose *instructions* are already right, mwcc's store
order, register colouring and load placement follow the source order.  Hand-tuning
that per unit costs an hour; the search space is a permutation of independent
statements, so a hill climb closes it in seconds.  Positional `pct` is a bad guide
(one inserted word marks every later word wrong), so the objective is
`difflib.SequenceMatcher` similarity over the normalized disassembly, which degrades
smoothly with the number of edits.  Every accepted move is re-measured with
`handlers.lanes.prepare_candidate`, and the run stops the moment pct hits 100.

Moves: adjacent transposition of top-level statements, reversal of a 3-statement
window, permutation of a short run, and permutation of the leading declaration
block.  Only moves between independent statements are offered (no `if`/`for`
keyword lines, no `++`, no assignment to the same base through different forms is
tracked - statements are treated as order-free, which is what these initializers
are in practice).
"""
from __future__ import annotations

import argparse
import difflib
import json
import re
import random
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

OBJDUMP = M.BIN / "powerpc-eabi-objdump"
CTRL = ("if", "for", "while", "switch", "else", "do", "return", "break", "continue",
        "goto", "case", "default", "}")


def disasm(obj: Path) -> list[str]:
    p = M.run([str(OBJDUMP), "-d", "--section=.text", str(obj)])
    out = []
    for line in p.stdout.splitlines():
        m = re.match(r"\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} )+\s*(.*)$", line)
        if m:
            out.append(re.sub(r"\s+", " ", m.group(1)).strip())
    return out


def norm(ins: str) -> str:
    """Keep the mnemonic, replace branch targets and symbol addends."""
    m = re.match(r"(\S+)\s*(.*)", ins)
    if not m:
        return ins
    op = m.group(2)
    op = re.sub(r"<[^>]*>", "<t>", op)
    return f"{m.group(1)} {op}".strip()


class Climb:
    def __init__(self, unit, src, iters=400, seed=0):
        self.unit = unit
        self.src = Path(src)
        self.module, self.name = unit.split(":")
        self.iters = iters
        self.rng = random.Random(seed)
        self.retail = [norm(x) for x in disasm(Path(M.unit_paths(
            self.module, self.name)["retail"]))]
        self.best = None

    def compile(self, lines) -> list[str] | None:
        """Compile through the installer's own path; return the normalized stream."""
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        tmp = Path("/var/tmp/w_m89_5/climb") / f"{self.module}__{self.name}.c"
        tmp.parent.mkdir(parents=True, exist_ok=True)
        tmp.write_text("\n".join(lines) + "\n")
        out = prepare_candidate(self.unit, str(tmp), None, None, "")
        if not out.get("built"):
            return None
        self.last_pct = out["score"].get("pct") or 0.0
        return [norm(x) for x in disasm(Path(out["obj"]))]

    def sim(self, cand) -> float:
        if cand is None:
            return -1.0
        return difflib.SequenceMatcher(None, self.retail, cand, autojunk=False).ratio()

    def pct(self, lines) -> float:
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        tmp = Path("/var/tmp/w_m89_5/climb") / f"{self.module}__{self.name}__v.c"
        tmp.write_text("\n".join(lines) + "\n")
        out = prepare_candidate(self.unit, str(tmp), None, None, "")
        if not out.get("built"):
            return -1.0
        return out["score"].get("pct") or 0.0

    def spans(self, lines):
        """Top-level statement spans inside the function body."""
        start = None
        for i, l in enumerate(lines):
            if not l[:1].isspace() and "(" in l and ";" not in l:
                start = i
                break
        if start is None:
            return None, []
        depth, end = 0, None
        for j in range(start, len(lines)):
            depth += lines[j].count("{") - lines[j].count("}")
            if "{" in lines[j] and depth == 0:
                end = j
                break
        end = (end or len(lines)) - 1
        out, i = [], start + 1
        while i <= end:
            if not lines[i].strip():
                i += 1
                continue
            s = i
            d = 0
            while i <= end:
                d += lines[i].count("{") - lines[i].count("}")
                i += 1
                if d <= 0 and lines[i - 1].rstrip().endswith((";", "}")):
                    break
            out.append((s, i - 1))
        return (start, end), out

    def run(self):
        lines = self.src.read_text().splitlines()
        self.last_pct = 0.0
        cand = self.compile(lines)
        cur = self.sim(cand)
        bestlines = list(lines)
        print(f"{self.unit} start sim {cur:.4f}")
        if cand is None:
            return None
        for it in range(self.iters):
            span, stmts = self.spans(bestlines)
            if not stmts:
                break
            movable = [k for k, (lo, hi) in enumerate(stmts)
                       if bestlines[lo].strip() and not bestlines[lo].strip().startswith(CTRL)]
            if len(movable) < 2:
                break
            move = self.rng.random()
            trial = list(bestlines)
            if move < 0.72:
                k = self.rng.randrange(len(movable) - 1)
                a, b = movable[k], movable[k + 1]
                (alo, ahi), (blo, bhi) = stmts[a], stmts[b]
                trial = (bestlines[:alo] + bestlines[blo:bhi + 1]
                         + bestlines[alo:ahi + 1] + bestlines[bhi + 1:])
            elif move < 0.9 and len(movable) >= 3:
                k = self.rng.randrange(len(movable) - 2)
                a, b, c = movable[k], movable[k + 1], movable[k + 2]
                spans = [stmts[a], stmts[b], stmts[c]]
                order = self.rng.choice([(1, 2, 0), (2, 0, 1), (1, 0, 2), (2, 1, 0)])
                chunk = []
                for j in order:
                    lo, hi = spans[j]
                    chunk += bestlines[lo:hi + 1]
                trial = bestlines[:spans[0][0]] + chunk + bestlines[spans[2][1] + 1:]
            else:
                # declaration block permutation
                s0 = span[0] + 1
                i = s0
                decls = []
                while i < span[1] and bestlines[i].strip().endswith(";") \
                        and not bestlines[i].strip().startswith(CTRL):
                    decls.append(bestlines[i])
                    i += 1
                if len(decls) < 2:
                    continue
                self.rng.shuffle(decls)
                trial = bestlines[:s0] + decls + bestlines[i:]
            c2 = self.compile(trial)
            s2 = self.sim(c2)
            if s2 > cur + 1e-9:
                cur, bestlines = s2, trial
                print(f"  it{it} sim {cur:.4f}")
                if cur > 0.999:
                    break
        p = self.pct(bestlines)
        out = Path("/var/tmp/w_m89_5/climb") / f"{self.module}__{self.name}__best.c"
        out.write_text("\n".join(bestlines) + "\n")
        print(f"{self.unit} final sim {cur:.4f} pct {p:.2f} -> {out}")
        return (self.unit, round(cur, 4), p, str(out))


def one(args):
    unit, src, iters, seed = args
    return Climb(unit, src, iters, seed).run()


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    ap.add_argument("src", nargs="?")
    ap.add_argument("--batch", default="")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--iters", type=int, default=400)
    a = ap.parse_args(argv)
    items = []
    if a.batch:
        for e in json.loads(Path(a.batch).read_text()):
            items.append((e["unit"], e["src"], a.iters, e.get("seed", 0)))
    else:
        items.append((a.unit, a.src, a.iters, 0))
    from concurrent.futures import ThreadPoolExecutor
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = [r for r in ex.map(one, items) if r]
    for r in res:
        print(f"{r[0]:22s} sim {r[1]:.4f} pct {r[2]:6.2f}  {r[3]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
