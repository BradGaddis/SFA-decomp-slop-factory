#!/usr/bin/env python3
"""w_sdkfin: installable unit from the *whole* SDK translation unit.

The whole-TU build is byte-identical to retail for every remaining unit (measured in
`wfin_analyze.py`), so the last resort is to install the whole file and carve the object
down with post steps:

  1. `wfin_reloc_pair.py --range` repoints the function's relocations to the split's
     names (the bytes are identical, so the k-th slot is the same access).  That makes
     the calls to sibling functions *external*, which is what retail has.
  2. `trim_dead.py` drops every other function body, leaving exactly the retail unit.
  3. `data_extern.py` drops the file's data sections (the relocations already name the
     retail symbols).
  4. `wfin_reloc_pair.py` again for anything left, then `retarget_sym.py`.

    python3 tools/wfin_full.py --jobs 3
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from handlers import lanes  # noqa: E402
from wfin_tu import syms  # noqa: E402

OUT = Path("/var/tmp/w_sdkfin/fullsrc")


def run_tool(cmd: list[str]) -> tuple[int, str]:
    p = subprocess.run(cmd, capture_output=True, text=True, cwd=str(ROOT))
    return p.returncode, (p.stdout + p.stderr)


def make(unit: str, an: dict, out: Path) -> dict:
    tu = an[unit]
    sdk = ROOT / tu["sdk_src"]
    retail = M.unit_paths("main", unit)["retail"]
    want = [s["name"] for s in syms(retail) if s["sec"] == ".text"]
    if len(want) != 1:
        return {"unit": unit, "error": f"retail .text symbols {want}"}
    want = want[0]
    func = tu["func"]
    text = sdk.read_text()
    if func != want:
        text = f"#define {func} {want}\n" + text
    out.mkdir(parents=True, exist_ok=True)
    src = out / f"{unit}.c"
    src.write_text(text)
    comp = tu.get("compiler", "GC/1.2.5n")
    flags = ["-O4,p"]
    obj = out / f"{unit}.o"
    ok, log = M.build(src, obj, comp, flags)
    if not ok:
        return {"unit": unit, "error": "build failed", "log": log[-400:]}
    tgt = [s for s in syms(obj) if s["name"] == want and s["sec"] == ".text"]
    if not tgt:
        return {"unit": unit, "error": "target function missing in whole-TU object"}
    t = tgt[0]
    rtext = M.section_bytes(retail).get(".text", b"")
    if M.section_bytes(obj)[".text"][t["off"]:t["off"] + t["size"]] != rtext:
        return {"unit": unit, "error": "whole-TU body differs"}
    rng = f"{t['off']},{t['off'] + t['size']}"
    rc, msg = run_tool(["python3", "tools/wfin_reloc_pair.py", str(obj), str(retail),
                        "--range", rng, "--keep", want])
    if rc != 0:
        return {"unit": unit, "error": "range reloc pairing failed", "log": msg[-300:]}
    dead = [s["name"] for s in syms(obj)
            if s["sec"] == ".text" and s["name"] != want and s["type"] in "Tt"]
    rc, msg = run_tool(["python3", "tools/trim_dead.py", str(obj), *dead])
    if rc != 0:
        return {"unit": unit, "error": "trim failed", "log": msg[-300:]}
    steps = [f"$python tools/wfin_reloc_pair.py build/GF7E01/src/{unit}.o "
             f"build/GF7E01/obj/{unit}.o --range {rng} --keep {want}",
             "$python tools/trim_dead.py build/GF7E01/src/" + f"{unit}.o " + " ".join(dead)]
    # drop the file's data sections; the relocations already name the split's symbols
    secs = sorted({s["sec"] for s in syms(obj) if s["sec"] not in ("", ".text")})
    if secs:
        args = []
        for sec in secs:
            args += ["--section", f"{sec}=__wf_unused_{sec.strip('.')}"]
        steps.append(f"$python tools/data_extern.py build/GF7E01/src/{unit}.o "
                     + " ".join(args))
    base = " && ".join(steps)
    cpath = f"build/GF7E01/src/{unit}.o"
    real = f"build/GF7E01/obj/{unit}.o"
    for post in (base, f"{base} && $python tools/wfin_reloc_pair.py {cpath} {real}",
                 f"{base} && $python tools/retarget_sym.py {cpath} {real}",
                 f"{base} && $python tools/reloc_offset_alias.py {cpath} {real}"):
        sc = lanes.unit_score(unit, str(src), comp, flags, post=post)
        if sc.get("ok"):
            return {"unit": unit, "ok": True, "post": post, "src": str(src),
                    "compiler": comp, "flags": flags, "bytes": len(rtext)}
        last = sc
    return {"unit": unit, "error": "post chain failed", "post": base,
            "sections": last.get("sections"), "pct": last.get("pct"),
            "reloc_equal": last.get("reloc_equal"), "src": str(src),
            "compiler": comp, "flags": flags, "bytes": len(rtext)}


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--todo", default="/var/tmp/w_sdkfin/todo.json")
    ap.add_argument("--analyze", default="/var/tmp/w_sdkfin/analyze.json")
    ap.add_argument("--json", default="/var/tmp/w_sdkfin/full.json")
    ap.add_argument("--manifest", default="/var/tmp/w_sdkfin/batch_full.json")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--unit", action="append", default=[])
    a = ap.parse_args(argv)
    an = {r["unit"]: r for r in json.loads(Path(a.analyze).read_text())}
    units = a.unit or json.loads(Path(a.todo).read_text())
    OUT.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        res = list(pool.map(lambda u: make(u, an, OUT), units))
    Path(a.json).write_text(json.dumps(res, indent=1) + "\n")
    good = [r for r in res if r.get("ok")]
    man = [{"unit": r["unit"], "module": "main", "src": r["src"],
            "compiler": r["compiler"], "flags": r["flags"], "post": r["post"]}
           for r in good]
    Path(a.manifest).write_text(json.dumps(man, indent=1) + "\n")
    print(f"{len(good)}/{len(res)} installable via whole TU, "
          f"{sum(r.get('bytes', 0) for r in good)} B")
    for r in res:
        print(("OK  " if r.get("ok") else "no  "), r["unit"],
              r.get("error", ""), r.get("sections") or "")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
