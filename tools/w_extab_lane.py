#!/usr/bin/env python3
"""The extab lane: measure the stored bodies first, then lift and measure the rest.

`blocker='extab'` is a *classification* (the retail object owns `.extab`/`.extabindex`),
not a measurement. A previous wave found two units sitting in the queue under that label
whose `.text` was already byte-exact: they had never been run through the section bar with
their own stored recipe (`-Cpp_exceptions on`) and the registered `unit_post` chain, and
both installed. So the lane has two layers, cheapest first:

  layer 1  every open extab unit that already has a body in `w_cand_src`: compile it with
           *that body's own* compiler and flags and put it through `unit_sections.one()` -
           the install bar, which runs the registered `unit_post.json` entry for the unit
           and then `link_alias`/`reloc_offset_alias`/`autopost`. No lift, no editing.
           A unit that is already exact here was never measured work.

  layer 2  the rest: lift with m2c, compile as `.c` first (C mode plus `-Cpp_exceptions on`
           emits the same tables as C++ on most compilers and cannot mangle the symbol), and
           only fall back to `.cp` with `extern "C"` when the unit genuinely needs C++.

Every unit gets a `w_extab_ledger` row (exact / sections-differ:<first fact> /
compile-failed / lift-failed) with the best percentage and the residual, and every exact
unit is written to a manifest in the shape `tools/integrate.py --submit` expects.

    python3 tools/w_extab_lane.py --init-db
    python3 tools/w_extab_lane.py --layer1 --jobs 6
    python3 tools/w_extab_lane.py --layer2 --band 128 --limit 11 --jobs 6
    python3 tools/w_extab_lane.py --report
"""
from __future__ import annotations

import argparse
import hashlib
import io
import json
import os
import re
import sqlite3
import sys
import time
import traceback
from contextlib import redirect_stdout
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
HOME = ROOT / "scratch" / "work" / "w_extab"

DDL = """
CREATE TABLE IF NOT EXISTS w_extab_tool (
  ts REAL NOT NULL, tool TEXT NOT NULL, what TEXT NOT NULL,
  status TEXT NOT NULL, note TEXT NOT NULL DEFAULT '', cmd TEXT NOT NULL DEFAULT '',
  PRIMARY KEY (ts, tool, what));
CREATE TABLE IF NOT EXISTS w_extab_ledger (
  unit TEXT NOT NULL, bytes INTEGER NOT NULL DEFAULT 0, band INTEGER NOT NULL DEFAULT 0,
  pct_best REAL NOT NULL DEFAULT 0, compiler TEXT NOT NULL DEFAULT '',
  flags TEXT NOT NULL DEFAULT '', verdict TEXT NOT NULL DEFAULT '',
  layer TEXT NOT NULL DEFAULT '', ts REAL NOT NULL,
  detail TEXT NOT NULL DEFAULT '', src TEXT NOT NULL DEFAULT '',
  suffix TEXT NOT NULL DEFAULT '', residual TEXT NOT NULL DEFAULT '',
  PRIMARY KEY (unit, layer, verdict, ts));
CREATE INDEX IF NOT EXISTS w_extab_ledger_unit ON w_extab_ledger(unit, pct_best DESC);
"""


def db() -> sqlite3.Connection:
    conn = sqlite3.connect(DB, timeout=120)
    conn.execute("PRAGMA journal_mode=WAL")
    conn.execute("PRAGMA busy_timeout=120000")
    return conn


def note(conn, tool: str, what: str, status: str, text: str = "") -> None:
    conn.execute("INSERT OR REPLACE INTO w_extab_tool(ts, tool, what, status, note) "
                 "VALUES(?,?,?,?,?)", (time.time(), tool, what, status, text[:1500]))
    conn.commit()


def ledger(conn, row: dict) -> None:
    """One current row per (unit, layer): a re-measure replaces its own verdict.

    Keying on (unit, layer, verdict, ts) let a re-run append a second, contradictory verdict
    and left the reader to guess which was current. The ledger is state, not a log.
    """
    conn.execute("DELETE FROM w_extab_ledger WHERE unit=? AND layer=?",
                 (row["unit"], row["layer"]))
    conn.execute(
        "INSERT OR REPLACE INTO w_extab_ledger"
        "(unit, bytes, band, pct_best, compiler, flags, verdict, layer, ts, detail,"
        " src, suffix, residual, seq_ratio, shape_ratio)"
        " VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        (row["unit"], row.get("bytes", 0), row.get("band", 0), row.get("pct_best", 0.0),
         row.get("compiler", ""), row.get("flags", ""), row["verdict"], row["layer"],
         time.time(), row.get("detail", ""), row.get("src", ""), row.get("suffix", ""),
         row.get("residual", ""), row.get("seq"), row.get("shape")))
    conn.commit()


# ---------------------------------------------------------------- measurement

_DONE: dict = {}


def _boot(tmp_root: str) -> None:
    """Per-worker compiler scratch, and build the install preflight once per process."""
    os.makedirs(tmp_root, exist_ok=True)
    os.environ["MWCC_TMP"] = tmp_root
    os.environ.setdefault("SFA_NO_RECORD", "1")
    import unit_sections as US  # noqa: PLC0415
    US._cross_ctx("main")       # install_units.split_symbol_owners() et al, once, not per unit


