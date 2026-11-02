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
    "nopeep": ["-O4,p", "-opt", "nopeephole", "-Cpp_exceptions", "on"],
    "nosched": ["-O4,p", "-schedule", "off", "-Cpp_exceptions", "on"],
    "o4s": ["-O4,s", "-Cpp_exceptions", "on"],
    "noinline": ["-O4,p", "-inline", "noauto", "-Cpp_exceptions", "on"],
    "noalias": ["-O4,p", "-opt", "nopropagation", "-Cpp_exceptions", "on"],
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


_CTX_DECLS: dict[str, str] | None = None


def ctx_decls() -> dict[str, str]:
    """The shipped prototype for every symbol `build/GF7E01/ctx.h` knows.

    m2c lifts a call but does not emit the callee's prototype: the body compiles on
    an implicit `int` declaration, so a callee that really returns `f32`, `u64` or a
    pointer generates the wrong code (an `OSGetTime` low/high pair collapses to one
    word). Copying the shipped prototype back in is a measurement fix, not an
    invention: the declaration already exists in the project.
    """
    global _CTX_DECLS
    if _CTX_DECLS is None:
        text = (ROOT / "build" / "GF7E01" / "ctx.h").read_text()
        _CTX_DECLS = {
            m.group(2): m.group(0)
            for m in re.finditer(
                r"^extern\s+([A-Za-z_][\w *]*?)\s+([A-Za-z_]\w*)\s*\(([^)]*)\);",
                text, re.M)
        }
        # ctx.h types OSGetTime as the 32-bit `s32`, but the shipped body reads
        # the full 64-bit OSTime (it stores the high word and the low word of one
        # call into two adjacent fields). The declared return type is load-bearing
        # for these units, so the exception is explicit here rather than silent.
        _CTX_DECLS["OSGetTime"] = "extern u64 OSGetTime(void);"
    return _CTX_DECLS


def inject_ctx(text: str) -> str:
    decls = ctx_decls()
    head, sep, body = text.partition('#include "types.h"')
    body = sep + body
    calls = set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", body))
    defined = set(re.findall(r"^[\w *]*?\b([A-Za-z_]\w*)\s*\([^;]*\)\s*\{", body, re.M))
    add = []
    for name in sorted(calls & set(decls)):
        if name in defined:
            continue
        line = decls[name]
        # Drop a weaker declaration m2c/autofix invented for the same name, then
        # install the shipped one in one place.
        pat = re.compile(r"^[ \t]*extern[^;\n]*\b" + re.escape(name) + r"\s*\([^;\n]*\);[ \t]*\n",
                         re.M)
        body = pat.sub("", body)
        add.append(line)
    if add:
        body = body.replace('#include "types.h"',
                            '#include "types.h"\n' + "\n".join(add), 1)
    return head + body


def repair_file(dst: Path, out: Path, unit: str) -> None:
    text = dst.read_text()
    if not text.lstrip().startswith("#include"):
        text = '#include "types.h"\n\n' + text
    plain = normalize(text)
    probe = Path(tempfile.mkdtemp(prefix="pfl-")) / "p.c"
    # Two arms, measured not assumed. `lift/` keeps the arm that compiles (the
    # body without ctx.h prototypes if it builds, the repaired one otherwise);
    # `liftc/` keeps the same body with the shipped ctx.h prototypes, but only
    # when that arm compiles. A ctx prototype whose pointer parameters the lift
    # passes as integers is a build error, not a candidate, so it never lands in
    # `lift/` and never silently deletes the unit from the sweep.
    plain_fixed = M.autofix_compile(plain, "GC/1.3", work=out / "fix" / unit) if not M.build(
        _write(dst, plain), probe.with_suffix(".o"), "GC/1.3", ["-O4,p"])[0] else plain
    if plain_fixed:
        dst.write_text(plain_fixed)
    built_plain = plain_fixed is not None and M.build(
        dst, probe.with_suffix(".o"), "GC/1.3", ["-O4,p"])[0]
    ctx = inject_ctx(plain_fixed or plain)
    ctx_path = out / "liftc" / dst.name
    ctx_path.parent.mkdir(parents=True, exist_ok=True)
    ctx_path.write_text(ctx)
    built_ctx = M.build(ctx_path, probe.with_suffix(".o"), "GC/1.3", ["-O4,p"])[0]
    if not built_ctx:
        fixed_ctx = M.autofix_compile(ctx, "GC/1.3", work=out / "fixc" / unit)
        if fixed_ctx and M.build(_write(ctx_path, fixed_ctx), probe.with_suffix(".o"),
                                 "GC/1.3", ["-O4,p"])[0]:
            built_ctx = True
    if not built_ctx:
        ctx_path.unlink(missing_ok=True)
    if not built_plain:
        dst.write_text(plain)


