#!/usr/bin/env python3
"""Enumerate m2c RECONSTRUCTION modes for one unit and rank the bodies they produce.

WHY THIS EXISTS
---------------
The dominant blocker on the open ordinary-c sample is `text`: the body compiles, but
to the wrong size.  Most of those are not spelling mistakes - m2c recovered the wrong
CONTROL FLOW, and no find/replace edit can turn one reconstruction family into another.
The project only ever asked m2c for three cells (default, `--no-switches`, no frame),
so a body that landed in the wrong family looked like a dead end when it was really
one flag away from a different shape.

m2c exposes a real knob space - gotos-only, `--passes 1..3`, `--void`, `--no-andor`,
`--no-unk-inference`, `--no-stack-spill` - and each one produces a genuinely different
C body from the same retail object.  This module runs that matrix, repairs what does
not compile with the project's rule engine (`lift_scaffold`), scores every survivor
through the INSTALL path, and ranks by the progress tuple.  It is the cheap alternative
to hand-writing a body: 10-13 compiles, one call.

USAGE
    python3 tools/lift_matrix.py main:fn_801FACE0
    python3 tools/lift_matrix.py main:fn_801FACE0 --modes gotos,passes1 --repair
    python3 tools/lift_matrix.py main:fn_801FACE0 --json

Every measured cell is written to `lift_try`, so `untried` can answer "which
reconstruction has never been tried here" and `rule_mine` can see which families win.

Library use:
    from lift_matrix import run
    out = run("main:fn_801FACE0", modes=["gotos", "passes1"], repair=True)
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", str(ROOT / "build" / "scratch" / "cand" / "tmp"))

CAND = ROOT / "scratch" / "cand"

# Ordered cheapest/most-likely first, because `limit` truncates the list.  `default`
# is the body every lane already starts from, so it is the baseline, not an experiment.
MODES: list[dict] = [
    {"name": "default", "args": []},
    {"name": "gotos", "args": ["--gotos-only"]},
    {"name": "passes1", "args": ["--passes", "1"]},
    {"name": "passes3", "args": ["--passes", "3"]},
    {"name": "no-andor", "args": ["--no-andor"]},
    {"name": "void", "args": ["--void"]},
    {"name": "no-unk", "args": ["--no-unk-inference"]},
    {"name": "no-spill", "args": ["--no-stack-spill"]},
    {"name": "switches-on", "args": [], "switches": True},
    {"name": "switches-off", "args": ["--no-switches"]},
    {"name": "gotos+void", "args": ["--gotos-only", "--void"]},
    {"name": "passes1+gotos", "args": ["--passes", "1", "--gotos-only"]},
    {"name": "no-frame", "args": [], "frame": False},
]
BY_NAME = {m["name"]: m for m in MODES}

SCHEMA = """
CREATE TABLE IF NOT EXISTS lift_try (
    unit       TEXT NOT NULL,
    mode       TEXT NOT NULL,
    sha1       TEXT NOT NULL,
    path       TEXT NOT NULL DEFAULT '',
    compiler   TEXT NOT NULL DEFAULT '',
    flags      TEXT NOT NULL DEFAULT '[]',
    built      INTEGER NOT NULL DEFAULT 0,
    repaired   INTEGER NOT NULL DEFAULT 0,
    size_equal INTEGER NOT NULL DEFAULT 0,
    multiset_equal INTEGER NOT NULL DEFAULT 0,
    seq_exact  REAL,
    folded_exact REAL,
    installable INTEGER NOT NULL DEFAULT 0,
    verdict    TEXT NOT NULL DEFAULT '',
    cost_s     REAL NOT NULL DEFAULT 0,
    ts         REAL NOT NULL,
    PRIMARY KEY (unit, mode, sha1)
);
"""


def connect():
    import db  # noqa: PLC0415
    con = db.connect()
    con.executescript(SCHEMA)
    return con


def _sha(text: str) -> str:
    return hashlib.sha1(text.encode("utf-8", "replace")).hexdigest()[:12]


def _rank(row: dict) -> tuple:
    """The project's progress tuple; positional pct is deliberately absent."""
    return (1 if row.get("size_equal") else 0,
            1 if row.get("multiset_equal") else 0,
            row.get("seq_exact") if row.get("seq_exact") is not None else -1.0,
            row.get("folded_exact") if row.get("folded_exact") is not None else -1.0)