def measure(unit: str, source: str, compiler: str, flags: str,
            keep: Path | None = None) -> dict:
    """One candidate through the real install bar. Returns rc, pct, first fact, stdout."""
    import shutil  # noqa: PLC0415

    import unit_sections as US  # noqa: PLC0415
    buf = io.StringIO()
    fl = US.parse_flags(flags or "")
    built: list = []
    try:
        with redirect_stdout(buf):
            rc = US.one(unit, source, compiler or None, fl, "", built=built)
    except Exception as exc:  # noqa: BLE001 - name the failure, never hide it
        return {"rc": 2, "pct": 0.0, "why": f"measure-failed: {exc}",
                "out": f"{exc}\n{traceback.format_exc()[-600:]}"}
    if keep is not None and built and built[0].get("obj"):
        # The lane's temp object is pruned by the next prepare_candidate in this process, so
        # an object that has to be read later (the instruction-sequence residual) is copied.
        try:
            shutil.copyfile(built[0]["obj"], keep)
        except OSError:
            pass
    out = buf.getvalue()
    pct = 0.0
    m = re.search(r"([0-9]+(?:[.][0-9]+)?)%", out)
    if m:
        pct = float(m.group(1))
    # The verdict line names the *first* fact that failed, which is the residual class.
    # `one()` prints it as an indented bullet under "not installable:".
    why = ""
    for line in out.splitlines():
        if line.startswith("  ") and not line.startswith(("  sequence:", "  pool:",
                                                          "  residual:")):
            why = line.strip()
            break
    if not why:
        for line in out.splitlines():
            s = line.strip()
            if s.startswith(("sections match", "does not compile", "not allow-listed")):
                why = s
                break
    return {"rc": rc, "pct": pct, "why": why, "out": out}


# ---------------------------------------------------------------- layer 1

def _shape(unit: str, src: str, compiler: str, flags: str, pct: float,
           out: Path) -> tuple:
    """(seq_ratio, shape_ratio, residual) for a body that does not install.

    Position-matched pct is a bad near-miss measure - one inserted instruction zeroes the
    rest - so every layer records the aligned sequence and mnemonic-shape ratios, not just
    layer 2. The object is copied out of the lane temp dir because the next measure in this
    process prunes it.
    """
    import insn_seq as IS  # noqa: PLC0415
    import match as _M  # noqa: PLC0415
    module, _, stem = unit.partition(":")
    if not stem:
        module, stem = "main", unit
    obj = out / "shape.o"
    r = measure(unit, src, compiler, flags, keep=obj)
    if not (obj.is_file() and r["rc"] == 1):
        return None, None, ""
    try:
        info = IS.report(unit, obj, _M.unit_paths(module, stem)["retail"], pct)
        return (info.get("seq_ratio"), info.get("shape_ratio"),
                (info.get("residual") or "")[:400])
    except Exception:  # noqa: BLE001 - a diagnostic never outranks the verdict
        return None, None, ""


def _l1_job(spec: tuple) -> dict:
    unit, src, compiler, flags, suffix, pct_seed = spec
    r = measure(unit, src, compiler, flags)
    r.update({"unit": unit, "src": src, "compiler": compiler, "flags": flags,
              "suffix": suffix, "pct_seed": pct_seed})
    if r["rc"] != 0:
        out = HOME / "l1" / unit.replace(":", "__")
        out.mkdir(parents=True, exist_ok=True)
        seq, shape, resid = _shape(unit, src, compiler, flags, r["pct"], out)
        r.update({"seq": seq, "shape": shape, "residual": resid})
    return r


def layer1(args) -> int:
    conn = db()
    conn.executescript(DDL)
    rows = conn.execute(
        "SELECT q.module||':'||q.unit, q.bytes, q.band FROM queue q"
        " WHERE q.blocker='extab' AND EXISTS"
        "  (SELECT 1 FROM w_cand_src c WHERE c.unit=q.module||':'||q.unit)"
        " ORDER BY q.bytes ASC").fetchall()
    if not rows:
        print("layer 1: no stored bodies left under blocker='extab'")
        return 0
    specs: list[tuple] = []
    for unit, nbytes, band in rows:
        variants = conn.execute(
            "SELECT src, compiler, flags, pct, sha1, suffix FROM w_cand_src"
            " WHERE unit=? ORDER BY pct DESC, ts DESC", (unit,)).fetchall()
        out = HOME / "l1" / unit.replace(":", "__")
        out.mkdir(parents=True, exist_ok=True)
        seen: set[str] = set()
        picked = 0
        for src, compiler, flags, pct, sha1, suffix in variants:
            if sha1 in seen:
                continue
            seen.add(sha1)
            if picked >= args.variants:
                break
            path = out / f"{sha1[:12]}{suffix or '.c'}"
            if not path.is_file() or path.read_text(errors="replace") != src:
                path.write_text(src)
            specs.append((unit, str(path), compiler, flags, suffix or ".c", pct))
            picked += 1
    note(conn, "unit_sections", "layer1-plan", "ok",
         f"{len(rows)} unit(s) with a stored body, {len(specs)} candidate(s), "
         f"bar=unit_sections.one() + registered unit_post")
    print(f"layer 1: {len(rows)} unit(s), {len(specs)} stored candidate(s)")

    best: dict[str, dict] = {}
    exact: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs, initializer=_boot,
                             initargs=(str(HOME / "tmp"),)) as pool:
        for r in pool.map(_l1_job, specs, chunksize=1):
            u = r["unit"]
            tag = "exact" if r["rc"] == 0 else (
                "compile-failed" if "does not compile" in r["out"] else
                "measure-failed" if r["rc"] == 2 else "sections-differ")
            r["verdict"] = tag
            if tag == "exact":
                exact.append(r)
                print(f"  EXACT {u} {r['compiler']} {r['flags']} <- {Path(r['src']).name}")
            b = best.get(u)
            if b is None or r["pct"] > b["pct"]:
                best[u] = r
    for u, r in best.items():
        nbytes = next(n for k, n, _ in rows if k == u)
        band = next(b for k, _, b in rows if k == u)
        ledger(conn, {"unit": u, "bytes": nbytes, "band": band,
                      "pct_best": r["pct"], "compiler": r["compiler"],
                      "flags": r["flags"], "verdict": r["verdict"], "layer": "1",
                      "detail": r["why"], "src": r["src"], "suffix": r["suffix"],
                      "residual": r.get("residual", ""), "seq": r.get("seq"),
                      "shape": r.get("shape")})
    man = HOME / "manifest_l1.json"
    man.parent.mkdir(parents=True, exist_ok=True)
    man.write_text(json.dumps([
        {"unit": "main:" + r["unit"].split(":", 1)[1] if r["unit"].startswith("main:")
         else r["unit"], "src": r["src"], "compiler": r["compiler"], "flags": r["flags"]}
        for r in exact], indent=1) + "\n")
    note(conn, "unit_sections", "layer1-measure", "ok",
         f"{len(exact)} exact of {len(best)} measured")
    print(f"layer 1: {len(exact)} of {len(best)} already exact -> {man}")
    return 0


