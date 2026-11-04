#!/usr/bin/env python3
"""Try a matrix of C source variants against retail's .text and rank them.

Body authorship is a search over shapes. Doing that search by hand costs a compile
per edit; this takes a JSON list of variant sources and reports, for each, the number
of differing words and the first differing word's instructions, so one round trip
covers a dozen shapes.

    python3 tools/w_addend_variants.py <unit> variants.json [--compiler GC/1.3] [--flags "-O4,p"]

`variants.json` is a list of {"name": ..., "src": "/path/to.c"} or
{"name": ..., "text": "full C source"}.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402


def one(unit: str, row: dict, compiler: str, flags: list[str], retail_text: bytes) -> dict:
    stem = unit.rpartition(":")[2]
    work = Path("/var/tmp/w_addend/var") / stem
    work.mkdir(parents=True, exist_ok=True)
    # wibo/mwcc take Windows paths: an object name longer than ~80 characters fails with an
    # empty diagnostic ("does not compile"), so the flags part of the key is hashed, not spelled.
    tag = hashlib.sha1(" ".join(flags).encode()).hexdigest()[:8]
    key = "".join(c if c.isalnum() or c in "_-" else "_" for c in row["name"])[:40] + "_" + tag
    src = work / f"{key}.c"
    if "text" in row:
        src.write_text(row["text"])
    else:
        src = Path(row["src"])
    obj = work / f"{key}.o"
    ok, log = M.build(src, obj, compiler, flags)
    res = {"name": row["name"], "src": str(src), "built": ok}
    if not ok:
        res["log"] = log[-300:]
        return res
    cand = M.section_bytes(obj).get(".text", b"")
    tw = [retail_text[i:i + 4] for i in range(0, len(retail_text), 4)]
    cw = [cand[i:i + 4] for i in range(0, len(cand), 4)]
    bad = [i for i, (a, b) in enumerate(zip(tw, cw)) if a != b]
    res.update({
        "size": len(cand), "retail_size": len(retail_text),
        "words": len(tw), "bad": len(bad) + abs(len(tw) - len(cw)),
        "first": bad[:4],
        "obj": str(obj),
    })
    return res


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("variants")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--flagsets", default="",
                    help="semicolon-separated flagstrings; cross-producted with the variants")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--show", type=int, default=1, help="variants whose first diff is shown")
    args = ap.parse_args(argv)

    module, _, stem = args.unit.rpartition(":")
    retail = Path(M.unit_paths(module, stem)["retail"])
    retail_text = M.section_bytes(retail).get(".text", b"")
    rows = json.loads(Path(args.variants).read_text())
    flagsets = [s for s in args.flagsets.split(";") if s] or [args.flags]
    work = []
    for row in rows:
        for fl in flagsets:
            r = dict(row)
            r["name"] = f"{row['name']}|{fl}" if len(flagsets) > 1 else row["name"]
            r["_flags"] = fl
            work.append(r)
    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        res = list(ex.map(
            lambda r: one(args.unit, r, r.get("_compiler") or args.compiler,
                          r["_flags"].split(), retail_text), work))
    res.sort(key=lambda r: (not r.get("built"), r.get("bad", 1 << 30),
                            r.get("size") != len(retail_text)))
    for r in res:
        if not r.get("built"):
            print(f"{r['name']:<50s} BUILD-FAIL "
                  f"{(r.get('log') or '').splitlines()[-1:][0][:110] if r.get('log') else ''}")
            continue
        print(f"{r['name']:<24s} bad={r['bad']:>3d}/{r['words']:<3d} "
              f"size {r['size']}/{r['retail_size']} first={r['first']}")
    for r in res[: args.show]:
        if not r.get("built") or r["bad"] == 0:
            continue
        print(f"\n### {r['name']}  ({r['src']})")
        print(D.align(Path(r["obj"]), retail, context=2))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
