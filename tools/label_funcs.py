#!/usr/bin/env python3
"""Promote a code label that is really a function entry into a function symbol.

dtk names an address `lbl_*` when nothing proves it is a function entry. Inside a
collapsed split range nothing does: the range begins at one entry and the splitter
never looks inside it, so the entries it cannot name stay labels for ever - and a
label has no size, so the range can never be tiled per function.

The proof is in the instruction stream. A function entry restarts the stack frame
(`stwu r1, -N(r1)`) and the preceding word cannot fall into it (`blr` or a plain
`b`). That shape holds for the two leaves at the end of the mbg interpreter
ranges, which the neighbouring function stores into a global dispatch struct -
they are function pointers, so they are functions.

Promotion is a symbol rename plus a size, and it is byte-neutral by construction:
the size is the distance to the next entry, so the object layout does not move.
The tool runs the same gate as every split edit and restores the symbol table if
the linked image changes.

    python3 tools/label_funcs.py --unit mbg0:lbl_19_text_1DEC --plan
    python3 tools/label_funcs.py --unit mbg0:lbl_19_text_1DEC --apply
"""
from __future__ import annotations

import argparse
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / "config" / "GF7E01"
BUILD = ROOT / "build" / "GF7E01"
SRC = ROOT / "src" / "GF7E01"

SYM_RE = re.compile(r"^(\S+)\s*=\s*\.text:0x([0-9A-Fa-f]+);\s*//(.*)$")
INS_RE = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]{8}  (.*?) \*/\t(.*)$")
SYM_LINE = re.compile(r"^\.sym (\S+), ")
PROLOGUE = re.compile(r"^stwu\s+r1, -0x[0-9A-F]+\(r1\)$")


def module_id(module: str) -> str:
    """`19` for mbg0, i.e. the dtk id the unit names already carry."""
    for line in (CONF / module / "symbols.txt").read_text().splitlines():
        m = re.match(r"^fn_(\d+)_[0-9A-F]+ = ", line)
        if m:
            return m.group(1)
    raise SystemExit(f"{module}: no fn_<id>_ symbol to learn the module id from")


def text(module: str, unit: str) -> list[tuple[int, str]] | None:
    path = BUILD / module / "asm" / f"{unit}.s"
    if not path.is_file():
        return None
    ins = []
    for line in path.read_text(errors="replace").splitlines():
        m = INS_RE.match(line)
        if m:
            ins.append((int(m.group(1), 16), m.group(3).strip()))
    return ins


def entries(module: str) -> dict[str, int]:
    """Address -> name for every function symbol of the module."""
    out = {}
    for line in (CONF / module / "symbols.txt").read_text().splitlines():
        m = SYM_RE.match(line.strip())
        if m and "type:function" in m.group(3):
            out[m.group(1)] = int(m.group(2), 16)
    return out


def label_names(module: str, unit: str) -> list[str]:
    """Labels of one unit, in address order, with their line numbers."""
    out = []
    for i, line in enumerate((CONF / module / "symbols.txt").read_text().split("\n")):
        m = SYM_RE.match(line.strip())
        if m and "type:label" in m.group(3) and m.group(1).startswith("lbl_"):
            out.append((i, m.group(1), int(m.group(2), 16)))
    return out


def promotions(module: str, unit: str) -> list[dict]:
    """Labels of `unit` that the instruction stream proves are function entries."""
    ins = text(module, unit)
    if ins is None:
        raise SystemExit(f"{module}:{unit}: no generated asm")
    at = {a: t for a, t in ins}
    order = [a for a, _ in ins]
    starts = set(entries(module).values())
    want = [(i, n, a) for i, n, a in label_names(module, unit)
            if unit_start(module, unit) <= a < unit_end(module, unit)]
    out = []
    for i, name, addr in want:
        t = at.get(addr)
        if not t or not PROLOGUE.match(t):
            continue
        prev = at.get(addr - 4, "")
        if not (prev == "blr" or (prev.startswith("b ") and not prev.startswith("bl"))):
            continue
        if addr in starts or addr == unit_start(module, unit):
            continue
        out.append({"line": i, "name": name, "addr": addr, "kind": "label"})
    if unit_start(module, unit) in at and PROLOGUE.match(at[unit_start(module, unit)]):
        out.insert(0, {"line": None, "name": unit, "addr": unit_start(module, unit),
                       "kind": "unit"})
    return out


