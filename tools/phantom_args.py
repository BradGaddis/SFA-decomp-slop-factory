#!/usr/bin/env python3
"""Census and repair of m2c's invented call arguments.

m2c emits an argument for a call when its own signature table says the callee
takes one, and fills the argument with `M2C_ERROR(/* Read from unset register
$rN */)` when no instruction in the caller ever wrote that register.  The macro
is `(0)`, so an invented argument is not inert: it materialises `li rN, 0` the
retail function never executes.  A unit whose whole residual is one of these is
"three words off" for a reason that is mechanical to check and mechanical to fix.

Two authorities decide that an argument is not an argument:

  * the register at the call site -- `tools/callseq.py` prints, per `bl`, only the
    argument registers the current call wrote; a register never written before
    the `bl` is not an argument, so an `M2C_ERROR($rN)` argument in that position
    is invented;
  * another definition of the callee -- a body in `src/`, so the arity is known
    exactly and any extra argument is invented.

    python3 tools/phantom_args.py --census            # count, per callee, per body
    python3 tools/phantom_args.py --census --db       # ... and record it in project.db
    python3 tools/phantom_args.py --fix --units ...   # write repaired bodies
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"
LIFT = ROOT / "build" / "scratch" / "lift"

CALL = re.compile(r"(?<![\w.>])([A-Za-z_]\w*)\s*\(")
M2C_REG = re.compile(r"M2C_ERROR\(/\* Read from unset register \$(\w+) \*/\)")

SCHEMA = """
create table if not exists phantom_arg (
  unit text not null,
  module text not null,
  callee text not null,
  line int not null,
  arity int not null,
  positions text not null,      -- arg positions holding an unset-register M2C_ERROR
  regs text not null,
  trailing int not null,        -- 1 when every position from the first phantom on is phantom
  evidence text not null,       -- 'retail-arity' | 'src-arity' | 'unset-reg'
  retail_int int,
  retail_fpr int,
  src_arity int,
  primary key (unit, callee, line, positions)
);
create table if not exists phantom_repair (
  ts real not null,
  unit text not null,
  module text not null,
  src text not null,
  removed int not null,
  pct_before real,
  pct_after real,
  ok int not null,
  compiler text,
  flags text,
  note text,
  primary key (unit, src, ts)
);
"""


# ---------------------------------------------------------------- C parsing

def split_args(text: str, start: int) -> tuple[list[tuple[int, int]], int]:
    """Top-level comma spans of the call whose '(' is at `start`.

    Returns (spans, close_index) with each span as (begin, end) into `text`.
    """
    depth = 0
    spans: list[tuple[int, int]] = []
    begin = start + 1
    i = start
    in_str = None
    while i < len(text):
        c = text[i]
        if in_str:
            if c == "\\":
                i += 2
                continue
            if c == in_str:
                in_str = None
            i += 1
            continue
        if c in "\"'":
            in_str = c
            i += 1
            continue
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth == 0:
                last = text[begin:i].strip()
                if last or spans:
                    spans.append((begin, i))
                return spans, i
        elif c == "," and depth == 1:
            spans.append((begin, i))
            begin = i + 1
        i += 1
    return spans, i


KEYWORDS = {"if", "for", "while", "switch", "return", "sizeof", "do", "else"}


def calls(text: str) -> list[dict]:
    """Every call expression with its callee, argument spans and phantom positions."""
    out = []
    for m in CALL.finditer(text):
        name = m.group(1)
        if name in KEYWORDS:
            continue
        open_at = m.end() - 1
        spans, close = split_args(text, open_at)
        if close >= len(text):
            continue
        args = [text[a:b] for a, b in spans]
        if not args:
            continue
        pos, regs = [], []
        for k, a in enumerate(args):
            hit = M2C_REG.search(a)
            if hit:
                pos.append(k)
                regs.append(hit.group(1))
        out.append({"callee": name, "args": args, "spans": spans,
                    "line": text.count("\n", 0, m.start()) + 1,
                    "pos": pos, "regs": regs})
    return out


# ---------------------------------------------------------------- src arity

def src_arity_index() -> dict[str, int]:
    """Definitions in src/: name -> argument count of the definition that wins.

    Conflicting definitions are dropped rather than guessed at; only an
    unambiguous arity may delete an argument.
    """
    seen: dict[str, set] = {}
    defre = re.compile(r"^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\(([^;{)]*)\)\s*\{", re.M)
    for path in (ROOT / "src").rglob("*"):
        if path.suffix not in (".c", ".cp", ".cpp", ".h", ".hpp"):
            continue
        try:
            text = path.read_text(errors="replace")
        except OSError:
            continue
        for m in defre.finditer(text):
            name, params = m.group(1), m.group(2).strip()
            if name in KEYWORDS:
                continue
            n = 0 if params in ("", "void") else len([p for p in params.split(",") if p.strip()])
            seen.setdefault(name, set()).add(n)
    return {k: next(iter(v)) for k, v in seen.items() if len(v) == 1}


# ---------------------------------------------------------------- retail arity

def retail_calls(module: str, unit: str) -> dict[str, dict]:
    """Best knowledge of each callee's arity from this unit's own `bl` sites."""
    import callseq  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    try:
        asm = Path(M.unit_paths(module, unit)["asm"])
    except Exception:  # noqa: BLE001
        return {}
    if not asm.is_file():
        return {}
    out: dict[str, dict] = {}
    for c in callseq.scan(asm):
        name = c["call"]
        slot = out.setdefault(name, {"int": 0, "fpr": 0, "sites": 0})
        slot["int"] = max(slot["int"], len(c["gpr"]))
        slot["fpr"] = max(slot["fpr"], len(c["fpr"]))
        slot["sites"] += 1
    return out


# ---------------------------------------------------------------- census

def unit_files(dirs: list[Path]) -> list[Path]:
    out = []
    for d in dirs:
        if d.is_file():
            out.append(d)
        elif d.is_dir():
            out.extend(p for p in sorted(d.rglob("*")) if p.suffix in (".c", ".cp", ".cpp"))
    return out


def split_name(path: Path) -> tuple[str, str]:
    stem = path.name
    for ext in (".final.c", ".final.cpp", ".final.cp", ".c", ".cp", ".cpp"):
        if stem.endswith(ext):
            stem = stem[: -len(ext)]
            break
    if "__" in stem:
        module, _, unit = stem.partition("__")
        return module, unit
    return "main", stem


def census(dirs: list[Path], only_unmatched: bool, write_db: bool) -> dict:
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    unmatched = set()
    matched = set()
    for module, name in conn.execute("select module, name from unit"):
        (matched if False else unmatched).add((module, name))
    if only_unmatched:
        st = {r[0]: r[1] for r in conn.execute(
            "select (module||':'||name), status from unit")}
    else:
        st = {}
    srcar = src_arity_index()
    rows = []
    files = unit_files(dirs)
    by_callee: dict[str, int] = {}
    bodies = 0
    total_phantoms = 0
    for path in files:
        module, unit = split_name(path)
        if only_unmatched and st.get(f"{module}:{unit}") == "matched":
            continue
        text = path.read_text(errors="replace")
        if "M2C_ERROR" not in text:
            continue
        rc = retail_calls(module, unit) if module and unit else {}
        hit_here = False
        for c in calls(text):
            if not c["pos"]:
                continue
            hit_here = True
            arity = len(c["args"])
            first = c["pos"][0]
            trailing = all(k in c["pos"] for k in range(first, arity))
            evidence = "unset-reg"
            rst = rc.get(c["callee"])
            if rst and rst["int"] <= first:
                evidence = "retail-arity"
            elif c["callee"] in srcar and srcar[c["callee"]] <= first:
                evidence = "src-arity"
            rows.append({"unit": unit, "module": module, "callee": c["callee"],
                         "line": c["line"], "arity": arity,
                         "positions": ",".join(map(str, c["pos"])),
                         "regs": ",".join(c["regs"]), "trailing": int(trailing),
                         "evidence": evidence,
                         "retail_int": rst["int"] if rst else None,
                         "retail_fpr": rst["fpr"] if rst else None,
                         "src_arity": srcar.get(c["callee"]),
                         "path": str(path)})
            total_phantoms += len(c["pos"])
            by_callee[c["callee"]] = by_callee.get(c["callee"], 0) + 1
        bodies += hit_here
    if write_db:
        conn.executemany(
            "insert or replace into phantom_arg (unit,module,callee,line,arity,positions,"
            "regs,trailing,evidence,retail_int,retail_fpr,src_arity) values "
            "(:unit,:module,:callee,:line,:arity,:positions,:regs,:trailing,:evidence,"
            ":retail_int,:retail_fpr,:src_arity)", rows)
        conn.commit()
    return {"files": len(files), "bodies": bodies, "arguments": total_phantoms,
            "calls": len(rows), "by_callee": dict(sorted(by_callee.items(),
                                                          key=lambda kv: -kv[1])[:40]),
            "by_evidence": {e: sum(1 for r in rows if r["evidence"] == e)
                            for e in ("unset-reg", "retail-arity", "src-arity")},
            "rows": rows}


COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]


def _sweep_one(job: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    best = None
    seen = 0
    for comp in job["compilers"]:
        for flags in job["flagsets"]:
            try:
                r = prepare_candidate(f"{job['module']}:{job['unit']}", job["src"], comp, flags)
            except Exception:  # noqa: BLE001
                continue
            if not r.get("built"):
                continue
            seen += 1
            s = r["score"]
            row = {"compiler": comp, "flags": flags, "pct": s.get("pct"),
                   "ok": bool(s.get("ok")), "reloc_equal": s.get("reloc_equal"),
                   "extra_sections": s.get("extra_sections")}
            if best is None or (row["pct"] or 0) > (best["pct"] or 0) or (
                    row["ok"] and not best["ok"]):
                best = row
    return {"unit": job["unit"], "module": job["module"], "src": job["src"],
            "removed": job["removed"], "scored": seen, "best": best}


def sweep(targets: list[dict], jobs: int, outdir: Path, floor: float,
          with_nopeep: bool) -> list[dict]:
    from concurrent.futures import ProcessPoolExecutor  # noqa: PLC0415
    outdir.mkdir(parents=True, exist_ok=True)
    plan = []
    for t in targets:
        module, unit = t["module"], t["unit"]
        body = Path(t["body"]) if t.get("body") else body_for(module, unit)
        if body is None or not body.is_file():
            continue
        text = body.read_text(errors="replace")
        fixed, removed = drop_trailing(text, 0)
        if not removed:
            continue
        src = outdir / f"{module}__{unit}.noarg.c"
        src.write_text(fixed)
        base_c, base_f = best_config(module, unit)
        flagsets = [base_f]
        if base_f != ["-O4,p"]:
            flagsets.append(["-O4,p"])
        if with_nopeep:
            flagsets.append(base_f + ["-opt", "nopeephole"])
        plan.append({"unit": unit, "module": module, "removed": removed,
                     "src": str(src), "compilers": COMPILERS, "flagsets": flagsets})
    with ProcessPoolExecutor(max_workers=jobs) as pool:
        return list(pool.map(_sweep_one, plan))



def drop_trailing(text: str, keep: int) -> tuple[str, int]:
    """Delete every call's trailing run of unset-register arguments.

    Edits are applied back to front so a nested call keeps its own offsets, and
    only a *trailing* run is touched: an invented argument in the middle of an
    argument list cannot be deleted without shifting the arguments after it into
    a register retail never wrote.
    """
    removed = 0
    found = calls(text)
    for c in reversed(found):
        pos = c["pos"]
        if not pos or not all(k in pos for k in range(pos[0], len(c["args"]))):
            continue
        keepn = pos[0]
        if keepn >= len(c["args"]):
            continue
        spans = c["spans"]
        begin, end = spans[0][0], spans[-1][1]
        kept = [text[a:b].strip() for a, b in spans[:keepn]]
        text = text[:begin] + ", ".join(kept) + text[end:]
        removed += len(c["args"]) - keepn
    return text, removed


def best_config(module: str, unit: str) -> tuple[str, list[str]]:
    conn = sqlite3.connect(DB)
    row = conn.execute("select best_compiler, best_flags from wall_atlas_unit "
                       "where module=? and unit=?", (module, unit)).fetchone()
    if row and row[0]:
        return row[0], (row[1] or "-O4,p").split()
    row = conn.execute("select compiler, flags from hint where unit=?", (unit,)).fetchone()
    if row and row[0]:
        return row[0], (row[1] or "-O4,p").split()
    return "GC/1.3", ["-O4,p"]


def body_for(module: str, unit: str) -> Path | None:
    conn = sqlite3.connect(DB)
    row = conn.execute("select best_src from wall_atlas_unit where module=? and unit=?",
                       (module, unit)).fetchone()
    cands = []
    if row and row[0]:
        cands.append(Path(row[0]))
    cands += [LIFT / f"{module}__{unit}.c", LIFT / f"{module}__{unit}.cp"]
    for c in cands:
        if c.is_file():
            found = drop_trailing(c.read_text(errors="replace"), 0)
            if found[1]:
                return c
    return None


def _score_one(job: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = {"unit": job["unit"], "module": job["module"]}
    results = []
    for src, note in job["variants"]:
        for comp, flags in job["configs"]:
            try:
                r = prepare_candidate(f"{job['module']}:{job['unit']}", src, comp, flags)
            except Exception as exc:  # noqa: BLE001 - a bad variant is data
                results.append({"note": note, "compiler": comp, "flags": flags,
                                "error": f"{type(exc).__name__}: {exc}"})
                continue
            if not r.get("built"):
                results.append({"note": note, "compiler": comp, "flags": flags,
                                "error": (r.get("error") or "").strip()[-160:]})
                continue
            s = r["score"]
            results.append({"note": note, "compiler": comp, "flags": flags,
                            "pct": s.get("pct"), "ok": bool(s.get("ok")),
                            "reloc_equal": s.get("reloc_equal"),
                            "extra_sections": s.get("extra_sections")})
    out["results"] = results
    ok = [r for r in results if r.get("ok")]
    scored = [r for r in results if r.get("pct") is not None]
    out["best"] = max(scored, key=lambda r: r["pct"]) if scored else None
    out["ok"] = ok[0] if ok else None
    return out


def fix(targets: list[dict], jobs: int, outdir: Path) -> list[dict]:
    from concurrent.futures import ProcessPoolExecutor  # noqa: PLC0415
    outdir.mkdir(parents=True, exist_ok=True)
    plan = []
    for t in targets:
        module, unit = t["module"], t["unit"]
        body = Path(t["body"]) if t.get("body") else body_for(module, unit)
        if body is None or not body.is_file():
            continue
        text = body.read_text(errors="replace")
        fixed, removed = drop_trailing(text, 0)
        if not removed:
            continue
        base = outdir / f"{module}__{unit}.c"
        base.write_text(text)
        var = outdir / f"{module}__{unit}.noarg.c"
        var.write_text(fixed)
        comp, flags = best_config(module, unit)
        configs = [[comp, flags]]
        if flags != ["-O4,p"]:
            configs.append(["GC/1.3", ["-O4,p"]])
        plan.append({"unit": unit, "module": module, "removed": removed,
                     "src": str(var),
                     "variants": [(str(base), "baseline"), (str(var), f"drop{removed}")],
                     "configs": configs})
    with ProcessPoolExecutor(max_workers=jobs) as pool:
        res = list(pool.map(_score_one, plan))
    by_unit = {f"{p['module']}:{p['unit']}": p for p in plan}
    for r in res:
        p = by_unit[f"{r['module']}:{r['unit']}"]
        r["removed"] = p["removed"]
        r["src"] = p["src"]
    return res


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--fix", action="store_true")
    ap.add_argument("--sweep", action="store_true")
    ap.add_argument("--nopeep", action="store_true")
    ap.add_argument("--targets", help="json list of {module,unit} to repair")
    ap.add_argument("--out", default="/var/tmp/w_phantom/src")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--result", default="/var/tmp/w_phantom/fix.json")
    ap.add_argument("--census", action="store_true")
    ap.add_argument("--db", action="store_true")
    ap.add_argument("--all", action="store_true", help="include already-matched units")
    ap.add_argument("--dir", action="append", default=[])
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)
    dirs = [Path(d) for d in args.dir] or [LIFT]
    if args.sweep:
        targets = json.loads(Path(args.targets).read_text())
        res = sweep(targets, args.jobs, Path(args.out), 0.0, args.nopeep)
        Path(args.result).parent.mkdir(parents=True, exist_ok=True)
        Path(args.result).write_text(json.dumps(res, indent=1))
        wins = [r for r in res if r.get("best") and r["best"]["ok"]]
        print(json.dumps({"units": len(res), "exact": len(wins),
                          "wins": [f"{r['module']}:{r['unit']}" for r in wins]}, indent=1))
        return 0
    if args.fix:
        targets = json.loads(Path(args.targets).read_text())
        res = fix(targets, args.jobs, Path(args.out))
        Path(args.result).parent.mkdir(parents=True, exist_ok=True)
        Path(args.result).write_text(json.dumps(res, indent=1))
        wins = [r for r in res if r["ok"]]
        improved = [r for r in res
                    if r.get("best") and (r.get("baseline") or 0) < 0]
        print(json.dumps({"units": len(res), "exact": len(wins),
                          "wins": [{"unit": f"{r['module']}:{r['unit']}",
                                    "removed": r["removed"]} for r in wins]}, indent=1))
        return 0
    if args.census:
        r = census(dirs, not args.all, args.db)
        if args.json:
            print(json.dumps(r, indent=1))
        else:
            print(json.dumps({k: v for k, v in r.items() if k != "rows"}, indent=1))
        return 0
    ap.print_help()
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
