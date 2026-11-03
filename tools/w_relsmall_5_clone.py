#!/usr/bin/env python3
"""Clone a closed source to its sibling units, renaming the module symbol prefix.

The mbg0/mbg1 pair of a unit is byte-identical modulo the module's `fn_NN_`/`lbl_NN_`
prefix (measured on the retail listings: 34 of 36 unmatched units), and 10 of the
mbg2 triads too.  So one body closes two or three units.  Targets are named
explicitly because mbg2's layout is shifted: the same body can live at fn_21_5B7C
rather than fn_21_5B64, so guessing the name is wrong more often than not.

    python3 tools/w_relsmall_5_clone.py src.c mbg1:fn_20_5B64 mbg2:fn_21_5B7C --check
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("targets", nargs="+")
    ap.add_argument("--out", default="/var/tmp/w_relsmall_5/src")
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args(argv)
    text = Path(a.src).read_text()
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    digits = sorted(set(re.findall(r"\b(?:fn|lbl)_(\d+)_", text)))
    for spec in a.targets:
        module, _, unit = spec.partition(":")
        m = re.match(r"^(?:fn|lbl)_(\d+)_", unit)
        if not m:
            print(f"{spec}: unit name has no module digit")
            continue
        digit = m.group(1)
        body = text
        for d in digits:
            if d != digit:
                body = body.replace(f"fn_{d}_", f"fn_{digit}_")
                body = body.replace(f"lbl_{d}_", f"lbl_{digit}_")
        dst = out / f"{module}_{unit}.c"
        dst.write_text(body)
        line = f"{spec:22s} {dst}"
        if a.check:
            r = prepare_candidate(spec, str(dst), None, None, "")
            if not r.get("built"):
                line += "  BUILD-FAIL " + (r.get("error") or "")[-140:].replace("\n", " ")
            else:
                s = r["score"]
                line += (f"  pct={s.get('pct'):.2f} reloc={s.get('reloc_equal')} "
                         f"extra={s.get('extra_sections')} ok={s.get('ok')}")
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
