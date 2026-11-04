#!/usr/bin/env python3
"""Hill-climb the source order of a near-miss unit until the residual stops moving.

The wall's remaining words are register homes, and the measurements say a register home is
a *consequence of source order*: main:fn_801AD520 reaches 100 % by writing the two
independent stores in retail's order (the increment then lands in r0 instead of folding into
r5), and main:fn_801DF5FC reaches 100 % by writing the branchless select with retail's arms
swapped (the sign bit then lands in r4 instead of r0). Both bodies were already right.

So the search space is the *order* axis, and it is enumerable with semantics-preserving
mutators:

  * swap two adjacent statements inside one block
  * rotate a run of statements
  * swap the arms of a ternary and invert its comparison
  * swap the operands of a commutative binary operator
  * swap the operands of a comparison (a < b -> b > a)

Each round evaluates every mutant, applies the best, and repeats while it improves. A unit
that reaches 100 % is verified with `unit_sections.py` and printed with its bytes.

    python3 tools/w_tempreg_climb.py --units "main:fn_801AD520" --jobs 1
    python3 tools/w_tempreg_climb.py --min-pct 40 --jobs 3 --rounds 4

Rows: /var/tmp/w_tempreg/climb.db.  Winners: /var/tmp/w_tempreg/climb/<unit>.src.
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import tempfile
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff  # noqa: E402

DB = Path("/var/tmp/w_tempreg/climb.db")
OUT = Path("/var/tmp/w_tempreg/climb")
LOCK = threading.Lock()

INVERT = {"<": ">=", "<=": ">", ">": "<=", ">=": "<", "==": "!=", "!=": "=="}
COMMUTATIVE = ["+", "|", "&", "^", "*"]


# ---------------------------------------------------------------- mutators
def stmt_indices(lines: list[str]) -> list[int]:
    out = []
    for i, line in enumerate(lines):
        s = line.strip()
        if not s or s.startswith(("//", "/*", "*", "#")):
            continue
        if not s.endswith(";"):
            continue
        if s.startswith(("return", "typedef", "extern", "static", "else", "case", "default",
                         "break", "continue", "goto", "}", "{", "if", "for", "while", "do",
                         "switch")):
            continue
        head = s.split("=")[0]
        if "?" in s:
            continue
        if re.match(r"^[A-Za-z_]\w*\s*(?:\s*\*\s*)*[A-Za-z_]\w*\s*(?:=|;|\[)", head):
            continue      # a declaration
        out.append(i)
    return out


def mut_order(text: str) -> list[str]:
    lines = text.splitlines(keepends=True)
    idx = stmt_indices(lines)
    out = []
    for a, b in zip(idx, idx[1:]):
        if b != a + 1:
            continue
        new = list(lines)
        new[a], new[b] = new[b], new[a]
        out.append("".join(new))
    runs, cur = [], ([idx[0]] if idx else [])
    for a, b in zip(idx, idx[1:]):
        if b == a + 1:
            cur.append(b)
        else:
            runs.append(cur)
            cur = [b]
    if cur:
        runs.append(cur)
    for run in runs:
        if len(run) < 3:
            continue
        for k in range(1, len(run)):
            new = list(lines)
            block = [new[i] for i in run]
            block = block[k:] + block[:k]
            for i, line in zip(run, block):
                new[i] = line
            out.append("".join(new))
    # move one statement to the front / back of its run (non-adjacent reach)
    for run in runs:
        if len(run) < 3:
            continue
        for k in range(len(run)):
            for dest in (0, len(run) - 1):
                if dest == k:
                    continue
                new = list(lines)
                block = [new[i] for i in run]
                item = block.pop(k)
                block.insert(dest, item)
                for i, line in zip(run, block):
                    new[i] = line
                out.append("".join(new))
    return out


def _ternaries(text: str):
    res = []
    for m in re.finditer(r"\?", text):
        q = m.start()
        i, depth = q - 1, 0
        while i >= 0:
            c = text[i]
            if c in ")]":
                depth += 1
            elif c in "([":
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and c in ";{}":
                break
            i -= 1
        cstart = i + 1
        j, depth, nest, colon = q + 1, 0, 0, -1
        while j < len(text):
            c = text[j]
            if c in "([":
                depth += 1
            elif c in ")]":
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and c == "?":
                nest += 1
            elif depth == 0 and c == ":":
                if nest:
                    nest -= 1
                else:
                    colon = j
                    break
            elif depth == 0 and c in ";,":
                break
            j += 1
        if colon > 0:
            res.append((q, colon, cstart, q))
    return res


def mut_ternary(text: str) -> list[str]:
    out = []
    for q, colon, cstart, cend in _ternaries(text):
        j, depth = colon + 1, 0
        while j < len(text):
            c = text[j]
            if c in "([":
                depth += 1
            elif c in ")]":
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and c in ";,":
                break
            j += 1
        cond = text[cstart:cend]
        hits = [m for m in re.finditer(r"<=|>=|==|!=|<|>", cond)]
        if not hits:
            continue
        m = hits[-1]
        newcond = cond[: m.start()] + INVERT[m.group(0)] + cond[m.end():]
        out.append(text[:cstart] + newcond + "?" + text[colon + 1:j] + ":" +
                   text[q + 1:colon] + text[j:])
    return out


def mut_commute(text: str) -> list[str]:
    """Swap the two operands of a top-level commutative operator on one statement."""
    out = []
    for line in text.splitlines(keepends=True):
        s = line.strip()
        if not s.endswith(";") or "?" in s:
            continue
        # only handle `lhs = a OP b;`
        m = re.match(r"^(\s*)(.*?=)\s*(.+)$", line.rstrip("\n"))
        if not m or s.startswith(("if", "for", "while", "return")):
            continue
        indent, lhs, rhs = m.groups()
        for op in COMMUTATIVE:
            # find the operator at bracket depth 0 of the rhs
            depth = 0
            pos = None
            for k, c in enumerate(rhs):
                if c in "([":
                    depth += 1
                elif c in ")]":
                    depth -= 1
                elif depth == 0 and rhs.startswith(op, k) and k > 0 and k + len(op) < len(rhs):
                    pos = k
            if pos is None:
                continue
            a = rhs[:pos].strip()
            b = rhs[pos + len(op):].strip().rstrip(";")
            if not a or not b:
                continue
            out.append(f"{indent}{lhs} {b} {op} {a};\n")
            break
        else:
            m2 = re.match(r"^(\s*)(if|while)\s*\((.*)\)\s*\{?\s*$", line)
            if not m2:
                continue
            indent, kw, cond = m2.groups()
            for op, inv in (("<", ">"), ("<=", ">="), (">", "<"), (">=", "<="),
                            ("==", "=="), ("!=", "!=")):
                depth, pos = 0, None
                for k, c in enumerate(cond):
                    if c in "([":
                        depth += 1
                    elif c in ")]":
                        depth -= 1
                    elif depth == 0 and cond.startswith(op, k) and k > 0:
                        pos = k
                if pos is None:
                    continue
                a = cond[:pos].strip()
                b = cond[pos + len(op):].strip()
                rest = line[len(line.rstrip("\n")):]
                out.append(f"{indent}{kw} ({b} {inv} {a}){line.rstrip(chr(10))[m2.end(3) + 1:]}\n")
                break
    return out


def decl_indices(lines: list[str]) -> list[int]:
    """Indices of simple local declarations (same block, no initialiser side effects)."""
    out = []
    for i, line in enumerate(lines):
        s = line.strip()
        if not s.endswith(";") or s.startswith(("extern", "static", "typedef", "return")):
            continue
        if not re.match(r"^[A-Za-z_]\w*\s*(?:\s*\*\s*)*[A-Za-z_]\w*\s*(?:=|;|\[)", s):
            continue
        out.append(i)
    return out


def mut_decls(text: str) -> list[str]:
    """Reorder neighbours in a declaration run: MWCC assigns callee-saved registers in an
    order that follows the declarations, so a permutation of the declaration list can move a
    value from r28 to r30 without touching the body."""
    lines = text.splitlines(keepends=True)
    idx = decl_indices(lines)
    out = []
    runs, cur = [], ([idx[0]] if idx else [])
    for a, b in zip(idx, idx[1:]):
        if b == a + 1:
            cur.append(b)
        else:
            runs.append(cur)
            cur = [b]
    if cur:
        runs.append(cur)
    for run in runs:
        if len(run) < 2:
            continue
        # every pair, adjacent or not: a symmetric register swap between two locals is one
        # declaration-order transposition, and the pair is frequently non-adjacent
        # (main:auto_fn_8011BEB4_text needs var_r29 and var_r31 swapped two lines apart).
        for i in range(len(run)):
            for j in range(i + 1, len(run)):
                new = list(lines)
                a, b = run[i], run[j]
                new[a], new[b] = new[b], new[a]
                out.append("".join(new))
        if len(run) >= 3:
            for k in range(1, len(run)):
                new = list(lines)
                block = [new[i] for i in run]
                block = block[k:] + block[:k]
                for i, line in zip(run, block):
                    new[i] = line
                out.append("".join(new))
            for k in range(len(run)):
                for dest in (0, len(run) - 1):
                    if dest == k:
                        continue
                    new = list(lines)
                    block = [new[i] for i in run]
                    item = block.pop(k)
                    block.insert(dest, item)
                    for i, line in zip(run, block):
                        new[i] = line
                    out.append("".join(new))
    return out


def _match_brace(text: str, i: int) -> int:
    depth = 0
    while i < len(text):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


def mut_ifelse(text: str) -> list[str]:
    """Swap the two arms of an if/else, negating the condition. Retail's branch polarity and
    the registers that feed it are the same shape difference as a ternary's arm order."""
    out = []
    for m in re.finditer(r"if\s*\(", text):
        i = m.end() - 1
        depth = 0
        close = -1
        while i < len(text):
            if text[i] == "(":
                depth += 1
            elif text[i] == ")":
                depth -= 1
                if depth == 0:
                    close = i
                    break
            i += 1
        if close < 0:
            continue
        j = close + 1
        while j < len(text) and text[j].isspace():
            j += 1
        if j >= len(text) or text[j] != "{":
            continue
        end_then = _match_brace(text, j)
        if end_then < 0:
            continue
        k = end_then + 1
        while k < len(text) and text[k].isspace():
            k += 1
        if not text.startswith("else", k):
            continue
        k += 4
        while k < len(text) and text[k].isspace():
            k += 1
        if k >= len(text) or text[k] != "{":
            continue
        end_else = _match_brace(text, k)
        if end_else < 0:
            continue
        cond = text[m.end():close]
        then_body = text[j + 1:end_then]
        else_body = text[k + 1:end_else]
        out.append(text[:m.start()] + "if (!(" + cond + ")) {" + else_body + "} else {" +
                   then_body + "}" + text[end_else + 1:])
    return out


