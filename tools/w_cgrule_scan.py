#!/usr/bin/env python3
"""Classify the residual of every census near-miss into the two `w_cgwall` construct classes.

The `w_cgwall` wave proved two source-spelling rules (const + first-statement local hoists a
load above the callee-save block; a laundered local moves a parameter into a callee-saved
home).  Applying them to a corpus needs the corpus *screened*, not re-lifted: a unit whose
residual is a `li` placement is out of scope, and a unit whose residual is already a
prologue difference needs the hoist form, not the home form.

This tool compiles each census body with its recorded recipe, reads both instruction streams
and names one class:

    prologue_hoist   retail has a body load before its last callee-save and the candidate
                     does not (or the save *shape* differs: stmw vs individual stw)
    home_permutation same normalised instruction stream, different register names
    both             a hoist residual that also renames registers
    other            neither - out of scope for these two rules

Rows go to `w_cgrule_scan` so a re-run costs one compile per unit, not one per question.

    python3 tools/w_cgrule_scan.py --pct-min 1.0
    python3 tools/w_cgrule_scan.py --unit mb10a:fn_18_36A0
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import os
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import insn_seq  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SCRATCH = ROOT / "build" / "scratch" / "w_cgrule" / "scan"

DDL = """
CREATE TABLE IF NOT EXISTS w_cgrule_scan (
  ts REAL NOT NULL, unit TEXT NOT NULL, pct REAL, compiler TEXT, flags TEXT,
  src TEXT, class TEXT, retail_hoist INTEGER, cand_hoist INTEGER,
  save_shape INTEGER, bag REAL, seq REAL, register_only INTEGER,
  retail_saves TEXT, cand_saves TEXT, note TEXT,
  PRIMARY KEY(unit, src)
)
"""

_MIGRATE = ["ALTER TABLE w_cgrule_scan ADD COLUMN rego INTEGER",
            "ALTER TABLE w_cgrule_scan ADD COLUMN struct INTEGER"]

LOAD_OPS = {"lwz", "lbz", "lha", "lhz", "lfs", "lfd", "lmw", "lwzu", "lbzu",
            "lhzu", "lfsu", "lfdu", "lwarx", "lvx", "lwbrx", "lwzx", "lbzx"}
SAVE_OPS = {"stmw", "stw", "stfd", "stb", "stwu"}
_MEM = re.compile(r"^(-?(?:0x[0-9a-fA-F]+|\d+))\((r\d+)\)$")


def _split(unit: str) -> tuple[str, str]:
    module, _, stem = unit.rpartition(":")
    return module or "main", stem


def _insns(obj: Path) -> list[str]:
    if not obj.is_file():
        return []
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                 "--section=.text", str(obj)]).stdout
    rows = []
    for line in out.splitlines():
        m = re.match(r"\s*[0-9a-f]+:\t(.*)$", line)
        if m:
            rows.append(re.sub(r"\s+", " ", m.group(1).strip()))
    return rows


def _op(text: str) -> tuple[str, str]:
    mnemonic, _, operands = text.partition(" ")
    return mnemonic, operands


def _save_reg(text: str) -> str | None:
    """`stmw r26,8(r1)` -> 'stmw:r26'; `stw r0,36(r1)` -> 'stw:r0'; else None."""
    mnemonic, operands = _op(text)
    if mnemonic not in SAVE_OPS:
        return None
    parts = [x.strip() for x in operands.split(",")]
    if len(parts) != 2:
        return None
    reg, mem = parts
    hit = _MEM.match(mem)
    if not hit or hit.group(2) != "r1":
        return None
    return f"{mnemonic}:{reg}"


def _body_load(text: str) -> bool:
    mnemonic, operands = _op(text)
    if mnemonic not in LOAD_OPS:
        return False
    parts = [x.strip() for x in operands.split(",")]
    if len(parts) < 2:
        return False
    hit = _MEM.match(parts[-1])
    if not hit:
        return False
    return hit.group(2) not in ("r1", "r2")


def _prologue_window(insns: list[str], limit: int = 32) -> list[str]:
    """The header: stwu/mflr/cr-save plus the callee-save stores, ending at the first
    instruction that is neither.  A body load is exactly what ends it on a hoisted body,
    which is why the hoist test does not need a wider window."""
    out = []
    for text in insns[:limit]:
        mnemonic, _ = _op(text)
        if mnemonic in ("stwu", "mflr"):
            out.append(text)
            continue
        saved = _save_reg(text)
        if saved:
            out.append(text)
            continue
        if _body_load(text):
            out.append(text)   # a hoisted load sits here, before the callee-save block
            continue
        out.append(text)       # the first real body instruction ends the header
        break
    return out


def _callee_saves(region: list[str]) -> list[str]:
    """Save signature without the LR/CR saves: r0 is never a callee-save."""
    sig = []
    for t in region:
        hit = _save_reg(t)
        if not hit or hit.startswith("stwu"):
            continue
        if hit.split(":")[1] == "r0":
            continue                      # mflr's LR save, not a callee-save
        sig.append(hit)
    return sig


def _hoist(insns: list[str]) -> tuple[int, list[str], int]:
    """(loads before the first callee save, save signature, index of first callee save)."""
    region = _prologue_window(insns)
    first_save = len(region)
    for i, t in enumerate(region):
        hit = _save_reg(t)
        if hit and hit.startswith("stmw"):
            first_save = i
            break
        if hit and not hit.startswith("stwu") and hit.split(":")[1] != "r0":
            first_save = i
            break
    loads = [i for i, t in enumerate(region) if _body_load(t)]
    return sum(1 for i in loads if i < first_save), _callee_saves(region), first_save


def _first_div_hoist(ci: list[str], ri: list[str]) -> bool:
    """The first divergence is retail loading where the candidate stores a save.

    This catches the case the count test cannot: `m4:fn_8_508D0` hoists *one* load on each
    side but not the same one, so both counts are 1 and only the identity of the load differs.
    """
    for a, b in zip(ci, ri):
        if a == b:
            continue
        return _body_load(b) and _save_reg(a) is not None
    return False


def _save_shape(a: tuple[bool, list[str], int], b: tuple[bool, list[str], int]) -> bool:
    """True when one side saves with stmw and the other spells individual stores."""
    sa = any(x.startswith("stmw:") for x in a[1])
    sb = any(x.startswith("stmw:") for x in b[1])
    return sa != sb


_REGTOK = re.compile(r"\b(?:r|f|cr)\d+\b")


def _reg_fold(text: str) -> str:
    return _REGTOK.sub("R", text)


def _callee_reg(tok: str) -> bool:
    m = re.fullmatch(r"([rf])(\d+)", tok)
    if not m:
        return False
    n = int(m.group(2))
    return (m.group(1) == "r" and 13 <= n <= 31) or (m.group(1) == "f" and 14 <= n <= 31)


def _register_only(ci: list[str], ri: list[str]) -> tuple[int, int]:
    """(callee-saved home differences, structural differences).

    A home permutation renames a *callee-saved* register.  A scratch-register choice
    (`lwz r12` vs `lwz r5`) is the excluded `lis`/scratch class, so it is structural here -
    that is what keeps `m4:fn_8_2FB4` out of the launder queue.
    """
    if not ci or len(ci) != len(ri):
        return 0, 1
    rego = struct = 0
    for a, b in zip(ci, ri):
        if a == b:
            continue
        ma, oa = _op(a)
        mb, ob = _op(b)
        if ma != mb or _reg_fold(oa) != _reg_fold(ob):
            struct += 1
            continue
        ra = set(_REGTOK.findall(oa))
        rb = set(_REGTOK.findall(ob))
        moved = ra ^ rb
        if moved and all(_callee_reg(t) for t in moved):
            rego += 1
        else:
            struct += 1
    return rego, struct


def _recipe(unit: str, compiler: str | None) -> tuple[str, list[str]]:
    """Best recorded compiler/flags for a reltext unit; module defaults otherwise."""
    conn = sqlite3.connect(DB)
    row = conn.execute(
        "select compiler, flags from w_reltext_try where unit=? and pct is not null "
        "order by exact desc, pct desc, coalesce(length(flags),0) desc limit 1", (unit,)).fetchone()
    conn.close()
    comp = (row[0] if row and row[0] else None) or compiler or "GC/1.3"
    flags = (row[1].split() if row and row[1] else None) or \
        ["-O4,p", "-sdata", "0", "-sdata2", "0"]
    return comp, flags


def _rows(pct_min: float, only: str | None) -> list[dict]:
    conn = sqlite3.connect(DB)
    out = []
    for unit, src, pct, comp, flags in conn.execute(
            "select unit, src, pct, compiler, flags from w_mbsmall_residual "
            "where pct >= ? and pct < 100 and src is not null", (pct_min,)):
        out.append(dict(unit=unit, src=src, pct=pct, compiler=comp,
                        flags=(flags or "").split()))
    for unit, src, pct, comp in conn.execute(
            "select unit, source, pct, compiler from w_reltext_census "
            "where pct >= ? and pct < 100 and source is not null", (pct_min,)):
        c, f = _recipe(unit, comp)
        out.append(dict(unit=unit, src=src, pct=pct, compiler=c, flags=f))
    conn.close()
    if only:
        out = [r for r in out if r["unit"] == only]
    return out


def _cell(row: dict) -> dict:
    module, stem = _split(row["unit"])
    src = Path(row["src"])
    if not src.is_absolute():
        src = ROOT / src
    if not src.is_file():
        return dict(row, class_="missing", note="source missing", retail_saves="",
                    cand_saves="", bag=None, seq=None, register_only=None,
                    retail_hoist=None, cand_hoist=None, save_shape=None)
    outdir = SCRATCH / stem
    outdir.mkdir(parents=True, exist_ok=True)
    obj = outdir / f"{stem}.o"
    flags = row["flags"] or ["-O4,p", "-sdata", "0", "-sdata2", "0"]
    ok, log = M.build(src, obj, row["compiler"] or "GC/1.3", flags)
    if not ok:
        err = next((x for x in (log or "").splitlines() if "rror" in x), "no build")
        return dict(row, class_="no-compile", note=err.strip()[:120], retail_saves="",
                    cand_saves="", bag=None, seq=None, register_only=None,
                    retail_hoist=None, cand_hoist=None, save_shape=None)
    retail = M.unit_paths(module, stem)["retail"]
    ci, ri = _insns(obj), _insns(retail)
    try:
        res = insn_seq.analyse(ci, ri, 4)
        seq, bag = res["seq_ratio"], res["bag_ratio"]
        reg_only = res["register_only"]
    except Exception:  # noqa: BLE001
        seq = bag = None
        reg_only = None
    rh, rs, _ridx = _hoist(ri)
    ch, cs, _cidx = _hoist(ci)
    shape = _save_shape((rh, rs, 0), (ch, cs, 0))
    rego, struct = _register_only(ci, ri)
    reg_only = bool(rego >= 6 and struct <= 2 * rego)
    hoist = rh > ch or _first_div_hoist(ci, ri)
    home = reg_only
    if hoist and home:
        cls = "both"
    elif hoist or (shape and rh):
        cls = "prologue_hoist"
    elif shape and not hoist:
        cls = "save_shape"
    elif home:
        cls = "home_permutation"
    else:
        cls = "other"
    return dict(row, class_=cls, note="", retail_saves=" ".join(rs), cand_saves=" ".join(cs),
                bag=bag, seq=seq, register_only=int(reg_only),
                retail_hoist=int(rh), cand_hoist=int(ch),
                save_shape=int(bool(shape)), rego=rego, struct=struct)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--pct-min", type=float, default=1.0)
    ap.add_argument("--unit", default=None)
    ap.add_argument("--jobs", type=int, default=8)
    a = ap.parse_args()
    rows = _rows(a.pct_min, a.unit)
    if not rows:
        print("no census rows", file=sys.stderr)
        return 2
    os.environ.setdefault("MWCC_TMP", str(SCRATCH / "tmp"))
    (SCRATCH / "tmp").mkdir(parents=True, exist_ok=True)
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as pool:
        cells = list(pool.map(_cell, rows))
    conn = sqlite3.connect(DB, timeout=60)
    conn.execute(DDL)
    for stmt in _MIGRATE:
        try:
            conn.execute(stmt)
        except sqlite3.OperationalError:
            pass
    ts = time.time()
    conn.execute("delete from w_cgrule_scan where unit in (%s)"
                 % ",".join("?" * len({c['unit'] for c in cells})),
                 list({c['unit'] for c in cells}))
    for c in cells:
        conn.execute("insert or replace into w_cgrule_scan values "
                     "(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                     (ts, c["unit"], c["pct"], c["compiler"], " ".join(c["flags"]),
                      str(c["src"]), c["class_"], c["retail_hoist"], c["cand_hoist"],
                      c["save_shape"], c["bag"], c["seq"], c["register_only"],
                      c["retail_saves"], c["cand_saves"], c["note"],
                      c.get("rego"), c.get("struct")))
    conn.commit()
    counts = dict(conn.execute(
        "select class, count(*) from w_cgrule_scan group by class").fetchall())
    conn.close()
    print(f"{len(cells)} units scanned: " + ", ".join(f"{k}={v}" for k, v in sorted(counts.items())))
    for c in sorted(cells, key=lambda x: -(x["pct"] or 0)):
        print(f"  {c['pct']:6.2f}% {c['class_']:16s} {c['unit']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
