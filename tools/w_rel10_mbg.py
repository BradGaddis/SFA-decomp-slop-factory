#!/usr/bin/env python3
"""w_rel10_mbg.py - one body, three modules: emit and verify an mbg0/mbg1/mbg2 triplet.

Measured (2026-11, w_rel10): of the 32 open triplets, ALL 32 have instruction-identical
.text across mbg0, mbg1 and mbg2 once immediates, branch targets and symbol names are
masked. mbg0/mbg1 differ only in the `_19_`/`_20_` symbol prefix; mbg2 renumbers its
function symbols (fn_21_51BC for fn_19_51A4) and moves some data, so the function name
comes from the group row, not from a textual rename.

    python3 tools/w_rel10_mbg.py --list
    python3 tools/w_rel10_mbg.py --emit fn_19_7E60 /var/tmp/w_rel10/b/mbg/fn_19_7E60.c
    python3 tools/w_rel10_mbg.py --score fn_19_7E60 /var/tmp/w_rel10/b/mbg/fn_19_7E60.c
    python3 tools/w_rel10_mbg.py --score-all fn_19_7E60 <dir>     # sweep a dir of variants

Tables: `triplet` in scratch/data/w_rel10.db (mbg0 unit, mbg1 unit, mbg2 unit, instrs).
"""
from __future__ import annotations

import argparse
import difflib
import os
import re
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

QDB = ROOT / "scratch" / "data" / "w_rel10.db"
TMP = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_rel10/tmp"))
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def load(unit: str) -> tuple[str, str, str] | None:
    con = sqlite3.connect(QDB)
    row = con.execute("SELECT mbg0, mbg1, mbg2 FROM triplet WHERE mbg0=?", (unit,)).fetchone()
    return row


def build_triplets() -> int:
    con = sqlite3.connect(QDB)
    con.execute("CREATE TABLE IF NOT EXISTS triplet (mbg0 TEXT PRIMARY KEY, mbg1 TEXT, "
                "mbg2 TEXT, instrs INTEGER, bytes INTEGER)")
    con.execute("DELETE FROM triplet")
    rows = con.execute(
        "SELECT tg.members, tg.instrs, tg.open_bytes FROM twin_group tg "
        "WHERE (SELECT count(DISTINCT module) FROM twin WHERE twin.skel=tg.skel)=3 "
        "AND tg.skel IN (SELECT skel FROM twin WHERE module='mbg0') "
        "ORDER BY tg.open_bytes DESC").fetchall()
    out = []
    for members, instrs, ob in rows:
        d = dict(m.split(":") for m in members.split(","))
        out.append(("mbg0:" + d["mbg0"], "mbg1:" + d["mbg1"], "mbg2:" + d["mbg2"],
                    instrs, ob))
    con.executemany("INSERT INTO triplet VALUES (?,?,?,?,?)", out)
    con.commit()
    print(f"{len(out)} triplets, {sum(o[4] for o in out)} bytes")
    return 0


def _reloc_map(member: str) -> dict[str, str]:
    """{symbol} by relocation offset for one retail member object."""
    module, _, name = member.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    return {off: sym for _sec, off, _ty, sym in M.reloc_list(retail)}


def rename_maps(row: tuple[str, str, str]) -> list[dict[str, str]]:
    """mbg0 -> each member symbol map, built from the retail relocation OFFSETS.

    A prefix swap is not enough: mbg2 renumbers its *data* as well as its functions
    (mbg0 lbl_19_data_B370 is mbg2 lbl_21_data_7378 - the offsets are not even a
    constant difference, because mbg2's data layout is packed differently). The
    three members have identical instruction streams, so the relocation at a given
    .text offset refers to the same source expression in all three; matching by
    offset recovers the true per-member symbol names.
    """
    base = _reloc_map(row[0])
    out = []
    for member in row:
        other = _reloc_map(member)
        m: dict[str, str] = {}
        for off, sym in base.items():
            tgt = other.get(off)
            if tgt and tgt != sym:
                m[sym] = tgt
        out.append(m)
    return out


