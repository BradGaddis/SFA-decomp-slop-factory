#!/usr/bin/env python3
"""Classify every unit by the discriminators this project has had to learn the hard way.

Waves keep rediscovering the same facts about a unit — whether it owns an exception table,
whether it addresses through small data or absolutely, whether its `psq` instructions are just
a float callee-save, whether it belongs to a multi-member translation unit, and which compiler
the build actually registers for it. Each of those cost somebody an afternoon at least once.

This walks the retail objects and the dtk listings once and writes one row per unit so a wave
can query instead of guess:

  extab        retail object owns extab/extabindex -> -Cpp_exceptions on is mandatory
  memmodel     'sda21' | 'absolute' | 'mixed' from the relocation kinds
  psq          'none' | 'fpr-save' (qr0 only: ordinary C) | 'scaled' (qrN: data movement)
  asm_only     mnemonics no C compiler in this tree emits (mtspr/mfspr/mfmsr/mtmsr/mftb/rfi/
               dcbi/mfcr) plus scaled psq arithmetic (ps_add/ps_sub/ps_sum0/ps_merge*/
               ps_sel/ps_neg/ps_mulS0)
  tu           multi-member translation unit from tu_cluster, with the open member count
  compiler     the registered compiler, or the build default GC/2.6
  flags        the registered flags, or ["-O4,p"]
  verdict      ordinary-c | psq-fpr-save | asm-only | needs-tu | blocked-extab | unknown

Usage:
    python3 tools/unit_classify.py            # rebuild scratch/data/unit_class.db
    python3 tools/unit_classify.py --query fn_801A1B3C
    python3 tools/unit_classify.py --summary
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import struct
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build" / "GF7E01"
PROJ = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "scratch" / "data" / "unit_class.db"

# Mnemonics no compiler in this tree emits, measured by compiling the obvious C forms.
ASM_ONLY = re.compile(
    r"\b(mtspr|mfspr|mfmsr|mtmsr|mftb|mftbu|rfi|dcbi|mfcr|mtmsrr|mtsrr|mttbl|mttbu|"
    r"ps_add|ps_sub|ps_sum0|ps_sum1|ps_merge00|ps_merge01|ps_merge10|ps_merge11|"
    r"ps_sel|ps_neg|ps_muls0|ps_muls1|ps_madds0|ps_madds1)\b")
PSQ = re.compile(r"\b(psq_l|psq_st|psq_lu|psq_stu)\b[^\n]*?,\s*qr(\d)")
SDA = re.compile(r"R_PPC_EMB_SDA21")
ABSOLUTE = re.compile(r"R_PPC_ADDR16_(HA|LO)|R_PPC_REL24")


def elf_sections(data: bytes) -> list[dict]:
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    out = []
    for i in range(shnum):
        base = shoff + i * shentsize
        name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from(
            ">IIIIIIIIII", data, base)
        out.append({"name_off": name, "type": typ, "off": off, "size": size})
    strtab = out[shstrndx]
    for sh in out:
        o = strtab["off"] + sh["name_off"]
        sh["name"] = data[o:data.index(b"\x00", o)].decode("latin-1")
    return out


def reloc_kinds(path: Path) -> Counter:
    kinds: Counter = Counter()
    try:
        data = path.read_bytes()
    except OSError:
        return kinds
    for sh in elf_sections(data):
        if "rela" not in sh["name"] and not sh["name"].startswith(".rel"):
            continue
        # The relocation type is the low byte of r_info in both REL and RELA.
        entsize = 12 if "rela" in sh["name"] else 8
        for k in range(sh["size"] // entsize):
            base = sh["off"] + k * entsize
            info, = struct.unpack_from(">I", data, base + 4)
            kinds[f"type_{info & 0xFF}"] += 1
    return kinds


def asm_profile(path: Path) -> tuple[Counter, Counter]:
    """(asm-only mnemonic counts, psq qr indices) from a dtk listing."""
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return Counter(), Counter()
    return Counter(ASM_ONLY.findall(text)), Counter(PSQ.findall(text))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--query", default="")
    ap.add_argument("--summary", action="store_true")
    args = ap.parse_args(argv)

    if args.query or args.summary:
        db = sqlite3.connect(f"file:{OUT}?mode=ro", uri=True)
        if args.query:
            cols = [r[1] for r in db.execute("pragma table_info(unit_class)")]
            row = db.execute("select * from unit_class where name=?", (args.query,)).fetchone()
            if row is None:
                print(f"{args.query}: not classified")
                return 1
            print(json.dumps(dict(zip(cols, row)), indent=1))
        else:
            for verdict, n, b in db.execute(
                    "select verdict, count(*), sum(text_size) from unit_class "
                    "where status!='matched' group by verdict order by 3 desc"):
                print(f"  {verdict:16s} {n:5d} units {b:10,d} B")
        return 0

    con = sqlite3.connect(f"file:{PROJ}?mode=ro", uri=True)
    units = list(con.execute(
        "select module, name, text_size, status from unit"))
    mw = json.loads((ROOT / "config" / "GF7E01" / "unit_mw.json").read_text())
    fl = json.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text())

    # Multi-member translation units: dtk's own clustering, with the still-open member count.
    tu_count: dict[tuple[str, str], int] = {}
    try:
        for units_json, in con.execute("select units from tu_cluster"):
            members = json.loads(units_json)
            if len(members) < 2:
                continue
            for m in members:
                mod, _, nm = m.rpartition(":")
                tu_count[(mod or "main", nm)] = len(members)
    except sqlite3.Error:
        pass

    OUT.parent.mkdir(parents=True, exist_ok=True)
    db = sqlite3.connect(OUT)
    db.execute("drop table if exists unit_class")
    db.execute("""create table unit_class(
        module text, name text, text_size int, status text,
        extab int, memmodel text, sda21 int, absolute int,
        psq text, qr text, asm_only text, asm_only_n int,
        tu_members int, compiler text, flags text, verdict text,
        primary key(module, name))""")

    for module, name, size, status in units:
        obj = BUILD / ("obj" if module == "main" else f"{module}/obj") / f"{name}.o"
        asm = BUILD / ("asm" if module == "main" else f"{module}/asm") / f"{name}.s"
        kinds = reloc_kinds(obj)
        sda21 = kinds.get("type_109", 0)          # R_PPC_EMB_SDA21 = 109
        absolute = sum(v for k, v in kinds.items() if k in
                       ("type_6", "type_4", "type_10"))  # ADDR16_HA/LO, REL24
        extab = 0
        if obj.is_file():
            try:
                extab = int(any(s["name"] in ("extab", "extabindex") and s["size"]
                                for s in elf_sections(obj.read_bytes())))
            except Exception:
                extab = 0
        asm_only, qrs = asm_profile(asm)
        scaled = [q for (mn, q) in qrs if q != "0"]
        if not qrs:
            psq = "none"
            qr = ""
        elif scaled:
            psq = "scaled"
            qr = ",".join(sorted({q for _m, q in qrs}))
        else:
            psq = "fpr-save"
            qr = "0"
        if sda21 and absolute:
            memmodel = "mixed"
        elif sda21:
            memmodel = "sda21"
        elif absolute:
            memmodel = "absolute"
        else:
            memmodel = "none"
        members = tu_count.get((module, name), 1)
        comp = mw.get(f"{module}:{name}") or mw.get(name) or "GC/2.6"
        flags = fl.get(f"{module}:{name}") or fl.get(name) or ["-O4,p"]

        if asm_only or psq == "scaled":
            verdict = "asm-only"
        elif members > 1:
            verdict = "needs-tu"
        elif psq == "fpr-save":
            verdict = "psq-fpr-save"
        elif memmodel in ("sda21", "absolute"):
            verdict = "ordinary-c"
        else:
            verdict = "unknown"

        db.execute("insert or replace into unit_class values(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                   (module, name, size, status, extab, memmodel, sda21, absolute, psq, qr,
                    ",".join(sorted(asm_only)) if asm_only else "",
                    sum(asm_only.values()), members, comp, json.dumps(flags), verdict))
    db.commit()

    print(f"classified {len(units)} units -> {OUT}")
    for verdict, n, b in db.execute(
            "select verdict, count(*), sum(text_size) from unit_class "
            "where status!='matched' group by verdict order by 3 desc"):
        print(f"  {verdict:16s} {n:5d} units {b:10,d} B")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