def unit_start(module: str, unit: str) -> int:
    return next(u["start"] for u in split_units(module) if u["name"] == unit)


def unit_end(module: str, unit: str) -> int:
    return next(u["end"] for u in split_units(module) if u["name"] == unit)


def split_units(module: str) -> list[dict]:
    out, cur = [], None
    for line in (CONF / module / "splits.txt").read_text().split("\n"):
        m = re.match(r"^(\S+):$", line)
        if m:
            cur = {"name": m.group(1), "start": None, "end": None}
            out.append(cur)
            continue
        r = re.match(r"^\t\.text\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)\s*$", line)
        if r and cur is not None:
            cur["start"], cur["end"] = int(r.group(1), 16), int(r.group(2), 16)
    return [u for u in out if u["start"] is not None]


def reference_files(module: str) -> list[Path]:
    files = [CONF / module / "symbols.txt"]
    for ext in ("*.c", "*.cp"):
        files.extend(sorted((SRC / module).glob(ext)))
        files.extend(sorted(SRC.glob(ext)))
    return files


def apply(module: str, unit: str, gated: bool = True) -> None:
    import split_collapsed as SC  # noqa: E402  (same serialised gate)

    mid = module_id(module)
    plan = promotions(module, unit)
    if not plan:
        raise SystemExit(f"{module}:{unit}: nothing to promote")
    known = entries(module)
    bound = {**{n: a for n, a in known.items()},
             **{p["name"]: p["addr"] for p in plan}}
    addrs = sorted(set(bound.values()))
    for p in plan:
        nxt = next((a for a in addrs if a > p["addr"]), unit_end(module, unit))
        p["size"] = nxt - p["addr"]
        p["new"] = f"fn_{mid}_{p['addr']:X}"
        print(f"  {p['name']:<22} 0x{p['addr']:08X} +0x{p['size']:X} -> {p['new']}")

    sym_path = CONF / module / "symbols.txt"
    backup = sym_path.with_suffix(".txt.label.bak")
    shutil.copyfile(sym_path, backup)
    by_addr = {p["addr"]: p for p in plan}
    lines = sym_path.read_text().split("\n")
    renamed: dict[str, str] = {}
    for i, line in enumerate(lines):
        m = SYM_RE.match(line.strip())
        if not m:
            continue
        addr = int(m.group(2), 16)
        p = by_addr.get(addr)
        if p and p["name"] == m.group(1):
            lines[i] = (f"{p['new']} = .text:0x{addr:08X}; "
                        f"// type:function size:0x{p['size']:X}")
            renamed[p["name"]] = p["new"]
    sym_path.write_text("\n".join(lines))

    if renamed:
        pat = re.compile(r"\b(" + "|".join(map(re.escape, renamed)) + r")\b")
        for path in reference_files(module):
            if path == sym_path:
                continue
            body = path.read_text()
            new = pat.sub(lambda m: renamed[m.group(1)], body)
            if new != body:
                path.write_text(new)
                print(f"  rewrote {path.relative_to(ROOT)}")

    if not gated:
        print(f"{module}:{unit}: staged {len(renamed)} rename(s) without a build")
        return
    try:
        if not SC.gate():
            raise SystemExit("link or hash gate failed")
    except SystemExit:
        shutil.copyfile(backup, sym_path)
        SC.gate(attempts=3)
        print("reverted; symbols.txt restored", file=sys.stderr)
        raise
    backup.unlink()
    print(f"{module}:{unit}: promoted {len(renamed)} label(s); gate green")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="module:unit")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--no-gate", action="store_true",
                    help="stage the rename without a build; run the gate once after "
                         "the following split (the rename is symbol-only)")
    args = ap.parse_args(argv)
    module, _, unit = args.unit.partition(":")
    plan = promotions(module, unit)
    if not plan:
        sys.exit(f"{module}:{unit}: no label in the range is a function entry")
    print(f"{module}:{unit}: {len(plan)} function entries")
    if args.apply:
        apply(module, unit, gated=not args.no_gate)
    else:
        for p in plan:
            print(f"  {p['name']:<22} 0x{p['addr']:08X}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
