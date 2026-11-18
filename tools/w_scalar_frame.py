#!/usr/bin/env python3
"""Turn an m2c `sp_frame[]` + offset-macro body into distinct stack locals.

WHY THIS EXISTS
---------------
m2c models a stack frame it does not own as one byte array plus one macro per
slot:

    u8 sp_frame[384] __attribute__((aligned(16)));
    #define arg_sp60 (*(f32 *)(sp_frame + 0x40))
    ...
    fn_8015E8A8(&arg_sp60, &arg_sp60, arg0 + 0x80);

That shape is fine for the frame *size* but wrong for the body: because every
slot is a byte offset into one object, MWCC is free to hoist `addi rX,r1,K`
once and keep the base in a callee-saved register (`mr r4,r25`), where the
original source had separate variables and retail re-materialises
`addi r4,r1,K` at every use.  The symptom is a prologue that saves 7 GPRs
where retail saves 2, and a body that re-colours wholesale once the frame
matches (m9:fn_12_99DC, m9:fn_12_12708).

The fix is the shape the original source had: one declaration per live value.
MWCC lays locals out in declaration order with the first-declared at the
highest offset, so the declarations are emitted in descending offset order.
Slots whose address is taken form a contiguous run are emitted as one array
(the original source had `f32 sp90[3]`), which keeps them adjacent.

    python3 tools/w_scalar_frame.py <src.c>            # report the rewrite
    python3 tools/w_scalar_frame.py <src.c> --write    # rewrite in place
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

# size in bytes per C type as spelled in the macros m2c emits
SIZES = {
    "u8": 1, "s8": 1, "char": 1,
    "u16": 2, "s16": 2, "short": 2,
    "u32": 4, "s32": 4, "int": 4, "f32": 4, "float": 4,
    "M2C_UNK": 4,
    "void*": 4, "u32*": 4, "s32*": 4, "u8*": 4, "f32*": 4,
    "f64": 8, "double": 8,
}
ALIGN = {"u8": 1, "s8": 1, "char": 1, "u16": 2, "s16": 2, "short": 2,
         "f64": 8, "double": 8}

DEF_RE = re.compile(
    r"^#define\s+(arg_sp[0-9A-Fa-f]+)\s+\(\*\(\s*([A-Za-z_][\w ]*?\s*\*?)\s*\*\)\s*"
    r"\(\s*sp_frame\s*([+-])\s*(0x[0-9A-Fa-f]+|\d+)\s*\)\s*\)\s*$"
)
FRAME_RE = re.compile(r"^\s*u8\s+sp_frame\[(\d+)\]")


def parse(text: str):
    slots = []
    lines = text.splitlines()
    keep = []
    frame_len = None
    for line in lines:
        m = DEF_RE.match(line.strip())
        if m:
            name, typ, sign, off = m.groups()
            typ = typ.strip()
            n = int(off, 0)
            if sign == "-":
                n = -n
            slots.append({"name": name, "type": typ, "off": n,
                          "size": SIZES.get(typ, 4)})
            continue
        f = FRAME_RE.match(line)
        if f:
            frame_len = int(f.group(1))
            continue
        keep.append(line)
    return slots, keep, frame_len


def runs(slots, body: str):
    """Group contiguous address-taken slots that are used as a pointer base.

    A slot is a base when `&name` appears in the body.  Consecutive base slots
    whose offsets are exactly adjacent (in the direction the source addresses
    them) are one array in the original source.
    """
    addr_taken = {s["name"] for s in slots if ("&" + s["name"]) in body}
    out = []
    i = 0
    ordered = sorted(slots, key=lambda s: -s["off"])
    while i < len(ordered):
        s = ordered[i]
        if s["name"] not in addr_taken:
            out.append({"slots": [s], "array": False})
            i += 1
            continue
        grp = [s]
        j = i + 1
        while j < len(ordered):
            t = ordered[j]
            prev = grp[-1]
            if (t["name"] in addr_taken
                    and t["off"] + t["size"] == prev["off"]
                    and t["type"] == prev["type"]
                    and t["size"] == prev["size"]):
                grp.append(t)
                j += 1
            else:
                break
        out.append({"slots": grp, "array": len(grp) > 1})
        i = j
    return out, addr_taken


def rewrite(text: str):
    slots, body_lines, frame_len = parse(text)
    if not slots:
        return None, "no sp_frame offset macros found"
    body = "\n".join(body_lines)
    groups, addr_taken = runs(slots, body)

    decls = []
    for g in groups:
        first = g["slots"][0]
        if g["array"]:
            decls.append(f"    {first['type']} {first['name']}[{len(g['slots'])}];")
        else:
            decls.append(f"    {first['type']} {first['name']};")

    out = "\n".join(body_lines)
    # array base: drop the address-of; scalar: keep it
    for g in groups:
        if not g["array"]:
            continue
        for s in g["slots"]:
            out = out.replace("&" + s["name"], s["name"])

    # splice declarations in where the frame array used to be: right before the
    # first `#define`-derived use, i.e. after the last existing local decl.
    anchor = None
    for i, line in enumerate(out.splitlines()):
        if re.match(r"^\s*(u8|s8|u16|s16|u32|s32|f32|f64|M2C_UNK)\s+\w+(\[|;)", line):
            anchor = i
    lines = out.splitlines()
    if anchor is None:
        # fall back: after the function's opening brace
        for i, line in enumerate(lines):
            if line.rstrip().endswith("{") and "(" in line:
                anchor = i
                break
    if anchor is None:
        return None, "could not find a place to insert declarations"
    lines[anchor + 1:anchor + 1] = decls
    text = "\n".join(lines) + ("\n" if text.endswith("\n") else "")

    report = {
        "slots": len(slots),
        "arrays": [((g["slots"][0]["name"], len(g["slots"]))) for g in groups if g["array"]],
        "frame_len": frame_len,
        "decls": decls,
    }
    return text, report


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--out")
    a = ap.parse_args(argv[1:])
    p = Path(a.src)
    text = p.read_text()
    new, report = rewrite(text)
    if new is None:
        print(f"w_scalar_frame: {report}", file=sys.stderr)
        return 2
    print(f"slots={report['slots']} arrays={report['arrays']} frame={report['frame_len']}")
    for d in report["decls"]:
        print(d)
    if a.out:
        Path(a.out).write_text(new)
    elif a.write:
        p.write_text(new)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
