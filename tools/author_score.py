#!/usr/bin/env python3
"""Authoring loop helper: compile a draft and score it against retail.

    python3 tools/author_score.py <module:unit> <src.c> [--compiler GC/1.3] [--flags "-O4,p -sdata 0 -sdata2 0"] [--diff] [--disasm]

Prints the score (pct, first_diff, section status) and, with --diff, the first N
differing text words (retail vs candidate) plus a hint of the surrounding instructions.
With --disasm, prints the retail disassembly via `tools/dtk elf disasm`.

Resolves the unit's recipe from wall_atlas_unit (best_compiler/best_flags) when not given.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"


def _recipe(module: str, name: str) -> tuple[str, list[str]]:
    c = sqlite3.connect(DB, timeout=120)
    row = c.execute(
        "SELECT best_compiler, best_flags FROM wall_atlas_unit WHERE module=? AND unit=?",
        (module, name)).fetchone()
    c.close()
    if row and row[0]:
        fl = row[1]
        if isinstance(fl, str):
            import shlex
            fl = shlex.split(fl)
        return row[0], list(fl or [])
    return "GC/1.3", M.default_flags(module)


def score_one(module: str, name: str, src: Path, compiler: str, flags: list[str],
              diff: bool = False) -> dict:
    paths = M.unit_paths(module, name)
    retail = paths["retail"]
    obj = ROOT / "build" / "scratch" / "author" / f"{module}__{name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    flags = M.with_module_flags(module, flags)
    ok, log, used = M.build_like_install(src, obj, compiler, flags, retail)
    if not ok:
        tail = (log or "").strip().splitlines()
        return {"unit": f"{module}:{name}", "ok": False, "compile": False,
                "error": (tail[-1] if tail else "?")[:200]}
    sc = M.score(module, name, obj, retail)
    sc["compile"] = True
    sc["compiler"] = compiler
    sc["flags"] = used
    if diff:
        sc["diff"] = diff_words(module, name, obj, retail)
    return sc


def diff_words(module: str, name: str, obj: Path, retail: Path, limit: int = 40) -> list:
    tb = M.section_bytes(retail)
    cb = M.section_bytes(obj)
    t = tb.get(".text", b"")
    c = cb.get(".text", b"")
    out = []
    for i in range(min(len(t), len(c)) // 4):
        tw = int.from_bytes(t[i*4:i*4+4], "big")
        cw = int.from_bytes(c[i*4:i*4+4], "big")
        if tw != cw:
            out.append({"off": i*4, "retail": f"{tw:08X}", "cand": f"{cw:08X}"})
            if len(out) >= limit:
                break
    return out


def disasm(module: str, name: str) -> str:
    retail = M.unit_paths(module, name)["retail"]
    if not retail.is_file():
        return f"no retail {retail}"
    proc = subprocess.run([str(ROOT / "tools" / "dtk"), "elf", "disasm", str(retail)],
                          capture_output=True, text=True)
    return proc.stdout or proc.stderr


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", help="module:name")
    ap.add_argument("src", help="candidate source path")
    ap.add_argument("--compiler")
    ap.add_argument("--flags")
    ap.add_argument("--diff", action="store_true")
    ap.add_argument("--disasm", action="store_true")
    a = ap.parse_args(argv)
    module, _, name = a.unit.partition(":")
    if not name:
        name, module = module, "main"
    src = Path(a.src)
    if not src.is_file():
        print(f"no source {src}", file=sys.stderr)
        return 2
    if a.disasm:
        print(disasm(module, name))
        return 0
    comp, flags = _recipe(module, name)
    if a.compiler:
        comp = a.compiler
    if a.flags:
        import shlex
        flags = shlex.split(a.flags)
    sc = score_one(module, name, src, comp, flags, diff=a.diff)
    if not sc.get("compile"):
        print(f"{module}:{name}: COMPILE FAIL: {sc.get('error')}")
        return 1
    print(f"{module}:{name}: pct={sc['pct']:.2f} ok={sc['ok']} "
          f"reloc={sc['reloc_equal']} extra={sc['extra_sections']} "
          f"compiler={sc['compiler']} flags={' '.join(sc['flags'])}")
    if sc.get("first_diff") is not None:
        print(f"  first_diff=0x{sc['first_diff']:X}")
    for sec, st in sc.get("sections", {}).items():
        if st != "ok":
            print(f"  section {sec}: {st}")
    if a.diff:
        for d in sc.get("diff", []):
            print(f"  +0x{d['off']:X} retail={d['retail']} cand={d['cand']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