def emit(unit: str, src: Path, outdir: Path) -> list[tuple[str, Path]]:
    row = load(unit)
    if row is None:
        print(f"{unit} is not a triplet member")
        return []
    text = src.read_text()
    outdir.mkdir(parents=True, exist_ok=True)
    own = row[0].split(":")[1]              # fn_19_XXXX, the name the body was written for
    maps = rename_maps(row)
    res = []
    for (module, member), m in zip((("mbg0", row[0]), ("mbg1", row[1]), ("mbg2", row[2])), maps):
        name = member.split(":")[1]
        t = text.replace(own, name)         # the unit's own symbol first (also prefix-matching)
        for sym, tgt in sorted(m.items(), key=lambda kv: -len(kv[0])):
            t = t.replace(sym, tgt)
        num = {"mbg0": "19", "mbg1": "20", "mbg2": "21"}[module]
        t = t.replace("_19_", f"_{num}_")   # anything the map did not cover
        if name != own:
            t = t.replace(own, name)
        p = outdir / f"{name}.c"
        p.write_text(f"/* {member} */\n" + t)
        res.append((member, p))
    return res


def score_one(member: str, src: Path) -> dict:
    module, _, name = member.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    rw = words(M.section_bytes(retail).get(".text", b""))
    obj = TMP / "mbg" / f"{name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, used = M.build_like_install(src, obj, "GC/1.3", FLAGS, retail)
    if not ok:
        return {"unit": member, "ok": False, "why": (log.strip().splitlines() or ["?"])[-1][:120]}
    cw = words(M.section_bytes(obj).get(".text", b""))
    sm = difflib.SequenceMatcher(a=rw, b=cw, autojunk=False)
    edits = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal")
    pct = 100.0 * sum(1 for a, b in zip(rw, cw) if a == b) / max(len(rw), 1)
    exact = edits == 0 and len(rw) == len(cw)
    reloc = (M.relocations(retail) == M.relocations(obj)) if exact else None
    return {"unit": member, "ok": True, "words": len(cw), "rwords": len(rw), "edits": edits,
            "pct": pct, "exact": exact, "reloc": reloc, "obj": str(obj)}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--emit", action="store_true")
    ap.add_argument("--score", action="store_true")
    ap.add_argument("--score-all", action="store_true")
    ap.add_argument("--unit", default="")
    ap.add_argument("--src", default="")
    ap.add_argument("--dir", default="")
    ap.add_argument("--jobs", type=int, default=6)
    a = ap.parse_args()
    if a.build:
        return build_triplets()
    if a.list:
        con = sqlite3.connect(QDB)
        for r in con.execute("SELECT mbg0, mbg1, mbg2, instrs, bytes FROM triplet"):
            print(r)
        return 0
    if a.emit:
        outdir = TMP / "mbg" / "src" / a.unit.split(":")[1]
        outdir.mkdir(parents=True, exist_ok=True)
        for m, p in emit(a.unit, Path(a.src), outdir):
            print(m, p)
        return 0
    if a.score:
        for m, p in emit(a.unit, Path(a.src), TMP / "mbg" / "src" / a.unit.split(":")[1]):
            r = score_one(m, p)
            print(r)
        return 0
    if a.score_all:
        srcdir = Path(a.dir)
        srcs = sorted(srcdir.glob("*.c"))
        jobs = []
        for s in srcs:
            outdir = TMP / "mbg" / "src" / a.unit.split(":")[1]
            outdir.mkdir(parents=True, exist_ok=True)
            for m, p in emit(a.unit, s, outdir):
                jobs.append((s.name, m, p))
        with ThreadPoolExecutor(max_workers=a.jobs) as ex:
            res = list(ex.map(lambda j: (j[0], score_one(j[1], j[2])), jobs))
        agg: dict[str, list] = {}
        for srcname, r in res:
            agg.setdefault(srcname, []).append(r)
        rank = []
        for srcname, rs in agg.items():
            tot = sum((x.get("edits") if x["ok"] else 9999) for x in rs)
            rank.append((tot, srcname, rs))
        rank.sort()
        for tot, srcname, rs in rank[:6]:
            print(f"{tot:5d} {srcname}")
            for x in rs:
                print("   ", x)
        return 0
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
