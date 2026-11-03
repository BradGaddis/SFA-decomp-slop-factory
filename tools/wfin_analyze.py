#!/usr/bin/env python3
"""w_sdkfin: analyze every remaining SDK-carve unit against its whole-TU build.

For each unit this answers, in one compile per file:
  * does the whole-TU build reproduce retail's bytes for this function (and with which
    compiler/flags),
  * which symbols does the function's body relocate to, and what are their section
    offsets in the whole-TU object (the numbers a section-base shim needs),
  * what is the first differing instruction of the best single-function candidate.

    python3 tools/wfin_analyze.py --json /var/tmp/w_sdkfin/analyze.json --jobs 3
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import w_sdkcarve as W  # noqa: E402

OUT = Path("/var/tmp/w_sdkfin/tu")

OPTS = [
    ["-O4,p"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-DDEBUG"],
    ["-O4,p", "-DDEBUG", "-opt", "nopeephole"],
    ["-O3,p"],
    ["-O2,p"],
    ["-O4,p", "-schedule", "off"],
]


def nmsym(obj: Path) -> dict[str, tuple[int, int, str]]:
    out = M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only", str(obj)]).stdout
    res = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in "TtDdBbRr":
            res[p[3]] = (int(p[0], 16), int(p[1], 16), p[2])
    return res


def relocs(obj: Path) -> list[tuple[int, str, str, str]]:
    """(offset, type, symbol, addend) for .text."""
    rows = []
    for line in M.relocations(obj).get(".text", []):
        p = line.split()
        off, rtype = int(p[0], 16), p[1]
        rest = p[2:]
        sym, add = rest[0], (rest[1] if len(rest) > 1 else "0")
        rows.append((off, rtype, sym, add))
    return rows


def analyze(h: dict) -> dict:
    unit = h["unit"]
    stem = unit
    sdk = ROOT / h["file"]
    retail = M.unit_paths("main", stem)["retail"]
    rtext = M.section_bytes(retail).get(".text", b"")
    extra = ["-i", f"src/sdk/{sdk.parent.name}"]
    obj = OUT / f"{sdk.stem}.tu.o"
    tries = []
    for ver, opt in [(h.get("compiler") or "GC/1.2.5n", list(h.get("flags") or ["-O4,p"]))] \
            + [("GC/1.2.5n", o) for o in OPTS] + [("GC/1.3", ["-O4,p"])]:
        ok, log = M.build(sdk, obj, ver, extra + list(opt))
        if not ok:
            tries.append({"compiler": ver, "flags": opt, "error": log[-200:]})
            continue
        syms = nmsym(obj)
        if h["func"] not in syms:
            tries.append({"compiler": ver, "flags": opt, "error": "func missing"})
            continue
        start, size, _k = syms[h["func"]]
        data = M.section_bytes(obj).get(".text", b"")
        body = data[start:start + size]
        rs = [(o, t, s, a) for (o, t, s, a) in relocs(obj) if start <= o < start + size]
        if body != rtext:
            tries.append({"compiler": ver, "flags": opt, "len": [len(rtext), len(body)],
                          "refs": [s for (_o, _t, s, _a) in rs]})
            continue
        return {"unit": unit, "func": h["func"], "sdk_src": h["file"],
                "compiler": ver, "flags": list(opt), "bytes": len(rtext),
                "tu_exact": True,
                "refs": [{"off": o - start, "type": t, "sym": s, "add": a,
                          "value": syms.get(s, (None,))[0],
                          "size": syms.get(s, (None, None))[1],
                          "kind": syms.get(s, (None, None, ""))[2]} for (o, t, s, a) in rs],
                "syms": {k: list(v) for k, v in syms.items()}}
    return {"unit": unit, "func": h["func"], "sdk_src": h["file"],
            "tu_exact": False, "tries": tries[:4]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--census", default="/var/tmp/w_sdkfin/remainder.json")
    ap.add_argument("--json", default="/var/tmp/w_sdkfin/analyze.json")
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    OUT.mkdir(parents=True, exist_ok=True)
    rows = json.loads(Path(a.census).read_text())
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        res = list(pool.map(analyze, rows))
    Path(a.json).write_text(json.dumps(res, indent=1) + "\n")
    ok = [r for r in res if r.get("tu_exact")]
    print(f"{len(ok)}/{len(res)} whole-TU exact, {sum(r['bytes'] for r in ok)} B")
    for r in res:
        if not r.get("tu_exact"):
            print("NOTU", r["unit"], r.get("tries", [{}])[0].get("len") or
                  r.get("tries", [{}])[0].get("error"))
        else:
            secs = sorted({"synthetic" if s["sym"].startswith("...") else s["sym"]
                           for s in r["refs"] if s["type"].startswith("R_PPC_ADDR16")})
            print(f"TU   {r['unit']:14} {r['bytes']:5} {r['compiler']:10} "
                  f"{' '.join(r['flags']):24} {secs}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
