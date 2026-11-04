#!/usr/bin/env python3
"""Workbench for wave w_part3: dump retail asm, compile candidate sets, submit.

  dump   <unit>...            compact retail instruction list per unit
  check  <unit>...            compile /var/tmp/w_part3/src/<mod>__<stem>.c for each unit
                              with the first recipe that scores best; prints one line each
  diff   <unit>               divergence between last check's object and retail
  sub    <unit>...            submit the recorded recipes of these units as one manifest

Exit 0 when every unit in `check` is byte-exact.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

SRC = Path("/var/tmp/w_part3/src")
OBJ = Path("/var/tmp/w_part3/obj")
DB = ROOT / "scratch" / "data" / "project.db"
RECIPES = [
    ("GC/2.6", ["-O4,p"]),
    ("GC/1.3", ["-O4,p"]),
    ("GC/1.3.2", ["-O4,p"]),
    ("GC/1.2.5n", ["-O4,p"]),
    ("GC/2.6", ["-O4,p", "-opt", "off"]),
    ("GC/1.3", ["-O4,p", "-opt", "off"]),
    ("GC/2.6", ["-O4,p", "-opt", "nopropagation"]),
    ("GC/2.6", ["-O4,p", "-fp_contract", "off"]),
    ("GC/1.3", ["-O4,p", "-fp_contract", "off"]),
    ("GC/2.6", ["-O4,s"]),
    ("GC/1.3", ["-O4,s"]),
    ("GC/2.6", ["-O4,p", "-Cpp_exceptions", "on"]),
    ("GC/1.3", ["-O4,p", "-Cpp_exceptions", "on"]),
]


def paths(unit: str):
    mod, _, stem = unit.rpartition(":")
    if not stem:
        mod, stem = "main", unit
    asm = ROOT / "build" / "GF7E01" / (mod if mod != "main" else "") / "asm" / f"{stem}.s"
    if not asm.is_file():
        asm = ROOT / "build" / "GF7E01" / "asm" / f"{stem}.s"
    return mod, stem, asm


def dump(units):
    for u in units:
        mod, stem, asm = paths(u)
        if not asm.is_file():
            print(f"===== {u}  !no asm")
            continue
        t = asm.read_text()
        ins = []
        for line in t.splitlines():
            if line.startswith("/*"):
                ins.append(line.split("*/", 1)[1].strip())
            elif line.startswith(".L_"):
                ins.append(line.rstrip(":"))
        print(f"===== {u}  ({len([i for i in ins if not i.startswith('.L_')])*4} B)")
        print(" ; ".join(ins))


def candidate(u: str) -> Path:
    mod, stem, _ = paths(u)
    for ext in (".c", ".cp"):
        p = SRC / f"{mod}__{stem}{ext}"
        if p.is_file():
            return p
    return SRC / f"{mod}__{stem}.c"


def score_one(u: str, recipes=RECIPES):
    src = candidate(u)
    if not src.is_file():
        return None
    mod, stem, _ = paths(u)
    retail = M.unit_paths(mod, stem)["retail"]
    want = M.section_bytes(retail)
    obj = OBJ / f"{mod}__{stem}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    best = None
    for comp, flags in recipes:
        f = M.with_module_flags(mod, flags)
        ok, log = M.build(src, obj, comp, f)
        if not ok:
            continue
        got = M.section_bytes(obj)
        a_t, b_t = got.get(".text", b""), want.get(".text", b"")
        words = min(len(a_t), len(b_t)) // 4
        bad = sum(1 for i in range(words) if a_t[i * 4:i * 4 + 4] != b_t[i * 4:i * 4 + 4])
        if got == want:
            rec(u, "exact", comp, f, 100.0, str(src))
            return (u, 100.0, comp, f, True)
        key = bad + abs(len(a_t) - len(b_t)) // 4
        if best is None or key < best[0]:
            best = (key, comp, f, a_t, b_t, bad)
    if best is None:
        return (u, 0.0, "?", [], False)
    key, comp, f, a_t, b_t, bad = best
    pct = 100.0 * (min(len(a_t), len(b_t)) // 4 - bad) / max(1, len(b_t) // 4)
    rec(u, "best", comp, f, pct, str(src))
    # keep the best object for `diff`
    M.build(src, OBJ / f"{mod}__{stem}.o", comp, M.with_module_flags(mod, f))
    return (u, pct, comp, f, False, f"{len(a_t)}/{len(b_t)}B")


def rec(u, verdict, comp, flags, pct, src):
    try:
        c = sqlite3.connect(DB, timeout=30)
        c.execute("update w_part3_unit set verdict=?,compiler=?,flags=?,pct=?,src=? where unit=?",
                  (verdict, comp, " ".join(flags), pct, src, u))
        c.commit()
        c.close()
    except sqlite3.Error:
        pass


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd")
    ap.add_argument("units", nargs="*")
    a = ap.parse_args(argv)
    if a.cmd == "dump":
        dump(a.units)
        return 0
    if a.cmd == "check":
        allok = True
        for u in a.units:
            r = score_one(u)
            if r is None:
                print(f"{u}: no candidate")
                allok = False
                continue
            u, pct, comp, flags, exact, *extra = r
            tail = f" {extra[0]}" if extra else ""
            print(f"{u:26s} {'EXACT' if exact else '     '} {pct:6.2f} {comp:10s} {' '.join(flags)}{tail}")
            allok = allok and exact
        return 0 if allok else 1
    if a.cmd == "diff":
        for u in a.units:
            mod, stem, _ = paths(u)
            cand = OBJ / f"{mod}__{stem}.o"
            retail = M.unit_paths(mod, stem)["retail"]
            ia, ib = D.instructions(cand), D.instructions(retail)
            import difflib
            sm = difflib.SequenceMatcher(a=ia, b=ib, autojunk=False)
            n = 0
            for tag, i1, i2, j1, j2 in sm.get_opcodes():
                if tag == "equal":
                    continue
                n += 1
                lo = max(0, j1 - 1)
                print(f"@{j1*4:04X} R:{' | '.join(ib[lo:j2])}")
                print(f"      C:{' | '.join(ia[max(0,i1-1):i2])}")
            if n == 0:
                print(f"{u}: streams identical")
        return 0
    if a.cmd == "sub":
        c = sqlite3.connect(DB)
        entries = []
        for u in a.units:
            row = c.execute("select compiler,flags,src from w_part3_unit where unit=?", (u,)).fetchone()
            if not row or not row[0]:
                print(f"{u}: no recipe recorded")
                continue
            entries.append({"unit": u, "src": row[2], "compiler": row[0],
                            "flags": row[1].split()})
        man = Path("/var/tmp/w_part3") / f"manifest_{int(time.time())}.json"
        man.write_text(json.dumps(entries, indent=1) + "\n")
        print(f"{len(entries)} entries -> {man}")
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "integrate.py"), "--submit",
                            str(man), "--wave", "w_part3"], capture_output=True, text=True)
        print(r.stdout[-1500:], r.stderr[-1500:])
        return r.returncode
    raise SystemExit("unknown cmd")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
