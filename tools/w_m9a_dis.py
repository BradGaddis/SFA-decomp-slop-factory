#!/usr/bin/env python3
"""Compile one candidate source for a unit and print its .text side by side with retail.

Fast loop for a wave that is hand-writing bodies from the disassembly: build the
object the way the installer would, then either list every instruction with the
retail instruction at the same address (`--full`) or only the first N divergences
(`--diffs`).  Nothing is installed and no database is written.

    python3 tools/w_m9a_dis.py m9:fn_12_B6EC /var/tmp/w_m9a/c/fn_12_B6EC.c --full
    python3 tools/w_m9a_dis.py m9:fn_12_B6EC src.c --diffs 30
"""
from __future__ import annotations

import argparse
import os
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

try:
    from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
except Exception:  # pragma: no cover
    Cs = None

DEFAULT_FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0"]


def text(obj: Path) -> bytes:
    return M.section_bytes(obj).get(".text", b"")


def dis(code: bytes) -> list[str]:
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.detail = False
    md.skipdata = True
    return [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(code, 0)]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default=",".join(DEFAULT_FLAGS))
    ap.add_argument("--full", action="store_true")
    ap.add_argument("--diffs", type=int, default=12)
    ap.add_argument("--section", default=".text")
    args = ap.parse_args(argv)

    module, _, name = args.unit.partition(":")
    paths = M.unit_paths(module, name)
    import re as _re
    flags: list[str] = []
    for chunk in _re.split(r",(?=-)", args.flags):
        for token in chunk.split():
            if "," in token and not _re.fullmatch(r"-O\d+,[a-z]", token):
                flags.extend(part for part in token.split(",") if part)
            else:
                flags.append(token)
    tmp = Path(tempfile.mkdtemp(prefix="w9dis-", dir=os.environ.get(
        "MWCC_TMP", "/var/tmp")))
    obj = tmp / f"{name}.o"
    ok, log, _ = M.build_like_install(Path(args.source), obj, args.compiler,
                                      flags, paths["retail"])
    if not ok:
        print(log[-4000:])
        return 1
    r = M.section_bytes(paths["retail"])
    c = M.section_bytes(obj)
    print(f"# retail sections {[(k, len(v)) for k, v in sorted(r.items())]}")
    print(f"# cand   sections {[(k, len(v)) for k, v in sorted(c.items())]}")
    ra, ca = r.get(args.section, b""), c.get(args.section, b"")
    print(f"# retail {len(ra)} B  candidate {len(ca)} B")
    rl, cl = dis(ra), dis(ca)
    n = max(len(rl), len(cl))
    shown = 0
    for i in range(n):
        rw = ra[i * 4:i * 4 + 4].hex()
        cw = ca[i * 4:i * 4 + 4].hex()
        same = rw == cw
        if not args.full and same:
            continue
        if not args.full and shown >= args.diffs:
            print(f"# ... {sum(1 for j in range(i, n) if ra[j*4:j*4+4] != ca[j*4:j*4+4])} more differing words")
            break
        ri = rl[i] if i < len(rl) else "<none>"
        ci = cl[i] if i < len(cl) else "<none>"
        print(f"{i*4:05X} {'  ' if same else '!!'} {ri:34s} | {ci}")
        shown += 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
