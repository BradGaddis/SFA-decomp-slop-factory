#!/usr/bin/env python3
"""w_repair: derive a per-symbol `data_extern.py` argument list from the retail object.

A whole-TU carve (GXInit, __GXInitGX) keeps the data the shipped build placed in
another unit (`tu_gxinit` for GX, an auto_* data unit for everything else). The
registration that tried to fix that named the *sections* only:

    data_extern.py --section .bss=__wf_unused_bss --section .data=__wf_unused_data ...

`data_extern.py` only redirects a symbol when it is named or carries mwcc's
`...sec.0` pseudo name, so every real symbol stayed DEFINED, and the link died with
`undefined: resetFuncRegistered$145_803868B4` / `@267_8038AA4C` - the text kept
pointing at names the dropped sections no longer owned.

The retail object is the authority for the mapping: the bytes already agree, so the
k-th `.text` relocation is the same reference. Every candidate symbol that is
defined in a data section and appears in a text slot is renamed to the retail
symbol at that slot. Symbols left over are unreferenced and can be stripped.

    python3 tools/w_repair_data_map.py --cand <obj> --retail <obj> [--json]
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BIN = ROOT / "build" / "tools" / "binutils"


def relocs(obj: Path) -> list[tuple[str, str]]:
    out = subprocess.run([str(BIN / "powerpc-eabi-readelf"), "-rW", str(obj)],
                         capture_output=True, text=True).stdout
    cur, rows = "", []
    for line in out.splitlines():
        if line.startswith("Relocation section"):
            cur = line.split("'")[1]
            cur = cur[6:] if cur.startswith(".rela") else cur[4:]
            continue
        if cur != "text":
            continue
        parts = line.split()
        if len(parts) >= 5 and len(parts[0]) == 8:
            rows.append((parts[0].lower(), parts[4].split("+")[0]))
    return rows


def symbols(obj: Path) -> list[dict]:
    out = subprocess.run([str(BIN / "powerpc-eabi-readelf"), "-sW", str(obj)],
                         capture_output=True, text=True).stdout
    secs = {}
    hdr = subprocess.run([str(BIN / "powerpc-eabi-readelf"), "-SW", str(obj)],
                         capture_output=True, text=True).stdout
    import re
    for line in hdr.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)\s+(\S+)", line)
        if m:
            secs[m.group(1)] = m.group(2)
    rows = []
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 8 and p[6].isdigit():
            rows.append({"value": int(p[1], 16), "size": int(p[2], 16), "type": p[3],
                         "bind": p[4], "shndx": int(p[6]), "name": p[7]})
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cand", required=True)
    ap.add_argument("--retail", required=True)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    cand, retail = Path(a.cand), Path(a.retail)
    csyms = {s["name"]: s for s in symbols(cand)}
    a_rows, b_rows = relocs(cand), relocs(retail)
    if len(a_rows) != len(b_rows):
        print(f"w_repair_data_map: reloc count {len(a_rows)} vs retail {len(b_rows)}: "
              f"the object does not match yet", file=sys.stderr)
        return 1
    # section name per shndx
    hdr = subprocess.run([str(BIN / "powerpc-eabi-readelf"), "-SW", str(cand)],
                         capture_output=True, text=True).stdout
    import re
    secname = {}
    for line in hdr.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)\s+(\S+)", line)
        if m:
            secname[int(m.group(1))] = m.group(2)
    pairs: dict[str, str] = {}
    for (offa, sa), (offb, sb) in zip(a_rows, b_rows):
        if (int(offa, 16) & ~3) != (int(offb, 16) & ~3) or sa == sb:
            continue
        s = csyms.get(sa)
        if not s:
            continue
        sec = secname.get(s["shndx"], "")
        if sec.startswith(".text"):
            continue                      # a function kept by the carve
        if sb.startswith("@") and sa.startswith("..."):
            pass
        pairs[sa] = sb
    # section targets: the retail name at the section's base (the ...sec.0 pseudo)
    targets: dict[str, str] = {}
    for name, s in csyms.items():
        if not name.startswith("..."):
            continue
        sec = "." + name[3:].rsplit(".", 1)[0]
        if name in pairs:
            targets[sec] = pairs[name]
    # any section with no pseudo gets the retail name of its first mapped symbol
    for name, s in sorted(csyms.items(), key=lambda kv: (kv[1]["shndx"], kv[1]["value"])):
        sec = secname.get(s["shndx"], "")
        if sec in targets or not sec.startswith(".") or sec.startswith(".text"):
            continue
        if name in pairs:
            targets[sec] = pairs[name]
    args = []
    for sec, tgt in sorted(targets.items()):
        args += ["--section", f"{sec}={tgt}"]
    for sa, sb in sorted(pairs.items()):
        args += ["--sym", f"{sa}={sb}"]
    result = {"sections": targets, "symbols": pairs}
    if a.json:
        print(json.dumps(result, indent=1))
    else:
        print(" ".join(f"'{x}'" if " " in x else x for x in args))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