# ---------------------------------------------------------------- layer 2

MAIN_RECIPES = [
    ("GC/1.3", "-O4,p -Cpp_exceptions on"),
    ("GC/2.6", "-O4,p -Cpp_exceptions on"),
    ("GC/1.3", "-O3,p -Cpp_exceptions on"),
    ("GC/1.3", "-O2,p -Cpp_exceptions on"),
    ("GC/1.2.5n", "-O4,p -Cpp_exceptions on"),
    ("GC/1.3.2", "-O4,p -Cpp_exceptions on"),
    ("GC/1.3", "-O4,s -Cpp_exceptions on"),
]
REL_SUFFIX = " -sdata 0 -sdata2 0"
REL_RECIPES = [
    ("GC/1.3.2", "-O4,p" + REL_SUFFIX + " -func_align 8 -Cpp_exceptions on"),
    ("GC/1.3", "-O4,p" + REL_SUFFIX + " -func_align 8 -Cpp_exceptions on"),
    ("GC/1.3.2", "-O4,p" + REL_SUFFIX + " -Cpp_exceptions on"),
    ("GC/1.3", "-O4,p" + REL_SUFFIX + " -Cpp_exceptions on"),
    ("GC/1.3.2", "-O2,p" + REL_SUFFIX + " -func_align 8 -Cpp_exceptions on"),
    ("GC/2.6", "-O4,p" + REL_SUFFIX + " -func_align 8 -Cpp_exceptions on"),
]


def _try(unit: str, path: Path, suffix: str, recipes: list[tuple]) -> tuple[dict | None, dict | None]:
    """Run one body through the recipe lattice. Returns (exact_hit, best_attempt)."""
    best: dict | None = None
    compiled = False
    for comp, flags in recipes:
        r = measure(unit, str(path), comp, flags)
        r.update({"compiler": comp, "flags": flags, "suffix": suffix, "src": str(path)})
        if r["rc"] == 0:
            return r, r
        if "does not compile" not in r["out"]:
            compiled = True
        if best is None or r["pct"] > best["pct"]:
            best = r
    return None, (best if compiled else None)


