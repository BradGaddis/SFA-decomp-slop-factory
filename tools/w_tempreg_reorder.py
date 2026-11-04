#!/usr/bin/env python3
"""Statement-order sweep: swap adjacent independent statements and score.

Measured lever. main:fn_801AD520 (48 B) is two independent stores; retail emits the
address materialisation first and the `x++` second, and MWCC then writes the increment to
r0 instead of folding it into r5. The candidate's source had the statements the other way
round. Swapping them is a 100 % match. main:809DF5FC showed the same thing at expression
level (which ternary arm is the true arm).

So the residual after the body is right is often *retail's statement order*, and that is
enumerable: for each contiguous run of statements, swap the pair (i, i+1) and keep every
variant that scores higher.

    python3 tools/w_tempreg_reorder.py --min-pct 60 --jobs 3
    python3 tools/w_tempreg_reorder.py --units "main:fn_801AD520" --jobs 1

Winners land in /var/tmp/w_tempreg/reorder/<unit>.src, rows in /var/tmp/w_tempreg/reorder.db.
"""
from __future__ import annotations

import argparse
import json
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

DB = Path("/var/tmp/w_tempreg/reorder.db")
OUT = Path("/var/tmp/w_tempreg/reorder")
LOCK = threading.Lock()


def statement_lines(lines: list[str]) -> list[int]:
    """Indices of lines that look like a standalone statement (safe to move)."""
    out = []
    for i, line in enumerate(lines):
        s = line.strip()
        if not s or s.startswith(("//", "/*", "*", "#")):
            continue
        if not s.endswith(";"):
            continue
        if s.startswith(("return", "typedef", "extern", "static", "else", "case", "default",
                         "break", "continue", "goto", "}", "{", "if", "for", "while",
                         "do", "switch")):
            continue
        if "?" in s or ":" in s:
            continue
        # a declaration ("type name = ..." / "type name;") — moving declarations is a
        # different lever and C89 ordering makes it unsafe.
        head = s.split("=")[0].strip()
        if len(head.split()) == 2 and "(" not in head:
            continue
        if "(" in s.split("=")[0] and head.split()[:1] and head.split()[0] in (
                "u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64", "f32", "f64",
                "int", "char", "void", "float", "double", "s32*", "u8*"):
            continue
        out.append(i)
    return out


def variants(text: str, cap: int) -> list[str]:
    lines = text.splitlines(keepends=True)
    idx = statement_lines(lines)
    out = []
    # adjacent swaps
    for a, b in zip(idx, idx[1:]):
        if b != a + 1:
            continue
        new = list(lines)
        new[a], new[b] = new[b], new[a]
        out.append("".join(new))
    # rotate each statement to the front of its run
    runs = []
    cur = [idx[0]] if idx else []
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
    return out[:cap]


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--min-pct", type=float, default=60.0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--cap", type=int, default=40)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, check_same_thread=False)
    conn.execute("pragma journal_mode=wal")
    conn.executescript("""
create table if not exists reorder (unit text primary key, base real, best real,
  variant int, n int, src text);
""")
    OUT.mkdir(parents=True, exist_ok=True)
    src_db = sqlite3.connect("/var/tmp/w_tempreg/w.db")
    if a.units:
        want = [u for u in a.units.split(",") if u]
        q = "select unit,src,compiler,flags from unit where unit in (%s)" % ",".join("?" * len(want))
        rows = src_db.execute(q, want).fetchall()
    else:
        rows = src_db.execute(
            "select unit,src,compiler,flags from unit where built=1 and cand_pct>=? "
            "order by bytes desc", (a.min_pct,)).fetchall()
    hits: list = []

    def score(text, comp, flags, suffix, retail):
        d = Path(tempfile.mkdtemp(prefix="wtrr-"))
        c = d / f"x{suffix}"
        c.write_text(text)
        obj = d / "x.o"
        try:
            ok, log, used = M.build_like_install(c, obj, comp, flags, retail)
        except Exception:  # noqa: BLE001
            return None
        if not ok:
            return None
        return insn_diff.diff(obj, retail, limit=400)

    def work(row):
        unit, src, comp, flags = row
        module, _, stem = unit.rpartition(":")
        retail = M.unit_paths(module, stem)["retail"]
        text = Path(src).read_text()
        fl = flags.split()
        suffix = Path(src).suffix
        base = score(text, comp, fl, suffix, retail)
        if base is None:
            return
        best = (base["text_pct"], -1, text, base["difference_count"])
        for k, alt in enumerate(variants(text, a.cap)):
            r = score(alt, comp, fl, suffix, retail)
            if r and r["text_pct"] > best[0]:
                best = (r["text_pct"], k, alt, r["difference_count"])
        with LOCK:
            conn.execute("insert or replace into reorder values (?,?,?,?,?,?)",
                         (unit, base["text_pct"], best[0], best[1], best[3],
                          best[2] if best[1] >= 0 else ""))
            conn.commit()
        if best[1] >= 0:
            (OUT / (unit.replace(":", "_") + suffix)).write_text(best[2])
            print(f"IMPROVED {unit}: {base['text_pct']:.2f} -> {best[0]:.2f} n={best[3]} "
                  f"variant#{best[1]}", file=sys.stderr)
            if best[0] >= 100.0:
                hits.append(unit)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(work, rows))
    print(json.dumps(hits, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
