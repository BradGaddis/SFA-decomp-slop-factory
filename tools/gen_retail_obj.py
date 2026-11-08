#!/usr/bin/env python3
"""Regenerate a missing RETAIL split object from the dtk assembly split.

WHY THIS EXISTS
---------------
`build/<ver>/[<module>/]obj/<unit>.o` is ground truth: every post fixer compares
the candidate against it, and the linker takes it as an input. A unit can be
added to the splits after the object set was generated, so the split and its
`asm/<unit>.s` exist while the object does not. Then:

  * `configure.py` emits a link rule for a file that does not exist
    ("missing and no known rule to make it"), breaking that module's build, and
  * a verified 100% body cannot install - the post chain aborts with
    FileNotFoundError, which reads as a hash-gate failure.

Measured 2026-11-08: `mb10a:fn_18_49F0` and `m0:fn_4_2548` were in this state
while their split neighbours were fine; two verified bodies were blocked.

HOW IT RECONSTRUCTS THE OBJECT
------------------------------
The dtk assembly split is a faithful transcription of the retail bytes (that is
its whole contract). Assembling it with the project's powerpc-eabi-as produces a
`.text` identical to the retail object - verified byte-for-byte against
fn_18_4C38 before this tool was trusted. The missing object is therefore just
that assembly, assembled with the Gekko extensions enabled.

    python3 tools/gen_retail_obj.py mb10a fn_18_49F0 [--check]
    python3 tools/gen_retail_obj.py --all-missing      # every gap in the tree

Exit codes: 0 = object present or written; 1 = could not assemble; 2 = --check
and the object is missing.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
AS = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-as"
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"


def _paths(module: str, unit: str) -> tuple[Path, Path]:
    base = ROOT / "build" / VERSION / ("" if module == "main" else module)
    return base / "asm" / f"{unit}.s", base / "obj" / f"{unit}.o"


def gen(module: str, unit: str, check: bool = False) -> int:
    asm, obj = _paths(module, unit)
    if not asm.is_file():
        print(f"gen_retail_obj: no assembly split for {module}:{unit} ({asm})",
              file=sys.stderr)
        return 1
    if obj.is_file():
        print(f"gen_retail_obj: {module}:{unit} already has {obj.name}")
        return 0
    if check:
        print(f"gen_retail_obj: MISSING {module}:{unit}")
        return 2
    if not AS.is_file():
        print(f"gen_retail_obj: assembler not found at {AS}", file=sys.stderr)
        return 1
    proc = subprocess.run(
        [str(AS), "-mgekko", "-I", str(ROOT / "include"), "-o", str(obj), str(asm)],
        capture_output=True, text=True)
    if proc.returncode == 0 and obj.is_file():
        # A standalone assembly emits empty .data/.bss; the dtk-split objects carry only
        # .text (+ .comment/.note.split). An empty .data still counted as a section
        # difference in M.score ("sections: {'.text':'ok','.data':'diff'}"), so strip them
        # to reproduce the real object layout.
        subprocess.run([str(OBJCOPY), "--remove-section=.data", "--remove-section=.bss",
                        str(obj)], capture_output=True, check=False)
    if proc.returncode != 0 or not obj.is_file():
        print(f"gen_retail_obj: {module}:{unit} assembly failed:\n"
              f"{(proc.stderr or proc.stdout).strip()[:800]}", file=sys.stderr)
        return 1
    print(f"gen_retail_obj: wrote {obj.relative_to(ROOT)} "
          f"({obj.stat().st_size} B) from {asm.relative_to(ROOT)}")
    return 0


def _missing() -> list[tuple[str, str]]:
    """Every (module, unit) that has an assembly split but no retail object."""
    out = []
    build = ROOT / "build" / VERSION
    for asm in build.rglob("asm/*.s"):
        if "scratch" in asm.parts:
            continue
        module = asm.parent.parent.name
        module = "main" if module == VERSION else module
        unit = asm.stem
        if not (asm.parent.parent / "obj" / f"{unit}.o").is_file():
            out.append((module, unit))
    return sorted(out)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("module", nargs="?")
    ap.add_argument("unit", nargs="?")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--all-missing", action="store_true")
    a = ap.parse_args(argv)
    if a.all_missing:
        gaps = _missing()
        if not gaps:
            print("gen_retail_obj: no gaps")
            return 0
        rc = 0
        for module, unit in gaps:
            rc = max(rc, gen(module, unit, a.check))
        return rc
    if not a.module or not a.unit:
        ap.error("give <module> <unit>, or --all-missing")
    return gen(a.module, a.unit, a.check)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
