#!/usr/bin/env python3
"""Name a compiled unit's private literal-pool symbol the way the retail object does.

WHY THIS EXISTS
---------------
MWCC turns an unsigned-int -> float conversion into a load of the 2^52 bias double
from its own literal pool and refers to that pool entry by a private name (`@176`).
The retail object loads the *same bytes from the same place* through the split's
symbol (`lbl_10_rodata_550`).  The bytes already agree; only the name differs, and
every structural post step pairs relocations by symbol name, so the whole chain
refuses before it starts:

    w_base_materialise_fix: a symbol's ADDR16_LO sites do not pair with retail

`pool_sym` retargets a pool entry but refuses until `.text` is already equal, which
is exactly the deadlock: the step that makes `.text` equal is the one that needs the
name.  This renames the pool symbol *before* the structural steps, so they can pair.

WHAT IT DOES
------------
Finds the symbol(s) the compiler labelled `@N` that are the target of an
`R_PPC_ADDR16_HA`/`R_PPC_ADDR16_LO` relocation (split symbols such as switch tables
use ADDR32 and are left alone), and renames the single such symbol to the requested
name with `objcopy --redefine-sym`.  A symbol that is already named is a no-op, so a
second run (or a build that never produced a pool entry) exits 0 without writing.

REFUSALS
  * more than one distinct `@N` pool symbol is referenced by ADDR16 relocations
    (the caller must say which one, `old=new`);
  * the requested name is already used by a different symbol.

    python3 tools/w_pool_sym_rename.py <candidate.o> [new_name | old=new]
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OBJCOPY = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objcopy"
READELF = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"

POOL = re.compile(r"^@\d+$")


def readelf(obj: Path, *args: str) -> str:
    return subprocess.run([str(READELF), *args, str(obj)],
                          capture_output=True, text=True, check=True).stdout


def reloc_targets(obj: Path) -> set[str]:
    """Symbol names carrying ANY relocation, not just ADDR16_HA/LO.

    A compiler-private pool entry is addressed by ADDR16_HA/LO under `-sdata2 0`, but by
    R_PPC_EMB_SDA21 under the default `-sdata2` placement (a single `lfd f1,@8@sda21(r2)`).
    Filtering on the two ADDR16 types made this tool print "no private pool symbol ... nothing
    to do" and exit 0 on such an object, so every downstream fixer then refused on a
    symbol-name mismatch the caller believed was already repaired (lane150 #409). The POOL name
    filter below is what keeps this safe, not the relocation type.
    """
    out = set()
    for line in readelf(obj, "-rW").splitlines():
        f = line.split()
        if len(f) >= 5 and f[2].startswith("R_PPC") and not f[2].startswith("R_PPC_NONE"):
            out.add(f[4])
    return out


def defined_symbols(obj: Path) -> set[str]:
    return {line.split()[-1] for line in readelf(obj, "-sW").splitlines()
            if line.strip() and line.split()[0].endswith(":") and len(line.split()) >= 8}


def main(argv: list[str]) -> int:
    if any(a in ("-h", "--help") for a in argv[1:]):
        print(__doc__.strip())
        return 0
    if len(argv) < 2:
        print(__doc__.strip().splitlines()[-1], file=sys.stderr)
        return 2
    obj = Path(argv[1])
    spec = argv[2] if len(argv) > 2 else "lbl_10_rodata_550"
    # A float-heavy TU mixes 4+ literals and each has its own private pool symbol
    # (auto_fn_8006DBB0_text: @18, @19, @21, @24). One rename per run meant the fixer could
    # never handle them; accept a comma-separated list of old=new pairs (lane120 #291).
    specs = [x.strip() for x in spec.split(",") if x.strip()]
    pairs: list[tuple[str, str]] = []
    for item in specs:
        if "=" not in item:
            pairs.append((None, item))
        else:
            o, n = item.split("=", 1)
            pairs.append((o.strip(), n.strip()))
    if len(pairs) > 1 and any(o is None for o, _ in pairs):
        print("w_pool_sym_rename: with several renames every item needs old=new", file=sys.stderr)
        return 1

    defined = defined_symbols(obj)
    if len(pairs) == 1 and pairs[0][0] is None and pairs[0][1] in defined:
        print(f"w_pool_sym_rename: {pairs[0][1]} already defined; nothing to do")
        return 0

    pool = sorted(n for n in reloc_targets(obj) if POOL.match(n))
    if pairs[0][0] is not None:
        chosen_pairs = pairs
    else:
        if not pool:
            print(f"w_pool_sym_rename: no private pool symbol in {obj.name}; nothing to do")
            return 0
        if len(pool) > 1:
            example = ",".join(f"{p}=<name>" for p in pool)
            print("w_pool_sym_rename: several pool symbols "
                  f"({', '.join(pool)}); name them in one run, e.g. "
                  f"{obj} {example}", file=sys.stderr)
            return 1
        chosen_pairs = [(pool[0], pairs[0][1])]

    args = [str(OBJCOPY)]
    renames = []
    for old_name, new_name in chosen_pairs:
        if old_name not in pool:
            print(f"w_pool_sym_rename: {old_name} is not an ADDR16 pool symbol of {obj.name}",
                  file=sys.stderr)
            return 1
        if new_name in defined and new_name != old_name:
            print(f"w_pool_sym_rename: {new_name} is already a different symbol of {obj.name}",
                  file=sys.stderr)
            return 1
        args.append(f"--redefine-sym={old_name}={new_name}")
        renames.append(f"{old_name}->{new_name}")
    args.append(str(obj))
    subprocess.run(args, check=True)
    _globalise(obj, [n for _o, n in chosen_pairs])
    print(f"w_pool_sym_rename: {obj.name}: {', '.join(renames)}")
    return 0


def _globalise(obj: Path, names: list[str]) -> None:
    """Make the renamed symbols GLOBAL if objcopy left them LOCAL.

    objcopy --redefine-sym keeps the old binding, so a private pool symbol (`@51`, LOCAL) renamed
    to a retail name stayed `LOCAL UND` - and a LOCAL undefined symbol cannot be resolved from the
    unit that defines it: the link failed with `undefined: 'jumptable_802959D4' / Referenced from
    fn_8017A708` after the object had passed every section/reloc/symtab gate (defect #395).
    """
    import struct  # noqa: PLC0415
    d = bytearray(obj.read_bytes())
    if d[:4] != b"\x7fELF" or d[5] != 2:
        return
    shoff = struct.unpack_from(">I", d, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", d, 0x2E)
    secs = []
    for i in range(shnum):
        base = shoff + i * shentsize
        f = struct.unpack_from(">IIIIIIIIII", d, base)
        secs.append({"hdr": f, "data": f[4], "size": f[5], "type": f[1], "link": f[6],
                     "entsize": f[9] or 16})
    symtab = next((x for x in secs if x["type"] == 2), None)
    if symtab is None:
        return
    strtab = secs[symtab["link"]]
    patched = 0
    for k in range(symtab["size"] // symtab["entsize"]):
        off = symtab["data"] + k * symtab["entsize"]
        name_off, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", d, off)
        end = d.find(b"\0", strtab["data"] + name_off)
        name = bytes(d[strtab["data"] + name_off:end]).decode("latin-1")
        if name in names and shndx == 0 and (info >> 4) != 1:
            d[off + 12] = (1 << 4) | (info & 0x0F)   # STB_GLOBAL, keep the type
            patched += 1
    if patched:
        obj.write_bytes(bytes(d))


if __name__ == "__main__":
    sys.exit(main(sys.argv))
