#!/usr/bin/env python3
"""Match a retail unit's instruction-mnemonic sequence against every `asm ... { }`
body shipped in the tree (src/), so an asm-only unit can be identified as a
transcription of a shipped source instead of being re-derived by hand.

Usage:
  python3 tools/w_asm_match.py --units u1,u2 --top 5 [--json out.json]
  python3 tools/w_asm_match.py --all-asm-bodies      # just list the corpus

Scoring is difflib on the *mnemonic* sequence (operands dropped), so register
allocation and scheduling noise do not defeat a real identity match, while a
genuinely different routine still scores low.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from difflib import SequenceMatcher
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DTK = ROOT / "tools" / "dtk"

ASM_START = re.compile(r"^\s*(?:asm|__asm)\s+(?:void|u8|u16|u32|s32|f32|[A-Za-z_][A-Za-z0-9_]*\s*)\s*([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;{]*)\)\s*\{", re.M)
ASM_END = re.compile(r"^\s*\}\s*$", re.M)

# a mnemonic is the first token of an instruction line
INSN_LINE = re.compile(r"^\s*([a-z][a-z0-9_.]{1,15})\b")
# operands-only lines we must ignore (data, labels, directives, comments)
SKIP = {"nofralloc", "entry", "label", "blr", "nop"}


def strip_comments(line: str) -> str:
    for c in ("#", "//", "/*"):
        i = line.find(c)
        if i >= 0:
            line = line[:i]
    return line


def asm_body_mnemonics(text: str) -> list[str]:
    out = []
    for raw in text.splitlines():
        line = strip_comments(raw)
        if not line.strip():
            continue
        if line.strip().endswith(":"):
            continue
        m = INSN_LINE.match(line)
        if not m:
            continue
        mn = m.group(1)
        if mn in ("asm", "void", "register", "extern", "typedef", "return"):
            continue
        out.append(mn)
    return out


def extract_bodies(path: Path):
    text = path.read_text(errors="replace")
    res = []
    for m in ASM_START.finditer(text):
        name = m.group(1)
        # brace matching from the opening brace
        i = text.index("{", m.end() - 1)
        depth = 0
        j = i
        while j < len(text):
            if text[j] == "{":
                depth += 1
            elif text[j] == "}":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        body = text[i + 1 : j]
        mns = asm_body_mnemonics(body)
        if len(mns) >= 4:
            res.append({"sym": name, "file": str(path.relative_to(ROOT)), "len": len(mns), "mns": mns})
    return res


def build_corpus() -> list[dict]:
    corpus = []
    for p in sorted(ROOT.joinpath("src").rglob("*")):
        if p.suffix not in (".c", ".cpp", ".h") or not p.is_file():
            continue
        try:
            corpus.extend(extract_bodies(p))
        except Exception:
            continue
    return corpus


def unit_mnemonics(unit: str) -> list[str]:
    """Disassemble the retail object and return its mnemonic sequence."""
    name = unit.split(":")[-1]
    obj = ROOT / "build" / "GF7E01" / "obj" / f"{name}.o"
    if not obj.exists():
        raise SystemExit(f"no retail object for {unit}: {obj}")
    out = subprocess.run([str(DTK), "elf", "disasm", str(obj)], capture_output=True, text=True).stdout
    mns = []
    for line in out.splitlines():
        # format: /* ADDR OFFSET  BYTES */ \t mnemonic operands
        m = re.match(r"^/\*[^*]+\*/\s+([a-z][a-z0-9_.]{1,15})\b", line)
        if m:
            mns.append(m.group(1))
    return mns


def score(a: list[str], b: list[str]) -> float:
    return SequenceMatcher(a=a, b=b, autojunk=False).ratio()


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--top", type=int, default=5)
    ap.add_argument("--json", default="")
    ap.add_argument("--min-ratio", type=float, default=0.55)
    a = ap.parse_args()

    corpus = build_corpus()
    if not a.units:
        for c in sorted(corpus, key=lambda c: -c["len"]):
            print(f"{c['len']:5d} {c['sym']:34s} {c['file']}")
        return 0

    report = {}
    for unit in [u for u in a.units.split(",") if u]:
        mns = unit_mnemonics(unit)
        rows = []
        for c in corpus:
            r = score(mns, c["mns"])
            rows.append((r, c["sym"], c["file"], c["len"]))
        rows.sort(reverse=True)
        report[unit] = {
            "n_insn": len(mns),
            "head": mns[:12],
            "candidates": [
                {"ratio": round(r, 4), "sym": s, "file": f, "len": n}
                for r, s, f, n in rows[: a.top]
            ],
        }
        print(f"\n== {unit}  ({len(mns)} insn)")
        for r, s, f, n in rows[: a.top]:
            flag = "  <== IDENTITY" if r >= 0.97 and n == len(mns) else ("  <= near" if r >= a.min_ratio else "")
            print(f"   {r:6.3f}  {s:32s} {f} ({n}){flag}")

    if a.json:
        Path(a.json).write_text(json.dumps(report, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
