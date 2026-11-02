#!/usr/bin/env python3
"""Repair an m2c lift of a pool-allocator REL unit into the retail source shape.

The lift is structurally right and mechanically wrong in four ways that all come
from m2c not modelling the stack frame or the callee's prototype:

  * the frame prologue becomes four bogus statements
    (`*(sp + (-0x30 - ((s32) sp & 0xF))) = sp;` and `saved_reg_*` stores);
  * a 16-byte-aligned stack buffer becomes three fake *parameters*
    `arg_sp10/14/18`, so the function gets a 6-argument signature it never had
    and the alignment prologue (`clrlwi/subfic/stwux`) disappears;
  * the allocator's private-state symbol is declared `M2C_UNK` instead of a byte
    array, so the `(u32) &lbl_...` argument prints an address-of-local;
  * `(f32) lbl_...` scalar reads are emitted for what retail loads with
    `lfs 0(rBase)`.

Each rewrite is the shape retail's own instructions show, so it is a translation
of the lift, not an invention: the prologue test reads the retail `.s`.

    python3 tools/relpool_repair.py <module>:<unit> <lift.c> <out.c>
    python3 tools/relpool_repair.py --family fam.tsv --dir lift --out rep
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
import match as M  # noqa: E402

PROLOGUE_PATTERNS = [
    r"^\s*\*\(sp \+ \([^;]*\) = sp;\s*$",
    r"^\s*M2C_FIELD\(sp, s32 \*, -?(?:\d+|0x[0-9A-Fa-f]+)\) = \(s32\) saved_reg_\w+;\s*$",
    r"^\s*M2C_FIELD\(sp, s32 \*, -?(?:\d+|0x[0-9A-Fa-f]+)\) = saved_reg_\w+;\s*$",
]


def aligned_frame(module: str, unit: str) -> bool:
    """True when retail's prologue is the run-time stack-alignment form."""
    p = M.unit_paths(module, unit)["asm"]
    try:
        text = p.read_text()
    except OSError:
        return False
    return "stwux" in text and "clrlwi r11, r1, 28" in text


def repair(text: str, module: str, unit: str) -> str:
    lines = text.splitlines()
    out = [ln for ln in lines
           if not any(re.match(p, ln) for p in PROLOGUE_PATTERNS)]
    text = "\n".join(out) + "\n"

    # Allocator private state: a byte array whose *address* is the argument.
    text = re.sub(r"extern\s+M2C_UNK\s+lbl_802B2900\s*;",
                  "extern u8 lbl_802B2900[];", text)
    text = text.replace("(u32) &lbl_802B2900", "lbl_802B2900")

    # Function-pointer field stores: retail stores the symbol address as a word.
    def fp_store(m: re.Match) -> str:
        rhs = m.group(3).strip()
        while True:
            nxt = re.sub(r"^\([^()]*\)\s*\(", "", rhs, count=1)
            if nxt == rhs:
                break
            rhs = nxt.strip()
        rhs = rhs.rstrip(")")
        rhs = rhs.lstrip("&")
        return f"M2C_FIELD({m.group(1)}, u32 *, {m.group(2)}) = (u32) {rhs};"

    text = re.sub(r"M2C_FIELD\(([^,]+), M2C_UNK \*\*, (0x[0-9A-Fa-f]+)\) = (.*);",
                  fp_store, text)

    # `arg_spNN` are stack locals of the aligned region starting at r1+0x10.
    # The fake frame-pointer parameter (`arg_sp0`, offset zero) is not a local at
    # all: it is m2c's name for the frame pointer of the alignment prologue.
    spargs = sorted({int(m.group(1), 16) for m in
                     re.finditer(r"\barg_sp([0-9A-Fa-f]+)\b", text)})
    body_args = [o for o in spargs if o >= 0x10]
    n = (max(body_args) - 0x10) // 4 + 1 if body_args else 0

    def strip_params(m: re.Match) -> str:
        kept = [p for p in m.group(2).strip("()").split(",") if "arg_sp" not in p]
        return m.group(1) + "(" + ",".join(kept) + ")" + m.group(3)

    text = re.sub(r"(?m)^((?:[A-Za-z_][\w *]*?\s+)?[A-Za-z_]\w*\s*)(\([^;{)]*\))(\s*\{)",
                  strip_params, text, count=1)
    for off in body_args:
        text = re.sub(rf"\barg_sp0*{off:X}\b", f"v[{(off - 0x10) // 4}]", text)
        text = re.sub(rf"\barg_sp0*{off:x}\b", f"v[{(off - 0x10) // 4}]", text)
    if n:
        attr = " __attribute__((aligned(16)))" if aligned_frame(module, unit) else ""
        decl = f"    f32 v[{n}]{attr};\n"
        # first body brace of the definition
        i = re.search(r"(?m)^((?:[A-Za-z_][\w *]*?\s+)?[A-Za-z_]\w*\s*\([^;{)]*\)\s*\{)\n", text)
        if i:
            text = text[:i.end()] + decl + text[i.end():]
    return text


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    ap.add_argument("src", nargs="?")
    ap.add_argument("dst", nargs="?")
    ap.add_argument("--family")
    ap.add_argument("--dir", default="")
    ap.add_argument("--out", default="")
    a = ap.parse_args(argv)
    if a.family:
        fam = [l.split("\t") for l in Path(a.family).read_text().splitlines() if l.strip()]
        Path(a.out).mkdir(parents=True, exist_ok=True)
        n = 0
        for row in fam:
            module, unit = row[0], row[1]
            src = Path(a.dir) / f"{unit}.c"
            if not src.is_file():
                continue
            (Path(a.out) / f"{unit}.c").write_text(repair(src.read_text(), module, unit))
            n += 1
        print(f"repaired {n}")
        return 0
    spec = a.unit
    module, unit = (spec.split(":", 1) if ":" in spec else ("main", spec))
    Path(a.dst).write_text(repair(Path(a.src).read_text(), module, unit))
    print(a.dst)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
