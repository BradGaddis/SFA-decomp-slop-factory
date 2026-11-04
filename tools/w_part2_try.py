#!/usr/bin/env python3
"""w_part2_try: compile one candidate source for a unit and report the diff.

The per-unit loop this slice needs: write a body, compile it the way an install
would (per-unit compiler + flags, module addressing mode, the build's post chain),
and get a verdict plus the first differing instructions.

    python3 tools/w_part2_try.py main:fn_801BBB6C cand.c
    python3 tools/w_part2_try.py main:fn_801BBB6C cand.c --recipe-matrix
    python3 tools/w_part2_try.py main:fn_801BBB6C --show-hint   # retail asm

`--recipe-matrix` tries every plausible compiler against the unit's flag entry
and prints the table, so a near miss is measured the way it will be submitted.
Exit 0 only when a section-exact object was produced.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

FLAGS_JSON = ROOT / "config" / "GF7E01" / "unit_flags.json"
MW_JSON = ROOT / "config" / "GF7E01" / "unit_mw.json"
MATRIX = ["GC/2.6", "GC/1.3", "GC/1.3.2", "GC/1.2.5n", "GC/2.0", "GC/1.2.5"]

_CACHE: dict[str, object] = {}
_FAITHFUL = None


def is_reconstruction(path: str | Path) -> bool:
    """False for a transcribed `asm void f(){ nofralloc ... }` body.

    The /var/tmp corpus is full of them: they reproduce the bytes exactly and are
    not a reconstruction, so every lane that searches scratch sources has to throw
    them out before it can call a hit a hit. integrate.py refuses them at submit,
    which is the right place for the *final* refusal - but a lane that keeps
    proposing them burns its budget and reports false green.
    """
    global _FAITHFUL
    try:
        if _FAITHFUL is None:
            import faithful  # noqa: PLC0415
            _FAITHFUL = faithful
        text = Path(path).read_text(errors="replace")
    except OSError:
        return False
    return not (_FAITHFUL.ASM_DEF.findall(text) + _FAITHFUL.ASM_BLOCK.findall(text))


def _json(path: Path) -> dict:
    key = str(path)
    if key not in _CACHE:
        _CACHE[key] = json.loads(path.read_text()) if path.is_file() else {}
    return _CACHE[key]


def recipe(unit: str) -> tuple[str, list[str]]:
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    flags = _json(FLAGS_JSON).get(f"{module}:{stem}") or _json(FLAGS_JSON).get(stem)
    mw = _json(MW_JSON).get(f"{module}:{stem}") or _json(MW_JSON).get(stem)
    if flags is None:
        retail = Path(M.unit_paths(module, stem)["retail"])
        secs = M.section_bytes(retail) if retail.is_file() else {}
        need_cpp = any(k.startswith((".extab", "extab")) for k in secs)
        flags = ["-O4,p"] + (["-Cpp_exceptions", "on"] if need_cpp else [])
    return (mw or "GC/2.6"), list(flags)


def disasm(obj: Path, limit: int = 80) -> list[str]:
    out = M.run([str(ROOT / "build/tools/binutils/powerpc-eabi-objdump"),
                 "-dr", "--section=.text", str(obj)]).stdout
    lines = []
    for ln in out.splitlines():
        if not ln.startswith(" ") or "\t" not in ln:
            continue
        lines.append(ln.split("\t", 1)[-1].strip())
    return lines[:limit]


def measure(unit: str, src: Path, compiler: str, flags: list[str]) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = prepare_candidate(unit, str(src), compiler, flags)
    if not out.get("built"):
        return {"unit": unit, "compiler": compiler, "flags": flags,
                "ok": False, "pct": 0.0, "built": False,
                "error": (out.get("error") or "").strip().splitlines()[-1:]}
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = Path(M.unit_paths(module, stem)["retail"])
    sc = dict(out.get("score") or {})
    sc["problems"] = M.object_equivalent(Path(out["obj"]), retail)
    sc["obj"] = out["obj"]
    sc["compiler"] = compiler
    sc["flags"] = out.get("flags") or flags
    sc["built"] = True
    return sc


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source", nargs="?")
    ap.add_argument("--compiler")
    ap.add_argument("--flags")
    ap.add_argument("--recipe-matrix", action="store_true")
    ap.add_argument("--show-hint", action="store_true")
    ap.add_argument("--diff", action="store_true")
    args = ap.parse_args(argv)

    unit = args.unit if ":" in args.unit else f"main:{args.unit}"
    mw, flags = recipe(unit)
    if args.compiler:
        mw = args.compiler
    if args.flags:
        flags = args.flags.split(",")

    module, _, stem = unit.rpartition(":")
    if args.show_hint or not args.source:
        print(Path(M.unit_paths(module, stem)["asm"]).read_text())
        if not args.source:
            return 0
    src = Path(args.source)
    compilers = [mw] + ([c for c in MATRIX if c != mw] if args.recipe_matrix else [])
    best = None
    for c in compilers:
        r = measure(unit, src, c, flags)
        if not r.get("built"):
            print(f"{unit} [{c} {' '.join(flags)}] does not compile: {r['error']}")
            continue
        mark = " EXACT" if r.get("ok") else " " + str(r.get("problems"))[:220]
        print(f"{unit} [{c} {' '.join(flags)}] pct {r['pct']:.2f}{mark}")
        if best is None or r["pct"] > best["pct"]:
            best = r
    if best and not best.get("ok") and (args.diff or True):
        retail = Path(M.unit_paths(module, stem)["retail"])
        a, b = disasm(retail, 200), disasm(Path(best["obj"]), 200)
        print("--- retail | candidate")
        for i in range(max(len(a), len(b))):
            x = a[i] if i < len(a) else ""
            y = b[i] if i < len(b) else ""
            print(f"{i*4:4d} {' ' if x == y else '!'} {x:36s} | {y}")
    return 0 if (best and best.get("ok")) else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
