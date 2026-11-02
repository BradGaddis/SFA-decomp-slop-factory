#!/usr/bin/env python3
"""The pool-allocator family wave: lift, screen, sweep, submit.

142 unmatched `main` units open on `bl fn_8003D1D4` (the pool allocator) with a
fixed field-store tail.  They form one template family, so the work is not 142
functions: it is one body shape plus the constants that differ per member (size,
destination fields, trailing calls).  This tool runs the whole family through the
same measurement an install would use, so the wave spends its time on the members
that are close instead of guessing:

    lift      m2c lift + scaffold repair, one file per member
    sweep     compile x (compiler, flags) -> build_like_install -> post chain -> score
    manifest  the units at 100 % text + equal relocations + no extra sections

    python3 tools/poolfam_wave.py lift   --family fam.tsv --out /var/tmp/w_poolfam
    python3 tools/poolfam_wave.py sweep  --family fam.tsv --out /var/tmp/w_poolfam --jobs 8
    python3 tools/poolfam_wave.py manifest --out /var/tmp/w_poolfam --manifest m.json

Every measurement is written to the `poolfam_score` table, so a second run is a
query and the residual classes are a `GROUP BY`, not a log scrape.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
import tempfile
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
sys.path.insert(0, str(ROOT / "tools" / "mcp" / "handlers"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists poolfam_score (
  module text, unit text, variant text, compiler text, flags text,
  pct real, ok int, reloc_equal int, extra text, first_diff int,
  bytes int, src text, ts real,
  primary key (module, unit, variant, compiler, flags)
);
create table if not exists poolfam_try (
  module text, unit text, variant text, compiler text, flags text,
  built int, compile_error text, ts real
);
"""

# Compiler choice is per-region and decisive: never prune on percentage.  The
# already-matched half of this family is GC/1.3 and GC/2.6 in roughly equal
# numbers, so both stay; the rest are the versions the project has closed units
# with elsewhere in main.
COMPILERS = ["GC/1.3", "GC/2.6", "GC/1.2.5n", "GC/3.0a3", "GC/1.0", "GC/1.3.2"]
FLAGSETS = {
    "p": ["-O4,p"],
    "p_cpp": ["-O4,p", "-Cpp_exceptions", "on"],
    "o3p": ["-O3,p"],
    "o3p_cpp": ["-O3,p", "-Cpp_exceptions", "on"],
    "nocse": ["-O4,p", "-opt", "nocse"],
    "nocse_cpp": ["-O4,p", "-opt", "nocse", "-Cpp_exceptions", "on"],
}


def connect() -> sqlite3.Connection:
    conn = sqlite3.connect(DB, timeout=60)
    conn.executescript(SCHEMA)
    return conn


def read_family(path: str) -> list[tuple[str, str]]:
    out = []
    for line in Path(path).read_text().splitlines():
        if not line.strip():
            continue
        parts = line.split("\t")
        module, unit = parts[0], parts[1]
        out.append((module, unit))
    return out


def _post(obj: Path, retail: Path, name: str) -> None:
    from handlers import lanes  # noqa: PLC0415

    lanes._apply_post(obj, retail, name)


def _one_variant(job: dict) -> dict:
    """Compile one (source, compiler, flags) and measure it the way an install will."""
    module, unit = job["module"], job["unit"]
    src = Path(job["src"])
    variant = job["variant"]
    comp = job["compiler"]
    flags = M.with_module_flags(module, job["flags"])
    paths = M.unit_paths(module, unit)
    retail = paths["retail"]
    tdir = Path(tempfile.mkdtemp(prefix="pf-"))
    obj = tdir / f"{unit}.o"
    ok, log, used = M.build_like_install(src, obj, comp, flags, retail)
    if not ok:
        return {"built": False, "module": module, "unit": unit, "variant": variant,
                "compiler": comp, "flags": json.dumps(used),
                "error": log[-1200:]}
    _post(obj, retail, unit)
    r = M.score(module, unit, obj, retail)
    return {
        "built": True, "module": module, "unit": unit, "variant": variant,
        "compiler": comp, "flags": json.dumps(used), "pct": r.get("pct") or 0.0,
        "ok": int(bool(r.get("ok"))), "reloc_equal": int(bool(r.get("reloc_equal"))),
        "extra": json.dumps(r.get("extra_sections") or []),
        "first_diff": r.get("first_diff", -1), "src": str(src),
    }


