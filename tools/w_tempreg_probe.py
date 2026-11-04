#!/usr/bin/env python3
"""Fast probe harness for the allocator-temp-reg wall.

Compiles one small C snippet with mwcceppc under wibo and prints the disassembly of the
requested symbol. A probe is ~1 s; a full unit is minutes, so every hypothesis about the
register allocator is settled here first.

    python3 tools/w_tempreg_probe.py --src /var/tmp/w_tempreg/p1.c --compiler GC/1.3
    python3 tools/w_tempreg_probe.py --src p1.c --dump obj      # keep the object
    python3 tools/w_tempreg_probe.py --sweep cases.json         # [{name,src,compiler,flags}]

Every variant is compiled into its own temp dir with a private TMPDIR (wibo's temp-name
collision corrupts concurrent builds otherwise).
"""
from __future__ import annotations

import argparse
import json
import os
import shutil
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

try:
    from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
except Exception:  # pragma: no cover
    Cs = None


def disasm(obj: Path, sym: str = "") -> list[str]:
    code = M.section_bytes(obj).get(".text", b"")
    if Cs is None:
        out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)]).stdout
        return [l.split("\t", 2)[-1].strip() for l in out.splitlines() if ":\t" in l]
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.detail = False
    md.skipdata = True
    rows = []
    for i in md.disasm(code, 0):
        tgt = ""
        if i.mnemonic.startswith("b") and i.op_str.startswith("0x"):
            tgt = ""
        rows.append(f"{i.address:04X}  {i.mnemonic} {i.op_str}".rstrip())
    return rows


def build(src_text: str, compiler: str = "GC/1.3", flags: list[str] | None = None,
          name: str = "probe") -> tuple[Path | None, str]:
    d = Path(tempfile.mkdtemp(prefix="wtrp-", dir=os.environ.get("MWCC_TMP") or None))
    c = d / f"{name}.c"
    c.write_text(src_text)
    obj = d / f"{name}.o"
    ok, log = M.build(c, obj, compiler, list(flags or []))
    if not ok:
        return None, log[-2000:]
    return obj, ""


def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--src")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", nargs="*", default=["-O4,p"])
    ap.add_argument("--sweep", default="")
    ap.add_argument("--dump", default="")
    ap.add_argument("--name", default="probe")
    a = ap.parse_args(argv)
    if a.sweep:
        cases = json.loads(Path(a.sweep).read_text())
        for case in cases:
            obj, log = build(case["src"], case.get("compiler", a.compiler),
                             case.get("flags", a.flags), case.get("name", "probe"))
            print(f"### {case.get('name', '?')}")
            if obj is None:
                print("  COMPILE FAIL: " + log.replace("\n", "\n  "))
                continue
            for row in disasm(obj):
                print("  " + row)
        return 0
    if not a.src:
        ap.error("need --src or --sweep")
    obj, log = build(Path(a.src).read_text(), a.compiler, a.flags, a.name)
    if obj is None:
        print(log, file=sys.stderr)
        return 1
    if a.dump == "obj":
        print(obj)
        return 0
    for row in disasm(obj):
        print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
