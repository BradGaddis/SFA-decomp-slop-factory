#!/usr/bin/env python3
"""Instruction-level blame: show the candidate's and retail's instructions side by side.

A match percentage tells you *how much* is wrong; it never tells you *which line of C* to change.
Every wave was building its own disassembly differ to answer that, so it lives here now: align the
two `.text` sections word by word and print the first N places they diverge, with both sides'
instructions and the byte offset.

    python3 tools/insn_diff.py --unit main:fn_8015B408 --source src/GF7E01/fn_8015B408.c
    python3 tools/insn_diff.py --candidate build/scratch/verify/main__fn_X.o --retail build/GF7E01/obj/fn_X.o
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

try:  # capstone gives readable operands; objdump is the fallback
    from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
except Exception:  # pragma: no cover - optional dependency
    Cs = None


def _text(obj: Path) -> bytes:
    return M.section_bytes(obj).get(".text", b"")


def _capstone(code: bytes) -> list[str]:
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.detail = False
    md.skipdata = True
    return [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(code, 0)]


def _objdump(obj: Path) -> list[str]:
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)]).stdout
    rows = []
    for line in out.splitlines():
        if ":\t" not in line:
            continue
        rows.append(line.split("\t", 1)[1].strip())
    return rows


def instructions(obj: Path) -> list[str]:
    code = _text(obj)
    return _capstone(code) if Cs is not None else _objdump(obj)


def diff(candidate: Path, retail: Path, limit: int = 25) -> dict:
    """Word-aligned comparison; returns every diverging index with both sides."""
    a, b = _text(candidate), _text(retail)
    ia, ib = instructions(candidate), instructions(retail)
    words = min(len(a), len(b)) // 4
    bad = [i for i in range(words) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4]]
    rows = []
    for i in bad[:limit]:
        rows.append({
            "offset": f"0x{i * 4:03X}",
            "retail": ib[i] if i < len(ib) else "",
            "candidate": ia[i] if i < len(ia) else "",
            "retail_bytes": b[i * 4:i * 4 + 4].hex(),
            "candidate_bytes": a[i * 4:i * 4 + 4].hex(),
        })
    rel_a = M.relocations(candidate).get(".text", [])
    rel_b = M.relocations(retail).get(".text", [])
    rel_delta = [f"want {x} got {y}" for x, y in zip(sorted(rel_b), sorted(rel_a)) if x != y]
    return {
        "retail_bytes": len(b),
        "candidate_bytes": len(a),
        "size_match": len(a) == len(b),
        "difference_count": len(bad),
        "text_pct": round(100.0 * (words - len(bad)) / words, 2) if words else 0.0,
        "relocations_equal": rel_a == rel_b,
        "first_differences": rows,
        "relocation_deltas": rel_delta[:limit],
        "notes": [] if Cs is not None else ["capstone is not installed; operands come from objdump"],
    }


def align(candidate: Path, retail: Path, context: int = 3) -> str:
    """Sequence-align the two instruction streams and print the edits, in unified-diff form.

    `diff` compares word k with word k, which is the scoring rule but a terrible debugging
    rule: one missing instruction makes every later word "wrong" and a 96%-correct body
    measures 2%. Alignment answers the question a wave actually has — which instruction is
    missing, which is extra, which is substituted — without pretending the score changed.
    """
    import difflib  # noqa: PLC0415

    ia, ib = instructions(candidate), instructions(retail)
    sm = difflib.SequenceMatcher(a=ia, b=ib, autojunk=False)
    out: list[str] = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        lo_r, hi_r = max(0, j1 - context), min(len(ib), j2 + context)
        out.append(f"@@ retail[{j1}:{j2}] candidate[{i1}:{i2}] {tag}")
        for k in range(lo_r, j1):
            out.append(f"   {k * 4:04X}  R {ib[k]}")
        for k in range(j1, j2):
            out.append(f"   {k * 4:04X}  R {ib[k]}")
        for k in range(i1, i2):
            out.append(f"   {k * 4:04X}  C {ia[k]}")
        for k in range(j2, hi_r):
            out.append(f"   {k * 4:04X}  R {ib[k]}")
    return "\n".join(out) or "identical instruction streams"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", help="module:unit whose retail object is the reference")
    ap.add_argument("--source", help="C source to compile first (uses the unit's registered compiler)")
    ap.add_argument("--candidate", help="already-built candidate object")
    ap.add_argument("--retail", help="retail object (defaults to the unit's split object)")
    ap.add_argument("--compiler")
    ap.add_argument("--flags", nargs="*")
    ap.add_argument("--limit", type=int, default=25)
    ap.add_argument("--align", action="store_true",
                    help="print a sequence alignment of the two instruction streams "
                         "instead of the word-index diff")
    args = ap.parse_args(argv)

    retail = Path(args.retail) if args.retail else None
    if args.unit:
        module, _, stem = args.unit.rpartition(":")
        if not stem:
            module, stem = "main", args.unit
        retail = retail or M.unit_paths(module, stem)["retail"]
    if retail is None:
        raise SystemExit("need --retail or --unit")
    candidate = Path(args.candidate) if args.candidate else None
    if args.source:
        conf = ROOT / "config" / "GF7E01"
        try:
            mw = json.loads((conf / "unit_mw.json").read_text())
            fl = json.loads((conf / "unit_flags.json").read_text())
        except Exception:
            mw, fl = {}, {}
        key = args.unit or ""
        compiler = args.compiler or mw.get(key) or mw.get(key.rpartition(":")[2]) or "GC/1.3"
        flags = args.flags or fl.get(key) or fl.get(key.rpartition(":")[2]) or ["-O4,p"]
        out = ROOT / "build" / "scratch" / "insndiff" / (Path(args.source).stem + ".o")
        ok, log = M.build(Path(args.source), out, compiler, fl and flags or ["-O4,p"])
        if not ok:
            print(log[-1200:], file=sys.stderr)
            return 1
        candidate = out
    if candidate is None:
        raise SystemExit("need --source or --candidate")
    if args.align:
        print(align(candidate, retail))
        return 0
    result = diff(candidate, retail, args.limit)
    print(json.dumps(result, indent=1))
    return 0 if result["difference_count"] == 0 else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
