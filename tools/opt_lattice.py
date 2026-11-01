#!/usr/bin/env python3
"""Sweep mwcc's real -opt lattice against a unit and report *two* numbers per cell.

`fam_probe.py` ranks source spellings by instruction distance. This answers the
orthogonal question: for a fixed source, which compiler option set reproduces both
the retail instruction *body* and the retail *address shape*? For the interior-base
family (retail `addi rD,rBase,K` + small displacements) a single distance number
cannot separate "base materialised, body wrong" from "body exact, base folded", so
every cell reports:

    cost   alignment distance (insert+delete+replace) against retail .text
    base   fraction of retail's positive-offset `addi rt,ra,simm` patterns that the
           candidate also contains (opcode+immediate match, registers ignored)
    size   candidate bytes / retail bytes
    reloc  whether the relocation list matches

The option sets are named axes so the result table reads as a measurement of the
*axis*, not of a bag of flags. -opt display is checked for each axis entry: mwcc
silently accepts an unknown suboption with exit 0, and a cell that measured the
default would otherwise look like a real negative.

    python3 tools/opt_lattice.py --unit m2:fn_6_D830 --source s.c --axis level
    python3 tools/opt_lattice.py --list-axis
    python3 tools/opt_lattice.py --report            # every stored cell, grouped

Results are stored in scratch/data/project.db:optlattice, so a later pass reads the
matrix instead of recompiling it.
"""
from __future__ import annotations

import argparse
import itertools
import re
import json
import os
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "optlattice"
WIBO = ROOT / "build" / "tools" / "bin" / "wibo"
COMPILERS = ROOT / "build" / "tools" / "compilers"

# --- axes -------------------------------------------------------------------
# Each axis is a list of (label, extra flags). The base flag list from match.CFLAGS
# already contains -O4,p, so an axis entry that names -opt is an override of it.
SPEED = "speed"
SCHED = "schedule"

AXES: dict[str, list[tuple[str, list[str]]]] = {}


def _axis(name: str, cells: list[tuple[str, list[str]]]) -> None:
    AXES[name] = cells


def _lvl(L: int, peep: bool = True, sched: bool = True, extra: str = "") -> list[str]:
    words = [SPEED, f"level={L}"]
    if peep:
        words.append("peephole")
    if sched:
        words.append(SCHED)
    if extra:
        words += extra.split(",")
    return ["-opt", ",".join(words)]


# Axis 1: the level number itself, with and without the peephole pass, scheduling on.
_axis("level", [(f"L{L}{'p' if p else 'n'}",
                 _lvl(L, peep=p)) for L in range(5) for p in (True, False)])

# Axis 2: the complement of the level ladder - start at level 1 (which materialises an
# interior base on 1.3) and re-enable the named passes one at a time, keeping CSE off.
_ORDER = ["propagation", "deadcode", "deadstore", "lifetimes", "strength", "loop"]
_cells = [("L1-base", _lvl(1))]
_acc: list[str] = []
for w in _ORDER:
    _acc.append(w)
    _cells.append((f"L1+{w}", _lvl(1, extra=",".join(_acc))))
_cells.append(("L1+all", _lvl(1, extra=",".join(_ORDER))))
_axis("enable", _cells)

# Axis 3: the project's default (-O4,p) with each named pass disabled, singly and in
# the pairs that the folded-base hypothesis names first.
_axis("disable", [("O4p", ["-O4,p"])] + [
    (f"O4p-no{w}", _lvl(4, extra=f"no{w}"))
    for w in ["commonsubs", "propagation", "deadcode", "deadstore", "lifetimes",
              "loop", "strength", "peephole", "schedule"]
] + [
    ("O4p-no-cse-prop", _lvl(4, extra="nocommonsubs,nopropagation")),
    ("O4p-no-cse-life", _lvl(4, extra="nocommonsubs,nolifetimes")),
    ("O4p-no-cse-peep", _lvl(4, extra="nocommonsubs,nopeephole")),
])

# Axis 4: the "commonsubs off" family at each level, which separates "CSE off" from
# "optimisation level low" (the two explanations the playbook conflates).
_axis("nocse", [(f"L{L}-nocse{'p' if p else 'n'}", _lvl(L, peep=p, extra="nocommonsubs"))
                for L in range(1, 5) for p in (True, False)])

