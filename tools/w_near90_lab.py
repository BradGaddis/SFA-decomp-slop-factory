#!/usr/bin/env python3
"""w_near90_lab - build one near-miss, score it, and show the aligned residual.

The wave's inner loop. One command answers the three questions a residual asks:

  * what does the install chain measure?  (pct, reloc_equal, per-section diff)
  * where does it first diverge?          (aligned instruction stream, not word index)
  * what exactly is the differing word?   (offset, retail instruction, candidate instruction)

    python3 tools/w_near90_lab.py main:fn_8019D228 /var/tmp/w_near90/work/fn.c
    python3 tools/w_near90_lab.py --json ...        # machine-readable record

Objects are kept per unit under /var/tmp/w_near90/work/obj/ so a later pass can re-diff
without recompiling.
"""
from __future__ import annotations

import argparse
import difflib
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

WORK = Path("/var/tmp/w_near90/work")


def stream(obj: Path) -> list[str]:
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "-r", "--section=.text", str(obj)])
    out = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            try:
                bytes.fromhex(p[1].replace(" ", ""))
            except ValueError:
                continue
            out.append(p[2].strip())
        elif len(p) >= 2 and p[0].strip().endswith(":") and "R_PPC" in p[-1]:
            if out:
                out[-1] = out[-1] + "  [" + p[-1].strip().replace("R_PPC_", "") + "]"
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--post", default="")
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    flags = a.flags.replace(", ", " ").split()
    out = prepare_candidate(a.unit, a.source, a.compiler, flags, a.post)
    if not out.get("built"):
        print(f"{a.unit}: does not compile\n{(out.get('error') or '')[-1200:]}")
        return 1
    module, _, name = a.unit.partition(":")
    retail = Path(out["retail"])
    cand = Path(out["obj"])
    keep = WORK / "obj"
    keep.mkdir(parents=True, exist_ok=True)
    kept = keep / f"{module}__{name}.o"
    kept.write_bytes(cand.read_bytes())
    ca, ra = M.section_bytes(cand), M.section_bytes(retail)
    sec = [f"{k}:{len(ca.get(k) or b'')}/{len(ra.get(k) or b'')}"
           for k in sorted(set(ca) | set(ra)) if ca.get(k) != ra.get(k)]
    sa, sr = stream(cand), stream(retail)
    sm = difflib.SequenceMatcher(None, sr, sa, autojunk=False)
    res = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        res.append({"tag": tag, "retail_idx": i1, "cand_idx": j1,
                    "retail": sr[i1:i2], "cand": sa[j1:j2], "off": i1 * 4})
    sc = out["score"]
    rec = {"unit": a.unit, "compiler": out["compiler"], "flags": out["flags"],
           "pct": sc.get("pct"), "reloc_equal": sc.get("reloc_equal"),
           "extra_sections": sc.get("extra_sections"), "section_diff": sec,
           "residual": res, "residual_count": len(res),
           "obj": str(kept), "src": str(Path(a.source).resolve())}
    if a.json:
        print(json.dumps(rec, indent=1))
        return 0
    print(f"{a.unit}  {out['compiler']} {' '.join(out['flags'])}  pct={sc.get('pct'):.2f}"
          f"  reloc={'Y' if sc.get('reloc_equal') else 'N'}  extra={sc.get('extra_sections')}")
    if sec:
        print("  sections: " + "; ".join(sec))
    for r in res[:a.limit]:
        print(f"  @{r['off']:04x} {r['tag']}")
        for x in r["retail"]:
            print(f"    R {x}")
        for x in r["cand"]:
            print(f"    C {x}")
    if len(res) > a.limit:
        print(f"  ... {len(res) - a.limit} more residual groups")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
