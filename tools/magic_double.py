#!/usr/bin/env python3
"""Screen unmatched units for the *unreachable* spelling of mwcc's int->float bias.

Metrowerks converts an unsigned 32-bit integer to float through the 8-byte
constant 0x4330000080000000, and it reaches that constant in two different
shapes:

    lis  r0, 0x4330             <- the 0x4330 half built in a register
    xoris r3, rN, 0x8000
    stw  r3, 0xc(r1) / stw r0, 8(r1) / lfd f1, 8(r1)
    lfd  f2, lbl_12_rodata_570@l(r4)      <-- (A) constant addressed by NAME
    ...
    lis  r5, lbl_12_rodata_570@ha         <-- (B) constant reached as a bare
    lfd  f2, 0x10(r5)                          displacement off a shared base

Shape (A) is fully reproducible by a one-function TU: compile with
`-sdata2 0` (which puts the compiler's private pool entry in `.rodata` with the
same `lis`+`lfd @l` shape) and let `tools/pool_sym.py` rename the private `@N`
to the retail symbol. That is proven, not theorised: `m0:fn_4_1CC0` (292 B)
closes at 100% .text with equal relocations under
`-O4,p -sdata 0 -sdata2 0`, and pool_sym replaces its private pool entry with
retail's `lbl_4_rodata_D8`.

Shape (B) is the one a one-function TU cannot emit: retail kept the constant
inside a whole-TU `.rodata` blob that several functions address off one base
register, so the load carries a *displacement* (`0x10`) and no relocation at
all, and the object that owns the blob is a data unit. Our compiler instead
loads its own private base (`lis r3, @6@ha; lfd f2, 0(r3)`), which is a
different instruction sequence, not a different addend: there is nothing for a
relocation retarget to carry. Measured on `mbg0:fn_19_8580`, the unit named as
the displacement case: its best candidate is 41.4% and 17 words differ, and an
exhaustive check of every blocked unit whose `.text` length already matches
retail's found **zero** cases whose residual is a displacement-only difference.
So (B) is a genuine TU-join class and (A) is not a class at all.

WHAT THIS TOOL USED TO DO, AND WHY IT CHANGED
---------------------------------------------
It excluded a unit whenever its asm had `xoris ...,0x8000` + `lis 0x4330` *or*
any `lfd` naming a symbol. The second clause is a category error: `lfd f0,
lbl_8_rodata_630@l(r4)` is an ordinary read of a double constant, not an
int->float conversion, and a source that declares `extern const f64
lbl_8_rodata_630[]` reproduces it with no post step at all (m4:fn_8_37EB0,
installed at 100%). The first clause also excluded cases like m0:fn_4_1CC0,
which pool_sym closes. Between them the old screen held 543 units / 952,772 B
out of every reach set, while 124 units that already sit at 100% in this tree
trigger it (102 of them from pure C sources) -- the exclusions were wrong more
often than right.

THE SCREEN NOW
--------------
A unit is `blocked` only when it builds the bias in registers *and* loads no
constant by name (`bias-blob`): the shape (B) class above. Everything else is
`reachable` with a `shape` tag that tells a sweep what to expect:

    bias-blob    the constant lives in a shared blob base        (blocked)
    bias-symbol  the bias is loaded by name; use -sdata2 0 + pool_sym
    data-lfd     an ordinary double/single constant read, no conversion
    none         neither spelling: nothing to worry about

Excluding wrongly is the expensive error (the unit is invisible to every lane);
including wrongly costs one build, which the length gate rejects immediately.

    python3 tools/magic_double.py --modules m4,m8,m9 --json /var/tmp/w_rel5/reach.json
    python3 tools/magic_double.py --unit m4:fn_8_16C
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build" / "GF7E01"
DB = ROOT / "scratch" / "data" / "project.db"

REL_MODULES = ("m4", "m8", "m9", "m2", "m3", "m10", "mb05", "mb02",
               "mb01b", "mb10a", "mbg0", "mbg1", "mbg2")

XORIS_8000 = re.compile(r"\bxoris\b[^#\n]*,\s*0x8000")
LIS_4330 = re.compile(r"\blis\b[^#\n]*,\s*0x4330")
LIS_4330_ANY = re.compile(r",\s*0x4330\b")
LFD = re.compile(r"\blfd\b")

# `lfd fY, <operand>` where the operand names a symbol instead of a bare
# displacement. dtk writes the operand either as `sym@l(rN)` / `sym@sda21(rN)`
# (the relocation form) or as plain `rN` for a base register loaded elsewhere.
LFD_SYM = re.compile(r"\blfd\b[^#\n]*(?:@l|@ha|@sda21|\blbl_|\b[0-9A-Fa-f]{4}_?rodata)")
LFD_OPERAND = re.compile(r"^\s*/\*[^*]*\*/\s+lfd\s+[^,]+,\s*([^#\n]*)")


def named_lfd(text: str) -> int:
    """`lfd` instructions whose operand names a symbol (any, not just rodata)."""
    n = 0
    for line in text.splitlines():
        m = LFD_OPERAND.match(line)
        if not m:
            continue
        op = m.group(1).strip()
        if "(" not in op:
            continue
        if "@" in op or "lbl_" in op or op.startswith(("lbl", "jumptable")):
            n += 1
    return n


def scan(text: str) -> dict:
    """Evidence for one unit's int->float bias, and whether it is reachable.

    `magic` keeps its old meaning -- "excluded from the reach set" -- but is now
    the narrow `bias-blob` class, because that is the only spelling a
    one-function TU genuinely cannot emit.
    """
    xoris = len(XORIS_8000.findall(text))
    lis4330 = len(LIS_4330.findall(text))
    lfd_sym = len([1 for line in text.splitlines() if LFD_SYM.search(line)])
    by_name = named_lfd(text)
    bias_reg = xoris > 0 and lis4330 > 0
    if bias_reg and not by_name:
        shape = "bias-blob"
    elif bias_reg:
        shape = "bias-symbol"
    elif by_name:
        shape = "data-lfd"
    else:
        shape = "none"
    return {"xoris": xoris, "lis4330": lis4330, "lfd_sym": lfd_sym,
            "lfd_named": by_name, "bias_reg": bias_reg, "shape": shape,
            "magic": shape == "bias-blob"}


def asm_path(module: str, unit: str) -> Path:
    mod_asm = BUILD / module / "asm" / f"{unit}.s"
    if mod_asm.is_file():
        return mod_asm
    return BUILD / "asm" / f"{unit}.s"


def units(modules: list[str]) -> list[tuple[str, str, str, int, int]]:
    con = sqlite3.connect(DB)
    q = ("select module,name,status,text_size,data_size from unit "
         f"where status='asm' and module in ({','.join('?' * len(modules))}) "
         "order by text_size desc")
    return con.execute(q, modules).fetchall()


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--modules", default=",".join(REL_MODULES))
    ap.add_argument("--unit")
    ap.add_argument("--json")
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args()

    if a.unit:
        module, _, name = a.unit.partition(":")
        p = asm_path(module, name)
        print(json.dumps({"path": str(p), **scan(p.read_text())}, indent=1))
        return 0

    mods = a.modules.split(",")
    reach, blocked, missing = [], [], []
    for module, name, status, text_size, data_size in units(mods):
        p = asm_path(module, name)
        if not p.is_file():
            missing.append(f"{module}:{name}")
            continue
        s = scan(p.read_text())
        row = {"unit": f"{module}:{name}", "module": module, "name": name,
               "text_size": text_size, "data_size": data_size, **s}
        (blocked if s["magic"] else reach).append(row)

    out = {"reachable": reach, "blocked": blocked, "missing": missing,
           "shapes": {sh: sum(1 for r in reach if r["shape"] == sh)
                      for sh in ("bias-symbol", "data-lfd", "none")}}
    if a.json:
        Path(a.json).write_text(json.dumps(out, indent=1) + "\n")
    if not a.quiet:
        by = {}
        for r in reach:
            b = by.setdefault(r["module"], [0, 0])
            b[0] += 1
            b[1] += r["text_size"]
        print(f"reachable {len(reach)} units / {sum(r['text_size'] for r in reach)} B "
              f"{out['shapes']}")
        for m, (n, t) in sorted(by.items(), key=lambda kv: -kv[1][1]):
            print(f"  {m:7s} {n:4d} units {t:7d} B")
        print(f"blocked   {len(blocked)} units / "
              f"{sum(r['text_size'] for r in blocked)} B (bias-blob only)")
        print(f"missing   {len(missing)}: {missing[:5]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
