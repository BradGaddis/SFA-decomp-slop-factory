#!/usr/bin/env python3
"""w_switch_decoder: regenerate a VLC decoder's case bodies from its own asm.

The three 17 KB decoders are one algorithm: a bit-cache loop that dispatches
`bits >> 24` through a 256-entry table into ~86 contiguous case blocks. Each
block is a *coefficient write*: read a scan index out of a byte cursor, dequant
it, store a float. The blocks are contiguous and the table picks the entry, so
the source is a `switch` whose cases are laid out in address order.

This tool reads the asm and emits the C that reproduces each block, with the
constants (bit length, cursor offsets, update amounts) taken from the asm
itself. Two modes:

    # prove per-block fidelity: one standalone function per block, compiled and
    # compared instruction-for-instruction with the retail block
    python3 tools/w_switch_decoder.py --unit main:fn_801C2794 --blocks

    # emit the whole function body (head + cases + epilogue)
    python3 tools/w_switch_decoder.py --unit main:fn_801C2794 --function /tmp/x.c

A block whose instruction count does not reproduce is printed with the first
word that differs, so the next pass has a worklist instead of a percentage.
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import w_switch_blocks as W  # noqa: E402

OBJDUMP = ROOT / "build/tools/binutils/powerpc-eabi-objdump"

TYPES = '''#include "types.h"

typedef struct Ctx {
    u32 bits_hi;        /* 0x00 */
    u32 bits_lo;        /* 0x04 */
    s32 nbits;          /* 0x08 */
    u32 *next;          /* 0x0C */
    u8 pad10[0x1C];
    u8 *p;              /* 0x2C */
    s16 *masks;         /* 0x30 */
    f32 *dq;            /* 0x34 */
    u8 pad38[0x1B0];
    s32 mode;           /* 0x1E8 */
} Ctx;

typedef struct St {
    s32 f00;            /* 0x00 */
    s32 f04;            /* 0x04 */
    s32 f08;            /* 0x08 */
    s32 f0c;            /* 0x0C */
    s32 f10;            /* 0x10 */
    s32 coef;           /* 0x14 */
    u8 pad18[0x04];
    f32 *out;           /* 0x1C */
    u8 *qtab;           /* 0x20 */
    s32 mul;            /* 0x24 */
    s32 *acc;           /* 0x28 */
    u8 *cf;             /* 0x2C */
} St;

extern const f32 lbl_8021A318;
extern const f32 lbl_8021A320;
'''


def insns(path: Path) -> list[str]:
    out = subprocess.run([str(OBJDUMP), "-d", str(path)], capture_output=True,
                         text=True).stdout
    rows = []
    for line in out.splitlines():
        parts = line.split("\t")
        if len(parts) == 3 and re.match(r"^\s*[0-9a-f]+:$", parts[0]):
            rows.append(parts[2].strip())
    return rows


def fn_body(path: Path, name: str) -> list[str]:
    out = subprocess.run([str(OBJDUMP), "-d", str(path)], capture_output=True,
                         text=True).stdout
    rows, on = [], False
    for line in out.splitlines():
        if re.match(rf"^[0-9a-f]+ <{name}>:$", line.strip()):
            on = True
            continue
        if on:
            if re.match(r"^[0-9a-f]+ <", line.strip()):
                break
            parts = line.split("\t")
            if len(parts) == 3 and re.match(r"^\s*[0-9a-f]+:$", parts[0]):
                rows.append(parts[2].strip())
    return rows


def norm(ins: str) -> str:
    """Opcode + operands with register numbers erased and immediates canonical."""
    op, _, rest = ins.partition(" ")
    rest = re.sub(r"\bcr\d\w*", "cr", rest)
    rest = re.sub(r"\br\d+\b", "r", rest)
    rest = re.sub(r"\bf\d+\b", "f", rest)
    rest = re.sub(r"\.L_[0-9A-Fa-f]+", "@", rest)
    rest = re.sub(r"0x([0-9A-Fa-f]+)", lambda m: str(int(m.group(1), 16)), rest)
    rest = re.sub(r"\b(\d+)\b", lambda m: str(int(m.group(1))), rest)
    return (op + " " + rest).replace(" ", "").replace(",", ",")


def block_c(g: dict) -> str:
    """The C for one family-A block: read N scan indices, write N coefficients."""
    lines = []
    if g["len"] is not None:
        lines.append(f"    n += {g['len']};")
    for read in g["reads"]:
        off, upd = read
        if upd:
            lines.append(f"    i = (s8) *(p += {off});")
        else:
            lines.append(f"    i = (s8) p[{off}];")
        lines += [
            "    s->coef = i;",
            "    i = s->coef;",
            "    v = (s->mul * 2) * s->qtab[i];",
            "    s->out[i] = (f32) (-((((v >> 4) - 1) | 1))) * c->dq[i];",
        ]
    if g["len"] is not None:
        lines += [
            "    if (n >= 0x20) {",
            "        n -= 0x20;",
            "        bits = lo << n;",
            "        lo = *q++;",
            "    } else {",
            f"        bits = hi << {g['len']};",
            "    }",
        ]
    return "\n".join(lines)


def parse_block(L: list[str]) -> dict | None:
    """Recognise a family-A block.  None when the block is an escape path."""
    ln = None
    reads = []
    for ins in L:
        m = re.match(r"addi r7, r7, (0x[0-9a-f]+|\d+)", ins)
        if m:
            ln = int(m.group(1), 16)
        m = re.match(r"(lbzu?) r\d+, (0x[0-9a-f]+|\d+)\(r9\)", ins)
        if m:
            reads.append((int(m.group(2), 16), m.group(1) == "lbzu"))
    st = sum(1 for ins in L if ins.startswith("stfsx"))
    if ln is None or st == 0 or len(reads) != st:
        return None
    # the refill's else shift must equal the length
    sh = [int(m.group(1), 0) for m in
          (re.match(r"slwi r0, r0, (0x[0-9a-f]+|\d+)", i) for i in L) if m]
    if not sh or sh[-1] != ln:
        return None
    return {"len": ln, "reads": reads}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--blocks", action="store_true")
    ap.add_argument("--function")
    ap.add_argument("--count", type=int, default=256)
    args = ap.parse_args(argv)
    module, _, unit = args.unit.rpartition(":")
    if not unit:
        module, unit = "main", args.unit
    asm = W.asm_dir(module) / f"{unit}.s"
    fn, rows = W.parse(asm)
    ents = W.table_entries(module, unit, fn, args.count)
    ks = sorted(set(ents))
    idx = {o: i for i, o in enumerate([r[0] for r in rows])}
    codes = {}
    for c, e in enumerate(ents):
        codes.setdefault(e, []).append(c)
    blocks = []
    for j, a in enumerate(ks):
        b = ks[j + 1] if j + 1 < len(ks) else rows[-1][0] + 4
        L = [rows[i][1] for i in range(idx[a], idx.get(b, len(rows)))]
        blocks.append((a, L, parse_block(L)))
    simple = [(a, L, g) for a, L, g in blocks if g]
    print(f"{fn}: {len(ks)} blocks, {len(simple)} family-A, "
          f"{len(blocks) - len(simple)} escape")
    if args.blocks:
        src = [TYPES]
        for k, (a, L, g) in enumerate(simple):
            src.append(f"void blk_{a:x}(Ctx *c, St *s, s32 n, u32 hi, u32 lo, u32 *q) {{")
            src.append("    u8 *p = c->p;")
            src.append("    s32 i, v;")
            src.append("    u32 bits;")
            src.append(block_c(g))
            src.append("    c->p = p; c->nbits = n; c->next = q; (void) bits;")
            src.append("}\n")
        out = Path("/var/tmp/w_switch/dec/blocks.c")
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text("\n".join(src))
        obj = out.with_suffix(".o")
        ok, log = M.build(out, obj, "GC/1.3", ["-O4,p"])
        print("compile", ok)
        if not ok:
            print(log[-1500:])
            return 1
        good = 0
        for a, L, g in simple:
            mine = fn_body(obj, f"blk_{a:x}")
            # drop the pointer setup (lwz rX,0x2c(r3)) and the trailing stores
            tgt = [norm(i) for i in L]
            cand = [norm(i) for i in mine]
            # align: find the first candidate instruction equal to tgt[0]
            start = next((k for k, i in enumerate(cand) if i == tgt[0]), None)
            if start is None:
                print(f"{a:#06x}  cannot find block start")
                continue
            cand = cand[start:start + len(tgt)]
            same = sum(1 for x, y in zip(tgt, cand) if x == y)
            if same == len(tgt):
                good += 1
                print(f"{a:#06x}  {len(tgt):2d}/{len(tgt)} exact")
            else:
                k = next(i for i, (x, y) in enumerate(zip(tgt, cand)) if x != y)
                print(f"{a:#06x}  {same:2d}/{len(tgt)} first diff at +{k}: "
                      f"retail [{tgt[k]}] cand [{cand[k] if k < len(cand) else ''}]")
        print(f"exact blocks: {good}/{len(simple)}")
    if args.function:
        global CODE_MAP, CODES
        CODES = ents
        CODE_MAP = codes
        src = [TYPES, emit_function(blocks, fn)]
        Path(args.function).write_text("\n".join(src))
        print("wrote", args.function)
    return 0


CODE_MAP: dict = {}
CODES: list = []


def emit_function(blocks, fn) -> str:
    out = [f"void {fn}(Ctx *c, St *s) {{"]
    out.append("    u32 hi = c->bits_hi;")
    out.append("    u32 lo = c->bits_lo;")
    out.append("    s32 n = c->nbits;")
    out.append("    u32 *q = c->next;")
    out.append("    u8 *p;")
    out.append("    u32 bits, peek, code, bit;")
    out.append("    s32 len, run, total, dc;")
    out.append("")
    out.append("    peek = hi >> 16;")
    out.append("    if (n > 0x10) {")
    out.append("        peek |= lo >> (0x30 - n);")
    out.append("    }")
    out.append("    code = s->cf[peek >> 9];")
    out.append("    len = code >> 4;")
    out.append("    run = code & 0xF;")
    out.append("    if (len != 0) {")
    out.append("        total = run + len;")
    out.append("        bit = 1U << (len - 1);")
    out.append("        dc = (peek & (u32) c->masks[run]) >> (0x10 - total);")
    out.append("        if (!(dc & bit)) {")
    out.append("            dc += (bit << 1) - 1;")
    out.append("        }")
    out.append("        dc <<= 3;")
    out.append("        n += total;")
    out.append("        if (n >= 0x20) {")
    out.append("            n -= 0x20;")
    out.append("            bits = lo << n;")
    out.append("            lo = *q++;")
    out.append("        } else {")
    out.append("            bits = hi << total;")
    out.append("        }")
    out.append("        dc += *s->acc;")
    out.append("        *s->acc = dc;")
    out.append("        *s->out = (f32) dc * lbl_8021A320;")
    out.append("        s->f10 = 0;")
    out.append("        s->coef = 0;")
    out.append("        p = c->p;")
    out.append("        if (c->mode == 4) {")
    out.append("            goto done;")
    out.append("        }")
    out.append("        for (;;) {")
    out.append("            if (n != 0) {")
    out.append("                bits |= lo >> (0x20 - n);")
    out.append("            }")
    out.append("            switch (bits >> 24) {")
    bycodes = {}
    for a, L, g in blocks:
        bycodes[a] = g
    for c, e in enumerate(CODES):
        pass
    # cases in body-address order, one label group per block
    for a, L, g in blocks:
        if not g:
            continue
        labels = " ".join(f"case {c:#04x}:" for c in CODE_MAP[a])
        out.append(f"            {labels} /* {len(L)} insns @ {a:#x} */")
        out.append("                {")
        out.append("                    s32 i, v;")
        out.append(block_c(g))
        out.append("                }")
        out.append("                break;")
    out.append("            default:")
    out.append("                goto done;")
    out.append("            }")
    out.append("        }")
    out.append("    }")
    out.append("done:")
    out.append("    c->bits_hi = bits;")
    out.append("    c->bits_lo = lo;")
    out.append("    c->nbits = n;")
    out.append("    c->next = q;")
    out.append("    if (s->coef != s->f10) {")
    out.append("        s->coef = -s->coef;")
    out.append("    }")
    out.append("    return;")
    out.append("}")
    return "\n".join(out)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