def _l2_job(job: tuple) -> dict:
    unit, nbytes, band, seed, seed_suffix = job
    import match as M  # noqa: PLC0415
    module, _, stem = unit.partition(":")
    if not stem:
        module, stem = "main", unit
    out = HOME / "l2" / unit.replace(":", "__")
    out.mkdir(parents=True, exist_ok=True)
    res: dict = {"unit": unit, "bytes": nbytes, "band": band, "verdict": "lift-failed",
                 "pct_best": 0.0, "compiler": "", "flags": "", "src": "",
                 "suffix": "", "detail": "", "residual": ""}
    # A layer-1 near miss above 50 % is a better starting point than a fresh m2c lift: the
    # body already carries the statement shape and only the codegen is wrong. The seed keeps
    # its own extension: `match.build` picks `-lang=c` or `-lang=c++` from the suffix, so a
    # `.cp` body written to `lift.c` is compiled as C and `extern "C"` is a syntax error -
    # which reads as "does not compile" for a body that only needed C++ mode.
    suffix = seed_suffix or ".c"
    if seed:
        raw = out / f"seed{suffix}"
        raw.write_text(seed)
    else:
        raw = out / "lift.c"
        try:
            M.lift(module, stem, raw)
        except Exception as exc:  # noqa: BLE001
            res["detail"] = f"lift-failed: {exc}"
            return res
        if not raw.is_file():
            res["detail"] = "lift-failed: no output"
            return res
    text = raw.read_text(errors="replace")
    res["src"] = str(raw)
    res["suffix"] = suffix
    recipes = REL_RECIPES if module != "main" else MAIN_RECIPES
    exact, best = _try(unit, raw, suffix, recipes)
    if exact:
        res.update({"verdict": "exact", "pct_best": 100.0,
                    "compiler": exact["compiler"], "flags": exact["flags"],
                    "src": exact["src"], "suffix": exact["suffix"],
                    "detail": "sections match"})
        return res
    # An unscoreable lift is an m2c *tooling* gap, not a body defect. Repair the mechanical
    # ones (`M2C_ERROR` markers, undeclared stack slots, missing externs), then let the
    # project's own autofixer do the casts mwcc names; measure whatever comes out instead of
    # recording a compile failure that says nothing about the unit.
    if best is None and suffix == ".c":
        import m2c_repair as R  # noqa: PLC0415
        try:
            fixed, applied = R.repair(text, "GC/2.6",
                                      ["-O4,p", "-Cpp_exceptions", "on"],
                                      work=out / "repair")
        except Exception:  # noqa: BLE001
            fixed, applied = text, []
        if applied:
            (out / "repaired.c").write_text(fixed)
            exact, b2 = _try(unit, out / "repaired.c", ".c", recipes)
            if exact:
                res.update({"verdict": "exact", "pct_best": 100.0,
                            "compiler": exact["compiler"], "flags": exact["flags"],
                            "src": exact["src"], "suffix": exact["suffix"],
                            "detail": "sections match (m2c_repair)"})
                return res
            if b2 is not None and (best is None or b2["pct"] > best["pct"]):
                best = b2
                text = fixed
        if best is None:
            try:
                fixed2 = M.autofix_compile(text, "GC/2.6",
                                           ["-O4,p", "-Cpp_exceptions", "on"],
                                           work=out / "autofix")
            except Exception:  # noqa: BLE001
                fixed2 = None
            if fixed2:
                (out / "fixed.c").write_text(fixed2)
                exact, b2 = _try(unit, out / "fixed.c", ".c", recipes)
                if exact:
                    res.update({"verdict": "exact", "pct_best": 100.0,
                                "compiler": exact["compiler"], "flags": exact["flags"],
                                "src": exact["src"], "suffix": exact["suffix"],
                                "detail": "sections match (autofix)"})
                    return res
                if b2 is not None and (best is None or b2["pct"] > best["pct"]):
                    best = b2
    if best is None and suffix != ".cp":
        # `.cp` + extern "C" is the last resort: a `.cp` turns untyped callees into varargs
        # calls and costs byte-exactness, so it is only reached when C mode cannot produce a
        # compiling body at all.
        cpp = out / "lift.cp"
        cpp.write_text(M.wrap_cpp_linkage(text))
        exact, b2 = _try(unit, cpp, ".cp", recipes[:3])
        if exact:
            res.update({"verdict": "exact", "pct_best": 100.0,
                        "compiler": exact["compiler"], "flags": exact["flags"],
                        "src": exact["src"], "suffix": exact["suffix"],
                        "detail": "sections match (.cp fallback)"})
            return res
        if b2 is not None and (best is None or b2["pct"] > best["pct"]):
            best = b2
    if best is not None:
        res.update({"pct_best": best["pct"], "compiler": best["compiler"],
                    "flags": best["flags"], "src": best["src"],
                    "suffix": best["suffix"], "verdict": "sections-differ",
                    "detail": best["why"], "residual": best["out"][-800:]})
        # Position-matched pct is a bad near-miss measure (one inserted instruction zeroes
        # the rest), so the aligned sequence/shape ratios are what tells the next wave
        # whether the body is *nearly right* or simply not the shipped statements.
        obj = out / "best.o"
        r = measure(unit, best["src"], best["compiler"], best["flags"], keep=obj)
        from pathlib import Path as _P  # noqa: PLC0415
        module, _, stem = unit.partition(":")
        if not stem:
            module, stem = "main", unit
        import insn_seq as IS  # noqa: PLC0415
        import match as _M  # noqa: PLC0415
        if obj.is_file() and r["rc"] == 1:
            try:
                info = IS.report(unit, obj, _M.unit_paths(module, stem)["retail"],
                                 best["pct"])
                res["seq"] = info.get("seq_ratio")
                res["shape"] = info.get("shape_ratio")
                res["residual"] = (info.get("residual") or "")[:400]
            except Exception:  # noqa: BLE001 - a diagnostic never outranks the verdict
                pass
    else:
        # A compile failure with no diagnostic is not a residual: name what mwcc said, so the
        # class ("unscoreable lift" vs "the unit needs C++") is read, not guessed.
        why = "compile-failed: no recipe produced an object"
        try:
            src_for_log = out / "repaired.c" if (out / "repaired.c").is_file() else raw
            ok, log = M.build(src_for_log, out / "probe.o", "GC/2.6",
                              ["-O4,p", "-Cpp_exceptions", "on"])
            if not ok:
                why = "compile-failed: " + _err_text(log)
        except Exception:  # noqa: BLE001
            pass
        res["detail"] = why
        res["verdict"] = "compile-failed"
    return res


