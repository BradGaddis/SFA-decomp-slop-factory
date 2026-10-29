#!/usr/bin/env python3
"""Reconstruct a data-only split unit as C initialisers.

Data units (`.data`, `.sdata2`, `.rodata` blobs) hold jump tables, strings, constant
pools and tables. They have no code, so the reconstruction is mechanical: emit each
symbolised run as an array, every relocatable word as `(u8*)&symbol + addend`, and
any gap between symbols as padding so the next symbol lands at its retail offset.
That is how the shipped bytes are expressed in source, and the hash gate decides
whether the result is right.

    python3 tools/data_blob.py fn_x auto_07_8022682C_data --out /tmp/opencode/blob
    python3 tools/data_blob.py --all --out /tmp/opencode/blob --min-size 0
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402


def load_symbols() -> list[tuple[int, int, str, str, int, bool]]:
    out = []
    for line in (ROOT / "config" / "GF7E01" / "symbols.txt").read_text().splitlines():
        m = re.match(r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);\s*//(.*)", line.strip())
        if not m:
            continue
        rest = m.group(4)
        size = re.search(r"size:0x([0-9A-Fa-f]+)", rest)
        align = re.search(r"align:(\d+)", rest)
        out.append((int(m.group(3), 16), int(size.group(1), 16) if size else 0,
                    m.group(1), m.group(2), int(align.group(1)) if align else 4,
                    "scope:local" in rest))
    out.sort()
    return out


def section_bytes(obj: Path, sec: str) -> bytes | None:
    hdr = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout
    for line in hdr.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)", line)
        if m and m.group(1) == sec:
            off, size = int(m.group(4), 16), int(m.group(5), 16)
            return obj.read_bytes()[off:off + size]
    return None


def unit_section(obj: Path) -> str | None:
    for line in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+\.(\w+)\s+PROGBITS", line)
        if m and m.group(1) in ("data", "sdata2", "sdata", "rodata"):
            return m.group(1)
    return None


def generate(unit: str) -> tuple[str | None, str | None]:
    paths = M.unit_paths("main", unit)
    retail = paths["retail"]
    if not retail.is_file():
        return None, "no retail object"
    asm = paths["asm"].read_text(errors="replace")
    m = re.search(r"^# 0x([0-9A-F]+)\.\.0x([0-9A-F]+)", asm, re.M)
    if not m:
        return None, "no address header"
    base, end = int(m.group(1), 16), int(m.group(2), 16)
    sec = unit_section(retail)
    if sec is None:
        return None, "no data section"
    data = section_bytes(retail, "." + sec)
    if data is None or len(data) != end - base:
        return None, f"section size {None if data is None else len(data)} != {end - base}"
    symbols = [s for s in load_symbols() if base <= s[0] < end]
    # relocations per word, in ascending offset order as the retail object lists them
    relocs: dict[int, tuple[str, int]] = {}
    cur = ""
    for line in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(retail)]).stdout.splitlines():
        mm = re.match(r"Relocation section '\.rela?(\S+)'", line)
        if mm:
            cur = mm.group(1).lstrip(".")
            continue
        mm = re.match(r"([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s+(R_PPC_\S+)\s+[0-9A-Fa-f]+\s+(\S+)\s+\+\s+([0-9A-Fa-f]+)", line.strip())
        if mm and cur == sec:
            relocs[int(mm.group(1), 16)] = (mm.group(3), int(mm.group(4), 16))
    entries: list[tuple[int, int, str]] = []
    pos = base
    for addr, size, name, _sec, _align, _local in symbols:
        if addr > pos:
            entries.append((pos, addr - pos, f"lbl_{pos:08X}"))
        entries.append((addr, size if size else end - addr, name))
        pos = addr + max(size, 0) if size else end
    if pos < end:
        entries.append((pos, end - pos, f"lbl_{pos:08X}"))

    lines = ["#include \"types.h\"", ""]
    declared = sorted({v[0] for v in relocs.values()})
    if declared:
        lines.extend([f"extern u8 {s}[];" for s in declared] + [""])
    for addr, size, name in entries:
        off = addr - base
        blob = data[off:off + size]
        if size % 4 or not blob:
            lines.append(f'__declspec(section ".{sec}") u8 {name}[0x{size:X}] = {{')
            for i in range(0, len(blob), 12):
                lines.append("    " + ", ".join(f"0x{b:02X}" for b in blob[i:i + 12]) + ",")
            lines.append("};")
            lines.append("")
            continue
        # Split at relocations: mwcc emits relocations in reverse order within one
        # initialiser, so each relocatable word gets its own declaration.
        chunks: list[tuple[int, list[str]]] = []
        cur_vals: list[str] = []
        cur_start = off
        for i in range(0, size, 4):
            rel = relocs.get(off + i)
            if rel:
                if cur_vals:
                    chunks.append((cur_start, cur_vals))
                sym, addend = rel
                word = f"(u32)((u8 *)&{sym} + 0x{addend:X})" if addend else f"(u32)&{sym}"
                chunks.append((off + i, [word]))
                cur_vals = []
                cur_start = off + i + 4
            else:
                cur_vals.append(f"0x{int.from_bytes(blob[i:i + 4], 'big'):08X}")
        if cur_vals:
            chunks.append((cur_start, cur_vals))
        for index, (start, vals) in enumerate(chunks):
            # Not static: retail's own local symbols are still referenced from
            # other units, so the definition has to be visible to the linker.
            sym_name = name if index == 0 else f"blob_{base + start:08X}"
            lines.append(f'__declspec(section ".{sec}") u32 {sym_name}[0x{len(vals):X}] = {{')
            lines.append("    " + ", ".join(vals) + ",")
            lines.append("};")
        lines.append("")
    return "\n".join(lines) + "\n", None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="*")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--out", default=str(ROOT / "build" / "scratch" / "blob"))
    ap.add_argument("--min-size", type=int, default=0)
    ap.add_argument("--max-size", type=int, default=1 << 30)
    ap.add_argument("--resume", action="store_true", help="skip units already measured as byte-exact")
    args = ap.parse_args(argv)
    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    units = list(args.units)
    if args.all:
        import db
        conn = db.connect()
        db.init(conn)
        units += [r[0] for r in conn.execute(
            "select name from unit where module='main' and kind='data' and status!='matched' "
            "and data_size between ? and ? order by data_size", (args.min_size, args.max_size))]
    done = matched = 0
    results: dict[str, dict] = {}
    results_path = out / "results.json"
    if args.resume and results_path.is_file():
        results = json.loads(results_path.read_text())
    for unit in units:
        if args.resume and results.get(unit, {}).get("pct") == 100.0:
            matched += 1
            done += 1
            continue
        text, err = generate(unit)
        if text is None:
            print(f"{unit:30s} skip: {err}")
            continue
        src = out / f"{unit}.c"
        src.write_text(text)
        obj = out / f"{unit}.o"
        ok, log = M.build(src, obj, "GC/2.6")
        if not ok:
            print(f"{unit:30s} build failed: {log.strip().splitlines()[-1][:90]}")
            continue
        r = M.score("main", unit, obj)
        done += 1
        results[unit] = {"unit": unit, "pct": r["pct"], "sections": r["sections"],
                         "source": str(src)}
        results_path.write_text(json.dumps(results, indent=1, sort_keys=True) + "\n")
        if r["pct"] == 100.0 and r["sections"].get(".data", "ok") == "ok":
            matched += 1
        print(f"{unit:30s} {r['pct']:6.2f}% {r['sections']}")
    print(f"generated {done}, byte-exact {matched} of {len(units)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
