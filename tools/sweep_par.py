#!/usr/bin/env python3
"""Parallel version of sweep.py.

Sequential sweeping spends most of its time in interpreter startup (one m2c
process and one wibo process per unit). This driver lifts with m2c in-process
per worker and compiles with the same one-process-per-file rule the build uses,
fanning out over all cores. Results are recorded once, in the parent.

    python3 tools/sweep_par.py --module main --workers 12 --max-size 4096
    python3 tools/sweep_par.py --module main --all
"""
from __future__ import annotations

import argparse
import contextlib
import io
import json
import os
import shutil
import sys
import time
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "m2c"))

import match as M  # noqa: E402
from db import connect, init  # noqa: E402

LIFT = ROOT / "build" / "scratch" / "lift"


def normalized_asm(module: str, unit: str) -> Path:
    """Return an m2c-friendly copy of the assembly (stwux frames canonicalized)."""
    path = M.unit_paths(module, unit)["asm"]
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return path
    if "stwux r1, r1" not in text:
        return path
    import normalize_stwux  # noqa: PLC0415
    norm = normalize_stwux.normalize(text)
    if not norm:
        return path
    out = ROOT / "build" / "scratch" / "norm_asm" / f"{module}__{unit}.s"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(norm)
    return out


def lift_text(module: str, unit: str) -> str | None:
    """Run m2c in-process and return the C text."""
    from m2c import main as m2c_main  # noqa: PLC0415

    path = normalized_asm(module, unit)
    buf = io.StringIO()
    old = sys.argv
    try:
        ctx = ROOT / "build" / "GF7E01" / "ctx.h"
        sys.argv = ["m2c", "-t", "ppc-mwcc", "--valid-syntax"]
        if ctx.is_file():
            sys.argv += ["--context", str(ctx)]
        sys.argv.append(str(path))
        with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(io.StringIO()):
            m2c_main.main()
    except SystemExit:
        pass
    except Exception:  # noqa: BLE001 - a lift failure is data, not a crash
        return None
    finally:
        sys.argv = old
    text = buf.getvalue()
    if not text.strip() or "Decompilation failure" in text:
        return None
    return '#include "types.h"\n\n' + M.sanitize_source(text, module)


def lift_text_gotos(module: str, unit: str) -> str | None:
    """Lift with goto-based bodies: different control-flow shape, same code."""
    from m2c import main as m2c_main  # noqa: PLC0415

    path = normalized_asm(module, unit)
    buf = io.StringIO()
    old = sys.argv
    try:
        ctx = ROOT / "build" / "GF7E01" / "ctx.h"
        sys.argv = ["m2c", "-t", "ppc-mwcc", "--valid-syntax", "--gotos-only"]
        if ctx.is_file():
            sys.argv += ["--context", str(ctx)]
        sys.argv.append(str(path))
        with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(io.StringIO()):
            m2c_main.main()
    except SystemExit:
        pass
    except Exception:  # noqa: BLE001
        return None
    finally:
        sys.argv = old
    text = buf.getvalue()
    if not text.strip() or "Decompilation failure" in text:
        return None
    return '#include "types.h"\n\n' + M.sanitize_source(text, module)


def lift_text_variant(module: str, unit: str, extra_args: list[str]) -> str | None:
    """Lift with an alternate m2c reconstruction option set."""
    from m2c import main as m2c_main  # noqa: PLC0415

    path = M.unit_paths(module, unit)["asm"]
    buf = io.StringIO()
    old = sys.argv
    ctx = ROOT / "build" / "GF7E01" / "ctx.h"
    try:
        sys.argv = ["m2c", "-t", "ppc-mwcc", "--valid-syntax", *extra_args]
        if ctx.is_file():
            sys.argv += ["--context", str(ctx)]
        sys.argv.append(str(path))
        with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(io.StringIO()):
            m2c_main.main()
    except SystemExit:
        pass
    except Exception:  # noqa: BLE001
        return None
    finally:
        sys.argv = old
    text = buf.getvalue()
    if not text.strip() or "Decompilation failure" in text:
        return None
    return '#include "types.h"\n\n' + M.sanitize_source(text, module)