def layer2(args) -> int:
    conn = db()
    conn.executescript(DDL)
    # Layer 1 already measured the stored bodies; do not pay for them twice. The exclusion is
    # the ledger, not the store: a layer-1 near miss is still a body the next wave can finish,
    # so a stored body scoring >= 50 is handed to layer 2 as its seed instead of re-lifting.
    q = ("SELECT q.module||':'||q.unit, q.bytes, q.band FROM queue q"
         " WHERE q.blocker='extab' AND q.band <= ?"
         "   AND NOT EXISTS (SELECT 1 FROM w_extab_ledger l"
         "                    WHERE l.unit=q.module||':'||q.unit"
         "                      AND (l.verdict='exact' OR (? = 0 AND l.layer='2')))")
    params: list = [args.band, 1 if args.remeasure else 0]
    if args.module:
        q += " AND q.module = ?"
        params.append(args.module)
    q += " ORDER BY q.bytes ASC LIMIT ?"
    params.append(args.limit)
    if args.only_compile_failed:
        rows = conn.execute(
            "SELECT unit, bytes, band FROM w_extab_ledger WHERE verdict='compile-failed'"
            "   AND bytes <= ? ORDER BY bytes ASC LIMIT ?",
            (args.band, args.limit)).fetchall()
    else:
        rows = conn.execute(q, params).fetchall()
    if not rows:
        print("layer 2: empty work list")
        return 0
    jobs: list[tuple] = []
    seeded = 0
    for unit, nbytes, band in rows:
        seed, suffix = "", ""
        if not args.no_seed:
            r = conn.execute("SELECT src, suffix, pct FROM w_cand_src WHERE unit=?"
                             " ORDER BY pct DESC, ts DESC LIMIT 1", (unit,)).fetchone()
            if r and (r[2] or 0) >= 50:
                seed, suffix = r[0], (r[1] or ".c")
                seeded += 1
        jobs.append((unit, nbytes, band, seed, suffix))
    print(f"layer 2: {len(jobs)} unit(s), band<={args.band}, bytes "
          f"{rows[0][1]}..{rows[-1][1]}, {seeded} seeded from a stored body")
    note(conn, "m2c", "layer2-plan", "ok",
         f"{len(jobs)} unit(s) band<={args.band}, {args.jobs} worker(s), "
         f".c first + -Cpp_exceptions on, {seeded} seeded")
    exact: list[dict] = []
    dist: dict[str, int] = {}
    with ProcessPoolExecutor(max_workers=args.jobs, initializer=_boot,
                             initargs=(str(HOME / "tmp"),)) as pool:
        for r in pool.map(_l2_job, jobs, chunksize=1):
            r.setdefault("bytes", 0)
            r.setdefault("band", 0)
            r["layer"] = "2"
            ledger(conn, r)
            dist[r["verdict"]] = dist.get(r["verdict"], 0) + 1
            if r["verdict"] == "exact":
                exact.append(r)
                print(f"  EXACT {r['unit']} {r['compiler']} {r['flags']} [{r['suffix']}]")
    man = HOME / f"manifest_l2_b{args.band}.json"
    man.parent.mkdir(parents=True, exist_ok=True)
    man.write_text(json.dumps([
        {"unit": r["unit"], "src": r["src"], "compiler": r["compiler"],
         "flags": r["flags"]} for r in exact], indent=1) + "\n")
    note(conn, "unit_sections", "layer2-measure", "ok", json.dumps(dist))
    print(f"layer 2: {dist}; exact manifest -> {man}")
    return 0


# ---------------------------------------------------------------- report

FACT_CLASS = [
    (".text", "text-codegen"),
    (".sdata2", "pool-constant (.sdata2)"),
    (".rodata", "pool-constant (.rodata)"),
    (".sdata", "pool-constant (.sdata)"),
    ("extab", "exception-table (extab/extabindex)"),
    ("relocations", "terminals/relocations"),
    (".ctors", "ctor/init list"),
    (".bss", "NOBITS layout"),
    (".sbss", "NOBITS layout"),
    ("needs ", "undefined reference in tree"),
    ("defines ", "symbol ownership conflict"),
    ("does not define", "compiler-local symbol lost"),
    ("extra section", "extra section"),
]


def fact_class(detail: str) -> str:
    for needle, cls in FACT_CLASS:
        if detail.startswith(needle):
            return cls
    return "other" if detail else "(no diagnostic)"


def compile_class(detail: str) -> str:
    d = detail.lower()
    for needle, cls in (("undefined identifier", "m2c: undeclared identifier"),
                        ("pointer/array", "m2c: value used as pointer"),
                        ("m2c_error", "m2c: unset register operand"),
                        ("syntax error", "syntax"),
                        ("illegal", "illegal construct"),
                        ("cannot", "cannot convert"),
                        ("undefined", "undefined symbol")):
        if needle in d:
            return cls
    return detail[:70] or "(no diagnostic)"


GRID_COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]
GRID_FLAGSETS = [
    "-O4,p", "-O3,p", "-O2,p", "-O1,p", "-O4,s", "-O3,s",
    "-O4,p -opt noloop",
    "-O4,p -use_lmw_stmw off",
    "-O4,p -func_align 8",
    "-O4,p -schedule off",
    "-O4,p -opt speed,level=4,peephole,schedule,nocommonsubs",
    # The processor model changes the scheduler's latency table, and an older extab sweep
    # found bodies that only matched under `-proc 604`/`603`/`750`. Leaving these out of the
    # lattice is how a body that is one processor model away reads as "not a flag problem".
    "-O4,p -proc 604", "-O4,p -proc 603", "-O4,p -proc 750",
    "-O4,p -proc 604 -func_align 8",
    "-O4,p -proc 604 -use_lmw_stmw off",
]


def grid_recipes(module: str) -> list[tuple]:
    """The wide lattice: a body whose *shape* already matches is one flag away, not one
    rewrite away, and the residual classes of a previous extab wave were exactly this -
    allocator-temp-home, hoisted-load, prologue-order. Those are scheduler choices."""
    tail = " -Cpp_exceptions on" + ("" if module == "main" else " -sdata 0 -sdata2 0")
    return [(c, f + tail) for f in GRID_FLAGSETS for c in GRID_COMPILERS]


