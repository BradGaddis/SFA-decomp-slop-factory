#!/usr/bin/env python3
"""w_sdkfin: re-verify every submitted manifest entry at the name it installs under.

The install copies the source to `src/GF7E01/<stem>.c` and scores it there, so a source
must (a) score 100 % with equal relocations, (b) define the split's `.text` symbol, and
(c) leave no extra allocatable section.  The basename is the install name; mwcc's codegen
can depend on it (measured on vi.c:VIConfigure), so the check has to use that name.

    python3 tools/wfin_verify.py /var/tmp/w_sdkfin/batch1.json ...
"""
from __future__ import annotations

import argparse
import json
import shutil
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from handlers import lanes  # noqa: E402
from wfin_tu import syms  # noqa: E402

OUT = Path("/var/tmp/w_sdkfin/verify")


def one(entry: dict) -> dict:
    unit = entry["unit"]
    module, _, stem = unit.rpartition(":")
    module = module or "main"
    src = OUT / f"{stem}.c"
    shutil.copyfile(entry["src"], src)
    comp = entry.get("compiler") or "GC/1.2.5n"
    flags = list(entry.get("flags") or ["-O4,p"])
    post = entry.get("post", "")
    sc = lanes.unit_score(unit, str(src), comp, flags, post=post)
    retail = M.unit_paths(module, stem)["retail"]
    want = [s["name"] for s in syms(retail) if s["sec"] == ".text"]
    obj = OUT / f"{module}__{stem}.o"
    defined = []
    okb, _log = M.build(src, obj, comp, flags)
    if post and okb:
        import subprocess
        subprocess.run(post.replace("$python", "python3")
                       .replace(f"build/GF7E01/src/{stem}.o", str(obj))
                       .replace(f"build/GF7E01/obj/{stem}.o", str(retail)),
                       shell=True, capture_output=True, text=True, cwd=str(ROOT))
    if okb:
        txt = M.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only",
                     str(obj)]).stdout
        defined = [l.split()[-1] for l in txt.splitlines()
                   if len(l.split()) >= 3 and l.split()[-2] in ("T", "t", "W", "w")]
    good = bool(sc.get("ok")) and bool(want) and all(w in defined for w in want)
    return {"unit": unit, "ok": good, "pct": sc.get("pct"),
            "reloc_equal": sc.get("reloc_equal"), "want": want, "defined": defined,
            "error": sc.get("error"), "sections": sc.get("sections")}


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("manifests", nargs="+")
    ap.add_argument("--json", default="/var/tmp/w_sdkfin/verify.json")
    a = ap.parse_args(argv)
    entries = []
    for p in a.manifests:
        entries += json.loads(Path(p).read_text())
    OUT.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(max_workers=3) as pool:
        res = list(pool.map(one, entries))
    Path(a.json).write_text(json.dumps(res, indent=1) + "\n")
    good = [r for r in res if r["ok"]]
    print(f"{len(good)}/{len(res)} verified at the install name")
    for r in res:
        if not r["ok"]:
            print("  FAIL", r["unit"], r.get("pct"), r.get("reloc_equal"),
                  r.get("want"), r.get("defined"), r.get("error"))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