FP_FIELD = re.compile(
    r"M2C_FIELD\(([^,]+), [^,]*\(\*\*\)\([^)]*\), (0x[0-9A-Fa-f]+)\) = (.*);")
FP_CAST = re.compile(r"^\([^()]*\(\*\)\([^()]*\)\)")


def normalize(text: str) -> str:
    """Collapse the m2c artifacts that carry no meaning for this family.

    A function-pointer field store is a `stw` of the symbol's address; m2c types it
    as a function-pointer assignment and, inside a cast, nests the cast once per
    repair round until mwcc rejects it. Both forms become the u32 store the machine
    code actually performs: same instruction, same relocation.
    """
    import m2c_clean  # noqa: PLC0415

    text, _ = m2c_clean.clean(text)

    def repl(m: re.Match) -> str:
        rhs = m.group(3).strip()
        while True:
            nxt = FP_CAST.sub("", rhs, count=1)
            if nxt == rhs:
                break
            rhs = nxt.strip()
        return f"M2C_FIELD({m.group(1)}, u32 *, {m.group(2)}) = (u32) {rhs};"

    return FP_FIELD.sub(repl, text)


def repair_file(dst: Path, out: Path, unit: str) -> None:
    text = dst.read_text()
    if not text.lstrip().startswith("#include"):
        text = '#include "types.h"\n\n' + text
    text = normalize(text)
    dst.write_text(text)
    probe = Path(tempfile.mkdtemp(prefix="pfl-")) / "p.c"
    ok, _log = M.build(dst, probe.with_suffix(".o"), "GC/1.3", ["-O4,p"])
    if ok:
        return
    fixed = M.autofix_compile(text, "GC/1.3", work=out / "fix" / unit)
    if fixed:
        dst.write_text(normalize(fixed))


def cmd_repair(args) -> int:
    out = Path(args.out) / "lift"
    fam = read_family(args.family)
    n = 0
    for module, unit in fam:
        dst = out / f"{unit}.c"
        if not dst.is_file():
            continue
        repair_file(dst, Path(args.out), unit)
        n += 1
    print(json.dumps({"repaired": n}))
    return 0


def cmd_lift(args) -> int:
    out = Path(args.out) / "lift"
    out.mkdir(parents=True, exist_ok=True)
    fam = read_family(args.family)
    done = 0
    for module, unit in fam:
        dst = out / f"{unit}.c"
        if dst.is_file() and not args.force:
            done += 1
            continue
        try:
            M.lift(module, unit, dst)
        except SystemExit:
            continue
        if dst.is_file():
            repair_file(dst, Path(args.out), unit)
            done += 1
    print(json.dumps({"lifted": done, "of": len(fam)}))
    return 0