def _write(path: Path, text: str) -> Path:
    path.write_text(text)
    return path


def _repair_job(job: tuple[str, str, str]) -> int:
    out, unit, root = job
    dst = Path(out) / "lift" / f"{unit}.c"
    if not dst.is_file():
        return 0
    repair_file(dst, Path(out), unit)
    return 1


def cmd_repair(args) -> int:
    fam = read_family(args.family)
    jobs = [(args.out, unit, args.out) for _module, unit in fam]
    if args.jobs > 1:
        os.environ.setdefault("MWCC_TMP", os.path.join(tempfile.gettempdir(), "pf_mwcc"))
    if args.jobs > 1:
        with ProcessPoolExecutor(max_workers=args.jobs) as ex:
            n = sum(ex.map(_repair_job, jobs, chunksize=4))
    else:
        n = sum(_repair_job(j) for j in jobs)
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
                variants.append((extra.parent.name, extra))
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
    if args.fresh:
        conn.execute("delete from poolfam_score where module='main'")
        conn.execute("delete from poolfam_try where module='main'")
        conn.commit()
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


CLASS_DDL = """
create table if not exists poolfam_class (
  module text, unit text, pct real, klass text, first_diff int, detail text, ts real,
  primary key (module, unit)
);
"""

CMP_PAIR = {("cmpwi", "cmplwi"), ("cmplwi", "cmpwi"), ("cmpw", "cmplw"), ("cmplw", "cmpw")}


