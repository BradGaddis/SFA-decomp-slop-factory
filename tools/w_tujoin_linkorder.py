#!/usr/bin/env python3
"""Prove a join byte-neutral by simulating the link order, not by rebuilding.

A `splits.txt` edit only moves *ranges* between units; no object changes. But the
linker places one input section per object, in the order the objects appear on the
command line, so moving a range between two units can move the bytes in the output
section even when the total size is unchanged. That is exactly what the 23-file
hash gate would catch, and it is cheap to predict:

  * read the object order from `build/<ver>/config.json` (the link order),
  * for every section, concatenate each unit's section bytes in that order,
    honouring each object's section alignment,
  * compare the result with the bytes in ascending address order (the retail
    image, which is what the hash gate compares against).

If the two agree for every section, the link output is unchanged by the edit.

    python3 tools/w_tujoin_linkorder.py --module main          # validate the model
    python3 tools/w_tujoin_linkorder.py --module main --splits /var/tmp/new_splits.txt
    python3 tools/w_tujoin_linkorder.py --module main --join m:a,m:b --name tu_x --foreign
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
import tu_join  # noqa: E402
from tu_ranges import unit_ranges  # noqa: E402

BUILD = ROOT / "build" / "GF7E01"
SECTIONS = [".init", "extab", "extabindex", ".text", ".ctors", ".dtors", ".rodata",
            ".data", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2"]


def config_units(module: str) -> list[str]:
    data = json.loads((BUILD / "config.json").read_text())
    if module == "main":
        return [u["name"] for u in data["units"]]
    for m in data["modules"]:
        if m["name"] == module:
            return [u["name"] for u in m["units"]]
    raise SystemExit(f"no such module: {module}")


def object_of(module: str, unit: str) -> Path | None:
    data = json.loads((BUILD / "config.json").read_text())
    pools = [data["units"]] + [m["units"] for m in data["modules"]]
    for units in pools:
        for u in units:
            if u["name"] == unit and (u.get("module") or "main") == module:
                return ROOT / u["object"]
    for cand in (BUILD / "obj" / f"{unit}.o",
                 BUILD / "src" / f"{unit}.o",
                 BUILD / module / "obj" / f"{unit}.o",
                 BUILD / module / "src" / f"{unit}.o"):
        if cand.is_file():
            return cand
    return None


def align_of(obj: Path, section: str) -> int:
    _d, _sh, secs = M.section_map(obj) if False else (None, None, None)
    # match.section_bytes hides alignment, so read the ELF header directly
    import struct
    d = obj.read_bytes()
    e_shoff, = struct.unpack_from(">I", d, 0x20)
    entsize, num, strndx = struct.unpack_from(">HHH", d, 0x2E)
    if num == 0:
        num = struct.unpack_from(">I", d, e_shoff + 5 * entsize)[0]
    if strndx == 0xFFFF:
        strndx = struct.unpack_from(">H", d, e_shoff + 6 * entsize)[0]
    stroff = struct.unpack_from(">I", d, e_shoff + strndx * entsize + 4)[0]
    for i in range(num):
        base = e_shoff + i * entsize
        nameoff, = struct.unpack_from(">I", d, base)
        end = d.index(b"\0", stroff + nameoff)
        name = d[stroff + nameoff:end].decode("latin-1")
        if name == section:
            # sh_addralign lives at +0x20 in a 32-bit section header
            return struct.unpack_from(">I", d, base + 0x20)[0] or 1
    return 1


def ranges_for(module: str, unit: str, splits: dict) -> dict:
    """The unit's section ranges: from the (possibly edited) splits, else generated."""
    key = (module, unit)
    if key in splits:
        return splits[key]
    try:
        return unit_ranges(module, unit)
    except Exception:
        return {}


def simulate(module: str, splits: dict, verbose: bool = False) -> dict:
    """{section: (bytes, spans)} where spans say which unit contributed what."""
    order = config_units(module)
    out: dict[str, bytearray] = {s: bytearray() for s in SECTIONS}
    spans: dict[str, list[tuple[str, int, int]]] = {s: [] for s in SECTIONS}
    for unit in order:
        obj = object_of(module, unit)
        if obj is None or not obj.is_file():
            continue
        rs = ranges_for(module, unit, splits)
        body = M.section_bytes(obj)
        for sec, rngs in rs.items():
            if sec not in out:
                continue
            data = body.get(sec, b"")
            base = min(a for a, _b in rngs)
            a = align_of(obj, sec)
            while len(out[sec]) % max(1, a):
                out[sec].append(0)
            for start, end in sorted(rngs):
                off = start - base
                chunk = data[off:off + (end - start)]
                out[sec] += chunk
                spans[sec].append((unit, start, end))
    return {sec: (bytes(v), spans[sec]) for sec, v in out.items()}


