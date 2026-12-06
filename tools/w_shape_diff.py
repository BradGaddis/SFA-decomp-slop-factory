#!/usr/bin/env python3
"""Structural shape diff: retail .text vs a candidate source, registers/displacements folded.

Every lane iterates "edit a statement, compile, compare the instruction stream". insn_diff
reports mismatched *ranges*; what a reconstruction needs is the SHAPE delta - which
instructions retail emits that the source does not and vice versa - with register numbers
and displacements folded to `r` / `#` so a pure register-allocation difference is not
reported as a shape difference. Two streams that differ only in allocation produce an
empty diff; anything printed is a statement-shape problem (missing/extra/reordered word).

    python3 tools/w_shape_diff.py --unit main:fn_801D3580 --source body.c
    python3 tools/w_shape_diff.py --unit main:fn_801D3580 --source body.c --flags -O4,p -opt nocse
    python3 tools/w_shape_diff.py --unit main:fn_801D3580 --source body.c --regex    # keep registers

Numbers, registers, and relocation names are folded by default. `--regex` keeps registers so
an aligned pair still shows the allocation difference; `--min N` only prints hunks of at
least N words (default 1).
"""
from __future__ import annotations

import argparse
import difflib
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OBJDUMP = M.BIN / "powerpc-eabi-objdump"


def disasm(obj: pathlib.Path) -> list[tuple[str, str, str]]:
    out = subprocess.run(
        [str(OBJDUMP), "-d", "-j", ".text", "-M", "gekko", "-EB", "--adjust-vma=0", str(obj)],
        capture_output=True, text=True).stdout
    rows = []
    for line in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+([0-9a-f ]+)\s+(\S+)\s*(.*)", line)
        if m:
            rows.append((m.group(1), m.group(3), m.group(4).strip()))
    return rows


def norm(row: tuple[str, str, str], keep_regs: bool) -> str:
    mn, op = row[1], row[2]
    if not keep_regs:
        op = re.sub(r"\br\d+\b", "r", op)
    op = re.sub(r"<[^>]*>", "<s>", op)
    op = re.sub(r"-?0x[0-9a-f]+|-?\d+", "#", op)
    return f"{mn} {op}".strip()


def main(argv=None) -> int:
    argv = list(sys.argv[1:] if argv is None else argv)
    # argparse reads a leading `-` in `--flags -O4,p` as the next option; join it the way
    # cc_show.py does so the documented invocation works.
    joined: list[str] = []
    i = 0
    while i < len(argv):
        if argv[i] == "--flags":
            vals = [argv[i + 1]]
            j = i + 2
            while j < len(argv) and not argv[j].startswith("--"):
                vals.append(argv[j])
                j += 1
            joined.append("--flags=" + " ".join(vals))
            i = j
            continue
        joined.append(argv[i])
        i += 1
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source")
    ap.add_argument("--candidate")
    ap.add_argument("--retail")
    ap.add_argument("--compiler")
    ap.add_argument("--flags", nargs="+")
    ap.add_argument("--min", type=int, default=1)
    ap.add_argument("--regex", action="store_true", help="keep registers (default folds them)")
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(joined)
    if a.flags:
        a.flags = [t for chunk in a.flags for t in chunk.split()]
        if a.flags and a.flags[0] == "--":
            a.flags = a.flags[1:]

    module, _, name = a.unit.rpartition(":")
    if not name:
        module, name = "main", a.unit
    compiler, flags = a.compiler, a.flags
    if not compiler or not flags:
        sys.path.insert(0, str(ROOT / "tools" / "mcp"))
        from handlers.lanes import resolve_recipe  # noqa: PLC0415
        rc, rf = resolve_recipe(module, name, compiler, flags)
        compiler, flags = compiler or rc, flags or list(rf or [])
    retail = pathlib.Path(a.retail or ROOT / "build" / "GF7E01" / "obj" / f"{name}.o")
    cand = pathlib.Path(a.candidate) if a.candidate else None
    if cand is None:
        if not a.source:
            ap.error("--source or --candidate required")
        cand = pathlib.Path("/tmp") / f"_shape_{name}.o"
        ok, log = M.build(pathlib.Path(a.source), cand, compiler, list(flags or []))
        if not ok:
            print(log[-1500:], file=sys.stderr)
            return 2
    A = disasm(cand)
    B = disasm(retail)
    if not a.quiet:
        print(f"# {a.unit} candidate {len(A)} words retail {len(B)} words delta {len(A)-len(B):+d}")
    sa = [norm(x, a.regex) for x in A]
    sb = [norm(x, a.regex) for x in B]
    sm = difflib.SequenceMatcher(None, sb, sa, autojunk=False)
    hunks = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        if max(i2 - i1, j2 - j1) < a.min:
            continue
        hunks += 1
        print(f"--- {tag} retail[{i1}:{i2}] cand[{j1}:{j2}]"
              + (f"  @retail+0x{int(B[i1][0], 16):x}" if i1 < len(B) else ""))
        for k in range(i1, i2):
            print(f"   R {B[k][1]:8s} {B[k][2]}")
        for k in range(j1, j2):
            print(f"   C {A[k][1]:8s} {A[k][2]}")
    if not a.quiet:
        print(f"# {hunks} shape hunks")
    return 0 if hunks == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
