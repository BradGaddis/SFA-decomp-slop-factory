#!/usr/bin/env python3
"""w_m4rest_residual.py - one measured residual row per unit of the slice.

For every unit in the slice this prints (and stores) the best candidate body that
reproduces retail's .text length, the exact recipe, the measured operand-exact pct,
and the differing words grouped as edit operations. That is the evidence a wall
report needs: the class of each residual, not an opinion about it.

    python3 tools/w_m4rest_residual.py --json /var/tmp/w_m4rest/inv.json \
        --harvest /var/tmp/w_m4rest/harvest.db --db /var/tmp/w_m4rest/residual.db
"""
from __future__ import annotations

import argparse
import difflib
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

SCHEMA = """
create table if not exists residual (
  unit text primary key, bytes int, src text, compiler text, flags text,
  pct real, words int, diff_words int, ops text, retail_words text, cand_words text);
"""


def stream(path: Path) -> list[str]:
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "-r", "--section=.text",
               str(path)])
    out: list[str] = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            try:
                bytes.fromhex(p[1].replace(" ", ""))
            except ValueError:
                continue
            out.append(re.sub(r"\s+", " ", p[2].strip()))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", required=True)
    ap.add_argument("--harvest", required=True)
    ap.add_argument("--db", required=True)
    a = ap.parse_args(argv)
    inv = json.loads(Path(a.json).read_text())
    con = sqlite3.connect(a.db)
    con.executescript(SCHEMA)
    h = sqlite3.connect(f"file:{a.harvest}?mode=ro", uri=True)
    best: dict[str, tuple] = {}
    for unit, src, pct, cc, fl in h.execute(
            "select unit, src, pct, compiler, flags from wide_score "
            "where pct is not null order by pct desc"):
        best.setdefault(unit, (src, pct, cc, fl))
    rows = []
    for o in inv:
        if o["pending"] or o["unit"] not in best:
            continue
        src, pct, cc, fl = best[o["unit"]]
        rows.append((o["unit"], o["bytes"], src, cc, fl, pct))
    rows.sort(key=lambda r: -r[1])
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = []
    for unit, size, src, cc, fl, pct in rows:
        flags = fl.split()
        if Path(src).suffix.lower() in (".cp", ".cpp", ".cc") and \
                "-Cpp_exceptions" not in flags:
            flags = flags + ["-Cpp_exceptions", "off"]
        r = prepare_candidate(f"m4:{unit}", src, cc, flags)
        if not r.get("built"):
            continue
        retail = M.unit_paths("m4", unit)["retail"]
        cw, rw = stream(Path(r["obj"])), stream(retail)
        sm = difflib.SequenceMatcher(a=rw, b=cw, autojunk=False)
        ops = [f"{t}:{i1}-{i2}/{j1}-{j2}" for t, i1, i2, j1, j2 in sm.get_opcodes()
               if t != "equal"]
        dw = len(rw) - sum(b.size for b in sm.get_matching_blocks())
        out.append((unit, size, src, cc, " ".join(flags), r["score"]["pct"],
                    len(rw), dw, " ".join(ops), " | ".join(rw), " | ".join(cw)))
        print(f"{size:6d} {unit:14s} {r['score']['pct']:6.2f} words={len(rw):4d} "
              f"diff={dw:4d} groups={len(ops)}")
        for op in ops[:6]:
            print(f"        {op}")
    con.executemany("insert or replace into residual values (?,?,?,?,?,?,?,?,?,?,?)", out)
    con.commit()
    print(f"{len(out)} units with a length-exact body")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
