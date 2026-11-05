#!/usr/bin/env python3
"""Make each shared symbol's binding match retail's.

A symbol's *name and address* can be right and the unit still be wrong: `drop_blob --rename`
re-labels a `static u32 Type[4]` as `lbl_802DE8F0` and keeps it LOCAL, because that is what
the source declared. Retail exports it GLOBAL, and other installed objects reference it
(`fn_801420F8` has `U lbl_802DE8F0`), so a local definition does not resolve them and the
link fails with `undefined: lbl_802DE8F0` - after a full rebuild. The scorer only reads
.text, so nothing before the link can see this.

Mirroring retail's binding is the faithful rule: retail's object is the split contract, and
the symbol is only local here because a whole-TU carve kept the `static` the per-function
split had already dropped.

    python3 tools/w_bind_like_retail.py <obj> <retail.o>
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"

SHT_SYMTAB = 2
SHN_UNDEF = 0
STB_LOCAL, STB_GLOBAL = 0, 1


def symbols(path: Path) -> dict[str, int]:
    d = path.read_bytes()
    (shoff,) = struct.unpack_from(">I", d, 0x20)
    shentsize, shnum = struct.unpack_from(">HH", d, 0x2E)
    secs = []
    for i in range(shnum):
        base = shoff + i * shentsize
        f = struct.unpack_from(">IIIIIIIIII", d, base)
        secs.append({"type": f[1], "off": f[4], "size": f[5], "link": f[6]})
    symtab = next(s for s in secs if s["type"] == SHT_SYMTAB)
    strtab = secs[symtab["link"]]

    def cstr(off: int) -> str:
        end = d.index(b"\x00", off)
        return d[off:end].decode("latin-1")

    out: dict[str, int] = {}
    for i in range(symtab["size"] // 16):
        base = symtab["off"] + i * 16
        name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", d, base)
        if not name or shndx == SHN_UNDEF:
            continue
        out[cstr(strtab["off"] + name)] = info >> 4
    return out


def main(argv: list[str]) -> int:
    if len(argv) != 2:
        print("usage: w_bind_like_retail.py <obj> <retail.o>", file=sys.stderr)
        return 2
    obj, retail = Path(argv[0]), Path(argv[1])
    have, want = symbols(obj), symbols(retail)
    globalize = [n for n, b in have.items() if b == STB_LOCAL
                 and want.get(n) == STB_GLOBAL]
    localize = [n for n, b in have.items() if b != STB_LOCAL
                and want.get(n) == STB_LOCAL]
    if not globalize and not localize:
        print(f"w_bind_like_retail: {obj.name}: bindings already match retail")
        return 0
    args = [str(OBJCOPY)]
    for n in globalize:
        args += ["--globalize-symbol", n]
    for n in localize:
        args += ["--localize-symbol", n]
    args.append(str(obj))
    proc = subprocess.run(args, capture_output=True, text=True)
    if proc.returncode:
        print(f"w_bind_like_retail: {proc.stderr.strip()}", file=sys.stderr)
        return 1
    print(f"w_bind_like_retail: {obj.name}: globalized {len(globalize)}, "
          f"localized {len(localize)}"
          + (f" ({', '.join(globalize[:6])})" if globalize else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
