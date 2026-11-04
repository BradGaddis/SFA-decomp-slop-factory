#!/usr/bin/env python3
"""w_blob2_ab.py - A/B one unit against a folder of body variants.

Compiling is cheap (~0.4 s) and host reconstruction is mostly a search over
source shapes (loop form, condition form, which value is a local, declaration
order).  This compiles every variant of one unit, prints its score and, on
request, the aligned diff or a window of the candidate stream next to retail.

    python3 tools/w_blob2_ab.py fn_8_89BC /var/tmp/w_blob2/ab --jobs 3
    python3 tools/w_blob2_ab.py fn_8_89BC /var/tmp/w_blob2/ab --diff v3 --win 10:40
"""
from __future__ import annotations

import argparse
import difflib
import os
import re
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

TMP = Path("/var/tmp/w_blob2/tmp")
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "off"]
PRELUDE = Path("/var/tmp/w_blob2/prelude.c")
os.environ.setdefault("MWCC_TMP", str(TMP))


def stream(path: Path):
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(path)])
    out = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            try:
                bytes.fromhex(p[1].replace(" ", ""))
            except ValueError:
                continue
            out.append(re.sub(r"<[^>]*>", "", p[2].strip()).strip())
        elif len(p) >= 2 and p[0].strip().endswith(":") and "R_PPC" in p[-1]:
            if out:
                out[-1] += "   [" + p[-1].strip() + "]"
    return out


def one(job):
    unit, body, retail = job
    d = Path(tempfile.mkdtemp(prefix="ab-", dir=TMP))
    src = d / f"{unit}.cp"
    src.write_text(PRELUDE.read_text() + "\n" + body.read_text())
    obj = d / "c.o"
    ok, log, _ = M.build_like_install(src, obj, "GC/1.3", FLAGS, retail)
    if not ok:
        return {"v": body.stem, "err": log.strip().splitlines()[-1][:100]}
    sc = M.score("m4", unit, obj)
    a, b = stream(obj), stream(retail)
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    gs = [(t, i1, i2, j1, j2) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal"]
    return {"v": body.stem, "pct": sc["pct"], "reloc": bool(sc.get("reloc_equal")),
            "words": len(a), "rwords": len(b), "gs": gs, "ca": a, "cr": b}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("dir")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--diff", default=None)
    ap.add_argument("--win", default=None)
    ap.add_argument("--keep", default=None)
    a = ap.parse_args()
    retail = M.unit_paths("m4", a.unit)["retail"]
    bodies = sorted(Path(a.dir).glob("*.c"))
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(one, [(a.unit, b, retail) for b in bodies]))
    res.sort(key=lambda r: -r.get("pct", -1))
    for r in res:
        if "err" in r:
            print(f"  {r['v']:16s} FAIL {r['err']}")
            continue
        print(f"  {r['v']:16s} {r['pct']:6.2f}% reloc={int(r['reloc'])} "
              f"edit={len(r['gs']):3d} words={r['words']}/{r['rwords']}")
    show = a.diff or (res[0]["v"] if res and "pct" in res[0] else None)
    for r in res:
        if r.get("v") != show or "err" in r:
            continue
        print(f"\n=== {r['v']}")
        if a.win:
            lo, hi = (int(x) for x in a.win.split(":"))
            ca, cr = r["ca"], r["cr"]
            for i in range(lo, min(hi, max(len(ca), len(cr)))):
                x = ca[i] if i < len(ca) else ""
                y = cr[i] if i < len(cr) else ""
                mark = "" if x == y else "  <<"
                print(f"  {i:4d} {x:34s} | {y:34s}{mark}")
        for tag, i1, i2, j1, j2 in r["gs"]:
            print(f"  {tag}: cand[{i1}:{i2}] retail[{j1}:{j2}]")
            for x in r["ca"][i1:i2]:
                print(f"     - {x}")
            for y in r["cr"][j1:j2]:
                print(f"     + {y}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
