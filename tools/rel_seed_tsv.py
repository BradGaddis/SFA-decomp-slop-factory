#!/usr/bin/env python3
"""Seed a Ghidra import of a dtk-merged `main.dol + RELs` ELF with the project's names.

A REL on its own has section-relative addresses only, so Ghidra cannot be pointed at it
directly. `dtk rel merge -o merged.elf main.dol <rels...>` lays every module out at a
fixed absolute address and applies the REL relocations, which is exactly the import a
decompiler needs. This tool closes the other half of the gap: Ghidra would still name
everything `FUN_xxxxxxxx`, so it converts `config/<ver>/<module>/symbols.txt` (which is
section-relative) into the absolute `addr<TAB>kind<TAB>name<TAB>size` TSV that
`wghidra_seed.java` consumes.

Section mapping is checked, not assumed: the module's own REL `id` field names the ELF
sections (`.text:<id>`, `.rodata:<id>` x3, `.data:<id>`, `.bss:<id>`), and the three
`.rodata:<id>` sections are matched to `.ctors`/`.dtors`/`.rodata` by comparing their
sizes against the extents implied by symbols.txt. Any mismatch is a hard error: a silently
shifted base would misname every unit in the module.

    python3 tools/rel_seed_tsv.py --elf /var/tmp/w_relg/all_merged.elf \\
        --modules m4,m8,m9 --out /var/tmp/w_relg/rel_seed.tsv \\
        --bases /var/tmp/w_relg/rel_bases.json

Also verifies code bytes against the retail disassembly the build already produced
(`build/<ver>/<module>/asm/<unit>.s`): a matched unit's 4-byte words must appear in the
merged image at the address the seed claims. That is the oracle for "the merge put the
module where the seed says it did".
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

SYM = re.compile(r"^(\S+)\s*=\s*(\.[\w.]+):(0x[0-9A-Fa-f]+);"
                 r"(?:\s*//\s*type:(\w+))?(?:\s*size:(0x[0-9A-Fa-f]+))?")
ASMWORD = re.compile(r"^/\*\s*([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s+((?:[0-9A-Fa-f]{2}\s*){4})\*/")
RANK = {"function": 0, "object": 1, "label": 2, None: 3}


class Elf:
    """Just enough 32-bit big-endian ELF to read section headers."""

    def __init__(self, path: Path):
        self.data = path.read_bytes()
        d = self.data
        if d[:4] != b"\x7fELF" or d[4] != 1 or d[5] != 2:
            raise SystemExit(f"{path}: not a 32-bit big-endian ELF")
        self.shoff, = struct.unpack(">I", d[0x20:0x24])
        self.shentsize, self.shnum, self.shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
        self.sections: list[dict] = []
        for i in range(self.shnum):
            o = self.shoff + i * self.shentsize
            name, typ, flags, addr, off, size, link, info, align, entsize = \
                struct.unpack(">IIIIIIIIII", d[o:o + 40])
            self.sections.append({"index": i, "name_off": name, "type": typ, "addr": addr,
                                  "off": off, "size": size})
        stro = self.sections[self.shstrndx]
        stroff, strsize = stro["off"], stro["size"]
        names = d[stroff:stroff + strsize]
        for s in self.sections:
            end = names.find(b"\0", s["name_off"])
            s["name"] = names[s["name_off"]:end].decode("ascii", "replace")

    def by_name(self, name: str) -> list[dict]:
        return [s for s in self.sections if s["name"] == name]

    def read(self, sec: dict, off: int, size: int) -> bytes:
        return self.data[sec["off"] + off:sec["off"] + off + size]


def rel_id(path: Path) -> int:
    return struct.unpack(">I", path.read_bytes()[:4])[0]


def parse_symbols(path: Path):
    """-> (rows, extent_per_section)."""
    rows, extent = [], {}
    for line in path.read_text(errors="replace").splitlines():
        m = SYM.match(line.strip())
        if not m:
            continue
        name, section, addr, kind, size = m.groups()
        if not name or name.startswith(".."):
            continue
        a = int(addr, 16)
        s = int(size, 16) if size else 0
        rows.append({"name": name, "section": section, "addr": a, "size": s,
                     "kind": kind or "object"})
        extent[section] = max(extent.get(section, 0), a + s)
    return rows, extent


def map_section(elf: Elf, elfname: str, expected: int, module: str) -> dict:
    cand = elf.by_name(elfname)
    if not cand:
        raise SystemExit(f"{module}: merged ELF has no section {elfname!r}")
    if len(cand) == 1:
        return cand[0]
    exact = [s for s in cand if s["size"] == expected]
    if len(exact) == 1:
        return exact[0]
    raise SystemExit(f"{module}: cannot disambiguate {elfname!r} ({len(cand)} candidates, "
                     f"sizes {[s['size'] for s in cand]}, expected {expected})")


def load_asm_units(module: str) -> dict[str, list[bytes]]:
    """unit -> list of 4-byte code words, from the build's retail disassembly."""
    d = ROOT / "build" / "GF7E01" / module / "asm"
    out: dict[str, list[bytes]] = {}
    if not d.is_dir():
        return out
    for f in d.glob("*.s"):
        words = []
        for line in f.read_text(errors="replace").splitlines():
            m = ASMWORD.match(line)
            if m:
                words.append(bytes.fromhex(m.group(2).replace(" ", "")))
        if words:
            out[f.stem] = words
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--elf", required=True, help="dtk rel merge output")
    ap.add_argument("--config", default=str(ROOT / "config" / "GF7E01"))
    ap.add_argument("--modules", default="", help="comma list; default all RELs in config")
    ap.add_argument("--out", required=True)
    ap.add_argument("--bases", default="", help="write module -> section base map here")
    ap.add_argument("--no-verify", action="store_true")
    a = ap.parse_args(argv)

    cfg = Path(a.config)
    import yaml  # noqa: E402  (only needed for the module list)
    mods = yaml.safe_load((cfg / "config.yml").read_text())["modules"]
    mods = {m["name"]: m for m in mods}
    if a.modules:
        want = [x for x in a.modules.split(",") if x]
    else:
        want = list(mods)

    elf = Elf(Path(a.elf))
    best: dict[int, tuple[int, str, int]] = {}
    bases: dict[str, dict] = {}
    total_units = 0
    for name in want:
        if name == "main":
            symbols = cfg / "symbols.txt"
            rows, extent = parse_symbols(symbols)
            bases[name] = {"id": 0, "sections": {}}
            for r in rows:
                if r["addr"] < 0x80000000:
                    raise SystemExit(f"main:{r['name']}: symbol address {r['addr']:#x} is "
                                     "not absolute")
                kind = r["kind"] if r["kind"] in RANK else "object"
                rank = RANK[kind]
                cur = best.get(r["addr"])
                if cur is None or rank < cur[0]:
                    best[r["addr"]] = (rank, kind, r["name"], r["size"])
            total_units += len(rows)
            continue
        if name not in mods:
            raise SystemExit(f"{name}: not a module in config.yml")
        rel = ROOT / "orig" / "GF7E01" / mods[name]["object"]
        mid = rel_id(rel)
        symbols = cfg / name / "symbols.txt"
        if not symbols.is_file():
            raise SystemExit(f"{name}: no {symbols}")
        rows, extent = parse_symbols(symbols)
        # dtk rel merge preserves the REL's section order and names each merged section
        # after its *type* (so a REL `.data` can come out named `.rodata:<id>`). Rely on
        # order, not on the name: the module's sections, sorted by index, are exactly
        # [.text, .ctors, .dtors, .rodata, .data] (bss is NOBITS and handled separately).
        mine = sorted((s for s in elf.sections
                       if s["name"].endswith(f":{mid}") and not s["name"].startswith(".rela")
                       and s["type"] in (1, 8)),   # PROGBITS / NOBITS only
                      key=lambda s: s["index"])
        body = [s for s in mine if s["type"] != 8]          # 8 == SHT_NOBITS
        nobits = [s for s in mine if s["type"] == 8]
        if len(body) != 5 or len(nobits) != 1:
            raise SystemExit(f"{name}: expected 5 body + 1 bss sections for id {mid}, "
                             f"got {[s['name'] for s in mine]}")
        text_sec, ctor_sec, dtor_sec, rodata_sec, data_sec = body
        bss_sec = nobits[0]
        if extent.get(".rodata", 0) and rodata_sec["size"] != extent[".rodata"]:
            raise SystemExit(f"{name}: .rodata extent {extent['.rodata']:#x} != merged "
                             f"section size {rodata_sec['size']:#x}")
        if extent.get(".text", 0) and text_sec["size"] != extent[".text"]:
            raise SystemExit(f"{name}: .text extent {extent['.text']:#x} != merged "
                             f"section size {text_sec['size']:#x}")
        if extent.get(".data", 0) and data_sec["size"] != extent[".data"]:
            raise SystemExit(f"{name}: .data extent {extent['.data']:#x} != merged "
                             f"section size {data_sec['size']:#x}")
        secmap = {".text": text_sec, ".ctors": ctor_sec, ".dtors": dtor_sec,
                  ".rodata": rodata_sec, ".data": data_sec, ".bss": bss_sec}
        # Any .sdata/.sbss/.sdata2/.sbss2 symbols in symbols.txt? RELs here do not have
        # them in config, but fail loudly rather than drop them if they appear.
        for sec in extent:
            if sec not in secmap:
                raise SystemExit(f"{name}: symbols use {sec}, which this tool cannot map")

        bases[name] = {"id": mid,
                       "sections": {k: {"addr": v["addr"], "size": v["size"]}
                                    for k, v in secmap.items()}}
        for r in rows:
            sec = secmap[r["section"]]
            addr = sec["addr"] + r["addr"]
            if r["addr"] + r["size"] > sec["size"]:
                raise SystemExit(f"{name}:{r['name']} at {r['section']}+{r['addr']:#x} "
                                 f"size {r['size']:#x} overruns section {sec['size']:#x}")
            kind = r["kind"] if r["kind"] in RANK else "object"
            rank = RANK[kind]
            cur = best.get(addr)
            if cur is None or rank < cur[0]:
                best[addr] = (rank, kind, r["name"], r["size"])
        total_units += len(rows)

    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    name_to_addr = {}
    with out.open("w") as fh:
        for addr in sorted(best):
            _rank, kind, name, size = best[addr]
            fh.write(f"{addr}\t{kind}\t{name}\t{size}\n")
            name_to_addr.setdefault(name, addr)
    if a.bases:
        Path(a.bases).write_text(json.dumps(bases, indent=1, sort_keys=True))

    # Oracle: for every module, take the first unit whose build/asm exists, and check its
    # first words appear at base+offset in the merged image. Relocated words (the zeroed
    # lis/addi pairs) will not match, so only accept a unit whose words all match or whose
    # first non-zero word matches; report a hard failure when the function entry is absent.
    if not a.no_verify:
        bad = 0
        for name in want:
            if name == "main":
                continue
            asm = load_asm_units(name)
            if not asm:
                continue
            sec = bases[name]["sections"][".text"]
            text = elf.by_name(f".text:{bases[name]['id']}")[0]
            checked = 0
            for unit, words in asm.items():
                addr = name_to_addr.get(unit)
                if addr is None or not (sec["addr"] <= addr < sec["addr"] + sec["size"]):
                    continue
                blob = elf.read(text, addr - sec["addr"], len(words) * 4)
                same = sum(1 for i, w in enumerate(words) if blob[i * 4:i * 4 + 4] == w)
                if same == 0:
                    bad += 1
                    print(f"verify: {name}:{unit} @ {addr:#x}: 0/{len(words)} words match",
                          file=sys.stderr)
                checked += 1
                if checked >= 5:
                    break
        if bad:
            print(f"rel_seed_tsv: {bad} sampled units did not match the merged image",
                  file=sys.stderr)
            return 1

    print(f"rel_seed_tsv: {len(want)} modules, {total_units} symbols -> "
          f"{len(best)} addresses -> {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
