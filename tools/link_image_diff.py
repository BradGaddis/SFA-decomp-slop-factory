#!/usr/bin/env python3
"""Explain WHY a link screen failed: the first bytes where the built image differs from retail.

`link_screen` compares one sha1 and then throws the bad image away, so every refusal reads
"image hash differs" no matter what actually moved. This module keeps the bad image aside and
turns the hash into offsets: the first differing byte runs, the section each run lands in (REL
section table paired by order with the module's `.plf` ELF sections, or the DOL header), the
good/bad bytes, and - when the address resolves - the unit from the `function` table that owns
it.

It is a diagnosis, not a build input: nothing here writes the tree.

    python3 tools/link_image_diff.py --module m3 --candidate X.rel [--retail Y.rel] [--json]
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

DOL_TEXT = [f"text{i}" for i in range(7)]
DOL_DATA = [f"data{i}" for i in range(11)]

# GameCube REL header words, in file order. A byte run in the header is otherwise anonymous,
# so the diagnosis must say WHICH field moved (defect #1833).
REL_HEADER_FIELDS = ("id", "next", "prev", "num_sections", "section_info_offset",
                     "name_offset", "name_size", "version", "bss_size",
                     "reloc_table_offset", "reloc_table_size",
                     "import_table_offset", "import_table_size")


def _header_deltas(raw_a: bytes, raw_b: bytes, module: str) -> list[dict]:
    """Per-field REL header differences; a header byte run belongs to one of these words."""
    if module == "main":  # the DOL header is addresses/sizes, not named metadata fields
        return []
    out = []
    for i, field in enumerate(REL_HEADER_FIELDS):
        off = 4 * i
        if off + 4 > min(len(raw_a), len(raw_b)):
            break
        a = struct.unpack_from(">I", raw_a, off)[0]
        b = struct.unpack_from(">I", raw_b, off)[0]
        if a != b:
            out.append({"field": field, "offset": off, "candidate": a,
                        "retail": b, "delta": a - b})
    return out


def _symbol_name_at(raw: bytes, off: int) -> str:
    """Printable identifier surrounding `off`, for attributing a symtab/strtab byte run."""
    lo = max(0, off - 40)
    hi = min(len(raw), off + 40)
    chunk = raw[lo:hi]
    start = off - lo
    while start > 0 and 32 <= chunk[start - 1] < 127:
        start -= 1
    end = start
    while end < len(chunk) and 32 <= chunk[end] < 127:
        end += 1
    token = chunk[start:end].decode("latin-1").strip()
    if not 4 <= len(token) <= 80 or not any(c in token for c in "_."):
        return ""
    return token


def _elf_sections(path: Path) -> list[dict]:
    """Allocatable sections of a big-endian ELF32 object, in section-header order.

    Only the name/size/align/type are needed; the REL section table mirrors this order.
    """
    raw = path.read_bytes()
    if raw[:4] != b"\x7fELF" or raw[4] != 1 or raw[5] != 2:  # 32-bit big endian
        return []
    (shoff,) = struct.unpack(">I", raw[0x20:0x24])
    shentsize, shnum, shstrndx = struct.unpack(">3H", raw[0x2E:0x34])
    if not shoff or not shnum:
        return []
    heads = []
    for i in range(shnum):
        b = raw[shoff + i * shentsize: shoff + (i + 1) * shentsize]
        heads.append(struct.unpack(">10I", b[:40]))
    stroff = heads[shstrndx][4]
    strsize = heads[shstrndx][5]
    strtab = raw[stroff:stroff + strsize]

    def name_at(off: int) -> str:
        end = strtab.find(b"\0", off)
        return strtab[off:end if end >= 0 else len(strtab)].decode("latin-1")

    out = []
    for h in heads:
        sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, _l, _i, sh_align, _e = h
        if sh_name == 0 or sh_type == 0:  # NULL
            continue
        if not (sh_flags & 0x2):  # SHF_ALLOC
            continue
        out.append({"name": name_at(sh_name), "size": sh_size, "align": max(1, sh_align),
                    "offset": sh_offset, "nobits": sh_type == 8})
    return out


def rel_layout(rel: Path, plf: Path | None = None) -> dict:
    """Section table of a REL module: (file offset, size) per section, named from the .plf.

    REL section entries are `(offset, size)` pairs; entry 0 is the null section, entry k (1-based)
    mirrors the k-th allocatable section of the module's own ELF. Names therefore come from the
    `.plf`, never from a guess. `base` is the module-relative address of the section: for `.text`
    it is 0, which is exactly the address space the `function` table uses for a REL unit.
    """
    raw = rel.read_bytes()
    _id, _next, _prev, nsec, shoff = struct.unpack(">5I", raw[:20])
    entries = []
    for i in range(nsec):
        off, size = struct.unpack(">2I", raw[shoff + 8 * i: shoff + 8 * i + 8])
        entries.append((off, size))
    names: list[dict] = []
    if plf is not None and plf.is_file():
        names = _elf_sections(plf)
    sections = []
    for k, (off, size) in enumerate(entries[1:], start=1):
        declared = names[k - 1] if k - 1 < len(names) else None
        name = declared["name"] if declared else f"section{k}"
        # A REL entry with size 0 may still be a real empty NOBITS section, but it holds no
        # bytes to diff, so it is kept only for naming and never matched.
        sections.append({"index": k, "name": name, "file_offset": off, "size": size,
                         "nobits": bool(declared and declared["nobits"]) or off == 0})
    return {"kind": "rel", "sections": sections, "header_size": shoff,
            "rel_offset": struct.unpack(">I", raw[0x24:0x28])[0],
            "raw": raw}


def dol_layout(dol: Path) -> dict:
    raw = dol.read_bytes()
    toff = struct.unpack(">7I", raw[0:28])
    doff = struct.unpack(">11I", raw[28:28 + 44])
    # DOL header: 7 text offsets (0x00), 11 data offsets (0x1C), then the 18 section
    # addresses at 0x48 and the 18 sizes at 0x90. Reading the addresses at 0x38 turned every
    # main.dol address into a neighbouring section's vaddr and no owner ever resolved.
    vaddr = struct.unpack(">18I", raw[0x48:0x48 + 72])
    size = struct.unpack(">18I", raw[0x90:0x90 + 72])
    sections = []
    for i in range(18):
        off = toff[i] if i < 7 else doff[i - 7]
        name = DOL_TEXT[i] if i < 7 else DOL_DATA[i - 7]
        sections.append({"index": i, "name": name, "file_offset": off, "size": size[i],
                         "base": vaddr[i], "nobits": i >= 7 and off == 0 and size[i] > 0})
    bss_addr = struct.unpack(">I", raw[0xE4:0xE8])[0]
    bss_size = struct.unpack(">I", raw[0xE8:0xEC])[0]
    if bss_size:
        sections.append({"index": 18, "name": "bss", "file_offset": 0, "size": bss_size,
                         "base": bss_addr, "nobits": True})
    return {"kind": "dol", "sections": sections, "header_size": 0x100, "raw": raw}


def _section_of(layout: dict, offset: int) -> dict | None:
    for s in layout["sections"]:
        if s.get("nobits"):
            continue
        if s["file_offset"] <= offset < s["file_offset"] + s["size"]:
            return s
    return None


def _address_of(layout: dict, section: dict, offset: int) -> int | None:
    """Module address of a file offset, or None when the layout cannot say.

    REL `.text` is the one section whose module-relative address is known for certain (base 0,
    which is the space `function` rows use); the other REL sections are reported by section and
    in-section offset instead of inventing a base. A DOL section carries a real vaddr.
    """
    delta = offset - section["file_offset"]
    if layout["kind"] == "dol":
        return section["base"] + delta
    if section["name"] == ".text":
        return delta
    return None


def _owner_ranges(module: str) -> list[tuple[int, int, str]]:
    """(start, size, unit) from the `function` table, module-relative for a REL."""
    import sqlite3

    db = ROOT / "scratch" / "data" / "project.db"
    if not db.is_file():
        return []
    try:
        con = sqlite3.connect(f"file:{db}?mode=ro", uri=True, timeout=30)
        rows = con.execute("SELECT address, size, unit FROM function WHERE module=?",
                           (module,)).fetchall()
        con.close()
    except Exception:  # noqa: BLE001 - a diagnosis must still work without the DB
        return []
    return [(a, s, u if ":" in u else f"{module}:{u}") for a, s, u in rows if s]


def _owners(ranges, address) -> list[str]:
    return sorted({u for a, s, u in ranges if a <= address < a + s})


def unit_ranges(module: str, unit: str) -> list[tuple[int, int, str]]:
    """The `function` rows of one unit, in the same address space the diff resolves to."""
    key = f"{module}:{unit.rsplit(':', 1)[-1]}"
    return [r for r in _owner_ranges(module) if r[2] == key]


def _runs(raw_a: bytes, raw_b: bytes, layout: dict, limit: int) -> tuple[list, int, int]:
    """Coalesced differing byte runs between candidate (a) and retail (b)."""
    n = min(len(raw_a), len(raw_b))
    runs = []
    total_bytes = 0
    i = 0
    while i < n:
        if raw_a[i] == raw_b[i]:
            i += 1
            continue
        start = i
        while i < n and raw_a[i] != raw_b[i]:
            i += 1
        total_bytes += i - start
        if len(runs) < limit:
            runs.append((start, i - start))
    # A size difference is a difference too: report the tail as one run.
    if len(raw_a) != len(raw_b):
        start = n
        length = abs(len(raw_a) - len(raw_b))
        total_bytes += length
        if len(runs) < limit:
            runs.append((start, length))
    return runs, total_bytes, len(runs)


def diff_images(candidate: Path, retail: Path, module: str, limit: int = 12,
                with_owners: bool = True, plf: Path | None = None,
                candidate_unit: str | None = None,
                ranges_override: list[tuple[int, int, str]] | None = None) -> dict:
    cand = Path(candidate)
    ret = Path(retail)
    if module == "main":
        layout = dol_layout(ret)
    else:
        plf = Path(plf) if plf is not None else (
            ROOT / "build" / "GF7E01" / module / f"{module}.plf")
        layout = rel_layout(ret, plf)
    raw_a = cand.read_bytes()
    raw_b = ret.read_bytes()
    runs, total_bytes, total_runs = _runs(raw_a, raw_b, layout, max(1, limit))
    # DEFECT #1834: an image can grow with NO differing byte inside any function. An empty
    # allocatable section in the candidate object still has a sh_addralign; the linker rounds
    # the aggregated output section up by that alignment, so the REL section table grows and
    # every byte run lands in the header/unmapped region. Compare the two section tables by
    # index (the same order `rel_layout` names them) so the drift has a section name.
    section_deltas: list[dict] = []
    try:
        cand_layout = (dol_layout(cand) if module == "main" else rel_layout(cand, plf))
        for i, cs in enumerate(cand_layout["sections"]):
            if i >= len(layout["sections"]):
                break
            rs = layout["sections"][i]
            delta = int(cs["size"]) - int(rs["size"])
            if delta:
                section_deltas.append({"index": i, "name": rs["name"],
                                       "candidate": int(cs["size"]),
                                       "retail": int(rs["size"]), "delta": delta})
    except Exception:  # noqa: BLE001 - a diagnosis must survive a truncated/bad candidate
        pass
    # DEFECT #1833: a differing byte in the REL header/symbol string table is not inside any
    # function range, but it can still be the candidate's (an STT_FILE name with a `.c` suffix
    # shifts the string table). Name the header field and any identifier surrounding each
    # metadata byte run before calling the refusal unattributable.
    header_deltas = _header_deltas(raw_a, raw_b, module)
    name_deltas: list[dict] = []
    for off, _length in runs:
        sec = _section_of(layout, off)
        if sec is not None:
            continue
        a_name, b_name = _symbol_name_at(raw_a, off), _symbol_name_at(raw_b, off)
        if a_name != b_name and (a_name or b_name):
            name_deltas.append({"offset": off, "candidate": a_name, "retail": b_name})
            if len(name_deltas) >= 6:
                break
    ranges = (ranges_override if ranges_override is not None
              else (_owner_ranges(module) if with_owners else []))
    out_runs = []
    for off, length in runs:
        sec = _section_of(layout, off)
        if sec is None:
            # header / section table / relocation table
            if off < layout["header_size"]:
                where = "header"
            elif layout["kind"] == "rel" and off >= layout["rel_offset"]:
                where = "relocation-table"
            else:
                where = "unmapped"
            entry = {"offset": off, "length": length, "section": where,
                     "section_offset": off, "address": None, "units": []}
        else:
            addr = _address_of(layout, sec, off)
            entry = {"offset": off, "length": length, "section": sec["name"],
                     "section_offset": off - sec["file_offset"],
                     "address": addr,
                     "units": (_owners(ranges, addr) if addr is not None else [])}
        entry["candidate_hex"] = raw_a[off:off + min(length, 16)].hex()
        entry["retail_hex"] = (raw_b[off:off + min(length, 16)].hex()
                               if off < len(raw_b) else "")
        out_runs.append(entry)
    # BLAME: does any differing byte land inside the candidate unit's own ranges? A screen that
    # blames a unit for bytes it does not own is measuring the tree, not the candidate.
    owns = None
    if candidate_unit:
        mine = [r for r in ranges
                if r[2] == f"{module}:{candidate_unit.rsplit(':', 1)[-1]}"]
        if mine:
            owns = any(r["address"] is not None
                       and any(a <= r["address"] < a + s for a, s, _u in mine)
                       for r in out_runs)
    run_bytes = sum(length for _off, length in runs)
    return {"module": module, "candidate": str(cand), "retail": str(ret),
            "candidate_unit": candidate_unit, "candidate_owns_diff": owns,
            "section_size_deltas": section_deltas,
            "header_field_deltas": header_deltas,
            "symbol_name_deltas": name_deltas,
            "candidate_size": len(raw_a), "retail_size": len(raw_b),
            "size_delta": len(raw_a) - len(raw_b), "layout": layout["kind"],
            "sections": [{k: v for k, v in s.items() if k != "nobits"}
                         for s in layout["sections"]],
            # `total_diff_bytes` is FILE-LEVEL entropy between the two images, not the sum of
            # the difference runs. Reporting it as the size of the unit's defect made a 15-byte
            # tree-owned header drift look like 66 KB (defect #1764). The run sum is the number
            # an operator should read; both are kept so existing callers do not break.
            "runs": out_runs, "total_diff_bytes": total_bytes,
            "total_run_bytes": run_bytes,
            "total_runs": total_runs, "truncated": total_runs > len(out_runs)}


def format_report(diff: dict) -> str:
    run_bytes = diff.get("total_run_bytes", diff["total_diff_bytes"])
    lines = [f"image diff {diff['module']}: candidate {diff['candidate_size']} B vs retail "
             f"{diff['retail_size']} B (delta {diff['size_delta']:+d}); "
             f"{run_bytes} differing bytes in {diff['total_runs']} run(s)"]
    if diff["size_delta"]:
        lines.append(f"  SIZE: the built image is {abs(diff['size_delta'])} B "
                     f"{'larger' if diff['size_delta'] > 0 else 'smaller'} than retail")
    for d in diff.get("section_size_deltas") or []:
        lines.append(f"  SECTION: [{d['index']}] {d['name']} {d['candidate']} B vs retail "
                     f"{d['retail']} B ({d['delta']:+d})")
    for d in diff.get("header_field_deltas") or []:
        lines.append(f"  HEADER: {d['field']}@0x{d['offset']:02X} {d['candidate']} vs retail "
                     f"{d['retail']} ({d['delta']:+d})")
    for d in diff.get("symbol_name_deltas") or []:
        lines.append(f"  SYMBOL-NAME: +0x{d['offset']:X} candidate "
                     f"{d['candidate'] or '<none>'} vs retail {d['retail'] or '<none>'}")
    for r in diff["runs"]:
        addr = f" @0x{r['address']:08X}" if r["address"] is not None else ""
        owner = (" owner=" + ",".join(r["units"])) if r["units"] else ""
        lines.append(f"  +0x{r['offset']:06X} {r['length']}B {r['section']}"
                     f"+0x{r['section_offset']:X}{addr}{owner}")
        lines.append(f"      cand {r['candidate_hex']}")
        lines.append(f"      retl {r['retail_hex']}")
    if diff["truncated"]:
        lines.append(f"  ... {diff['total_runs'] - len(diff['runs'])} more run(s) not shown")
    owns = diff.get("candidate_owns_diff")
    if diff.get("candidate_unit") and owns is False:
        lines.append(f"  ATTRIBUTION: NONE of the differing bytes are inside "
                     f"{diff['candidate_unit']} - the image moved elsewhere in the tree, so "
                     f"this refusal is not the candidate's (rebuild the tree and re-screen)")
        if diff.get("section_size_deltas"):
            _names = ", ".join(f"{d['name']} ({d['delta']:+d} B)"
                               for d in diff["section_size_deltas"][:4])
            lines.append(f"  ATTRIBUTION (section table): {_names}; an empty allocatable "
                         f"section in {diff['candidate_unit']}'s object with a larger "
                         f"sh_addralign rounds the aggregated section up - inspect that "
                         f"object's ELF section sizes/alignments")
    elif diff.get("candidate_unit") and owns is True:
        lines.append(f"  ATTRIBUTION: the differing bytes include {diff['candidate_unit']}'s "
                     f"own range")
    return "\n".join(lines)


def _retail_path(module: str) -> Path:
    if module == "main":
        return ROOT / "orig" / "GF7E01" / "sys" / "main.dol"
    return ROOT / "orig" / "GF7E01" / "files" / f"{module}.rel"


retail_path = _retail_path


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", required=True)
    ap.add_argument("--candidate", required=True)
    ap.add_argument("--retail")
    ap.add_argument("--limit", type=int, default=12)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    retail = Path(a.retail) if a.retail else _retail_path(a.module)
    diff = diff_images(Path(a.candidate), retail, a.module, a.limit)
    if a.json:
        print(json.dumps({k: v for k, v in diff.items() if k != "sections"}, indent=1))
    else:
        print(format_report(diff))
    return 0 if diff["total_diff_bytes"] == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