def _grid_job(job: tuple) -> dict:
    unit, src, shape = job
    module, _, _stem = unit.partition(":")
    if not module:
        module = "main"
    res = {"unit": unit, "verdict": "", "pct_best": 0.0, "compiler": "", "flags": "",
           "src": src, "suffix": Path(src).suffix, "detail": "", "residual": "",
           "seq": None, "shape": shape}
    exact, best = _try(unit, Path(src), Path(src).suffix, grid_recipes(module))
    if exact:
        res.update({"verdict": "exact", "pct_best": 100.0, "compiler": exact["compiler"],
                    "flags": exact["flags"], "detail": "sections match (grid)"})
        return res
    res["verdict"] = "grid-no-hit"
    if best is not None:
        res.update({"pct_best": best["pct"], "compiler": best["compiler"],
                    "flags": best["flags"], "detail": best["why"],
                    "residual": best["out"][-400:]})
    return res


def grid(args) -> int:
    conn = db()
    conn.executescript(DDL)
    rows = conn.execute(
        "SELECT unit, src, shape_ratio FROM w_extab_ledger"
        " WHERE verdict IN ('sections-differ','grid-no-hit') AND shape_ratio >= ?"
        "   AND bytes <= ? ORDER BY shape_ratio DESC, pct_best DESC LIMIT ?",
        (args.min_shape, args.band, args.limit)).fetchall()
    if not rows:
        print("grid: nothing above the shape floor")
        return 0
    print(f"grid: {len(rows)} unit(s) shape>={args.min_shape}, "
          f"{len(GRID_COMPILERS) * len(GRID_FLAGSETS)} cells each")
    note(conn, "w_extab_lane", "grid-plan", "ok",
         f"{len(rows)} unit(s), {len(GRID_COMPILERS)}x{len(GRID_FLAGSETS)} lattice")
    hits = 0
    with ProcessPoolExecutor(max_workers=args.jobs, initializer=_boot,
                             initargs=(str(HOME / "tmp"),)) as pool:
        for r in pool.map(_grid_job, rows, chunksize=1):
            if r["verdict"] == "exact":
                hits += 1
                print(f"  EXACT {r['unit']} {r['compiler']} {r['flags']}")
            old = conn.execute("SELECT bytes, band, flags, compiler FROM w_extab_ledger"
                               " WHERE unit=? AND layer='2'", (r["unit"],)).fetchone()
            r["bytes"], r["band"] = (old[0], old[1]) if old else (0, 0)
            r["layer"] = "2"
            ledger(conn, r)
    note(conn, "w_extab_lane", "grid-run", "ok", f"{hits} exact of {len(rows)}")
    print(f"grid: {hits} exact of {len(rows)}")
    return 0


def _err_text(log: str, limit: int = 200) -> str:
    """The first mwcc diagnostic's *message*, not its caret line.

    mwcc prints `#  <line>: <source>` / `#   Error:   ^` / `#   <message>`; scraping the
    caret line made every compile failure land in a residual class named after a column.
    """
    lines = log.replace("\t", " ").splitlines()
    for i, line in enumerate(lines):
        if line.lstrip("# ").strip().startswith("Error:"):
            msg: list[str] = []
            for follow in lines[i + 1:i + 4]:
                t = follow.lstrip("# ").strip()
                if not t or t.startswith("###") or t.startswith("Error:"):
                    break
                msg.append(t)
            return " ".join(msg)[:limit] or line.lstrip("# ").strip()[:limit]
    for line in lines:
        t = line.lstrip("# ").strip()
        if t and not t.startswith("###"):
            return t[:limit]
    return ""


def _diag_job(job: tuple) -> tuple:
    unit, src = job
    import match as M  # noqa: PLC0415
    p = Path(src) if src else HOME / "l2" / unit.replace(":", "__") / "lift.c"
    # Prefer the repaired body: it is the one the sweep actually measured last, and the raw
    # lift's diagnostic is the one the repair step already consumed.
    rep = p.parent / "repaired.c" if p.parent.is_dir() else None
    if rep is not None and rep.is_file():
        p = rep
    if not p.is_file():
        return unit, "compile-failed: body no longer on disk"
    try:
        ok, log = M.build(p, p.with_suffix(".probe.o"), "GC/2.6",
                          ["-O4,p", "-Cpp_exceptions", "on"])
    except Exception as exc:  # noqa: BLE001
        return unit, f"compile-failed: build raised {exc}"
    if ok:
        return unit, "compiles at GC/2.6 -O4,p: earlier failure was recipe-specific"
    return unit, "compile-failed: " + _err_text(log)


def diagnose(args) -> int:
    """Name the compile failure class for every 'compile-failed' row, one build each.

    The sweep records the recipe that got furthest, not necessarily a compiling body, so the
    diagnostic a failure carries can be from an intermediate repair step. This re-probes the
    body that actually stayed on disk and writes the real mwcc message, which is what makes
    the residual class a name instead of a column of carets.
    """
    conn = db()
    rows = conn.execute("SELECT unit, src FROM w_extab_ledger"
                        " WHERE verdict='compile-failed'").fetchall()
    if not rows:
        print("diagnose: no compile-failed rows")
        return 0
    fixed = 0
    with ProcessPoolExecutor(max_workers=args.jobs, initializer=_boot,
                             initargs=(str(HOME / "tmp"),)) as pool:
        for unit, detail in pool.map(_diag_job, rows, chunksize=1):
            conn.execute("UPDATE w_extab_ledger SET detail=? WHERE unit=?"
                         " AND verdict='compile-failed'", (detail, unit))
            fixed += 1
    conn.commit()
    note(conn, "w_extab_lane", "diagnose", "ok", f"{fixed} compile-failed row(s) re-probed")
    print(f"diagnose: {fixed} row(s) re-probed")
    return 0