def _measure(unit: str, path: Path, compiler: str, flags: list[str]) -> dict:
    import body_sweep  # noqa: PLC0415
    try:
        return body_sweep.one((unit, str(path), compiler, list(flags or []), "", True))
    except Exception as exc:  # noqa: BLE001 - a bad cell is data
        return {"built": False, "error": f"{type(exc).__name__}: {exc}"[:400]}


def run(unit: str, modes: list[str] | None = None, wave: str = "lift",
        repair: bool = True, force: bool = False, record: bool = True,
        compiler: str | None = None, flags: list[str] | None = None) -> dict:
    """Lift `unit` under every requested mode, score each body, rank by the tuple.

    `repair` sends a non-compiling body through lift_scaffold (the same rule engine
    every lane uses).  Without it a third of the matrix is unscoreable and looks like
    noise; with it those cells become the near-miss bodies a lane can finish.
    """
    import match as M  # noqa: PLC0415
    from paths import resolve_unit  # noqa: PLC0415

    resolved = resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    full = f"{module}:{name}"
    wanted = [BY_NAME[m] for m in (modes or []) if m in BY_NAME] or MODES
    if modes:
        unknown = [m for m in modes if m not in BY_NAME]
        if unknown:
            return {"unit": full, "error": f"unknown mode(s): {', '.join(unknown)}",
                    "known": sorted(BY_NAME)}

    if not compiler:
        try:
            from handlers.lanes import resolve_recipe  # noqa: PLC0415
            compiler, flags = resolve_recipe(module, name)
        except Exception:  # noqa: BLE001 - fall back to the module default
            compiler, flags = "GC/2.6", ["-O4,p"]
    flags = list(flags or [])

    out_dir = CAND / wave / module
    out_dir.mkdir(parents=True, exist_ok=True)
    rows: list[dict] = []
    started = time.time()
    for mode in wanted:
        path = out_dir / f"{name}.{mode['name']}.c"
        if path.is_file() and not force:
            text = path.read_text(errors="replace")
        else:
            try:
                M.lift(module, name, path, switches=mode.get("switches"),
                       frame=mode.get("frame", True), m2c_args=mode.get("args") or None)
            except SystemExit:
                rows.append({"unit": full, "mode": mode["name"], "built": False,
                             "verdict": "m2c produced no body", "repaired": False})
                continue
            except Exception as exc:  # noqa: BLE001 - one mode must not kill the matrix
                rows.append({"unit": full, "mode": mode["name"], "built": False,
                             "verdict": f"{type(exc).__name__}: {exc}"[:300],
                             "repaired": False})
                continue
            if not path.is_file():
                rows.append({"unit": full, "mode": mode["name"], "built": False,
                             "verdict": "m2c produced no body", "repaired": False})
                continue
            text = path.read_text(errors="replace")

        t0 = time.time()
        row = _measure(full, path, compiler, flags)
        repaired = False
        if repair and not row.get("built"):
            # Same rule engine as every lane: a body that does not compile is not a
            # dead end, and the repaired text is what the next stage would use anyway.
            try:
                import lift_scaffold  # noqa: PLC0415
                work = out_dir / f"{name}.{mode['name']}.repair.c"
                ok, fixed, _ctx, log = lift_scaffold.repair(text, work, compiler, flags)
            except Exception:  # noqa: BLE001
                ok, fixed, log = False, "", ""
            if ok and fixed:
                path = out_dir / f"{name}.{mode['name']}.fixed.c"
                path.write_text(fixed)
                row = _measure(full, path, compiler, flags)
                repaired = bool(row.get("built"))
                if not repaired:
                    tail = (log or "").strip().splitlines()
                    row["error"] = tail[-1] if tail else (row.get("error") or "")
        row.update({"unit": full, "mode": mode["name"], "path": _rel(path),
                    "compiler": compiler, "flags": flags, "repaired": repaired,
                    "args": mode.get("args") or [], "cost_s": round(time.time() - t0, 2),
                    "sha1": _sha(text)})
        row["verdict"] = _verdict(row)
        rows.append(row)

    rows.sort(key=_rank, reverse=True)
    for row in rows:
        # A caller's recipe wins: cand_search acquired a body under a specific
        # compiler/flags and measures every lift under that same cell.
        row.setdefault("compiler", compiler)
        row.setdefault("flags", flags)
    best = rows[0] if rows else None
    if best and best.get("built") and best.get("path"):
        best_path = ROOT / best["path"]
        target = out_dir / f"{name}.best.c"
        try:
            target.write_text(best_path.read_text(errors="replace"))
            best["best_path"] = _rel(target)
        except OSError:
            best["best_path"] = best.get("path")

    if record and rows:
        con = connect()
        try:
            now = time.time()
            for row in rows:
                con.execute(
                    "INSERT OR REPLACE INTO lift_try(unit, mode, sha1, path, compiler, "
                    "flags, built, repaired, size_equal, multiset_equal, seq_exact, "
                    "folded_exact, installable, verdict, cost_s, ts) "
                    "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (full, row["mode"], row.get("sha1") or "", row.get("path") or "",
                     compiler, json.dumps(flags), 1 if row.get("built") else 0,
                     1 if row.get("repaired") else 0,
                     1 if row.get("size_equal") else 0,
                     1 if row.get("multiset_equal") else 0,
                     row.get("seq_exact"), row.get("folded_exact"),
                     1 if row.get("installable") else 0,
                     (row.get("verdict") or "")[:400], row.get("cost_s") or 0.0, now))
            con.commit()
        finally:
            con.close()

    return {"unit": full, "compiler": compiler, "flags": flags,
            "modes": [m["name"] for m in wanted], "rows": rows,
            "best": {k: best.get(k) for k in
                     ("mode", "path", "best_path", "size_equal", "multiset_equal",
                      "seq_exact", "folded_exact", "installable", "repaired",
                      "verdict")} if best else None,
            "installable": bool(best and best.get("installable")),
            "cost_s": round(time.time() - started, 2),
            "next": _next(best, rows)}