def cmd_sweep(args) -> int:
    out = Path(args.out)
    fam = read_family(args.family)
    only = set(args.unit or [])
    jobs = []
    for module, unit in fam:
        if only and unit not in only:
            continue
        if args.variant:
            base = out / args.variant / f"{unit}.c"
        else:
            base = out / "lift" / f"{unit}.c"
        if not base.is_file():
            continue
        variants = [(Path(args.variant or "lift").name, base)]
        if args.extra_dir:
            for extra in sorted((out / args.extra_dir).glob(f"{unit}*.c")):
                variants.append((extra.stem, extra))
        for vname, src in variants:
            for comp in (args.compiler or COMPILERS):
                for fname, flags in FLAGSETS.items():
                    if args.flagset and fname not in args.flagset:
                        continue
                    jobs.append({"module": module, "unit": unit, "src": str(src),
                                 "variant": vname, "compiler": comp, "flags": flags,
                                 "flagset": fname})
    # --flagset needs to reach the pk, otherwise two flagsets collide on the key.
    seen = {}
    for j in jobs:
        j["variant"] = f"{j['variant']}:{j['flagset']}"
        seen[(j["unit"], j["variant"], j["compiler"])] = j
    jobs = list(seen.values())
    # Free parallelism: with a private TMPDIR per worker, wibo's temp-name
    # collision cannot mix two compiles (measured safe in match.build).
    if args.jobs > 1:
        os.environ.setdefault("MWCC_TMP", os.path.join(tempfile.gettempdir(), "pf_mwcc"))
    print(f"jobs {len(jobs)}", file=sys.stderr)
    conn = connect()
    t0 = time.time()
    best: dict[tuple[str, str], tuple] = {}
    with ProcessPoolExecutor(max_workers=args.jobs) as ex:
        for i, r in enumerate(ex.map(_one_variant, jobs, chunksize=1), 1):
            if r["built"]:
                conn.execute(
                    "insert or replace into poolfam_score values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (r["module"], r["unit"], r["variant"], r["compiler"], r["flags"],
                     r["pct"], r["ok"], r["reloc_equal"], r["extra"],
                     r["first_diff"], 0, r["src"], time.time()))
            else:
                conn.execute(
                    "insert or replace into poolfam_try values (?,?,?,?,?,?,?,?)",
                    (r["module"], r["unit"], r["variant"], r["compiler"],
                     r["flags"], 0, r["error"], time.time()))
            if i % 50 == 0:
                conn.commit()
                print(f"{i}/{len(jobs)} {time.time()-t0:.0f}s", file=sys.stderr)
    conn.commit()
    rows = conn.execute(
        "select unit, max(pct), max(ok) from poolfam_score where module='main' group by unit").fetchall()
    print(json.dumps({"measured": len(rows),
                      "closed": sum(1 for r in rows if r[2]),
                      "ge90": sum(1 for r in rows if r[1] >= 90.0),
                      "seconds": round(time.time() - t0)}))
    return 0


def cmd_manifest(args) -> int:
    conn = connect()
    rows = conn.execute(
        "select unit, variant, compiler, flags, src, pct from poolfam_score "
        "where ok=1 order by unit, pct desc").fetchall()
    seen = set()
    manifest = []
    for unit, variant, comp, flags, src, pct in rows:
        if unit in seen:
            continue
        seen.add(unit)
        manifest.append({"unit": unit, "src": src, "compiler": comp,
                         "flags": json.loads(flags)})
    Path(args.manifest).write_text(json.dumps(manifest, indent=1))
    print(json.dumps({"units": len(manifest), "manifest": args.manifest}))
    return 0


def cmd_report(args) -> int:
    conn = connect()
    q = ("select unit, variant, compiler, flags, pct, ok, reloc_equal, extra, "
         "first_diff, src from poolfam_score where module='main' order by unit, pct desc")
    best = {}
    for row in conn.execute(q):
        best.setdefault(row[0], row)
    print(json.dumps({"measured": len(best)}, indent=1))
    for u, r in sorted(best.items(), key=lambda kv: -kv[1][4])[:40]:
        print(f"{r[4]:7.2f} ok={r[5]} rel={r[6]} {u} {r[2]} {r[3]} diff={r[8]}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("lift")
    p.add_argument("--family", default="/var/tmp/w_poolfam/family.tsv")
    p.add_argument("--out", default="/var/tmp/w_poolfam")
    p.add_argument("--force", action="store_true")
    p.set_defaults(func=cmd_lift)

    p = sub.add_parser("repair")
    p.add_argument("--family", default="/var/tmp/w_poolfam/family.tsv")
    p.add_argument("--out", default="/var/tmp/w_poolfam")
    p.set_defaults(func=cmd_repair)

    p = sub.add_parser("sweep")
    p.add_argument("--family", default="/var/tmp/w_poolfam/family.tsv")
    p.add_argument("--out", default="/var/tmp/w_poolfam")
    p.add_argument("--jobs", type=int, default=8)
    p.add_argument("--unit", action="append")
    p.add_argument("--compiler", action="append")
    p.add_argument("--flagset", action="append")
    p.add_argument("--variant")
    p.add_argument("--extra-dir")
    p.set_defaults(func=cmd_sweep)

    p = sub.add_parser("manifest")
    p.add_argument("--out", default="/var/tmp/w_poolfam")
    p.add_argument("--manifest", default="/var/tmp/w_poolfam/manifest.json")
    p.set_defaults(func=cmd_manifest)

    p = sub.add_parser("report")
    p.set_defaults(func=cmd_report)
    args = ap.parse_args(argv)
    return args.func(args)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