def _recall_bodies(conn, unit: str) -> list[tuple[Path, str, str]]:
    """Every body already on disk or in the store for one unit, best first.

    A wave that measured a unit and left the body in `scratch/work` has already paid for it;
    re-lifting is the expensive way to rediscover the same draft. `w_cand_src` is the
    content-addressed copy, but bodies also survive in older lane directories, so both are
    searched.
    """
    out: list[tuple[Path, str, str]] = []
    seen: set[str] = set()
    for src, comp, flags, suffix in conn.execute(
            "SELECT src, compiler, flags, suffix FROM w_cand_src WHERE unit=?"
            " ORDER BY pct DESC, ts DESC", (unit,)):
        import hashlib  # noqa: PLC0415
        h = hashlib.sha1(src.encode()).hexdigest()
        if h in seen:
            continue
        seen.add(h)
        p = HOME / "recall" / unit.replace(":", "__") / f"{h[:12]}{suffix or '.c'}"
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(src)
        out.append((p, comp, flags))
    stem = unit.rpartition(":")[2] or unit
    for pat in (f"**/{stem}.c", f"**/{stem}.cp", f"**/{stem}/*.c", f"**/{stem}/*.cp"):
        for p in (ROOT / "scratch" / "work").glob(pat):
            try:
                h = hashlib.sha1(p.read_bytes()).hexdigest()
            except OSError:
                continue
            if h in seen:
                continue
            seen.add(h)
            out.append((p, "", ""))
    return out


def recall(args) -> int:
    """Measure the bodies of units a *previous* wave scored high, through the install bar.

    This is layer 1 generalised: the w_cand_src store is one place a finished body can hide,
    and the w_extab_score sweep plus the scratch/work lanes are others. A unit at 97 % that
    nobody re-measured is exactly the case this lane exists to find.
    """
    conn = db()
    conn.executescript(DDL)
    q = ("SELECT q.module||':'||q.unit, q.bytes, q.band, max(s.pct) best"
         " FROM queue q JOIN w_extab_score s ON (q.module||':'||q.unit)=s.unit"
         " WHERE q.blocker='extab' GROUP BY q.module||':'||q.unit"
         " HAVING best >= ? ORDER BY best DESC LIMIT ?")
    rows = conn.execute(q, (args.min_pct, args.limit)).fetchall()
    if not rows:
        print(f"recall: no open extab unit scored >= {args.min_pct} before")
        return 0
    specs: list[tuple] = []
    for unit, nbytes, band, best in rows:
        bodies = _recall_bodies(conn, unit)
        if not bodies:
            print(f"  {unit}: recorded {best:.1f}% but no body survives on disk")
            continue
        for p, comp, flags in bodies[:args.variants]:
            specs.append((unit, str(p), comp or "GC/1.3",
                          flags or "-O4,p -Cpp_exceptions on", p.suffix, best))
    print(f"recall: {len(rows)} unit(s) >= {args.min_pct}%, {len(specs)} body/bodies")
    note(conn, "unit_sections", "recall-plan", "ok",
         f"{len(rows)} units with a prior pct >= {args.min_pct}, {len(specs)} bodies")
    best: dict[str, dict] = {}
    exact: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs, initializer=_boot,
                             initargs=(str(HOME / "tmp"),)) as pool:
        for r in pool.map(_l1_job, specs, chunksize=1):
            tag = "exact" if r["rc"] == 0 else (
                "compile-failed" if "does not compile" in r["out"] else
                "measure-failed" if r["rc"] == 2 else "sections-differ")
            r["verdict"] = tag
            if tag == "exact":
                exact.append(r)
                print(f"  EXACT {r['unit']} {r['compiler']} {r['flags']} <- {r['src']}")
            b = best.get(r["unit"])
            if b is None or r["pct"] > b["pct"]:
                best[r["unit"]] = r
    meta = {u: (n, b) for u, n, b, _ in rows}
    for u, r in best.items():
        nbytes, band = meta[u]
        ledger(conn, {"unit": u, "bytes": nbytes, "band": band, "pct_best": r["pct"],
                      "compiler": r["compiler"], "flags": r["flags"],
                      "verdict": r["verdict"], "layer": "1",
                      "detail": f"recall: {r['why']}", "src": r["src"],
                      "suffix": r["suffix"], "residual": r.get("residual", ""),
                      "seq": r.get("seq"), "shape": r.get("shape")})
    man = HOME / "manifest_recall.json"
    man.write_text(json.dumps([
        {"unit": ("main:" + r["unit"].split(":", 1)[1]) if r["unit"].startswith("main:")
         else r["unit"], "src": r["src"], "compiler": r["compiler"],
         "flags": r["flags"]} for r in exact], indent=1) + "\n")
    note(conn, "unit_sections", "recall-measure", "ok",
         f"{len(exact)} exact of {len(best)} re-measured")
    print(f"recall: {len(exact)} of {len(best)} already exact -> {man}")
    return 0