def batch(wave: str, blocker: str = "text", limit: int = 50,
          modes: list[str] | None = None, repair: bool = True) -> dict:
    """Run the matrix over a wave's frontier and report which units it moved.

    The frontier already says which units are blocked on the body's SHAPE; this runs
    the reconstruction matrix on exactly those and compares each unit's new best tuple
    with the tuple the candidate wave recorded, so the yield is measured, not assumed.
    """
    con = connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT f.unit, f.objective AS old_objective, c.path, c.compiler, c.flags "
            "FROM candidate_frontier f LEFT JOIN candidate c "
            "  ON c.wave=f.wave AND c.unit=f.unit "
            "WHERE f.wave=? AND f.blocker=? ORDER BY f.ts DESC LIMIT ?",
            (wave, blocker, max(1, int(limit))))]
    finally:
        con.close()
    moved, considered, errors = [], 0, []
    for row in rows:
        considered += 1
        print(json.dumps({"i": considered, "of": len(rows), "unit": row["unit"],
                          "moved": len(moved)}), flush=True)
        try:
            out = run(row["unit"], modes=modes, wave=f"lift-{wave}", repair=repair)
        except Exception as exc:  # noqa: BLE001 - one unit must not kill the batch
            errors.append({"unit": row["unit"], "error": f"{type(exc).__name__}: {exc}"[:200]})
            continue
        best = out.get("best") or {}
        old = _loads(row.get("old_objective")) or [0, 0, -1.0, -1.0]
        new = [1 if best.get("size_equal") else 0, 1 if best.get("multiset_equal") else 0,
               best.get("seq_exact") if best.get("seq_exact") is not None else -1.0,
               best.get("folded_exact") if best.get("folded_exact") is not None else -1.0]
        if tuple(new) > tuple(old or [0, 0, -1.0, -1.0]):
            moved.append({"unit": row["unit"], "mode": best.get("mode"),
                          "old": old, "new": new,
                          "path": best.get("best_path") or best.get("path"),
                          "delta_seq": round((new[2] or 0) - (old[2] or 0), 2)})
    moved.sort(key=lambda r: -r["delta_seq"])
    return {"wave": wave, "blocker": blocker, "considered": considered,
            "moved": len(moved), "errors": errors, "rows": moved,
            "note": "a unit moved when the matrix produced a strictly better tuple than "
                    "the candidate wave recorded"}


def _loads(value):
    try:
        return json.loads(value) if isinstance(value, str) else value
    except (ValueError, TypeError):
        return None