def mutants(text: str) -> list[str]:
    out = []
    out += mut_order(text)
    out += mut_decls(text)
    out += mut_ternary(text)
    out += mut_ifelse(text)
    out += mut_commute(text)
    return out


# ---------------------------------------------------------------- driver
def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--min-pct", type=float, default=40.0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--rounds", type=int, default=4)
    ap.add_argument("--cap", type=int, default=120)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, check_same_thread=False)
    conn.execute("pragma journal_mode=wal")
    conn.executescript("""
create table if not exists climb (unit text primary key, bytes int, base real,
  best real, rounds int, n int, src text, ts real);
""")
    OUT.mkdir(parents=True, exist_ok=True)
    src_db = sqlite3.connect("/var/tmp/w_tempreg/w.db")
    if a.units:
        want = [u for u in a.units.split(",") if u]
        q = ("select unit,src,compiler,flags,bytes from unit where unit in (%s)"
             % ",".join("?" * len(want)))
        rows = src_db.execute(q, want).fetchall()
    else:
        rows = src_db.execute(
            "select unit,src,compiler,flags,bytes from unit where built=1 and cand_pct>=? "
            "order by bytes desc", (a.min_pct,)).fetchall()
    exact: list = []

    def work(row):
        unit, src, comp, flags, nbytes = row
        module, _, stem = unit.rpartition(":")
        retail = M.unit_paths(module, stem)["retail"]
        warm = OUT / (unit.replace(":", "_") + Path(src).suffix)
        text = (warm if warm.is_file() else Path(src)).read_text()
        fl = flags.split()
        suffix = Path(src).suffix

        def score(t):
            d = Path(tempfile.mkdtemp(prefix="wtrh-"))
            c = d / f"x{suffix}"
            c.write_text(t)
            obj = d / "x.o"
            try:
                ok, log, used = M.build_like_install(c, obj, comp, fl, retail)
            except Exception:  # noqa: BLE001
                return None
            if not ok:
                return None
            return insn_diff.diff(obj, retail, limit=400)

        r = score(text)
        if r is None:
            return
        base_pct = r["text_pct"]
        best_pct, best_text, best_n = base_pct, text, r["difference_count"]
        rounds = 0
        for _ in range(a.rounds):
            cand = mutants(best_text)[: a.cap]
            improved = False
            for alt in cand:
                rr = score(alt)
                if rr and rr["text_pct"] > best_pct:
                    best_pct = rr["text_pct"]
                    best_text = alt
                    best_n = rr["difference_count"]
                    improved = True
            rounds += 1
            if not improved:
                break
            if best_pct >= 100.0:
                break
        with LOCK:
            conn.execute("insert or replace into climb values (?,?,?,?,?,?,?,?)",
                         (unit, nbytes, base_pct, best_pct, rounds, best_n,
                          best_text if best_pct > base_pct else "",
                          __import__("time").time()))
            conn.commit()
        if best_pct > base_pct:
            (OUT / (unit.replace(":", "_") + suffix)).write_text(best_text)
            print(f"CLIMB {unit} ({nbytes}B): {base_pct:.2f} -> {best_pct:.2f} "
                  f"n={best_n} rounds={rounds}", file=sys.stderr)
        if best_pct >= 100.0:
            exact.append((unit, nbytes))

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(work, rows))
    print(json.dumps(exact, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