def report(args) -> int:
    conn = db()
    conn.executescript(DDL)
    open_units = conn.execute("SELECT count(*) FROM queue WHERE blocker='extab'").fetchone()[0]
    print(f"open extab units in the queue: {open_units}")
    print("== ledger by layer/verdict")
    for row in conn.execute("SELECT layer, verdict, count(*), round(avg(pct_best),1),"
                            " sum(bytes) FROM w_extab_ledger GROUP BY layer, verdict"
                            " ORDER BY layer, 3 DESC"):
        print("   layer %s  %-16s %5d  avg %5.1f%%  %8d B" % row)
    print("== layer 2 pct (position-matched words) distribution")
    for row in conn.execute(
            "SELECT CASE WHEN pct_best>=100 THEN 'exact' WHEN pct_best>=90 THEN '90-99'"
            " WHEN pct_best>=75 THEN '75-89' WHEN pct_best>=50 THEN '50-74'"
            " WHEN pct_best>=25 THEN '25-49' WHEN pct_best>0 THEN '1-24'"
            " ELSE '0' END b, count(*) FROM w_extab_ledger WHERE layer='2'"
            " GROUP BY b ORDER BY min(pct_best) DESC"):
        print("   %-6s %5d" % row)
    print("== layer 2 sequence-aligned shape distribution (the honest near-miss measure)")
    for row in conn.execute(
            "SELECT CASE WHEN shape_ratio>=95 THEN '>=95 mnemonic-identical'"
            " WHEN shape_ratio>=75 THEN '75-95 schedule/order'"
            " WHEN shape_ratio>=50 THEN '50-75 inserts/deletes'"
            " WHEN shape_ratio>0 THEN '<50 different body'"
            " ELSE 'not measured (no object)' END b, count(*)"
            " FROM w_extab_ledger WHERE layer='2'"
            " GROUP BY b ORDER BY min(shape_ratio) DESC"):
        print("   %-28s %5d" % row)
    print("== layer 2 residual class (first failing fact)")
    buckets: dict[str, int] = {}
    for verdict, detail in conn.execute(
            "SELECT verdict, detail FROM w_extab_ledger WHERE layer='2'"):
        k = compile_class(detail) if verdict == "compile-failed" else fact_class(detail)
        buckets[k] = buckets.get(k, 0) + 1
    for k, n in sorted(buckets.items(), key=lambda kv: -kv[1]):
        print("   %-38s %5d" % (k, n))
    print("== coverage of the open queue")
    for row in conn.execute(
            "SELECT CASE"
            "  WHEN l1.unit IS NOT NULL AND l2.unit IS NOT NULL THEN 'layer 1 + layer 2'"
            "  WHEN l1.unit IS NOT NULL THEN 'layer 1 only'"
            "  WHEN l2.unit IS NOT NULL THEN 'layer 2 only'"
            "  ELSE 'unmeasured' END k, count(*)"
            " FROM queue q"
            " LEFT JOIN (SELECT DISTINCT unit FROM w_extab_ledger WHERE layer='1') l1"
            "   ON l1.unit=q.module||':'||q.unit"
            " LEFT JOIN (SELECT DISTINCT unit FROM w_extab_ledger WHERE layer='2') l2"
            "   ON l2.unit=q.module||':'||q.unit"
            " WHERE q.blocker='extab' GROUP BY k ORDER BY 2 DESC"):
        print("   %-20s %5d" % row)
    print("== open queue by band, measured / total")
    for row in conn.execute(
            "SELECT q.band, count(*), sum(CASE WHEN l.unit IS NULL THEN 0 ELSE 1 END)"
            " FROM queue q LEFT JOIN (SELECT DISTINCT unit FROM w_extab_ledger) l"
            "   ON l.unit=q.module||':'||q.unit"
            " WHERE q.blocker='extab' GROUP BY q.band ORDER BY q.band"):
        print("   band %-10d %4d / %4d measured" % (row[0], row[2], row[1]))
    exact = conn.execute("SELECT count(*) FROM w_extab_ledger WHERE verdict='exact'"
                         ).fetchone()[0]
    print(f"== exact found by this lane: {exact}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--init-db", action="store_true")
    ap.add_argument("--layer1", action="store_true")
    ap.add_argument("--layer2", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--diagnose", action="store_true",
                    help="re-probe every compile-failed row and name its mwcc message")
    ap.add_argument("--recall", action="store_true",
                    help="re-measure bodies of units a previous wave already scored high")
    ap.add_argument("--min-pct", type=float, default=90.0,
                    help="recall: prior recorded pct floor")
    ap.add_argument("--variants", type=int, default=4,
                    help="layer 1: max stored bodies per unit, best first")
    ap.add_argument("--band", type=int, default=256)
    ap.add_argument("--limit", type=int, default=50)
    ap.add_argument("--module")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--no-seed", action="store_true",
                    help="layer 2: lift every unit instead of starting from a >=50%% stored body")
    ap.add_argument("--grid", action="store_true",
                    help="wide compiler x flagset lattice over bodies whose shape already matches")
    ap.add_argument("--min-shape", type=float, default=90.0,
                    help="grid: minimum sequence-aligned shape ratio (a percentage) to "
                         "spend a lattice on")
    ap.add_argument("--remeasure", action="store_true",
                    help="layer 2: re-measure units the ledger already holds")
    ap.add_argument("--only-compile-failed", action="store_true",
                    help="layer 2: re-run only the rows the ledger calls compile-failed, so a "
                         "repair-rule improvement can be measured without redoing the sweep")
    a = ap.parse_args(argv)
    if a.init_db:
        conn = db()
        conn.executescript(DDL)
        conn.commit()
        note(conn, "w_extab_lane", "init-db", "ok", "w_extab_tool + w_extab_ledger")
        print("w_extab_tool, w_extab_ledger ready")
        return 0
    if a.layer1:
        return layer1(a)
    if a.layer2:
        return layer2(a)
    if a.grid:
        return grid(a)
    if a.diagnose:
        return diagnose(a)
    if a.recall:
        return recall(a)
    if a.report:
        return report(a)
    ap.error("pick --init-db, --layer1, --layer2 or --report")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
