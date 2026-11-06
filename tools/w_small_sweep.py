#!/usr/bin/env python3
"""w_small's variant x recipe sweep: one command, every candidate body, exact residual.

The wave's loop is "write a body, compile it, read the first difference". Doing that
one shell command at a time costs a process spawn per attempt and hides which recipe
was tried. This tool takes many bodies and many recipes, compiles them in parallel
with per-worker TMPDIR (wibo's temp-file collision is the reason match.build has that
switch), and prints the best results with the instruction-level residual.

    python3 tools/w_small_sweep.py main:fn_801D11A8 --body v1=f1.c --body v2=f2.c \
        --recipe 'GC/1.3|-O4,p' --recipe 'GC/1.0|-O4,p' --top 5
    python3 tools/w_small_sweep.py m4:fn_8_2BD4 --bodies /path/dir --matrix --top 3

Read-only against the tree: every object goes to a fresh w_small work directory and
nothing is recorded in the project database (`SFA_NO_RECORD=1`).
"""
from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
import tempfile
import traceback
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
os.environ.setdefault("SFA_NO_RECORD", "1")

import match as M  # noqa: E402

WORK = ROOT / "scratch" / "work" / "w_small" / "sweep"
NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"

MATRIX = [
    ("GC/1.3", ["-O4,p"]),
    ("GC/1.2.5n", ["-O4,p"]),
    ("GC/2.6", ["-O4,p"]),
    ("GC/1.0", ["-O4,p"]),
    ("GC/1.3", ["-O4,s"]),
    ("GC/1.2.5n", ["-O4,s"]),
    ("GC/2.6", ["-O4,s"]),
    ("GC/1.0", ["-O4,s"]),
    ("GC/1.3", ["-O3,p"]),
    ("GC/2.6", ["-O3,p"]),
    ("GC/1.3", ["-O2,p"]),
    ("GC/2.6", ["-O1,p"]),
]


def defined_text(path: Path) -> list[str]:
    if not path.is_file() or not NM.is_file():
        return []
    out = subprocess.run([str(NM), "--defined-only", str(path)],
                         capture_output=True, text=True).stdout
    return sorted(line.split()[2] for line in out.splitlines()
                  if len(line.split()) >= 3 and line.split()[1] in ("T", "W"))


def load_bodies(args) -> list[tuple[str, str]]:
    out: list[tuple[str, str]] = []
    for spec in args.body or []:
        name, _, path = spec.partition("=")
        if not path:
            name, path = Path(name).stem, name
        out.append((name, Path(path).read_text()))
    if args.bodies:
        for ext in ("*.c", "*.cp", "*.cpp"):
            for p in sorted(Path(args.bodies).glob(ext)):
                out.append((p.stem, p.read_text()))
    if args.json:
        for name, text in json.loads(Path(args.json).read_text()).items():
            out.append((name, text))
    if not out:
        raise SystemExit("no bodies: use --body name=file.c, --bodies DIR or --json FILE")
    return out


def recipes(args) -> list[tuple[str, list[str]]]:
    if args.matrix:
        return list(MATRIX)
    if not args.recipe:
        return [("", [])]  # the unit's registered recipe / hint
    out = []
    import shlex
    for spec in args.recipe:
        comp, _, flags = spec.partition("|")
        out.append((comp or "", shlex.split(flags.replace(";", " "))))
    return out


def one(task) -> dict:
    module, unit, bname, src, compiler, flags = task
    try:
        return _one(module, unit, bname, src, compiler, flags)
    except Exception as exc:  # noqa: BLE001 - one bad recipe must not kill the sweep
        return {"body": bname, "compiler": compiler, "flags": flags, "built": False,
                "pct": -1.0, "ok": False, "sections": {}, "reloc": False, "syms": False,
                "resid": "", "log": f"{type(exc).__name__}: {exc}"}


def _one(module, unit, bname, src, compiler, flags) -> dict:
    key = f"{unit}__{bname}__{compiler.replace('/', '_')}__{'_'.join(flags)}"
    key = key.replace(",", "_").replace(" ", "_")
    lane = WORK / key
    lane.mkdir(parents=True, exist_ok=True)
    cpath = lane / f"{unit}.c"
    cpath.write_text(src)
    obj = lane / f"{unit}.o"
    paths = M.unit_paths(module, unit)
    flags = M.with_module_flags(module, flags)
    ok, log, used = M.build_like_install(cpath, obj, compiler or "GC/1.3", flags, paths["retail"])
    row = {"body": bname, "compiler": compiler, "flags": used, "built": ok,
           "pct": -1.0, "ok": False, "sections": {}, "reloc": False, "syms": False,
           "resid": "", "log": ""}
    if not ok:
        row["log"] = log[-600:]
        return row
    res = M.score(module, unit, obj, paths["retail"])
    row.update(pct=res.get("pct", -1.0), ok=res.get("ok", False),
               sections=res.get("sections", {}), reloc=res.get("reloc_equal", False))
    row["syms"] = defined_text(obj) == defined_text(paths["retail"])
    if not res.get("ok"):
        row["resid"] = residual(obj, paths["retail"])
    return row


def residual(obj: Path, retail: Path) -> str:
    import insn_diff as ID
    d = ID.diff(obj, retail, limit=6)
    lines = []
    for item in d.get("first_differences", []):
        lines.append(f"{item['offset']} R {item['retail']} | C {item['candidate']}")
    for item in d.get("relocation_deltas", [])[:3]:
        lines.append(f"reloc {item}")
    return "; ".join(lines)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--body", action="append")
    ap.add_argument("--bodies")
    ap.add_argument("--json")
    ap.add_argument("--recipe", action="append")
    ap.add_argument("--matrix", action="store_true")
    ap.add_argument("--top", type=int, default=5)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--json-out")
    a = ap.parse_args(argv)
    module, _, unit = a.unit.rpartition(":") if ":" in a.unit else ("main", "", a.unit)
    bodies = load_bodies(a)
    rec = recipes(a)
    tasks = [(module, unit, bn, src, c, f) for bn, src in bodies for c, f in rec]
    os.environ["MWCC_TMP"] = str(WORK / "tmp")
    rows = []
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for row in ex.map(one, tasks):
            rows.append(row)
    rows.sort(key=lambda r: (r["ok"] and r["syms"], r["pct"]), reverse=True)
    for r in rows[: a.top]:
        state = "EXACT" if (r["ok"] and r["syms"]) else ("sections" if r["ok"] else "partial")
        print(f"{state:8} {r['pct']:6.2f}%  syms={'ok' if r['syms'] else 'DIFF'}  "
              f"{r['body']}  {r['compiler']} {','.join(r['flags'])}")
        if not r["ok"]:
            bad = [k for k, v in r["sections"].items() if v != "ok"]
            if bad:
                print("         sections: " + ", ".join(k + "=" + str(r["sections"][k]) for k in bad))
        if r["resid"]:
            for line in r["resid"].split("; "):
                print(f"         {line}")
        if not r["built"]:
            print(f"         build failed: {r['log'].splitlines()[-1] if r['log'] else ''}")
    if a.json_out:
        Path(a.json_out).write_text(json.dumps(rows, indent=1))
    return 0 if any(r["ok"] and r["syms"] for r in rows) else 1


if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv[1:]))
    except Exception:
        traceback.print_exc()
        sys.exit(2)
