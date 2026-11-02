#!/usr/bin/env python3
"""Record why each SDK-carve candidate failed: the differing instruction, not a percentage.

A wave is only allowed to drop a unit with the exact differing instruction and the source
line it came from, because "text differs 420 vs 444" tells the next lane nothing while
`0x48 mulli vs slwi, from GXInit.c:__GXInitRevisionBits` names the fix. The rows go into
the project database (never a ledger file).

    python3 tools/w_sdkcarve_drops.py /var/tmp/w_sdkcarve/carve_all5.json
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import w_sdkcarve as W  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SCHEMA = """
create table if not exists sdkcarve_drop(
  unit text, module text, status text, retail_bytes int, cand_bytes int,
  offset text, retail_insn text, cand_insn text, sdk_src text, asm_line text, ts real);
"""


def insns(code: bytes) -> list[str]:
    try:
        from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
    except Exception:  # noqa: BLE001
        return [code[i:i + 4].hex() for i in range(0, len(code) - 3, 4)]
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.skipdata = True
    return [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(code, 0)]


def asm_at(module: str, unit: str, off: int) -> str:
    p = M.unit_paths(module, unit)["asm"]
    if not p.is_file():
        return ""
    for line in p.read_text().splitlines():
        m = re.match(r"# \.text:0x([0-9A-Fa-f]+)", line)
        if m and int(m.group(1), 16) == off:
            return line.strip()
    return ""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("carve", nargs="+")
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    rows = []
    for p in a.carve:
        rows += json.loads(Path(p).read_text())
    conn = sqlite3.connect(DB)
    conn.execute(SCHEMA)
    import time
    n = 0
    for r in rows:
        if r.get("reloc_equal") and not r.get("error"):
            continue
        unit, module = r["unit"], r.get("module", "main")
        stem = unit.split(":")[-1]
        src = Path(r.get("src") or "")
        status = r.get("error") or "ok"
        retail = M.section_bytes(M.unit_paths(module, stem)["retail"]).get(".text", b"")
        cb = b""
        off = rt = ci = ""
        if r.get("sdk_src"):
            sdkfile = ROOT / r["sdk_src"]
            # the file on disk is whichever header variant was written last, which is not
            # necessarily the one that was measured; regenerate variant 0 from the SDK file.
            funcname = r.get("func") or stem
            if funcname in W.defs_in(sdkfile) or True:
                body = W.extract(sdkfile, funcname)
                if body and funcname != stem:
                    body = body.replace(funcname, stem)
                if body:
                    externs: dict[str, str] = {}
                    blocks = W.aggregate_blocks(sdkfile)
                    for _ in range(5):
                        W.autodeclare(body, sdkfile, externs, blocks)
                    text = "\n".join(W.includes(sdkfile)) + "\n\n" + \
                        "\n".join(externs[k] for k in sorted(externs)) + "\n\n" + body + "\n"
                    src = ROOT / "build" / "scratch" / "drops" / f"{module}__{stem}_probe.c"
                    src.parent.mkdir(parents=True, exist_ok=True)
                    src.write_text(text)
        if src.is_file():
            obj = src.with_suffix(".drop.o")
            cc = r.get("compiler") or "GC/1.2.5n"
            fl = list(r.get("flags") or ["-O4,p", "-DDEBUG"])
            ok, _log = M.build(src, obj, cc, fl + ["-i", f"src/sdk/{r['sdk_src'].split('/')[2]}"])
            if ok:
                cb = M.section_bytes(obj).get(".text", b"")
                ti, ci_list = insns(retail), insns(cb)
                for i in range(min(len(ti), len(ci_list))):
                    if ti[i] != ci_list[i]:
                        off = f"0x{i * 4:03X}"
                        rt, ci = ti[i], ci_list[i]
                        break
        conn.execute("insert into sdkcarve_drop values (?,?,?,?,?,?,?,?,?,?,?)",
                     (unit, module, status[:80], len(retail), len(cb), off, rt, ci,
                      r.get("sdk_src", ""),
                      asm_at(module, stem, int(off, 16)) if off else "", time.time()))
        n += 1
        print(f"{unit:28} {status[:22]:22} {len(retail):5}->{len(cb):5} {off:6} "
              f"{rt[:28]:28} | {ci[:28]:28} {r.get('sdk_src','')}")
    conn.commit()
    print(f"{n} drop rows -> sdkcarve_drop in {DB}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