def blacklisted(unit: str) -> bool:
    path = ROOT / "config" / "GF7E01" / "blacklist.json"
    if not path.is_file():
        return False
    try:
        return unit in json.loads(path.read_text()).get("units", [])
    except Exception:  # noqa: BLE001
        return False


def work(task: tuple[str, str, str]) -> dict:
    module, unit, compiler = task
    if blacklisted(unit):
        return {"module": module, "unit": unit, "stage": "lift", "why": "blacklisted"}
    cpath = LIFT / f"{module}__{unit}.c"
    obj = LIFT / f"{module}__{unit}.o"
    try:
        text = lift_text(module, unit)
    except Exception as exc:  # noqa: BLE001
        return {"module": module, "unit": unit, "stage": "lift", "why": str(exc)[:160]}
    if text is None:
        return {"module": module, "unit": unit, "stage": "lift", "why": "m2c failed"}
    cpath.write_text(text)
    # The retail object's extab tells us whether the original TU was compiled
    # with C++ exceptions. Reproduce that choice: a unit whose retail object has
    # extab must emit extab, one that does not must not.
    retail = M.unit_paths(module, unit)["retail"]
    try:
        has_extab = " extab " in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW",
                                        str(retail)]).stdout
    except Exception:  # noqa: BLE001
        has_extab = False
    extra = ["-Cpp_exceptions", "on"] if has_extab else []
    ok, log = M.build(cpath, obj, compiler, extra)
    if not ok:
        # Compiler-driven repair: insert the casts/prototypes mwcc asks for.
        fixed = M.autofix_compile(text, compiler, extra)
        if fixed != text:
            text = fixed
            cpath.write_text(text)
            ok, log = M.build(cpath, obj, compiler, extra)
    if not ok:
        # The retail objects carry extab: most TUs are C++. Retry as C++ so the
        # failure mode is a real source problem, not the wrong language.
        cpp = cpath.with_suffix(".cp")
        cpp.write_text(text)
        ok, log = M.build(cpp, obj, compiler, extra)
        if ok:
            cpath = cpp
    if not ok:
        why = "compile failed"
        lines = log.splitlines()
        for idx, line in enumerate(lines):
            if "Error:" in line:
                msg = next((l.strip("# ").strip() for l in lines[idx + 1:]
                            if l.strip("# ").strip()), "")
                src = lines[idx - 1].strip("# ").strip() if idx else ""
                why = f"{msg} | {src}"[:200]
                break
        return {"module": module, "unit": unit, "stage": "compile", "why": why}
    r = M.score(module, unit, obj)
    if not (r["pct"] == 100.0 and r["sections"].get(".text") == "ok"
            and r.get("promotable", False)):
        # Signedness fallback: m2c writes unsigned all-ones where the retail
        # code compares against signed -1 (cmpwi vs cmplwi).
        alt = text.replace("-1U", "-1")
        if alt != text:
            cpath.write_text(alt)
            if M.build(cpath, obj, compiler, extra)[0]:
                r2 = M.score(module, unit, obj)
                if r2["pct"] > r["pct"]:
                    r = r2
                    text = alt
    if not (r["pct"] == 100.0 and r["sections"].get(".text") == "ok"
            and r.get("promotable", False)):
        # Control-flow fallback: the goto form often matches where the
        # reconstructed if/switch tree does not.
        alt_text = lift_text_gotos(module, unit)
        if alt_text:
            alt_path = cpath.with_suffix(".goto.c")
            alt_path.write_text(alt_text)
            if M.build(alt_path, obj, compiler, extra)[0]:
                r3 = M.score(module, unit, obj)
                if r3["pct"] > r["pct"] or (r3["pct"] == 100.0
                                            and r3["sections"].get(".text") == "ok"
                                            and r3.get("promotable", False)):
                    r = r3
                    text = alt_text
                    cpath.write_text(text)
    if not (r["pct"] == 100.0 and r["sections"].get(".text") == "ok"
            and r.get("promotable", False)):
        # Alias-analysis fallback: the retail load order often needs the
        # parameters declared non-aliasing.
        alt = M.restrict_source(text)
        if alt != text:
            cpath.write_text(alt)
            ok2, _ = M.build(cpath, obj, compiler, extra)
            if ok2:
                r2 = M.score(module, unit, obj)
                if r2["pct"] > r["pct"] or (r2["pct"] == 100.0
                                            and r2["sections"].get(".text") == "ok"
                                            and r2.get("promotable", False)):
                    r = r2
                    text = alt
                    cpath.write_text(text)
    if not (r["pct"] == 100.0 and r["sections"].get(".text") == "ok"
            and r.get("promotable", False)):
        # Reconstruction variants: a different if/switch/and-or shape can match
        # the retail instruction stream where the default tree does not.
        for opts in (["--no-switches"], ["--no-ifs"], ["--no-andor"]):
            alt_text = lift_text_variant(module, unit, opts)
            if not alt_text:
                continue
            alt_path = cpath.with_suffix(f".{opts[0][2:]}.c")
            alt_path.write_text(alt_text)
            if M.build(alt_path, obj, compiler, extra)[0]:
                r2 = M.score(module, unit, obj)
                if (r2["pct"] == 100.0 and r2["sections"].get(".text") == "ok"
                        and r2.get("promotable", False)):
                    r = r2
                    text = alt_text
                    cpath.write_text(text)
                    break
    if not (r["pct"] == 100.0 and r["sections"].get(".text") == "ok"
            and r.get("promotable", False)):
        # Optimization-profile fallback: a few TUs were built at -O2/-O3.
        for profile in (["-O2,p"], ["-O3,p"], ["-O4,s"]):
            if M.build(cpath, obj, compiler, extra + profile)[0]:
                r2 = M.score(module, unit, obj)
                if (r2["pct"] == 100.0 and r2["sections"].get(".text") == "ok"
                        and r2.get("promotable", False)):
                    r = r2
                    r["profile_flags"] = profile
                    break
    r["compiler"] = compiler
    r["cpath"] = str(cpath)
    return r


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--max-size", type=int, default=4096)
    ap.add_argument("--min-size", type=int, default=1)
    ap.add_argument("--min-funcs", type=int, default=1)
    ap.add_argument("--max-funcs", type=int, default=1000)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--workers", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--compiler-sweep", action="store_true")
    ap.add_argument("--promote", action="store_true", default=True)
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args(argv)

    if not (ROOT / "build" / "GF7E01" / "ctx.h").is_file():
        import ctx_gen  # noqa: PLC0415
        ctx_gen.main([])
    conn = connect()
    init(conn)
    q = ("SELECT name, module, text_size FROM unit WHERE module=? AND status!='matched' "
         "AND name NOT LIKE 'sdk_%'")
    params: list = [args.module]
    if not args.all:
        q += " AND text_size<=? AND text_size>=?"
        params += [args.max_size, args.min_size]
    q += " AND functions>=? AND functions<=? ORDER BY text_size ASC"
    params += [args.min_funcs, args.max_funcs]
    if args.limit:
        q += f" LIMIT {args.limit}"
    units = conn.execute(q, params).fetchall()
    print(f"{len(units)} units, {args.workers} workers", flush=True)
    LIFT.mkdir(parents=True, exist_ok=True)

    tasks = [(r["module"], r["name"], args.compiler) for r in units]
    matched = 0
    matched_bytes = 0
    lift_fail = compile_fail = 0
    t0 = time.time()
    versions_file = LIFT / "compilers.json"
    versions = json.loads(versions_file.read_text()) if versions_file.is_file() else {}
    templates: dict[str, list[str]] = {}

    with ProcessPoolExecutor(max_workers=args.workers) as pool:
        futures = {pool.submit(work, t): t for t in tasks}
        for i, fut in enumerate(as_completed(futures), 1):
            r = fut.result()
            module, unit = r["module"], r["unit"]
            if i % 50 == 0:
                conn.commit()
            if r.get("stage") == "lift":
                lift_fail += 1
                conn.execute("UPDATE unit SET notes='m2c failed' WHERE module=? AND name=?",
                             (module, unit))
            elif r.get("stage") == "compile":
                compile_fail += 1
                conn.execute(
                    "INSERT INTO attempt(ts,unit,approach,tool,match_pct,bytes_equal,notes) "
                    "VALUES (?,?,?,?,?,?,?)",
                    (time.time(), unit, "sweep-par", args.compiler, 0.0, 0,
                     ("compile: " + r["why"])[:160]))
            else:
                conn.execute(
                    "INSERT INTO attempt(ts,unit,approach,tool,match_pct,bytes_equal,notes) "
                    "VALUES (?,?,?,?,?,?,?)",
                    (time.time(), unit, "sweep-par", r.get("compiler", args.compiler),
                     r["pct"], 1 if r["ok"] else 0, ""))
                conn.execute(
                    "UPDATE unit SET match_pct=? WHERE module=? AND name=?",
                    (r["pct"], module, unit))
                # A unit is promotable when every section it emits is
                # byte-identical to retail and the relocation kinds line up.
                # Relocation *symbol names* can differ (compiler-local pool
                # names) and still link to the same bytes.
                pairs = M.extab_rename_pairs(
                    module, unit, Path(r.get("candidate", ""))) \
                    if r.get("candidate") else None
                promotable = (r["pct"] == 100.0
                              and r["sections"].get(".text") == "ok"
                              and r.get("promotable", False)
                              and pairs is not None)
                if not promotable:
                    conn.execute(
                        "UPDATE unit SET status='needs-tu', notes=? WHERE module=? AND name=?",
                        (f"extra={r.get('extra_sections')} local={r.get('local_refs')}"[:200],
                         module, unit))
                if promotable:
                    r["ok"] = True
                    if pairs:
                        templates[unit] = pairs
                    profile = r.get("profile_flags")
                    if profile:
                        flag_path = ROOT / "config" / "GF7E01" / "unit_flags.json"
                        cur = json.loads(flag_path.read_text()) if flag_path.is_file() else {}
                        cur[unit] = list(dict.fromkeys([*cur.get(unit, []), *profile]))
                        flag_path.write_text(json.dumps(cur, indent=1, sort_keys=True) + "\n")
                    matched += 1
                    size = conn.execute(
                        "SELECT text_size FROM unit WHERE module=? AND name=?",
                        (module, unit)).fetchone()[0]
                    matched_bytes += size
                    if args.promote and not args.dry_run:
                        dest = (M.SRC / "GF7E01" / (unit + ".c") if module == "main"
                                else M.SRC / "GF7E01" / module / (unit + ".c"))
                        dest.parent.mkdir(parents=True, exist_ok=True)
                        shutil.copyfile(r["cpath"], dest)
                        if r.get("compiler", "GC/2.6") != "GC/2.6":
                            versions[f"{module}/{unit}"] = r["compiler"]
            if i % 100 == 0:
                print(f"[{i}/{len(units)}] matched={matched} lift_fail={lift_fail} "
                      f"compile_fail={compile_fail} {time.time()-t0:.0f}s", flush=True)
    conn.commit()
    if templates:
        rename_path = ROOT / "config" / "GF7E01" / "extab_rename.json"
        current = json.loads(rename_path.read_text()) if rename_path.is_file() else {}
        current.update(templates)
        rename_path.write_text(json.dumps(current, indent=1, sort_keys=True) + "\n")
    if versions:
        versions_file.write_text(json.dumps(versions, indent=2, sort_keys=True) + "\n")
    print(f"done: {len(units)} tried, {matched} matched, {matched_bytes} bytes, "
          f"{lift_fail} lift failures, {compile_fail} compile failures, "
          f"{time.time()-t0:.0f}s")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
