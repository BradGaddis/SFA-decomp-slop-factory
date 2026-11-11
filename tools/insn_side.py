#!/usr/bin/env python3
"""Print a candidate object's instructions side by side with the retail unit's.

`tools/insn_diff.py` reports *how many* words differ and the first N of them; the
answer to "why" is almost always a placement, not an opcode, and the first N
mismatches of an insert/delete pair all belong to one shifted tail. This tool
shows the whole function, aligned, so one glance separates

    * a shifted tail (one side has an inserted or deleted instruction), and
    * a real disagreement (same slot, different opcode or operand).

Operands are normalised: branch targets collapse to the mnemonic (`bl`, `beq`),
`lis` keeps only its register, and `@ha`/`@l` reloc suffixes plus hex-vs-decimal
formatting are erased. What remains is what the scheduler and the register
allocator chose, which is the part a source reconstruction can still fix.

    python3 tools/insn_side.py --unit m3:fn_7_8FE0 --source cand.c
    python3 tools/insn_side.py --unit m3:fn_7_8FE0 --obj build/scratch/score/x.o
    python3 tools/insn_side.py --unit m3:fn_7_8FE0 --source cand.c --compiler GC/2.6 \\
        --flag -O4,p --flag -schedule --flag off

The summary line is `# words retail=N cand=M mismatched=K (inserted I, deleted D,
replaced X)`, with `I`/`D`/`X` from the alignment, so a shifted tail is visible as
`replaced` being much smaller than `mismatched`/2.
"""
from __future__ import annotations

import argparse
import difflib
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OD = ROOT / "build/tools/binutils/powerpc-eabi-objdump"
BRANCH = ("bl", "b", "beq", "bne", "blt", "bge", "ble", "bgt", "bso", "bns",
          "bdnz", "bctrl", "blr", "beqlr", "bnelr")


def _hex(m: re.Match) -> str:
    return str(int(m.group(0), 16))


def norm(text: str) -> str:
    text = text.strip()
    m = re.match(r"(\S+)\s*(.*)", text)
    if not m:
        return text
    op, args = m.group(1), m.group(2)
    args = args.replace(", ", ",").replace(" ", "")
    args = re.sub(r"\b0x[0-9a-fA-F]+\b", _hex, args)
    args = re.sub(r"@(ha|l)\b", "", args)
    if op in BRANCH:
        return op
    if op == "lis":
        return f"lis {args.split(',')[0]}"
    # `addi rD,rA,-1` and `subi rD,rA,1` are the same word: dtk's listing prints the
    # subtractive pseudo-op and GNU objdump keeps the addi spelling, so a body that is
    # byte-identical reported a mismatch on every negative immediate. Canonicalise to
    # one spelling before comparing; the raw encodings still agree later.
    m2 = re.fullmatch(r"(r\d+),(r\d+),-(\w+)", args)
    if m2 and op in ("addi", "cali"):
        return f"subi {m2.group(1)},{m2.group(2)},{m2.group(3)}"
    # A relocation addend prints as a symbol name in retail's listing but as 0 in
    # the object (objdump without -r), so both spellings collapse to one token:
    # an identifier that is not a register is a symbol reference either way.
    args = re.sub(r"(?<![\w])([A-Za-z_]\w*)(?![\w])",
                  lambda m: m.group(1) if re.fullmatch(r"[rf]\d+|cr\d+", m.group(1)) else "@",
                  args)
    return f"{op} {args}"


