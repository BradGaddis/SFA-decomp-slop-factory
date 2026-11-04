#!/usr/bin/env python3
"""w_m4b_sweep.py - score many source variants of the same unit in one pass.

Host reconstruction is a search over spellings (declaration order, whether a
base address is named, where a temp is introduced).  Doing that one compile at a
time costs a tool round-trip per try; this renders every variant of every unit
through w_m4b_mk.render and prints one line each.

    /var/tmp/w_m4b/sweep.json = {"fn_8_x": {"decls": [...], "variants": [code, ...]}}

    python3 tools/w_m4b_sweep.py                 # all units in sweep.json
    python3 tools/w_m4b_sweep.py fn_8_1D8FC ...  # named units
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import w_m4b_mk as MK  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402

WORK = Path("/var/tmp/w_m4b")
SPEC = WORK / "sweep.json"
TMP = WORK / "tmp"
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-Cpp_exceptions", "off"]
PLAIN = ["-O4,p", "-sdata", "0", "-sdata2", "0"]


def main() -> int:
    spec = json.loads(SPEC.read_text())
    units = [a for a in sys.argv[1:] if not a.startswith("--")] or list(spec)
    TMP.mkdir(parents=True, exist_ok=True)
    for unit in units:
        entry = spec[unit]
        best = None
        for i, code in enumerate(entry["variants"]):
            lang_cp = entry.get("lang", "cp") == "cp"
            src = MK.render({"decls": entry.get("decls") or [],
                             "code": code, "free": entry.get("free", True)}, lang_cp)
            p = TMP / f"v_{unit}_{i}.{'cp' if lang_cp else 'c'}"
            p.write_text(src)
            out = prepare_candidate(f"m4:{unit}", str(p), None,
                                    FLAGS if lang_cp else PLAIN)
            if not out.get("built"):
                err = (out.get("error") or "").strip().splitlines()
                print(f"{unit} v{i}: COMPILE FAIL {err[-1][:90] if err else ''}")
                continue
            sc = out["score"]
            pct = sc.get("pct") or 0.0
            ok = (abs(pct - 100.0) < 1e-9 and sc.get("reloc_equal"))
            tag = "ACCEPT" if ok else ""
            words = sc.get("text_size") or 0
            print(f"{unit} v{i}: {pct:7.2f}% first_diff={sc.get('first_diff')} "
                  f"reloc={sc.get('reloc_equal')} {tag}")
            if best is None or pct > best[0]:
                best = (pct, i, p)
        if best:
            print(f"   -> {unit} best v{best[1]} at {best[0]:.2f}%")
    return 0


if __name__ == "__main__":
    sys.exit(main())