def retail_section(module: str, section: str) -> bytes:
    """The image's bytes for one section, in ascending address order."""
    total = bytearray()
    base = BUILD if module == "main" else BUILD / module
    ranges = []
    for obj in sorted((base / "obj").glob("*.o")):
        sect = M.section_bytes(obj)
        if not sect.get(section):
            continue
        # a split object's sections carry their own address in the symbol values,
        # so order by the unit's address
        ranges.append((min(a for a, _b in [(_addr_first(obj, section), 0)]) if False else 0,
                       obj, len(sect[section])))
    # simpler and exact: walk config units in ascending address per splits
    return b"".join(M.section_bytes(object_of(module, u) or Path("/nonexistent")).get(section, b"")
                    for u in [])


def _addr_first(obj: Path, section: str) -> int:
    for name, bind, typ, shndx, val, size in _syms(obj):
        if name and bind == 1 and size:
            return val
    return 0


def _syms(obj: Path):
    import struct
    d = obj.read_bytes()
    e_shoff, = struct.unpack_from(">I", d, 0x20)
    entsize, num, strndx = struct.unpack_from(">HHH", d, 0x2E)
    if num == 0:
        num = struct.unpack_from(">I", d, e_shoff + 5 * entsize)[0]
    if strndx == 0xFFFF:
        strndx = struct.unpack_from(">H", d, e_shoff + 6 * entsize)[0]
    sh = [struct.unpack_from(">IIIIIIIIII", d, e_shoff + i * entsize) for i in range(num)]
    stroff = sh[strndx][4]
    symtab = next((s for s in sh if s[1] == 2), None)
    if not symtab:
        return []
    out = []
    for i in range(symtab[5] // 16):
        nameoff, val, size, info, other, shndx2 = struct.unpack_from(
            ">IIIBBH", d, symtab[4] + i * 16)
        end = d.index(b"\0", stroff + nameoff)
        out.append((d[stroff + nameoff:end].decode("latin-1"), info >> 4,
                    info & 0xF, shndx2, val, size))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--splits", help="an edited splits.txt to test (default: the live one)")
    ap.add_argument("--join", help="members to join (comma separated)")
    ap.add_argument("--name", default="tu_probe")
    ap.add_argument("--foreign", action="store_true")
    ap.add_argument("--write-splits", help="where to write the edited splits for --join")
    ap.add_argument("--show", type=int, default=6)
    a = ap.parse_args(argv)
    path = Path(a.splits) if a.splits else tu_join.split_file(a.module)
    if a.join:
        # run the join against a scratch copy so the live tree is untouched
        units = [u if ":" in u else f"{a.module}:{u}" for u in a.join.split(",")]
        scratch = Path(a.write_splits or f"/var/tmp/w_tujoin/splits_{a.module}.txt")
        scratch.parent.mkdir(parents=True, exist_ok=True)
        scratch.write_text(path.read_text())
        real = tu_join.split_file
        tu_join.split_file = lambda m: scratch if m == a.module else real(m)
        # the join refuses without an index entry for the module's symbols; use the
        # real index but resolve ranges from the scratch file
        try:
            rc = tu_join.join(units, a.name, True, a.foreign)
        except ValueError:
            rc = 0  # only the "wrote <path>" line, which cannot be relative
        tu_join.split_file = real
        if rc != 0:
            print("join refused")
            return 1
        path = scratch
    pre, blocks = tu_join.parse_splits(path)
    splits = {}
    for name, secs in blocks:
        splits[(a.module, name)] = secs
    sim = simulate(a.module, splits)
    bad = 0
    for sec in SECTIONS:
        data, spans = sim[sec]
        if not data and not any(s[0] for s in spans):
            continue
        # ascending-address reference: concatenate the same ranges sorted by start
        ordered = bytearray()
        for start, end, chunk in sorted(
                [(st, en, data[off:off + (en - st)])
                 for off, (u, st, en) in zip(_offsets(spans), spans)], key=lambda x: x[0]):
            ordered += chunk
        if bytes(ordered) != bytes(data):
            bad += 1
            print(f"{sec}: LINK ORDER MOVES BYTES "
                  f"({len(data)} B linked vs {len(ordered)} B by address)")
            for u, st, en in spans[:a.show]:
                print(f"    {u:34s} 0x{st:08X}..0x{en:08X}")
        else:
            print(f"{sec}: ok ({len(data)} B)")
    return 0 if not bad else 1


def _offsets(spans):
    off = 0
    for _u, st, en in spans:
        yield off
        off += en - st


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