def disassemble(obj: Path) -> list[str]:
    out = subprocess.run([str(OD), "-d", "-r", "--no-show-raw-insn", str(obj)],
                         capture_output=True, text=True).stdout
    raw: list[str] = []
    reloc: list[bool] = []
    pending: int | None = None   # index of the instruction a reloc belongs to
    for line in out.splitlines():
        m = re.match(r"\s+[0-9a-f]+:\t(.*)", line)
        if m:
            raw.append(m.group(1))
            reloc.append(False)
            pending = len(raw) - 1
            continue
        if re.match(r"\s+[0-9a-f]+:\s+R_PPC_", line) and pending is not None:
            # The object carries a symbol where retail's listing carries a name;
            # both collapse to the same placeholder so the aligner compares shapes.
            reloc[pending] = True
    out_ins = []
    for text, has in zip(raw, reloc):
        s = norm(text)
        if has:
            s = re.sub(r"0$", "@", s)
        out_ins.append(s)
    return out_ins


def retail(unit: str) -> list[str]:
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    path = M.unit_paths(module, stem)["asm"]
    ins = []
    for line in path.read_text().splitlines():
        m = re.match(r"/\* [0-9A-F]{8} [0-9A-F]{8}  .*? \*/\t(.*)", line)
        if m:
            ins.append(norm(m.group(1)))
    return ins


def _join_flag_values(argv: list[str]) -> list[str]:
    """Rewrite `--flag -O4,p` to `--flag=-O4,p` before argparse sees it.

    argparse reads a leading `-` as the next option, so `--flag -O4,p` died with "argument
    --flag: expected one argument" and only `--flag=-O4,p` worked (lane190 #578).
    """
    out: list[str] = []
    i = 0
    while i < len(argv):
        if argv[i] == "--flag" and i + 1 < len(argv):
            out.append(f"--flag={argv[i + 1]}")
            i += 2
            continue
        out.append(argv[i])
        i += 1
    return out


def main(argv: list[str]) -> int:
    argv = _join_flag_values(list(argv))
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="module:unit")
    ap.add_argument("--source")
    ap.add_argument("--obj")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--limit", type=int, default=0, help="show at most N rows (0 = all)")
    args = ap.parse_args(argv)

    if bool(args.source) == bool(args.obj):
        raise SystemExit("give exactly one of --source or --obj")

    rally = retail(args.unit)
    if args.source:
        module, _, stem = args.unit.rpartition(":")
        out = ROOT / "build" / "scratch" / "score" / f"{stem}_side_{args.compiler.replace('/', '_')}.o"
        out.parent.mkdir(parents=True, exist_ok=True)
        ok, log = M.build(Path(args.source), out, args.compiler,
                          args.flag or ["-O4,p"])
        if not ok:
            print(f"COMPILE-FAIL {log.strip().splitlines()[-1][:200] if log.strip() else ''}")
            return 2
        cand = disassemble(out)
    else:
        cand = disassemble(Path(args.obj))

    sm = difflib.SequenceMatcher(None, rally, cand, autojunk=False)
    rows = []
    ins = dele = rep = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for k in range(i2 - i1):
                rows.append((i1 + k, rally[i1 + k], cand[j1 + k], " "))
            continue
        if tag == "insert":
            ins += j2 - j1
            for k in range(j2 - j1):
                rows.append((i1 + k, "", cand[j1 + k], "+"))
            continue
        if tag == "delete":
            dele += i2 - i1
            for k in range(i2 - i1):
                rows.append((i1 + k, rally[i1 + k], "", "-"))
            continue
        n = min(i2 - i1, j2 - j1)
        rep += n
        for k in range(n):
            rows.append((i1 + k, rally[i1 + k], cand[j1 + k], "|"))
        for k in range(i1 + n, i2):
            rows.append((k, rally[k], "", "-"))
        for k in range(j1 + n, j2):
            rows.append((i1 + n, "", cand[k], "+"))

    shown = rows if not args.limit else rows[:args.limit]
    for addr, r, c, mark in shown:
        print(f"{addr * 4:04X} {mark} R:{r:<32} C:{c}")
    mismatched = sum(1 for _, _, _, m in rows if m != " ")
    print(f"# words retail={len(rally)} cand={len(cand)} mismatched={mismatched} "
          f"(inserted {ins}, deleted {dele}, replaced {rep})")
    return 0 if mismatched == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
