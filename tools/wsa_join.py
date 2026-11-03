#!/usr/bin/env python3
"""w_sdkall: measure whether a unit is a *join* job rather than a carve job.

A carve compiles one function in a translation unit of its own.  A join compiles the
function inside its real translation unit, which is the only context in which mwcc's
register allocator and scheduler saw it when the function's bytes were emitted.  The two
are different pieces of work: a carve is a source the installer can take today, a join
needs the split's unit boundary changed (several retail units merged into one), so it is
a decision for whoever owns the split, not for a wave.

The measurement is the cheap half of a join: keep every `static` definition (the inlining
context) and drop the non-static siblings, which is exactly the context a join would add
back function by function.  If the target's bytes are exact in that reduced TU, then
adding the siblings back is what closes it, and the whole file is the join candidate.

    python3 tools/wsa_join.py --probe /var/tmp/w_sdkall/probe6.json \
        --census /var/tmp/w_sdkall/resid.json --json /var/tmp/w_sdkall/join.json
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import w_sdkcarve as W  # noqa: E402

OUT = Path(os.environ.get("WSA_OUT", "/var/tmp/w_sdkall/join"))


def defs_with_spans(text: str):
    """(start, end, name, is_static) for every top-level function definition."""
    out = []
    for m in re.finditer(r"(?m)^([A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;{]*\)\s*\{)",
                         text):
        name = m.group(2)
        i = text.index("{", m.end() - 1)
        depth, j = 0, i
        while j < len(text):
            c = text[j]
            if c in "\"'":
                q, k = c, j + 1
                while k < len(text):
                    if text[k] == "\\":
                        k += 2
                        continue
                    if text[k] == q:
                        break
                    k += 1
                j = k + 1
                continue
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        out.append((m.start(), j + 1, name,
                    text[m.start():m.end()].lstrip().startswith("static")))
    return out


def reduce_tu(sdk: Path, keep: str) -> str:
    text = sdk.read_text()
    for a, b, name, _static in reversed(defs_with_spans(text)):
        if name != keep:
            text = text[:a] + "#if 0\n" + text[a:b] + "\n#endif" + text[b:]
    return text


def one(row: dict, census: dict) -> dict:
    unit = row["unit"]
    module, _, stem = unit.rpartition(":")
    h = census.get(unit, {})
    sdk = ROOT / (h.get("file") or row.get("sdk_src") or "")
    fn = h.get("func") or stem
    if not sdk.is_file():
        return {"unit": unit, "error": "no sdk file"}
    retail = M.unit_paths(module, stem)["retail"]
    rtext = M.section_bytes(retail).get(".text", b"")
    if not rtext:
        return {"unit": unit, "error": "no retail text"}
    OUT.mkdir(parents=True, exist_ok=True)
    src = OUT / f"{stem}.red.c"
    src.write_text(reduce_tu(sdk, fn))
    obj = OUT / f"{stem}.red.o"
    best = None
    for fl in (["-O4,p"], ["-O4,p", "-opt", "nopeephole"]):
        ok, log = M.build(src, obj, "GC/1.2.5n",
                          ["-i", f"src/sdk/{sdk.parent.name}"] + fl)
        if not ok:
            return {"unit": unit, "error": "build failed", "log": log[-200:]}
        data = M.section_bytes(obj).get(".text", b"")
        rng = None
        for line in M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only",
                           str(obj)]).stdout.splitlines():
            p = line.split()
            if len(p) == 4 and p[3] == fn:
                rng = (int(p[0], 16), int(p[1], 16))
        if rng is None:
            return {"unit": unit, "error": "function missing in reduced TU"}
        body = data[rng[0]:rng[0] + rng[1]]
        if body == rtext:
            return {"unit": unit, "join": True, "bytes": len(rtext),
                    "sdk_src": str(sdk.relative_to(ROOT))}
        if best is None:
            best = len(body)
    return {"unit": unit, "join": False, "bytes": len(rtext), "len": [len(rtext), best],
            "sdk_src": str(sdk.relative_to(ROOT))}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--probe", required=True)
    ap.add_argument("--census", required=True)
    ap.add_argument("--json", default="")
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args(argv)
    rows = [r for r in json.loads(Path(a.probe).read_text()) if not r.get("text_exact")]
    census = {"main:" + h["unit"]: h for h in json.loads(Path(a.census).read_text())}
    from concurrent.futures import ThreadPoolExecutor
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        res = list(pool.map(lambda r: one(r, census), rows))
    joined = [r for r in res if r.get("join")]
    by_file = defaultdict(lambda: [0, 0])
    for r in joined:
        by_file[r["sdk_src"]][0] += 1
        by_file[r["sdk_src"]][1] += r["bytes"]
    for r in sorted(res, key=lambda x: -x.get("bytes", 0)):
        print(f"{'JOIN' if r.get('join') else 'no  '} {r['unit']:34} "
              f"{r.get('bytes') or 0:5} {r.get('sdk_src', r.get('error', ''))}")
    print(f"\n{len(joined)}/{len(res)} drops are exact in a reduced TU "
          f"({sum(r['bytes'] for r in joined)} B); a join would cover them:")
    for f, (n, b) in sorted(by_file.items(), key=lambda kv: -kv[1][1]):
        print(f"  {f:38} {n:2} units {b:6} B")
    if a.json:
        Path(a.json).write_text(json.dumps(res, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
