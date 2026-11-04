#!/usr/bin/env python3
"""w_m2 wave helpers: compact asm dump + fast score with the wave's measured recipe.

    python3 tools/w_m2_lib.py dis fn_6_C4F8            # asm, instructions only
    python3 tools/w_m2_lib.py score m2:fn_6_C4F8 /var/tmp/w_m2/x.c --blame
"""
from __future__ import annotations

import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / "build" / "GF7E01" / "m2" / "asm"
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0"]
CC = "GC/1.3"


def dis(unit: str) -> str:
    p = ASM / f"{unit}.s"
    out = []
    for line in p.read_text().splitlines():
        if line.startswith("#") or line.startswith(".include") or line.startswith(".balign"):
            continue
        m = re.match(r"/\* [0-9A-F]{8} [0-9A-F]{8}  (?:[0-9A-F ]+)\*/\t(.*)", line)
        if m:
            out.append("  " + m.group(1))
            continue
        if line.startswith("/*"):
            continue
        out.append(line)
    return "\n".join(out)


def score(unit: str, src: str, blame: bool = False, extra: list[str] | None = None) -> dict:
    args = [sys.executable, "tools/score_unit.py", "--unit", unit, "--source", src,
            "--compiler", CC]
    for f in FLAGS + (extra or []):
        args.append("--flag=" + f)
    if blame:
        args.append("--blame")
    p = subprocess.run(args, cwd=ROOT, capture_output=True, text=True)
    return {"out": p.stdout, "err": p.stderr, "rc": p.returncode}


def build(unit: str, src: str, extra: list[str] | None = None) -> Path:
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415

    out = Path("/var/tmp/w_m2/obj") / (unit.rpartition(":")[2] + ".o")
    out.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(Path(src), out, CC, FLAGS + (extra or []))
    if not ok:
        print("COMPILE-FAIL\n" + log[-3000:])
        raise SystemExit(1)
    return out


def cmp(unit: str, src: str, extra: list[str] | None = None) -> None:
    sys.path.insert(0, str(ROOT / "tools"))
    import insn_diff as D  # noqa: PLC0415
    import match as M  # noqa: PLC0415

    module, _, stem = unit.rpartition(":")
    retail = M.unit_paths(module, stem)["retail"]
    obj = build(unit, src, extra)
    a = D.instructions(obj)
    b = D.instructions(retail)
    # longest common suffix, to align a shift caused by an extra/missing word
    n = min(len(a), len(b))
    suf = 0
    while suf < n and a[-1 - suf] == b[-1 - suf]:
        suf += 1
    lim = max(len(a), len(b)) - suf
    print(f"{len(a)} vs {len(b)} insns, common suffix {suf}, diverging head {lim}")
    for i in range(max(lim, 0)):
        x = a[i] if i < len(a) else "---"
        y = b[i] if i < len(b) else "---"
        mark = "  " if x == y else ">>"
        print(f"{mark}{i:4d} C {x:32s} | R {y}")


PRELUDE = """typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
"""


def probe(src: str, name: str = "probe") -> None:
    """Compile a snippet as a standalone TU and print its disassembly."""
    sys.path.insert(0, str(ROOT / "tools"))
    import match as M  # noqa: PLC0415

    p = Path("/var/tmp/w_m2/probe") / f"{name}.c"
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(PRELUDE + src)
    out = p.with_suffix(".o")
    ok, log = M.build(p, out, CC, FLAGS)
    if not ok:
        print("COMPILE-FAIL\n" + log[-2000:])
        raise SystemExit(1)
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", str(out)]).stdout
    print("\n".join(line for line in r.splitlines() if "\t" in line))


if __name__ == "__main__":
    cmd = sys.argv[1]
    if cmd == "dis":
        print(dis(sys.argv[2]))
    elif cmd == "score":
        r = score(sys.argv[2], sys.argv[3], "--blame" in sys.argv)
        sys.stdout.write(r["out"])
        if r["rc"] != 0 and not r["out"].strip():
            sys.stderr.write(r["err"][-2000:])
    elif cmd == "cmp":
        cmp(sys.argv[2], sys.argv[3])
    elif cmd == "probe":
        probe(Path(sys.argv[2]).read_text(), Path(sys.argv[2]).stem)
