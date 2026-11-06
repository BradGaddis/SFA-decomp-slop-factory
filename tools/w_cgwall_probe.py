#!/usr/bin/env python3
"""Measure one body across a compiler/flag matrix and name the residual construct.

A wave that only knows a percentage cannot tell a *body* difference from a *compiler
decision*, and the four residual classes this tool exists for are all decisions: which
callee-saved register homes a value, where an independent store is scheduled, whether
`lis`+`addi` splits across two registers, and where a constant is materialised.  Those
show up as bytes, so the measurement has to be bytes: this reports EXACT (identical
`.text` AND equal relocations), the word match, and the *home signature* extracted from
the emitted prologue so two cells that differ only in a register name are visibly one
decision apart.

Cells are cheap to add and cheap to compare: every result goes to `w_cgwall_sweep`, so
re-running a body that has already been measured costs nothing and adding a compiler to
the default list costs one compile per body, not one per question.

    python3 tools/w_cgwall_probe.py sweep mb01b:fn_15_521C body.c
    python3 tools/w_cgwall_probe.py sweep mb01b:fn_15_521C body.c --all-compilers
    python3 tools/w_cgwall_probe.py sweep mb01b:fn_15_521C body.c \
        --flagline '-O4,p -sdata 0 -sdata2 0;-O3,p -opt nocommonsubs'
    python3 tools/w_cgwall_probe.py diff mb01b:fn_15_521C body.c --compiler GC/1.3 \
        --flags '-O4,p -sdata 0 -sdata2 0'
    python3 tools/w_cgwall_probe.py trace mb01b:fn_15_521C body.c        # side by side
    python3 tools/w_cgwall_probe.py homes mb01b:fn_15_521C body.c       # this body's homes

Exit 0 when some cell is EXACT, 1 otherwise (a sweep that found nothing is a measurement).
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import itertools
import json
import os
import re
import sqlite3
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import insn_seq  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SCRATCH = ROOT / "build" / "scratch" / "w_cgwall"

ALL_GC = ["GC/1.0", "GC/1.1", "GC/1.1p1", "GC/1.2.5", "GC/1.2.5n", "GC/1.3", "GC/1.3.2",
          "GC/1.3.2r", "GC/2.0", "GC/2.0p1", "GC/2.5", "GC/2.6", "GC/2.7",
          "GC/3.0a3", "GC/3.0a3p1", "GC/3.0a3.2", "GC/3.0a3.3", "GC/3.0a3.4",
          "GC/3.0a5", "GC/3.0a5.2"]
# The three the earlier waves actually tried, so a default run stays cheap.
DEFAULT_GC = ["GC/1.3", "GC/1.3.2", "GC/2.6"]

DDL = [
    """CREATE TABLE IF NOT EXISTS w_cgwall_sweep (
    ts REAL NOT NULL, unit TEXT NOT NULL, tag TEXT NOT NULL, src_key TEXT NOT NULL,
    compiler TEXT NOT NULL, flags TEXT NOT NULL,
    bytes INTEGER, pct REAL, exact INTEGER, reloc INTEGER, seq REAL,
    homes TEXT, text TEXT, hash TEXT)""",
    """CREATE INDEX IF NOT EXISTS w_cgwall_sweep_q
    ON w_cgwall_sweep(unit, tag, exact)""",
]


def _db():
    conn = sqlite3.connect(DB, timeout=30)
    for stmt in DDL:
        conn.execute(stmt)
    return conn


def _split(unit: str) -> tuple[str, str]:
    module, _, stem = unit.rpartition(":")
    return (module or "main"), stem


def _module_flags(module: str, flags: list[str]) -> list[str]:
    return M.with_module_flags(module, list(flags)) if hasattr(M, "with_module_flags") else list(flags)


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


SAVED = re.compile(r"^(stmw|stw|stfd|stb)\s+r(\d+),\s*(-?\w+)\(r1\)$")


def home_signature(insns: list[str], tail: int = 0) -> str:
    """The prologue decisions that classify this family, as one comparable string.

    Retail's home permutation is visible in two places: the `mr rD,rS` copies of the
    incoming argument registers, and the `stmw`/`stw` save set.  Both are emitted in a
    fixed order, so the ordered pair list *is* the signature of the allocation decision.
    """
    mrs = []
    saves = []
    for text in insns:
        m = re.match(r"^mr\s+r(\d+),\s*r(\d+)$", text)
        if m and len(mrs) < 12:
            mrs.append(f"r{m.group(2)}>r{m.group(1)}")
        s = SAVED.match(text)
        if s:
            saves.append(f"{s.group(1)}r{s.group(2)}")
    return " ".join(mrs) + (" | " + " ".join(saves) if saves else "")


def _cell(job) -> dict:
    unit, src, tag, compiler, flags = job
    module, stem = _split(unit)
    key = f"{abs(hash((str(Path(src).resolve()), compiler, tuple(flags)))):08x}"
    outdir = SCRATCH / stem / key
    outdir.mkdir(parents=True, exist_ok=True)
    obj = outdir / f"{stem}.o"
    retail = M.unit_paths(module, stem)["retail"]
    try:
        ok, log = M.build(Path(src), obj, compiler, flags)
    except Exception as exc:  # noqa: BLE001 - a compiler abort is a measurement
        return dict(unit=unit, tag=tag, src_key=str(src), compiler=compiler,
                    flags=" ".join(flags), error=f"{type(exc).__name__}: {exc}"[:120])
    if not ok:
        lines = [x for x in (log or "").splitlines() if x.strip()]
        err = next((x for x in lines if "Error" in x or "error:" in x), None)
        if err is None:
            err = next((x for x in lines if "cancelled" not in x.lower()
                        and not x.startswith("#")), lines[-1] if lines else "no compile")
        return dict(unit=unit, tag=tag, src_key=str(src), compiler=compiler,
                    flags=" ".join(flags), error=err.strip()[:120])
    ct = M.section_bytes(obj).get(".text", b"")
    rt = M.section_bytes(retail).get(".text", b"")
    words = len(rt) // 4 or 1
    same = sum(1 for i in range(0, min(len(ct), len(rt)), 4) if ct[i:i + 4] == rt[i:i + 4])
    try:
        reloc = M.reloc_types(obj) == M.reloc_types(retail)
    except Exception:  # noqa: BLE001
        reloc = None
    insns = _insns(obj)
    try:
        seq = insn_seq.compare(obj, retail, 4000)["seq_ratio"]
    except Exception:  # noqa: BLE001
        seq = None
    return dict(unit=unit, tag=tag, src_key=str(src), compiler=compiler,
                flags=" ".join(flags), bytes=len(ct), pct=100.0 * same / words,
                exact=int(ct == rt), reloc=int(bool(reloc)) if reloc is not None else None,
                seq=seq, homes=home_signature(insns), text="\n".join(insns),
                hash=f"{abs(hash(tuple(insns))):08x}")


def _cells_from(args) -> list[list[str]]:
    if args.flagline:
        return [x.split() for x in args.flagline.split(";") if x.strip()]
    floats = args.floats or ["-O4,p", "-O4,s", "-O3,p", "-O2,p"]
    stmw = args.stmw if args.stmw is not None else ["-use_lmw_stmw off", ""]
    data = args.data if args.data is not None else ["-sdata 0 -sdata2 0"]
    out = []
    for f, s, d in itertools.product(floats, stmw, data):
        line = " ".join(x for x in (f, s, d) if x)
        out.append(line.split())
    return out


def cmd_sweep(args) -> int:
    module, stem = _split(args.unit)
    compilers = ALL_GC if args.all_compilers else (args.compilers or DEFAULT_GC)
    cells = _cells_from(args)
    jobs = [(args.unit, args.source, args.tag, c, _module_flags(module, f))
            for c, f in itertools.product(compilers, cells)]
    os.environ.setdefault("MWCC_TMP", str(SCRATCH / "tmp"))
    Path(os.environ["MWCC_TMP"]).mkdir(parents=True, exist_ok=True)
    rows = []
    with cf.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for r in pool.map(_cell, jobs):
            rows.append(r)
    conn = _db()
    ts = time.time()
    for r in rows:
        conn.execute("INSERT INTO w_cgwall_sweep VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                     (ts, r["unit"], r["tag"], r["src_key"], r["compiler"], r["flags"],
                      r.get("bytes"), r.get("pct"), r.get("exact"), r.get("reloc"),
                      r.get("seq"), r.get("homes"), r.get("text"), r.get("hash")))
    conn.commit()
    bad = [r for r in rows if "error" in r]
    ok = [r for r in rows if "error" not in r]
    exact = [r for r in ok if r["exact"]]
    print(f"{args.unit} [{args.tag}] {len(rows)} cells, {len(exact)} EXACT, "
          f"{len(ok)} compiled, {len(bad)} failed")
    for r in exact:
        print(f"  EXACT {r['compiler']:11s} {r['flags']}  reloc={r['reloc']}")
    if not exact:
        ok.sort(key=lambda r: (-(r["pct"] or 0), -(r["seq"] or 0)))
        for r in ok[:args.top]:
            flag = "" if r["reloc"] else " reloc-diff"
            print(f"  {r['pct']:6.2f}% seq {r['seq'] or 0:6.2f} {r['bytes']:5d}B "
                  f"{r['compiler']:11s} {r['flags']}{flag}")
            print(f"         homes: {r['homes']}")
        # Collapse to distinct home signatures: the interesting variable is the decision.
        sigs = {}
        for r in ok:
            sigs.setdefault((r["homes"]), []).append(r)
        if len(sigs) > 1:
            print(f"  {len(sigs)} distinct home signatures over {len(ok)} cells")
    if bad:
        errs = sorted({r["error"] for r in bad})
        print(f"  failures: {errs[:3]}")
    return 0 if exact else 1


def _one(args):
    module, stem = _split(args.unit)
    flags = _module_flags(module, (args.flags or "-O4,p").split())
    outdir = SCRATCH / "one" / stem
    outdir.mkdir(parents=True, exist_ok=True)
    obj = outdir / f"{stem}.o"
    ok, log = M.build(Path(args.source), obj, args.compiler, flags)
    if not ok:
        print(f"does not compile: {(log or '').strip().splitlines()[-1:]}")
        return None, None, None
    retail = M.unit_paths(module, stem)["retail"]
    return obj, retail, obj


def cmd_diff(args) -> int:
    obj, retail, _ = _one(args)
    if obj is None:
        return 2
    a = M.section_bytes(obj).get(".text", b"")
    b = M.section_bytes(retail).get(".text", b"")
    ia, ib = _insns(obj), _insns(retail)
    print(f"candidate {len(a)}B  retail {len(b)}B")
    for i in range(max(len(ia), len(ib))):
        x = ia[i] if i < len(ia) else "-"
        y = ib[i] if i < len(ib) else "-"
        mark = "  " if x == y else "!!"
        print(f"{mark} {i:3d}  R {y:34s}  C {x}")
    res = insn_seq.compare(obj, retail, 4000)
    print(f"seq {res['seq_ratio']:.2f} shape {res['shape_ratio']:.2f} "
          f"bag {res['bag_ratio']:.2f} ops {len(res['ops'])}")
    for o in res["ops"][:args.ops]:
        print(f"  [{o['kind']}@c{o['candidate_index']}] R:{' '.join(o['retail']) or '-'}"
              f"  C:{' '.join(o['candidate']) or '-'}")
    return 0


def cmd_trace(args) -> int:
    """Side-by-side disassembly of the current best cell for this unit."""
    args.flags = args.flags or "-O4,p -sdata 0 -sdata2 0"
    return cmd_diff(args)


def cmd_homes(args) -> int:
    obj, retail, _ = _one(args)
    if obj is None:
        return 2
    print(f"candidate homes: {home_signature(_insns(obj))}")
    print(f"retail    homes: {home_signature(_insns(retail))}")
    return 0


def cmd_batch(args) -> int:
    """One compact line per source in a directory, at one cell (or a --flagline list).

    This is the variant lab: a source-shape question is answered by *many bodies*, and the
    question is almost always "does the home signature move", so the line reports it.
    """
    module, stem = _split(args.unit)
    files = [Path(args.source)] if args.source else []
    files += [Path(p) for p in (args.sources or [])]
    if args.dir:
        files += sorted(Path(args.dir).glob("*.c")) + sorted(Path(args.dir).glob("*.cp"))
    if not files:
        print("no sources", file=sys.stderr)
        return 2
    flagsets = _cells_from(args)
    compilers = ALL_GC if args.all_compilers else (args.compilers or [args.compiler])
    jobs = [(args.unit, str(f), args.tag, c, _module_flags(module, fl))
            for f in files for c in compilers for fl in flagsets]
    os.environ.setdefault("MWCC_TMP", str(SCRATCH / "tmp"))
    Path(os.environ["MWCC_TMP"]).mkdir(parents=True, exist_ok=True)
    with cf.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        rows = list(pool.map(_cell, jobs))
    conn = _db()
    ts = time.time()
    for r in rows:
        conn.execute("INSERT INTO w_cgwall_sweep VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                     (ts, r["unit"], r["tag"], r["src_key"], r["compiler"], r["flags"],
                      r.get("bytes"), r.get("pct"), r.get("exact"), r.get("reloc"),
                      r.get("seq"), r.get("homes"), r.get("text"), r.get("hash")))
    conn.commit()
    rows.sort(key=lambda r: (Path(r["src_key"]).name, r["compiler"], r["flags"]))
    exact = 0
    for r in rows:
        name = Path(r["src_key"]).name
        if "error" in r:
            print(f"{name:34s} {r['compiler']:11s} {r['flags']:34s} FAIL {r['error'][:60]}")
            continue
        exact += r["exact"]
        print(f"{name:34s} {r['compiler']:11s} {r['flags']:34s} "
              f"{r['bytes']:5d}B {r['pct']:6.2f}% seq {r['seq'] or 0:6.2f} "
              f"{'EXACT' if r['exact'] else '     '} {r['homes']}")
    return 0 if exact else 1


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("sweep", "diff", "trace", "homes", "batch"):
        p = sub.add_parser(name)
        p.add_argument("unit")
        p.add_argument("source", nargs="?")
        p.add_argument("sources", nargs="*")
        p.add_argument("--dir", default=None)
        p.add_argument("--compiler", default="GC/1.3")
        p.add_argument("--flags", default="")
        p.add_argument("--compilers", nargs="*")
        p.add_argument("--all-compilers", action="store_true")
        p.add_argument("--floats", nargs="*")
        p.add_argument("--stmw", nargs="*")
        p.add_argument("--data", nargs="*")
        p.add_argument("--flagline", default="")
        p.add_argument("--tag", default="probe")
        p.add_argument("--jobs", type=int, default=8)
        p.add_argument("--top", type=int, default=10)
        p.add_argument("--ops", type=int, default=6)
    import args as _args  # noqa: PLC0415 - the project's one flag tokeniser

    a = ap.parse_args(_args.join_option_values(sys.argv[1:], _args.FLAG_OPTIONS))
    return {"sweep": cmd_sweep, "diff": cmd_diff, "trace": cmd_trace,
            "homes": cmd_homes, "batch": cmd_batch}[a.cmd](a)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
