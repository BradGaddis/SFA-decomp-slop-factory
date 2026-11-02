#!/usr/bin/env python3
"""Try source-line variants of a near-exact body and report exactness, cheaply.

A one-or-two-word residual is usually one line of source: which register a value
lands in, whether a temporary is named, how an expression is spelled. The word diff
says *where* it leaves; this tool says *which spelling closes it*, for the price of
one compile per variant (~25 ms), instead of hand-editing a file and re-scoring.

    python3 tools/m4sd_home_try_w_m4sda.py --unit m4:fn_8_37AC \\
        --src body.cp --anchor 'HDR(o) + 4' --compiler GC/1.3 --flags '-O4,p' \\
        --variants /var/tmp/w_m4sda/v37.json

`--variants` is a JSON list of replacement lines (or of `[old, new]` substring pairs
when `--anchor` is empty). Every variant that compiles to retail's exact `.text` is
printed with its line and kept in `--out`; exit 0 if any variant is exact.
"""
from __future__ import annotations

import argparse
import os
import json
import re
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OUT = Path("/var/tmp/w_m4sda/obj")


def text_of(obj: Path) -> bytes:
    out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout
    for line in out.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+\.text\s+\S+\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+"
                     r"([0-9A-Fa-f]+)", line)
        if m:
            off, size = int(m.group(2), 16), int(m.group(3), 16)
            return obj.read_bytes()[off:off + size]
    return b""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--variants", required=True)
    ap.add_argument("--anchor", default="", help="substring of the line to replace")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--out", default=str(OUT))
    ap.add_argument("--jobs", type=int, default=8)
    a = ap.parse_args(argv)

    module, _, unit = a.unit.partition(":")
    retail = Path(M.unit_paths(module, unit)["retail"])
    rt = text_of(retail)
    base = Path(a.src).read_text()
    variants = json.loads(Path(a.variants).read_text())
    flags = [t for t in a.flags.split() if t]
    outdir = Path(a.out)
    outdir.mkdir(parents=True, exist_ok=True)
    # mwcc writes its own temporaries under MWCC_TMP; without a private one, parallel
    # variants collide and mwcc exits with "User break, cancelled" instead of a body.
    os.environ.setdefault("MWCC_TMP", str(outdir / "tmp"))

    def one(i: int) -> dict:
        v = variants[i]
        if a.anchor:
            lines = base.splitlines(keepends=True)
            hit = [n for n, ln in enumerate(lines) if a.anchor in ln]
            if not hit:
                return {"i": i, "err": f"anchor not found: {a.anchor}"}
            for n in hit:
                indent = re.match(r"\s*", lines[n]).group(0)
                lines[n] = indent + v.rstrip() + "\n"
            src_text = "".join(lines)
        else:
            old, new = v
            if old not in base:
                return {"i": i, "err": f"old text not found: {old[:40]}"}
            src_text = base.replace(old, new)
        sp = outdir / f"v{i}.cp" if Path(a.src).suffix == ".cp" else outdir / f"v{i}.c"
        sp.write_text(src_text)
        obj = outdir / f"v{i}.o"
        ok, log = M.build(sp, obj, a.compiler, flags)
        if not ok:
            return {"i": i, "variant": v, "built": False,
                    "err": log.splitlines()[-1][:120] if log else ""}
        cand = text_of(obj)
        tw = [rt[k:k + 4] for k in range(0, len(rt), 4)]
        cw = [cand[k:k + 4] for k in range(0, len(cand), 4)]
        same = sum(1 for x, y in zip(tw, cw) if x == y)
        first = next((k for k, (x, y) in enumerate(zip(tw, cw)) if x != y),
                     min(len(tw), len(cw)))
        return {"i": i, "variant": v, "built": True, "exact": rt == cand,
                "same": same, "words": len(tw), "size": len(cand),
                "first_diff": first}

    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        res = list(ex.map(one, range(len(variants))))
    res.sort(key=lambda r: (not r.get("exact"), -r.get("same", 0)))
    for r in res:
        if r.get("err") and not r.get("variant"):
            print(f"  {r['i']:2d} ERR {r['err']}")
        elif not r.get("built"):
            print(f"  {r['i']:2d} BUILD-FAIL {r.get('err','')}")
        else:
            tag = "EXACT" if r["exact"] else "     "
            print(f"  {r['i']:2d} {tag} same {r['same']}/{r['words']} "
                  f"first_diff 0x{r['first_diff']*4:03X}  {r['variant'][:90]}")
    best = res[0]
    if best.get("exact"):
        Path("/var/tmp/w_m4sda/exact_variant.json").write_text(
            json.dumps(best["variant"]) + "\n")
        return 0
    return 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
