#!/usr/bin/env python3
"""w_repair2: turn a candidate's extra data sections into retail's (absent) ones.

A whole-TU carve or an over-eager source keeps data the retail unit does not own.
Retail's object for such a unit is often text-only, so every defined data symbol in
the candidate is either a name the split already provides (externalise it, and the
text relocations resolve through the linker) or a symbol nothing references and
nothing in the split names (strip it).

This derives the exact `data_extern.py --section ... --sym ...` argument list plus
the `w_repair_strip.py` symbol list from the two objects, and can emit the whole
post command for a manifest.

    python3 tools/w_repair2_data_clean.py --cand <obj> --retail <obj> [--split symbols.txt]
    python3 tools/w_repair2_data_clean.py --cand <obj> --retail <obj> --command build/GF7E01/src/X.o
"""
from __future__ import annotations

import argparse
import re
import shlex
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BIN = ROOT / "build" / "tools" / "binutils"
SYMBOLS = ROOT / "config" / "GF7E01" / "symbols.txt"


def readelf(args: list[str]) -> str:
    return subprocess.run([str(BIN / "powerpc-eabi-readelf"), *args],
                          capture_output=True, text=True).stdout


def sections(obj: Path) -> dict[str, dict]:
    out: dict[str, dict] = {}
    for line in readelf(["-SW", str(obj)]).splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+"
                     r"([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+(\S*)", line)
        if not m:
            continue
        i, name, typ, _addr, off, size, _es, flags = m.groups()
        out[name] = {"i": int(i), "type": typ, "off": int(off, 16),
                     "size": int(size, 16), "flags": flags}
    return out


def symbols(obj: Path) -> list[dict]:
    out = []
    for line in readelf(["-sW", str(obj)]).splitlines():
        p = line.split()
        if len(p) >= 8 and p[6].isdigit():
            out.append({"value": int(p[1], 16), "size": int(p[2], 16), "type": p[3],
                        "bind": p[4], "shndx": int(p[6]), "name": p[7]})
    return out


def reloc_names(obj: Path) -> set[str]:
    names = set()
    for line in readelf(["-rW", str(obj)]).splitlines():
        p = line.split()
        if len(p) >= 5 and len(p[0]) == 8:
            names.add(p[4].split("+")[0])
    return names


def split_names() -> set[str]:
    out = set()
    for line in SYMBOLS.read_text(errors="replace").splitlines():
        m = re.match(r"\s*([^\s=]+)\s*=", line)
        if m:
            out.add(m.group(1))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cand", required=True)
    ap.add_argument("--retail", required=True)
    ap.add_argument("--command", default="", help="object path to put in the emitted post")
    ap.add_argument("--strip-tool", action="store_true", default=True)
    a = ap.parse_args(argv)
    cand, retail = Path(a.cand), Path(a.retail)
    cs, rs = sections(cand), sections(retail)
    have = split_names()
    csyms = symbols(cand)
    by_sec: dict[str, list[dict]] = {}
    for s in csyms:
        if s["shndx"] in (0, 0xFFF1, 0xFFF2):
            continue
        name = next((n for n, d in cs.items() if d["i"] == s["shndx"]), None)
        if name:
            by_sec.setdefault(name, []).append(s)
    targets: dict[str, str] = {}
    extern: dict[str, str] = {}
    strip: list[str] = []
    for name, d in sorted(cs.items()):
        if not name.startswith(".") or name.startswith((".text", ".rela", ".rel.")):
            continue
        if "A" not in d["flags"]:
            continue
        r = rs.get(name)
        if r and r["size"] == d["size"]:
            continue                     # section matches; leave it alone
        if d["size"] == 0:
            continue
        syms = [s for s in sorted(by_sec.get(name, []), key=lambda s: s["value"])
                if s["type"] != "SECTION"]
        if not syms:
            continue
        # the section pseudo (`...data.0`) and every named symbol: externalise when the
        # split knows the name, otherwise strip (nothing references it, so it cannot be
        # an undefined reference the linker has to resolve).
        targets[name] = syms[0]["name"]
        for s in syms:
            if s["name"].startswith("..."):
                continue
            if s["name"] in have or s["name"] in reloc_names(cand):
                extern[s["name"]] = s["name"]
            else:
                strip.append(s["name"])
    if not targets:
        print("w_repair2_data_clean: no extra data section", file=sys.stderr)
        return 1
    obj = a.command or str(cand)
    q = shlex.quote
    parts = ["python3 tools/data_extern.py", q(obj)]
    for sec, tgt in sorted(targets.items()):
        parts += ["--section", q(f"{sec}={tgt}")]
    for src, dst in sorted(extern.items()):
        parts += ["--sym", q(f"{src}={dst}")]
    cmd = " ".join(parts)
    # data_extern keeps an unassigned symbol DEFINED but the section loses its bytes, which
    # leaves a DEFINED GLOBAL for a name the split does not have. Strip those after.
    if strip:
        cmd += f" && python3 tools/w_repair_strip.py {q(obj)} " + " ".join(q(x) for x in strip)
    # A zero-size leftover still fails `unit_sections.py` (it compares section names), and
    # retail's text-only object has no such section, so drop it outright.
    absent = [n for n in sorted(targets) if n not in rs]
    if absent:
        cmd += f" && python3 tools/w_repair2_drop_sections.py {q(obj)} " + " ".join(absent)
    print(cmd)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
