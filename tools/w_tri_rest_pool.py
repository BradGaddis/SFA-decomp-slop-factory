#!/usr/bin/env python3
"""w_tri_rest_pool.py - inspect the private .rodata a candidate compiles to, and the
retail module pool it has to reproduce.

The mbg units address one TU-wide .rodata pool through a single base register, so a
candidate's private pool has to place every constant at retail's displacement.  This
prints both layouts side by side (offset, word, float, double) so a pool prelude can be
ordered by measurement instead of by guess.

    python3 tools/w_tri_rest_pool.py --retail mbg0 0xE8 0x60
    python3 tools/w_tri_rest_pool.py --cand  <unit.c> [--words N]
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]


def describe(words: list[bytes], base: int = 0) -> list[str]:
    out = []
    for i in range(0, len(words) - 1, 2):
        a, b = words[i], words[i + 1]
        ia = struct.unpack(">I", a)[0]
        fa = struct.unpack(">f", a)[0]
        d = struct.unpack(">d", a + b)[0]
        out.append(f"{base + i * 4:#06x}  {a.hex()} {b.hex()}  {ia:#010x} "
                   f"{fa!r:>16}  d={d!r}")
    if len(words) % 2:
        a = words[-1]
        ia = struct.unpack(">I", a)[0]
        fa = struct.unpack(">f", a)[0]
        out.append(f"{base + (len(words) - 1) * 4:#06x}  {a.hex()} --------  "
                   f"{ia:#010x} {fa!r:>16}")
    return out


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def retail_pool(module: str, off: int, size: int) -> int:
    data = None
    for obj in sorted((M.BUILD / module / "obj").glob("*.o")):
        try:
            secs = M.section_bytes(obj)
        except Exception:
            continue
        blob = secs.get(".rodata", b"")
        if len(blob) > off:
            # the module rodata owner is the object that covers the whole block
            if data is None or len(blob) > len(data):
                data = blob
    if data is None:
        print("no .rodata found in module objects", file=sys.stderr)
        return 1
    chunk = data[off:off + size]
    print(f"retail {module} .rodata {off:#x}..{off + size:#x}  ({len(data):#x} total)")
    for line in describe(words(chunk), off):
        print(line)
    return 0


def cand_pool(src: Path, max_words: int) -> int:
    obj = Path(M.TMP if hasattr(M, "TMP") else "/var/tmp/w_tri_rest/tmp") / "pool" / "cand.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log, _ = M.build_like_install(src, obj, "GC/1.3", FLAGS, None)
    if not ok:
        print((log or "?").strip().splitlines()[-1][:300])
        return 2
    secs = M.section_bytes(obj)
    for name in (".text", ".rodata", ".data", ".sdata", ".sdata2"):
        blob = secs.get(name)
        if blob is None:
            continue
        print(f"{name}: {len(blob):#x}")
    blob = secs.get(".rodata", b"")
    for line in describe(words(blob)[:max_words]):
        print(line)
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--retail", nargs=3, metavar=("MODULE", "OFF", "SIZE"))
    ap.add_argument("--cand")
    ap.add_argument("--words", type=int, default=64)
    a = ap.parse_args(argv)
    if a.retail:
        return retail_pool(a.retail[0], int(a.retail[1], 0), int(a.retail[2], 0))
    if a.cand:
        return cand_pool(Path(a.cand), a.words)
    ap.print_help()
    return 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
