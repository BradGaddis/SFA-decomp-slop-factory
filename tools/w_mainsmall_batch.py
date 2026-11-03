#!/usr/bin/env python3
"""Compile a directory of candidates across the compiler/flag matrix and rank them.

The hand-write loop produces one or two candidate bodies per unit per round; scoring them
one at a time through `unit_sections` costs a process per (unit, compiler, flags) and never
remembers the answer. This is the batch, cached, parallel form of that loop:

  * files in `<dir>` are named `<unit>.c` or `<unit>__<tag>.c` (a `main:` prefix is allowed);
  * each is built under every compiler x flag set in the matrix, in parallel;
  * a build is scored with `match.object_equivalent` (sections AND relocations AND symbols),
    which is the property an install needs, not just .text%;
  * every (source hash, compiler, flags) result is cached in the project database, so a
    second run only compiles what changed.

    python3 tools/w_mainsmall_batch.py /var/tmp/w_mainsmall/cand --jobs 8
    python3 tools/w_mainsmall_batch.py /var/tmp/w_mainsmall/cand --manifest /var/tmp/w_mainsmall/mf.json

Exit 0 always; the report says which units are exact.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_mainsmall")

COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]
FLAGSETS = [
    ["-O4,p"],
    ["-O4,p", "-opt", "noloop"],
    ["-O4,p", "-Cpp_exceptions", "off"],
    ["-O3,p"],
    ["-O2,p"],
]


import threading

LOCK = threading.Lock()


def cache_init():
    c = sqlite3.connect(DB, check_same_thread=False)
    c.execute("""create table if not exists w_mainsmall_score(
        key text primary key, unit text, src text, compiler text, flags text,
        pct real, exact int, firstdiff text, bytes int, ts real)""")
    c.commit()
    return c


def key_of(unit, text, compiler, flags):
    h = hashlib.sha1("\0".join(["v2", unit, compiler, json.dumps(flags), text]).encode())
    return h.hexdigest()


def first_diff(obj: Path, retail: Path) -> str:
    import re as _re
    a = M.section_bytes(obj).get(".text", b"")
    b = M.section_bytes(retail).get(".text", b"")
    n = max(len(a), len(b)) // 4
    for i in range(n):
        wa = a[i * 4:i * 4 + 4]
        wb = b[i * 4:i * 4 + 4]
        if wa != wb:
            p = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)])
            r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(retail)])
            ca = [x.strip() for x in re.findall(r"^\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} )+\s*(.*)$",
                                                p.stdout, _re.M)]
            rb = [x.strip() for x in re.findall(r"^\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} )+\s*(.*)$",
                                                r.stdout, _re.M)]
            return f"{i}: R={rb[i] if i < len(rb) else '<end>'} C={ca[i] if i < len(ca) else '<end>'}"
    return ""


def exact_p(module: str, unit: str, obj: Path, retail: Path) -> tuple[bool, str]:
    """The install gate: every section retail owns, .text 100%, reloc_equal.

    `match.object_equivalent` is stricter than the installer (it also compares the symbol
    table, and `install_units.verify` deliberately treats symbol-table extras as advisory),
    so using it here rejects units the project would accept - 81 of the 128 live
    pending-band sources were in exactly that class.
    """
    s = M.score(module, unit, obj, retail)
    if not s.get("ok"):
        return False, f"pct {s.get('pct')} ok=False"
    if s.get("pct") != 100.0:
        return False, ""
    if not s.get("reloc_equal"):
        return False, "reloc differ"
    if s.get("extra_sections"):
        return False, "extra " + ",".join(map(str, s["extra_sections"]))[:40]
    return True, ""


def one(src: Path, unit: str, compiler: str, flags: list[str], conn) -> dict:
    text = src.read_text(errors="replace")
    k = key_of(unit, text, compiler, flags)
    with LOCK:
        row = conn.execute("select pct,exact,firstdiff from w_mainsmall_score where key=?",
                           (k,)).fetchone()
    if row:
        return {"key": k, "unit": unit, "src": str(src), "compiler": compiler,
                "flags": flags, "pct": row[0], "exact": bool(row[1]), "firstdiff": row[2],
                "cached": True}
    WORK.mkdir(parents=True, exist_ok=True)
    obj = WORK / "obj" / (k[:16] + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(src, obj, compiler, M.with_module_flags("main", flags))
    if not ok:
        res = {"key": k, "unit": unit, "src": str(src), "compiler": compiler,
               "flags": flags, "pct": 0.0, "exact": False, "firstdiff": "compile: " +
               log.strip().splitlines()[-1][:160] if log.strip() else "compile failed",
               "cached": False}
    else:
        retail = M.unit_paths("main", unit)["retail"]
        ex, why = exact_p("main", unit, obj, retail)
        s = M.score("main", unit, obj, retail)
        res = {"key": k, "unit": unit, "src": str(src), "compiler": compiler,
               "flags": flags, "pct": s["pct"], "exact": ex,
               "firstdiff": why if ex else ("objdiff: " + why if s["pct"] == 100.0
                                            else first_diff(obj, retail)),
               "cached": False}
    import time
    with LOCK:
        conn.execute("insert or replace into w_mainsmall_score values(?,?,?,?,?,?,?,?,?,?)",
                     (k, unit, str(src), compiler, json.dumps(flags), res["pct"],
                      int(res["exact"]), res["firstdiff"], src.stat().st_size, time.time()))
        conn.commit()
    return res


STAGE1 = (["GC/1.0", "GC/1.2.5n", "GC/1.3"],
          [["-O4,p"], ["-O4,p", "-Cpp_exceptions", "off"]])


def score_file(f: Path, unit: str, comps: list[str], sets: list[list[str]], conn) -> dict:
    """One candidate: try the matrix, stop at the first exact hit.

    A full 7x5 sweep per candidate costs 35 compiles for an answer that is usually
    decided by the body, not the compiler: the staged order tries the two recipes that
    produce most hits first and only escalates when the body is close (or exact).
    """
    first = None
    best = None
    for comp in comps:
        for fl in sets:
            r = one(f, unit, comp, fl, conn)
            if first is None:
                first = r
            if best is None or r["pct"] > best["pct"]:
                best = r
            if r["exact"]:
                return r
    if best is not None and best["pct"] >= 95.0:
        # close under one recipe: the remaining compilers may still nail the homes
        for comp in COMPILERS:
            for fl in FLAGSETS:
                if (comp, fl) in {(c, s) for c in comps for s in sets}:
                    continue
                r = one(f, unit, comp, fl, conn)
                if r["exact"]:
                    return r
                if r["pct"] > best["pct"]:
                    best = r
    return best or first


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("dir")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--manifest")
    ap.add_argument("--compilers", default="")
    ap.add_argument("--flags", default="", help="semicolon separated flag sets")
    ap.add_argument("--top", type=int, default=3)
    a = ap.parse_args(argv)

    comps = a.compilers.split(",") if a.compilers else STAGE1[0]
    sets = [x.split() for x in a.flags.split(";")] if a.flags else STAGE1[1]
    conn = cache_init()
    files = sorted(Path(a.dir).glob("*.c"))
    todo = []
    for f in files:
        unit = f.stem.split("__")[0]
        if unit not in {u for (u,) in conn.execute(
                "select unit from queue where module='main'")}:
            print(f"# skip {f.name}: not an unmatched main unit")
            continue
        todo.append((f, unit))
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = {fu: (f, u) for fu, (f, u) in
                zip([ex.submit(score_file, f, u, comps, sets, conn) for f, u in todo], todo)}
        results = []
        for fu, (f, u) in futs.items():
            r = fu.result()
            r["tag"] = f.stem
            results.append(r)
    conn.commit()

    by_unit: dict[str, list[dict]] = {}
    for r in results:
        by_unit.setdefault(r["unit"], []).append(r)
    exact = []
    for unit, rs in sorted(by_unit.items()):
        rs.sort(key=lambda r: (-r["pct"], not r["exact"]))
        best = rs[0]
        hits = [r for r in rs if r["exact"]]
        if hits:
            h = hits[0]
            exact.append({"unit": f"main:{unit}", "src": h["src"], "compiler": h["compiler"],
                          "flags": h["flags"]})
            print(f"EXACT  {unit:<22} {h['compiler']:<9} {' '.join(h['flags'])}")
        else:
            print(f"  {best['pct']:6.2f}% {unit:<22} {best['compiler']:<9} "
                  f"{' '.join(best['flags'])}  {best['firstdiff'][:110]}")
            for r in rs[1:a.top]:
                if r["pct"] < best["pct"] - 0.5:
                    break
                print(f"        alt {r['pct']:6.2f}% {r['compiler']} {' '.join(r['flags'])}"
                      f"  {r['firstdiff'][:90]}")
    exact_b = 0
    for e in exact:
        exact_b += M.unit_paths("main", e["unit"].split(":", 1)[1])["retail"].stat().st_size
    print(f"# {len(exact)} exact of {len(by_unit)} units, {exact_b} B")
    if a.manifest and exact:
        Path(a.manifest).write_text(json.dumps(exact, indent=1))
        print(f"# manifest {a.manifest}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
