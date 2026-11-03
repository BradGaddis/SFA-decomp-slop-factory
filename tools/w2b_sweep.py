#!/usr/bin/env python3
"""Sweep compiler x flag recipes for one candidate, reporting text equality and relocs.

`tools/w_sdkcarve.py` stops at its fixed recipe list.  Most of the remaining SDK units are
text-exact under *some* recipe the list does not contain (the retail SDK was built with a
particular pair), and the difference between `stwu` before or after `mflr` is a compiler
version property, not a source property.  Sweeping is cheap (one mwcc run each) and says
which recipe to put in the manifest.

    python3 tools/w2b_sweep.py --unit main:__OSUnmaskInterrupts --src /var/tmp/w_sdk2b/src/main____OSUnmaskInterrupts.c
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OPT = ["-O4,p", "-O4,s", "-O3,p", "-O2,p", "-O4,p -schedule off", "-O4,p -DDEBUG",
       "-O3,p -DDEBUG", "-O4,s -DDEBUG", "-O4,p -DNDEBUG=1", "-O4,p -use_lmw_stmw on",
       "-O4,p -opt nopeephole"]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--include", action="append", default=[])
    ap.add_argument("--fix", action="store_true",
                    help="on a text-exact hit, apply the reloc renames and re-measure")
    a = ap.parse_args(argv)
    module, _, stem = a.unit.rpartition(":")
    module = module or "main"
    src = Path(a.src)
    retail = M.unit_paths(module, stem)["retail"]
    rtext = M.section_bytes(retail).get(".text", b"")
    obj = Path("/var/tmp/w_sdk2b") / f"sweep_{stem}.o"
    hits = []
    tried = 0
    stop = False
    for ver in M.MW_VERSIONS:
        if stop:
            break
        for opt in OPT:
            flags = a.include + opt.split()
            ok, log = M.build(src, obj, ver, flags)
            tried += 1
            if not ok:
                continue
            got = M.section_bytes(obj).get(".text", b"")
            if got != rtext:
                continue
            if a.fix:
                import w_sdkcarve as W  # noqa: PLC0415
                text = src.read_text()
                pairs, miss = W.reloc_map(obj, retail)
                if pairs:
                    fixed = W.rename(text, pairs)
                    src.write_text(fixed)
                    ok2, _log2 = M.build(src, obj, ver, flags)
                    got2 = M.section_bytes(obj).get(".text", b"") if ok2 else b""
                    if got2 != rtext:
                        src.write_text(text)
                        print(json.dumps({"renamed": "text broke", "compiler": ver,
                                          "flags": flags})[:400], flush=True)
                        continue
                sc = M.score(module, stem, obj)
                hits.append({"compiler": ver, "flags": flags, "pct": sc.get("pct"),
                             "reloc_equal": sc.get("reloc_equal"),
                             "sections": sc.get("sections"), "renamed": pairs or None,
                             "miss": miss[:6]})
                print(json.dumps(hits[-1])[:700], flush=True)
                if sc.get("reloc_equal"):
                    stop = True
                    break
                continue
            sc = M.score(module, stem, obj)
            hits.append({"compiler": ver, "flags": flags, "pct": sc.get("pct"),
                         "reloc_equal": sc.get("reloc_equal"),
                         "sections": sc.get("sections")})
            print(json.dumps(hits[-1]), flush=True)
    print(json.dumps({"unit": a.unit, "tried": tried, "hits": len(hits),
                      "best": hits[0] if hits else None})[:800])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
