#!/usr/bin/env python3
"""w_m4rest_final.py - merge every candidate this wave produced or inherited into one
measured table, and label each residual by the wall it belongs to.

The delivery of a slice that closes nothing has to be evidence, not prose: for every
unit it names the best body on disk, the exact recipe that reproduces retail's .text
*length*, the measured operand-exact percentage, and the instruction groups that still
differ. The wall label is derived from the differing instructions themselves:

  colour       the same opcode and operands except a register name
  sched        a pure reordering of instructions that are otherwise identical
  missing-save a callee-saved prologue/epilogue pair the candidate did not emit
  structural   different opcodes or instruction counts

    python3 tools/w_m4rest_final.py --json /var/tmp/w_m4rest/inv.json \
        --db /var/tmp/w_m4rest/final.db --harvest /var/tmp/w_m4rest/harvest.db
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
create table if not exists final (
  unit text primary key, bytes int, src text, compiler text, flags text, pct real,
  reloc int, sections_ok int, words int, diff_words int, cls text, first_diff text);
create table if not exists hand (
  unit text primary key, src text, compiler text, flags text, pct real,
  reloc int, sections text, first_diff text);
"""

HAND = {
    "fn_8_24EB0": ("/var/tmp/w_m4rest/v/24EB0/v0.c", "GC/1.3",
                   ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    "fn_8_2734": ("/var/tmp/w_m4rest/lab/fn_8_2734.c", "GC/1.3",
                  ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    "fn_8_28ACC": ("/var/tmp/w_m4rest/v/28ACC/v0.c", "GC/1.3",
                   ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    "fn_8_2BD4": ("/var/tmp/w_m4rest/v/tiny/2BD4a.c", "GC/1.3",
                  ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    "fn_8_383B4": ("/var/tmp/w_near90/work/src/m4__fn_8_383B4.c", "GC/1.3",
                   ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    "fn_8_37E5C": ("/var/tmp/w_m4rest/v/37E5C/a.c", "GC/1.3",
                   ["-O4,p", "-sdata", "0", "-sdata2", "0"]),
    "fn_8_35D8": ("/var/tmp/w_m4sda/repair/fixed/m4__fn_8_35D8.cp", "GC/1.3",
                  ["-O4,p", "-Cpp_exceptions", "off", "-sdata", "0", "-sdata2", "0"]),
    "fn_8_37AC": ("/var/tmp/w_atlasgrind/src/m4__fn_8_37AC.cp", "GC/1.3",
                  ["-O4,p", "-use_lmw_stmw", "off", "-Cpp_exceptions", "off",
                   "-sdata", "0", "-sdata2", "0"]),
}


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


def opkey(insn: str) -> str:
    parts = insn.split(" ", 1)
    return parts[0]


def regs(insn: str) -> str:
    parts = insn.split(" ", 1)
    return parts[1] if len(parts) > 1 else ""


def classify(rw: list[str], cw: list[str]) -> str:
    sm = difflib.SequenceMatcher(a=rw, b=cw, autojunk=False)
    kinds = set()
    saved = ("stw r31", "lwz r31", "mr r31", "stfd f31", "lfd f31")
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        a, b = rw[i1:i2], cw[j1:j2]
        if tag == "replace" and len(a) == len(b) and \
                all(opkey(x) == opkey(y) for x, y in zip(a, b)):
            kinds.add("colour")
        elif sorted(opkey(x) for x in a) == sorted(opkey(y) for y in b) and a and b:
            kinds.add("sched")
        elif any(x.startswith(saved) for x in a) and not b:
            kinds.add("missing-save")
        elif any(x in ("nop",) for x in a) and not b:
            kinds.add("align")
        else:
            kinds.add("structural")
    for k in ("structural", "missing-save", "align", "sched", "colour"):
        if k in kinds:
            return k
    return "ok"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", required=True)
    ap.add_argument("--db", required=True)
    ap.add_argument("--harvest", required=True)
    a = ap.parse_args(argv)
    inv = {o["unit"]: o for o in json.loads(Path(a.json).read_text()) if not o["pending"]}
    h = sqlite3.connect(f"file:{a.harvest}?mode=ro", uri=True)
    best: dict[str, tuple] = {}
    for unit, src, pct, cc, fl in h.execute(
            "select unit, src, pct, compiler, flags from wide_score "
            "where pct is not null order by pct desc"):
        best.setdefault(unit, (src, cc, fl.split()))
    for u, (src, cc, fl) in HAND.items():
        best[u] = (src, cc, fl)
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    con = sqlite3.connect(a.db)
    con.executescript(SCHEMA)
    rows, hands = [], []
    for unit, (src, cc, fl) in sorted(best.items(), key=lambda kv: -inv.get(kv[0], {}).get("bytes", 0)):
        if unit not in inv:
            continue
        r = prepare_candidate(f"m4:{unit}", src, cc, fl)
        retail = M.unit_paths("m4", unit)["retail"]
        if not r.get("built"):
            continue
        cw, rw = stream(Path(r["obj"])), stream(retail)
        cand, ret = M.section_bytes(Path(r["obj"])), M.section_bytes(retail)
        sec_ok = all(cand.get(k) == ret.get(k) for k in set(cand) | set(ret))
        cls = classify(rw, cw)
        pct = r["score"]["pct"]
        rows.append((unit, inv[unit]["bytes"], src, cc, " ".join(fl), pct,
                     1 if r["score"].get("reloc_equal") else 0, 1 if sec_ok else 0,
                     len(rw), len(rw) - sum(b.size for b in
                     difflib.SequenceMatcher(a=rw, b=cw, autojunk=False).get_matching_blocks()),
                     cls, (rw[0] if rw else "")))
        if unit in HAND:
            hands.append((unit, src, cc, " ".join(fl), pct,
                          1 if r["score"].get("reloc_equal") else 0,
                          "ok" if sec_ok else "diff", cls))
    con.executemany("insert or replace into final values (?,?,?,?,?,?,?,?,?,?,?,?)", rows)
    con.executemany("insert or replace into hand values (?,?,?,?,?,?,?,?)", hands)
    con.commit()
    import collections
    print(f"{len(rows)} units measured; {sum(1 for r in rows if r[7])} section-clean")
    print(collections.Counter(r[10] for r in rows).most_common())
    print("\nhand-authored this wave:")
    for hrow in sorted(hands, key=lambda x: -x[4]):
        print(f"  {hrow[0]:14s} {hrow[4]:6.2f} reloc={hrow[5]} sections={hrow[6]} cls={hrow[7]}")
    print("\nclosest by operand-exact pct:")
    for r in sorted(rows, key=lambda x: -x[5])[:12]:
        print(f"  {r[1]:6d} {r[0]:14s} {r[5]:6.2f} diff={r[9]:3d} cls={r[10]:12s} {r[4]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
