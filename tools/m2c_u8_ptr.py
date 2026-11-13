#!/usr/bin/env python3
"""Retype m2c's M2C_UNK* locals to u8* (byte pointers) and cast the uses.

Why: m2c types an unknown pointer as M2C_UNK*, i.e. a 4-byte type, so every
`p += k` / `p + k` / `p[i]` in a lifted body is scaled by 4.  Retail's stride is
usually bytes (0x10 records, 6-byte entries, ...).  Retyping the local to u8*
restores the byte stride; the assignments need `(u8 *)` and the stores back into
typed fields need `(M2C_UNK *)`.

Measured on lane362's 80-90% band: 11 of 17 bodies that still compile after the
rewrite improve, mean +1.0 folded_exact, max +3.95
(main:auto_fn_8001DF1C_text 84.21 -> 88.16).

Usage:
    python3 tools/m2c_u8_ptr.py IN OUT [--dry-run]
    python3 tools/m2c_u8_ptr.py --dir scratch/work/w_x/mut SOURCES...
prints one JSON object per file on stdout.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys

DECL = re.compile(r'^(\s*)M2C_UNK\s*\*\s*([A-Za-z_]\w*)\s*;\s*$')


def transform(text: str):
    names, out = [], []
    for line in text.split("\n"):
        m = DECL.match(line)
        if m:
            names.append(m.group(2))
            out.append("%su8 *%s;" % (m.group(1), m.group(2)))
        else:
            out.append(line)
    if not names:
        return None
    for i, line in enumerate(out):
        for n in names:
            m = re.match(r'^(\s*)%s\s*=\s*(.*?);\s*$' % re.escape(n), line)
            if m:
                ind, rhs = m.group(1), m.group(2)
                if not re.match(r'^\(\s*(u8|void)\s*\*', rhs) and not re.match(r'^(NULL|0)$', rhs):
                    out[i] = "%s%s = (u8 *)(%s);" % (ind, n, rhs)
                continue
            m = re.match(r'^(\s*)(M2C_FIELD\(.*\))\s*=\s*%s\s*;\s*$' % re.escape(n), line)
            if m:
                out[i] = "%s%s = (M2C_UNK *)%s;" % (m.group(1), m.group(2), n)
                continue
            m = re.match(r'^(\s*)([A-Za-z_][\w\.\[\]\->]*)\s*=\s*%s\s*;\s*$' % re.escape(n), line)
            if m and not m.group(2).startswith("return"):
                out[i] = "%s%s = (M2C_UNK *)%s;" % (m.group(1), m.group(2), n)
    return "\n".join(out), names


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("dst", nargs="?")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    text = open(a.src).read()
    got = transform(text)
    if got is None:
        print(json.dumps({"src": a.src, "changed": False}))
        return 0
    new, names = got
    if not a.dry_run:
        if not a.dst:
            a.dst = os.path.splitext(a.src)[0] + "_u8.c"
        with open(a.dst, "w") as fh:
            fh.write(new)
    print(json.dumps({"src": a.src, "dst": a.dst, "changed": True, "names": names}))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