def _verdict(row: dict) -> str:
    if row.get("installable"):
        return "installable"
    if not row.get("built"):
        return ((row.get("error") or "does not compile").strip().splitlines() or [""])[-1][:300]
    if not row.get("size_equal"):
        size = row.get("size") or {}
        if isinstance(size, dict):
            return (f".text {size.get('cand')} insns vs retail {size.get('retail')} "
                    f"({size.get('delta'):+d})" if size.get("delta") is not None else
                    f".text {size.get('cand')} insns vs retail {size.get('retail')}")
        return f".text {size} vs retail"
    return "; ".join((row.get("not_installable") or [])[:2]) or "size-equal, not exact"


def _next(best: dict | None, rows: list[dict]) -> str:
    if not best:
        return "no body"
    if best.get("installable"):
        return "installable: submit through land_manifest, do not rewrite the body"
    if not rows or not any(r.get("built") for r in rows):
        return "no mode compiled: write the body or try skeleton_try"
    if best.get("size_equal"):
        return "size-equal: repair the instruction bag (word_repair_propose / diff_report)"
    return ("the reconstruction family is still wrong: try the remaining modes, then "
            "skeleton_try; do not spend compiles on find/replace edits")


def _rel(path) -> str:
    p = Path(path)
    try:
        return str(p.resolve().relative_to(ROOT))
    except (ValueError, OSError):
        return str(path)


def self_test() -> int:
    """Invariants that a compile cannot check: mode table, ranking, verdicts."""
    failures = []
    names = [m["name"] for m in MODES]
    if len(names) != len(set(names)):
        failures.append("duplicate mode name")
    if set(names) != set(BY_NAME):
        failures.append("BY_NAME disagrees with MODES")
    # `default` must be the baseline every lane already runs, not an experiment.
    if not MODES or MODES[0]["name"] != "default" or MODES[0]["args"]:
        failures.append("default mode is not the unflagged baseline")
    bigger = {"size_equal": 0, "multiset_equal": 0, "seq_exact": 99.0, "folded_exact": 99.0}
    equal = {"size_equal": 1, "multiset_equal": 0, "seq_exact": 10.0, "folded_exact": 10.0}
    if _rank(bigger) >= _rank(equal):
        failures.append("size_equal must outrank a higher sequence score (the project rule)")
    if "insns" not in _verdict({"built": True, "size_equal": 0,
                                "size": {"cand": 3, "retail": 4, "delta": -1}}):
        failures.append("size mismatch verdict does not name the instruction count")
    if _verdict({"built": False, "error": "boom\nlast line"}) != "last line":
        failures.append("compile failure verdict must keep the compiler's last line")
    print(json.dumps({"self_test": "fail" if failures else "ok", "failures": failures},
                     indent=1))
    return 1 if failures else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("unit", nargs="?")
    ap.add_argument("--modes", help="comma-separated subset (default: all)")
    ap.add_argument("--wave", default="lift")
    ap.add_argument("--no-repair", action="store_true")
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--batch", metavar="WAVE",
                    help="run the matrix over a candidate wave's frontier instead of one unit")
    ap.add_argument("--blocker", default="text")
    ap.add_argument("--limit", type=int, default=50)
    a = ap.parse_args(argv)
    if a.self_test:
        return self_test()
    modes = [m for m in (a.modes or "").split(",") if m] or None
    if a.batch:
        out = batch(a.batch, blocker=a.blocker, limit=a.limit, modes=modes,
                    repair=not a.no_repair)
        print(json.dumps(out, indent=1, default=str))
        return 0
    if not a.unit:
        ap.error("a unit or --batch WAVE is required")
    out = run(a.unit, modes=modes, wave=a.wave, repair=not a.no_repair, force=a.force)
    if a.json:
        print(json.dumps(out, indent=1, default=str))
        return 0
    print(f"{out['unit']}  recipe {out['compiler']} {out['flags']}")
    for row in out.get("rows") or []:
        print(f"  {row['mode']:14s} built={int(bool(row.get('built')))} "
              f"size={int(bool(row.get('size_equal')))} "
              f"seq={row.get('seq_exact')} folded={row.get('folded_exact')} "
              f"{row['verdict'][:90]}")
    print("next:", out["next"])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
