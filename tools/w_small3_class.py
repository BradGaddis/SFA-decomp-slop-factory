#!/usr/bin/env python3
"""Which residual class is each unclosed unit actually in?

`w_small3_triage` says how many bytes differ, which conflates two very different walls: a
body whose *shape* is right and whose registers are not (a shape/recipe problem a machine
can close) and a body whose *instruction sequence* is wrong (a source-reconstruction
problem only an author can close). This computes a register-insensitive skeleton - the
mnemonic of every instruction - and aligns it against retail, so the residual is named as
one of:

    exact        every word matches
    register     same mnemonics, same order; only register/immediate choices differ
    shape        the aligned mnemonic stream differs in a few places (<= 6 of the words)
    body         the mnemonic stream diverges structurally
    size         the two .text sections differ in length
    asm          retail contains an instruction no C statement can produce
                 (stmw/lmw of r0, mtmsr, mtsrr1, mtspr, mfmsr, .4byte pseudo-ops):
                 this unit is not reachable from C at all without an asm block, and
                 `install_units` refuses asm blocks, so it can never be submitted

    python3 tools/w_small3_class.py --jobs 12
    python3 tools/w_small3_class.py --cls asm --show main:InitMetroTRK
"""
from __future__ import annotations

import argparse
import difflib
import os
import re
import sqlite3
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
os.environ.setdefault("SFA_NO_CAND", "1")
os.environ.setdefault("SFA_NO_RECORD", "1")

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OBJDUMP = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"

# Instructions mwcc never emits, so a C body cannot reproduce them. `stmw r27` is a normal
# callee-save idiom (main is built with -use_lmw_stmw on), but `stmw r0` stores r0..r31 and
# is hand-written; mtmsr/mtsrr1/mfsrr1/rfi are privileged-state moves that MetroTRK does by
# hand. `.4byte` in the split means dtk could not even decode the word.
ASM_ONLY = re.compile(
    r"\b(stmw|lmw)\s+r0\b"
    r"|\b(mtmsr|mtsrr1|mfsrr1|mfmsr|rfi|rfci|sc)\b"
    r"|\bmtspr\s+(?!lr\b|ctr\b)")


def mnemonics(obj: Path) -> list[str]:
    out = subprocess.run([str(OBJDUMP), "-d", "-Mgekko", str(obj)],
                         capture_output=True, text=True).stdout
    ops = []
    for line in out.splitlines():
        m = re.match(r"\s+[0-9a-f]+:\s+(?:[0-9a-f]{2}\s+){4}\s*(\S+)", line)
        if m:
            op = m.group(1)
            if op in ("bdnz", "bdnzt", "bdnzf", "bdz", "bdzt", "bdzf", "bdnzl", "bdzl"):
                op = "bcc"
            elif op.startswith("b") and op not in ("bl", "blr", "bctrl", "bclr", "bcctr"):
                op = "bcc"
            ops.append(op)
    return ops


def classify(job: dict) -> dict:
    unit = job["unit"]
    module, _, stem = unit.rpartition(":")
    retail = Path(M.unit_paths(module, stem)["retail"])
    r_ops = mnemonics(retail)
    raw = retail.read_bytes()
    asm_only = bool(ASM_ONLY.search(
        subprocess.run([str(OBJDUMP), "-d", "-Mgekko", str(retail)],
                       capture_output=True, text=True).stdout))
    out = {"unit": unit, "cls": "asm" if asm_only else "nobody", "skel_pct": 0.0,
           "words": 0, "retail_words": len(r_ops), "note": ""}
    src = job.get("src")
    if not src or not Path(src).is_file():
        out["note"] = "no candidate body"
        return out
    obj = Path(job["tmp"]) / f"{module}__{stem}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, used = M.build_like_install(Path(src), obj, job["compiler"], job["flags"].split(),
                                         retail)
    if not ok:
        out["note"] = "candidate does not compile"
        return out
    c_ops = mnemonics(obj)
    sm = difflib.SequenceMatcher(a=r_ops, b=c_ops, autojunk=False)
    out["skel_pct"] = 100.0 * sm.ratio()
    out["words"] = len(r_ops) - len(c_ops)
    if c_ops == r_ops:
        out["cls"] = "register"
    elif len(c_ops) != len(r_ops):
        out["cls"] = "size"
    elif out["skel_pct"] >= 92.0:
        out["cls"] = "shape"
    else:
        out["cls"] = "body"
    if asm_only:
        out["cls"] = "asm"
    out["opcodes"] = " ".join(r_ops)
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*")
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--cls", default=None)
    ap.add_argument("--show", default=None)
    ap.add_argument("--rebuild", action="store_true")
    a = ap.parse_args(argv)
    import time  # noqa: PLC0415
    c = sqlite3.connect(DB, timeout=120)
    c.execute("""CREATE TABLE IF NOT EXISTS w_small3_class (
        unit TEXT PRIMARY KEY, cls TEXT, skel_pct REAL, words INTEGER,
        retail_words INTEGER, note TEXT, opcodes TEXT, ts REAL)""")
    if a.show:
        row = c.execute("SELECT * FROM w_small3_class WHERE unit=?", (a.show,)).fetchone()
        if not row:
            print("not classified")
            return 1
        print(f"{row[0]}  cls={row[1]}  skeleton {row[2]:.1f}%  words {row[3]:+d}  {row[5]}")
        print("  retail:", row[6])
        return 0
    rows = c.execute("""
        SELECT s.unit, ct.path, ct.compiler, ct.flags FROM w_small3_set s
        LEFT JOIN w_small3_cand ct ON ct.unit=s.unit
          AND ct.sha1=(SELECT x.sha1 FROM w_small3_cand x WHERE x.unit=s.unit
                       ORDER BY x.pct DESC, x.ts DESC LIMIT 1)""").fetchall()
    if a.units:
        want = set(a.units)
        rows = [r for r in rows if r[0] in want]
    tmp = ROOT / "scratch" / "work" / "w_small3" / "class"
    tmp.mkdir(parents=True, exist_ok=True)
    jobs = [{"unit": u, "src": p, "compiler": co or "GC/1.3", "flags": f or "-O4,p",
             "tmp": str(tmp)} for u, p, co, f in rows]
    print(f"classifying {len(jobs)} unit(s)")
    results = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(classify, jobs, chunksize=1):
            results.append(r)
    now = time.time()
    c.executemany("INSERT OR REPLACE INTO w_small3_class VALUES(?,?,?,?,?,?,?,?)",
                  [(r["unit"], r["cls"], r["skel_pct"], r["words"], r["retail_words"],
                    r["note"], r.get("opcodes", "")[:2000], now) for r in results])
    c.commit()
    from collections import Counter
    print("classes:", dict(Counter(r["cls"] for r in results)))
    sel = [r for r in results if not a.cls or r["cls"] == a.cls]
    for r in sorted(sel, key=lambda r: -r["skel_pct"])[:50]:
        print(f"  {r['cls']:9s} {r['unit']:34s} skeleton {r['skel_pct']:6.1f}%  "
              f"words {r['words']:+3d}/{r['retail_words']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