def _classify(unit: str, src: str, comp: str, flags: list[str]) -> tuple[str, str]:
    """Name the residual of one candidate from its first aligned edit.

    Only the classes a wave can act on get a name, and each name is tied to the
    instruction where the two streams first diverge:

      frame-size              the prologue allocates a different stack frame
      allocator-temp-register the edit is the move/compare that consumes the pool
                              allocator's result (a register-allocation choice)
      argument-setup          a lis/li/addi/mr in the four instructions before a call
      decl-type               cmpwi vs cmplwi and friends - a guessed prototype
      body-shape              anything else
    """
    import tempfile

    import insn_diff  # noqa: PLC0415

    paths = M.unit_paths("main", unit)
    retail = paths["retail"]
    obj = Path(tempfile.mkdtemp(prefix="pc-")) / "c.o"
    ok, _log, used = M.build_like_install(Path(src), obj, comp, flags, retail)
    if not ok:
        return "does-not-compile", ""
    _post(obj, retail, unit)
    r = M.score("main", unit, obj, retail)
    if r.get("ok"):
        return "exact", ""
    ia, ib = insn_diff.instructions(obj), insn_diff.instructions(retail)
    import difflib  # noqa: PLC0415

    sm = difflib.SequenceMatcher(a=ia, b=ib, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        ra = ib[j1] if j1 < len(ib) else ""
        ca = ia[i1] if i1 < len(ia) else ""
        rw, cw = ra.split(" ")[0], ca.split(" ")[0]
        detail = f"R:{ra} | C:{ca} @{j1 * 4:04X}"
        if rw == cw and rw in ("b", "beq", "bne", "bge", "ble", "bgt", "blt",
                               "bdnz", "bso", "bns"):
            # Same branch, different displacement: the real edit is further down,
            # and the streams before it agree. Not a cause, a symptom.
            return "branch-target", detail
        if (rw, cw) in CMP_PAIR:
            return "decl-type", detail
        if j1 == 0:
            return "frame-size", detail
        # The pool allocator's own result handling.
        try:
            alloc_bl = next(k for k, x in enumerate(ib) if x.startswith("bl "))
        except StopIteration:
            alloc_bl = -1
        if 0 <= j1 - alloc_bl <= 2:
            return "allocator-temp-register", detail
        window = ib[max(0, j1 - 4):j1 + 1]
        if rw in ("lis", "li", "addi", "mr", "mr.", "ori", "slwi") and \
                any(x.startswith("bl ") for x in ib[j1:j1 + 5]):
            return "argument-setup", detail
        return "body-shape", detail
    return "body-shape", ""


def cmd_classes(args) -> int:
    conn = connect()
    conn.executescript(CLASS_DDL)
    best = {}
    for unit, variant, comp, flags, pct, src in conn.execute(
            "select unit, variant, compiler, flags, pct, src from poolfam_score "
            "where module='main' order by pct desc"):
        best.setdefault(unit, (variant, comp, flags, pct, src))
    for unit, (variant, comp, flags, pct, src) in best.items():
        klass, detail = _classify(unit, src, comp, json.loads(flags))
        conn.execute("insert or replace into poolfam_class values (?,?,?,?,?,?,?)",
                     ("main", unit, pct, klass, 0, detail, time.time()))
    conn.commit()
    for k, v, b in conn.execute(
            "select klass, count(*), sum(0) from poolfam_class group by klass order by 2 desc"):
        print(f"{v:4d} {k}")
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


DECL = re.compile(r"^extern\s+(u32|s32)\s+([A-Za-z_]\w*)\s*\(([^)]*)\);", re.M)
RETS = ("u32", "s32", "u64", "f32", "void *")


def _mutants(text: str) -> list[tuple[str, str]]:
    """One-line return-type flips on every call the body makes.

    The residual on a near-miss in this family is almost never the body: it is the
    type of a value the body consumes, and m2c had to guess it. `cmpwi` where
    retail has `cmplwi` is a signed callee, `srawi` after a call is a 64-bit one.
    Flipping exactly one declaration at a time keeps the search honest: a body only
    changes when a single, named type was wrong.
    """
    out = []
    for m in DECL.finditer(text):
        ret, name = m.group(1), m.group(2)
        for new in RETS:
            if new == ret:
                continue
            line = f"extern {new} {name}({m.group(3)});"
            out.append((f"{name}:{new.replace(' ', '')}", text[:m.start()] + line + text[m.end():]))
    return out


def cmd_tune(args) -> int:
    conn = connect()
    best = {}
    q = ("select unit, variant, compiler, flags, pct, src from poolfam_score "
         "where module='main' and pct >= ? order by pct desc")
    for unit, variant, comp, flags, pct, src in conn.execute(q, (args.min_pct,)):
        if unit not in best:
            best[unit] = (variant, comp, flags, pct, src)
    out = Path(args.out) / "tune"
    out.mkdir(parents=True, exist_ok=True)
    jobs = []
    for unit, (variant, comp, flags, pct, src) in best.items():
        text = Path(src).read_text()
        for i, (name, mutant) in enumerate(_mutants(text)):
            dst = out / f"{unit}__{i}.c"
            dst.write_text(mutant)
            jobs.append({"module": "main", "unit": unit, "src": str(dst),
                         "variant": f"tune:{name}", "compiler": comp,
                         "flags": json.loads(flags), "flagset": "tune"})
    if args.jobs > 1:
        os.environ.setdefault("MWCC_TMP", os.path.join(tempfile.gettempdir(), "pf_mwcc"))
    print(f"tune jobs {len(jobs)}", file=sys.stderr)
    t0 = time.time()
    with ProcessPoolExecutor(max_workers=args.jobs) as ex:
        for r in ex.map(_one_variant, jobs, chunksize=4):
            if r["built"]:
                conn.execute(
                    "insert or replace into poolfam_score values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (r["module"], r["unit"], r["variant"], r["compiler"], r["flags"],
                     r["pct"], r["ok"], r["reloc_equal"], r["extra"],
                     r["first_diff"], 0, r["src"], time.time()))
    conn.commit()
    rows = conn.execute("select unit, max(pct), max(ok) from poolfam_score "
                        "where module='main' group by unit").fetchall()
    print(json.dumps({"measured": len(rows),
                      "closed": sum(1 for r in rows if r[2]),
                      "seconds": round(time.time() - t0)}))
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
    p.add_argument("--jobs", type=int, default=1)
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
    p.add_argument("--fresh", action="store_true")
    p.set_defaults(func=cmd_sweep)

    p = sub.add_parser("tune")
    p.add_argument("--out", default="/var/tmp/w_poolfam")
    p.add_argument("--jobs", type=int, default=8)
    p.add_argument("--min-pct", type=float, default=80.0)
    p.set_defaults(func=cmd_tune)

    p = sub.add_parser("classes")
    p.add_argument("--out", default="/var/tmp/w_poolfam")
    p.set_defaults(func=cmd_classes)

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
