#!/usr/bin/env python3
"""Compile one candidate source against many (compiler, flagset) recipes, text-first.

`twin_harvest`/`clone_convert` sweep recipes through `handlers.lanes.prepare_candidate`,
which runs the post chain and writes a row into `unit` for every attempt. A wave that is
*authoring* a body instead of transplanting one needs the cheaper question first: is the
`.text` stream right, and if not, at which word does it leave? `match.score` needs readelf
on both objects and a database round trip; a raw word diff of `.text` answers in
microseconds and carries the only signal that matters before the body is byte-exact.

Two stages keep the matrix affordable:

    --stage compilers   every compiler at one flagset (default -O4,p)
    --stage flags       every flagset at the compilers that scored best

The tool never writes to the project database and never touches src/: it is a measuring
instrument for hand-authored bodies.

    python3 tools/lever_sweep.py --unit m4:fn_8_4711C --src /var/tmp/w_leverage/src/x.c
    python3 tools/lever_sweep.py --unit m4:fn_8_4711C --src x.c --stage flags --compilers GC/1.3
"""
from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OUT = Path("/var/tmp/w_leverage/obj")

FLAGSETS: dict[str, list[str]] = {
    "O4p": ["-O4,p"],
    "O4s": ["-O4,s"],
    "O3p": ["-O3,p"],
    "O3s": ["-O3,s"],
    "O2p": ["-O2,p"],
    "O1p": ["-O1,p"],
    "O4p_lmw": ["-O4,p", "-use_lmw_stmw", "off"],
    "O4p_noprop": ["-O4,p", "-opt", "nopropagation"],
    "O4p_nocse": ["-O4,p", "-opt", "nocse"],
    "O4p_nopeep": ["-O4,p", "-opt", "nopeephole"],
    "O4p_nofpc": ["-O4,p", "-fp_contract", "off"],
    "O4p_nosched": ["-O4,p", "-schedule", "off"],
    "O4p_noinline": ["-O4,p", "-inline", "noauto"],
    "O4s_lmw": ["-O4,s", "-use_lmw_stmw", "off"],
    "O4p_noinl_nosched": ["-O4,p", "-inline", "noauto", "-schedule", "off"],
    # An extern global that no source defines still gets small-data addressing from
    # mwcc's default -sdata 8, while retail's REL .bss globals are addressed with
    # lis/@ha. Measured on m4:fn_8_42A3C: 92 -> 108 instructions of the 111-word body.
    "sd0": ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    "sd0_off": ["-O4,p", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "off"],
    "sd0_O4s": ["-O4,s", "-sdata", "0", "-sdata2", "0"],
    "sd0_O4s_off": ["-O4,s", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "off"],
}


def compilers() -> list[str]:
    return [f"GC/{p.name}" for p in sorted(M.COMPILERS.glob("GC/*"))
            if (p / "mwcceppc.exe").is_file()]


def readelf_text(obj: Path) -> bytes | None:
    out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout
    for line in out.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+\.text\s+\S+\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+"
                     r"([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+(\S*)", line)
        if not m:
            continue
        off, size = int(m.group(2), 16), int(m.group(3), 16)
        return obj.read_bytes()[off:off + size]
    return None


def one(unit: str, src: Path, comp: str, tag: str, flags: list[str],
        retail_text: bytes) -> dict:
    obj = OUT / f"{unit.replace(':', '__')}.{comp.replace('/', '_')}.{tag}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(src, obj, comp, flags)
    if not ok:
        return {"compiler": comp, "tag": tag, "flags": flags, "built": False,
                "log": log[-300:]}
    cand = readelf_text(obj)
    if cand is None:
        return {"compiler": comp, "tag": tag, "flags": flags, "built": False,
                "log": "no .text"}
    tw = [retail_text[i:i + 4] for i in range(0, len(retail_text), 4)]
    cw = [cand[i:i + 4] for i in range(0, len(cand), 4)]
    same = sum(1 for a, b in zip(tw, cw) if a == b)
    first = next((i for i, (a, b) in enumerate(zip(tw, cw)) if a != b), min(len(tw), len(cw)))
    return {"compiler": comp, "tag": tag, "flags": flags, "built": True,
            "exact": retail_text == cand, "words": len(tw), "same": same,
            "size": len(cand), "first_diff": first, "obj": str(obj)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="module:unit")
    ap.add_argument("--src", required=True)
    ap.add_argument("--stage", default="compilers", choices=("compilers", "flags"))
    ap.add_argument("--compilers", default="")
    ap.add_argument("--flagsets", default="O4p")
    ap.add_argument("--top", type=int, default=3)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--show", type=int, default=0, help="print this many words at first diff")
    a = ap.parse_args(argv)

    module, _, unit = a.unit.partition(":")
    retail = Path(M.unit_paths(module, unit)["retail"])
    retail_text = readelf_text(retail)
    if retail_text is None:
        print(f"no retail .text for {a.unit}", file=sys.stderr)
        return 2
    src = Path(a.src)
    comps = [c.strip() for c in a.compilers.split(",") if c.strip()] or compilers()
    tags = [t.strip() for t in a.flagsets.split(",") if t.strip()]
    jobs = []
    for comp in comps:
        for tag in tags:
            jobs.append((comp, tag, FLAGSETS[tag]))
    os.environ.setdefault("MWCC_TMP", str(OUT / "tmp"))
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        res = list(ex.map(lambda j: one(a.unit, src, j[0], j[1], j[2], retail_text), jobs))
    ok = [r for r in res if r.get("built")]
    ok.sort(key=lambda r: (-(1 if r.get("exact") else 0), -r["same"], r["size"] != len(retail_text)))
    for r in ok[:max(1, a.top) * 2]:
        flag = "EXACT" if r.get("exact") else "     "
        print(f"{flag} {r['compiler']:>10s} {r['tag']:<18s} words {r['same']}/{r['words']}"
              f" size {r['size']}/{len(retail_text)} first_diff 0x{r['first_diff']*4:03X}")
    miss = [r for r in res if not r.get("built")]
    for r in miss[:3]:
        print(f"  BUILD-FAIL {r['compiler']} {r['tag']}: {r['log'].splitlines()[-1][:120]}")
    best = ok[0] if ok else None
    if best and a.show:
        cand = readelf_text(Path(best["obj"])) or b""
        print(f"--- retail vs {best['compiler']}/{best['tag']} at 0x{best['first_diff']*4:03X}")
        for i in range(max(0, best["first_diff"] - 2), min(best["first_diff"] + a.show, len(cand) // 4)):
            t = retail_text[i * 4:i * 4 + 4]
            c = cand[i * 4:i * 4 + 4]
            mark = " " if t == c else "*"
            print(f" {mark} {i*4:04X}  {t.hex():>8s} {c.hex():>8s}")
    if best:
        print(f"best {best['compiler']}/{best['tag']} -> {best['obj']}")
    return 0 if best and best.get("exact") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