# Axis 5: orthogonal code-generation axes applied to the default build.
_axis("orthogonal", [("O4p", ["-O4,p"])] + [
    (label, ["-O4,p", *flags]) for label, flags in [
        ("pool-off", ["-pool", "off"]),
        ("common-on", ["-common", "on"]),
        ("align-mac68k", ["-align", "mac68k"]),
        ("align-array", ["-align", "array"]),
        ("func-align16", ["-func_align", "16"]),
        ("inline-off", ["-inline", "off"]),
        ("inline-all", ["-inline", "all"]),
        ("inline-deferred", ["-inline", "deferred"]),
        ("no-lmw", ["-use_lmw_stmw", "off"]),
        ("str-noreuse", ["-str", "noreuse"]),
        ("fp-contract-off", ["-fp_contract", "off"]),
        ("sdata-0", ["-sdata", "0"]),
        ("sdata2-0", ["-sdata2", "0"]),
    ]
])

# Axis 6: the same two decisive cells at every installed GC compiler - the cliff is
# a version boundary claim, so it must be measured per version, not once.
_axis("version", [("O4p", ["-O4,p"]), ("L1p", _lvl(1)), ("L3-nocse", _lvl(3, extra="nocommonsubs"))])

ALL_AXES = list(AXES)


# --- measurement ------------------------------------------------------------
_ADDI = 14
_ALIGN = re.compile(r"^@@ retail\[(\d+):(\d+)\] candidate\[(\d+):(\d+)\] (\w+)")


def _words(obj: Path) -> list[int]:
    text = D._text(obj)
    return [int.from_bytes(text[i:i + 4], "big") for i in range(0, len(text) - 3, 4)]


def _addi_shape(words: list[int]) -> set[int]:
    """Positive-offset addi immediates (base materialisation fingerprints)."""
    return {(w & 0xFFFF) for w in words
            if (w >> 26) == _ADDI and ((w & 0xFFFF) & 0x8000) == 0
            and ((w >> 21) & 0x1F) != 1 and (w & 0xFFFF) >= 8}


def base_hit(cand: Path, retail: Path) -> tuple[int, int]:
    r = _addi_shape(_words(retail))
    if not r:
        return (0, 0)
    c = _addi_shape(_words(cand))
    return (len(r & c), len(r))


def display(flags: list[str], compiler: str, work: Path) -> str:
    src = work / "h.c"
    if not src.is_file():
        src.parent.mkdir(parents=True, exist_ok=True)
        src.write_text("int f(int *p,int n){int s=0,i;for(i=0;i<n;i++)s+=p[i]*3;return s;}\n")
    obj = work / f"display_{abs(hash(tuple(flags))) % 10**8}.o"
    env = dict(os.environ, TMPDIR=str(work))
    import subprocess
    p = subprocess.run([str(WIBO), str(COMPILERS / compiler / "mwcceppc.exe"),
                        "-nodefaults", "-proc", "gekko", "-c", "-opt", "display",
                        *flags, "-o", str(obj), str(src)],
                       capture_output=True, text=True, env=env)
    lines = [l.strip() for l in (p.stdout + p.stderr).splitlines() if l.strip().startswith("-")]
    return "; ".join(l[2:].strip() for l in lines)


def cell(job: dict) -> dict:
    src, compl, flags, label, axis, unit, retail = (
        job["src"], job["compiler"], job["flags"], job["label"], job["axis"],
        job["unit"], job["retail"])
    safe = "".join(c if c.isalnum() or c in "-_" else "_" for c in label)
    obj = OUT / "obj" / f"{unit.replace(':', '_')}_{compl.replace('/', '_')}_{safe}.o"
    ok, log = M.build(src, obj, compl, flags)
    rec = {"unit": unit, "axis": axis, "label": label, "compiler": compl,
           "flags": " ".join(flags), "source": str(src)}
    if not ok:
        rec.update(compile=False, error=(log.strip().splitlines() or [""])[-1][:160])
        return rec
    d = D.diff(obj, retail, 400)
    cost = 0
    for line in D.align(obj, retail, 1).splitlines():
        m = _ALIGN.match(line)
        if not m:
            continue
        r0, r1, c0, c1 = (int(m.group(i)) for i in (1, 2, 3, 4))
        kind = m.group(5)
        if kind == "replace":
            cost += max(r1 - r0, c1 - c0)
        elif kind == "insert":
            cost += c1 - c0
        else:
            cost += r1 - r0
    hit, tot = base_hit(obj, retail)
    rec.update(compile=True, cost=cost, diff=d["difference_count"],
               size=d["candidate_bytes"], retail_size=d["retail_bytes"],
               reloc=bool(d["relocations_equal"]), base_hit=hit, base_total=tot)
    return rec


