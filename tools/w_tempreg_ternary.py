#!/usr/bin/env python3
"""Arm-order sweep: invert a ternary and swap its arms, one `?:` at a time.

MWCC's branchless select is register-coloured by *which arm is the true arm*. Measured on
main:fn_801DF5FC: writing `(a ^ b) < 0 ? MIN : MAX` colours the sign bit into r0 and the
constant base into r3, while `(a ^ b) >= 0 ? MAX : MIN` - the same value - colours the sign
bit into r4 and the constant into r3, which is retail. The body is right in both; only the
arm order differs, so this is a mechanical sweep that costs one compile per `?:`.

    python3 tools/w_tempreg_ternary.py --units "main:fn_801DF5FC" --jobs 3
    python3 tools/w_tempreg_ternary.py --min-pct 60 --jobs 3

Every improvement lands in /var/tmp/w_tempreg/tern.db and the winning source in
/var/tmp/w_tempreg/tern/<unit>.src, ready for `unit_sections.py`.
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

DB = Path("/var/tmp/w_tempreg/tern.db")
OUT = Path("/var/tmp/w_tempreg/tern")
LOCK = threading.Lock()

INVERT = {"<": ">=", "<=": ">", ">": "<=", ">=": "<", "==": "!=", "!=": "=="}


def ternaries(text: str) -> list[tuple[int, int, int, int]]:
    """(mask, colon, cond_start, cond_end) for each top-level `?:` in the text."""
    out = []
    for m in re.finditer(r"\?", text):
        q = m.start()
        # walk back to the start of the condition: stop at ; { } or a previous ? :
        i = q - 1
        depth = 0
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
        start = i + 1
        # find the matching colon at depth 0
        j = q + 1
        depth = 0
        nest = 0
        colon = -1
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
            out.append((q, colon, start, q))
    return out


def swap_one(text: str, t: tuple[int, int, int, int]) -> str | None:
    q, colon, cstart, cend = t
    # find the end of the false arm
    j = colon + 1
    depth = 0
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
    tru = text[q + 1:colon]
    fal = text[colon + 1:j]
    # invert the last relational operator in the condition
    hits = [m for m in re.finditer(r"<=|>=|==|!=|<|>", cond)]
    if not hits:
        return None
    m = hits[-1]
    inv = INVERT[m.group(0)]
    newcond = cond[: m.start()] + inv + cond[m.end():]
    return text[:cstart] + newcond + "?" + fal + ":" + tru + text[j:]


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--min-pct", type=float, default=60.0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--max-variants", type=int, default=12)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, check_same_thread=False)
    conn.execute("pragma journal_mode=wal")
    conn.executescript("""
create table if not exists tern (unit text primary key, base real, best real,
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

    def score(unit, text, comp, flags, suffix, retail):
        d = Path(tempfile.mkdtemp(prefix="wtt-"))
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
        base = score(unit, text, comp, fl, suffix, retail)
        if base is None:
            return
        bpct = base["text_pct"]
        best = (bpct, -1, text, base["difference_count"])
        ts = ternaries(text)
        for k, t in enumerate(ts[: a.max_variants]):
            alt = swap_one(text, t)
            if not alt:
                continue
            r = score(unit, alt, comp, fl, suffix, retail)
            if r and r["text_pct"] > best[0]:
                best = (r["text_pct"], k, alt, r["difference_count"])
        with LOCK:
            conn.execute("insert or replace into tern values (?,?,?,?,?,?)",
                         (unit, bpct, best[0], best[1], best[3],
                          best[2] if best[1] >= 0 else ""))
            conn.commit()
        if best[1] >= 0:
            (OUT / (unit.replace(":", "_") + suffix)).write_text(best[2])
            print(f"IMPROVED {unit}: {bpct:.2f} -> {best[0]:.2f} n={best[3]} "
                  f"ternary#{best[1]}", file=sys.stderr)
            if best[0] >= 100.0:
                hits.append(unit)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(work, rows))
    print(json.dumps(hits, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