def store(records: list[dict]) -> None:
    con = sqlite3.connect(DB)
    con.execute("""create table if not exists optlattice(
        ts real, unit text, axis text, label text, compiler text, flags text,
        source text, compile int, cost int, diff int, size int, retail_size int,
        reloc int, base_hit int, base_total int, error text,
        primary key(unit, axis, label, compiler))""")
    import time
    for r in records:
        con.execute("""insert or replace into optlattice values(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)""",
                    (time.time(), r["unit"], r["axis"], r["label"], r["compiler"],
                     r["flags"], r["source"], int(r.get("compile", 0)), r.get("cost"),
                     r.get("diff"), r.get("size"), r.get("retail_size"),
                     int(r.get("reloc", 0)), r.get("base_hit"), r.get("base_total"),
                     r.get("error")))
    con.commit()
    con.close()



def axes_report(unit_filter: str | None, compiler: str) -> int:
    """Per-axis effect counts: improves / neutral / worsens against the project default.

    The default cell is the first -O4,p row of the `disable` axis at `compiler`. An axis
    "improves" a unit when its best cell has a smaller alignment cost than the default,
    "worsens" when every cell is worse, and "materialises" when any cell reproduces the
    retail interior-base immediates. Counting per axis (not per flag set) is what tells a
    later pass whether the axis is worth another run.
    """
    con = sqlite3.connect(DB)
    con.row_factory = sqlite3.Row
    sql = "select * from optlattice where compile=1 and compiler=?"
    args: tuple = (compiler,)
    if unit_filter:
        sql += " and unit=?"
        args += (unit_filter,)
    rows = [dict(r) for r in con.execute(sql, args)]
    con.close()
    units = sorted({r["unit"] for r in rows})
    base = {}
    for r in rows:
        if r["axis"] == "disable" and r["label"] == "O4p":
            base[r["unit"]] = r["cost"]
    axes = []
    for r in rows:
        if r["axis"] not in axes:
            axes.append(r["axis"])
    print(f"compiler {compiler}; baseline = -O4,p; units {len(units)}")
    print(f"{'axis':11s} {'improves':>8s} {'neutral':>8s} {'worsens':>8s} "
          f"{'materialises':>13s} {'best cell (unit: label cost size base)'}")
    for a in axes:
        imp = neu = wor = mat = 0
        best = None
        for u in units:
            cells = [r for r in rows if r["axis"] == a and r["unit"] == u]
            if not cells:
                continue
            top = min(cells, key=lambda r: (r["cost"] if r["cost"] is not None else 10**6,
                                            r["size"] or 10**6))
            b = base.get(u)
            if b is not None and top["cost"] is not None:
                if top["cost"] < b:
                    imp += 1
                elif top["cost"] > b:
                    wor += 1
                else:
                    neu += 1
            if any(r["base_hit"] for r in cells):
                mat += 1
            if best is None or (top["cost"], top["size"]) < (best[1], best[2]):
                best = (f"{u}:{top['label']}", top["cost"], top["size"], top["base_hit"],
                        top["base_total"])
        print(f"{a:11s} {imp:8d} {neu:8d} {wor:8d} {mat:13d} "
              f"{best[0]} cost={best[1]} size={best[2]} base={best[3]}/{best[4]}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit")
    ap.add_argument("--source")
    ap.add_argument("--axis", action="append", default=[])
    ap.add_argument("--compiler", action="append", default=[])
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--list-axis", action="store_true")
    ap.add_argument("--report", nargs="?", const="*")
    ap.add_argument("--axes-report", nargs="?", const="*")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--no-display", action="store_true")
    ap.add_argument("--retail", help="override the retail object (probe/control units)")
    args = ap.parse_args(argv)

    if args.list_axis:
        for name, cells in AXES.items():
            print(f"{name}: {len(cells)} cells")
            for label, flags in cells:
                print(f"   {label:20s} {' '.join(flags)}")
        return 0

    if args.axes_report:
        return axes_report(None if args.axes_report == "*" else args.axes_report,
                           (args.compiler or ["GC/1.3"])[0])

    if args.report:
        con = sqlite3.connect(DB)
        con.row_factory = sqlite3.Row
        q = "select * from optlattice"
        rows = list(con.execute(q + (" where unit=?" if args.report != "*" else ""),
                                ((args.report,) if args.report != "*" else ())))
        con.close()
        if args.json:
            print(json.dumps([dict(r) for r in rows], indent=1))
            return 0
        for r in sorted(rows, key=lambda r: (r["unit"], r["axis"], r["label"], r["compiler"])):
            print(f"{r['unit']:22s} {r['axis']:10s} {r['label']:18s} "
                  f"{r['compiler']:11s} cost={str(r['cost']):<4} diff={str(r['diff']):<4} "
                  f"size={r['size']}/{r['retail_size']} base={r['base_hit']}/{r['base_total']} "
                  f"reloc={r['reloc']}")
        return 0

    if not args.unit or not args.source:
        raise SystemExit("need --unit and --source")
    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    retail = Path(args.retail) if args.retail else Path(M.unit_paths(module, stem)["retail"])
    if not retail.is_file():
        raise SystemExit(f"no retail object: {retail}")
    src = Path(args.source).resolve()
    axes = args.axis or ALL_AXES
    compilers = args.compiler
    if not compilers or "all" in compilers:
        compilers = sorted("GC/" + p.name for p in COMPILERS.joinpath("GC").iterdir()
                           if p.is_dir() and (p / "mwcceppc.exe").is_file())
    flagsets = []
    for a in axes:
        if a not in AXES:
            raise SystemExit(f"unknown axis {a}")
        flagsets += [(a, l, f) for l, f in AXES[a]]
    jobs = [{"unit": args.unit, "src": src, "compiler": c, "flags": f, "label": l,
             "axis": a, "retail": retail}
            for c in compilers for a, l, f in flagsets]
    OUT.mkdir(parents=True, exist_ok=True)
    os.environ["MWCC_TMP"] = str(OUT / "tmp")
    with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        recs = list(pool.map(cell, jobs))
    store(recs)
    if not args.no_display:
        seen = {}
        for a, l, f in flagsets:
            key = (a, l)
            if key in seen:
                continue
            seen[key] = display(f, compilers[0], OUT / "tmp")
            recs.append({"unit": args.unit, "axis": a, "label": l, "compiler": compilers[0],
                         "flags": " ".join(f), "source": str(src), "compile": True,
                         "error": None, "display": seen[key]})
        # record the effective set in the same row
        con = sqlite3.connect(DB)
        con.execute("create table if not exists optlattice_display(unit text, compiler text,"
                    " axis text, label text, effective text, primary key(unit,axis,label,compiler))")
        for a, l, f in flagsets:
            con.execute("insert or replace into optlattice_display values(?,?,?,?,?)",
                        (args.unit, compilers[0], a, l, seen[(a, l)]))
        con.commit()
        con.close()
    rows = [r for r in recs if r["axis"] and "cost" in r]
    for r in sorted(rows, key=lambda r: ((r["cost"] if r.get("cost") is not None else 10**6),
                                         r.get("size", 0))):
        print(f"{r['axis']:10s} {r['label']:18s} {r['compiler']:11s} "
              f"cost={r['cost']:<4} diff={r['diff']:<4} size={r['size']}/{r['retail_size']} "
              f"base={r['base_hit']}/{r['base_total']} "
              f"{'EXACT' if r['diff'] == 0 and r['reloc'] else ('reloc-ok' if r['reloc'] else '')}")
    fails = [r for r in recs if not r.get("compile", True)]
    for r in fails:
        print(f"FAIL {r['axis']:10s} {r['label']:18s} {r['compiler']:11s} {r.get('error')}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
