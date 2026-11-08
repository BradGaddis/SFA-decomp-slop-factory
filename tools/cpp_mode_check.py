#!/usr/bin/env python3
"""Regression guard for the C++ compile path in the MCP measurement tools.

The suite exists because one class of failure kept costing a lane: a body was measured under
the wrong language. Two shapes of it, both silent or cryptic before this guard:

  * a `.c` file holding C++-only syntax (class/extern "C") -> C parse errors that say nothing
    about the real problem;
  * a `.cp` body whose exported definition is not `extern "C"` -> sections can be byte-exact
    while the object defines `fn_8_10AC__FP5Outer` and retail's `fn_8_10AC` is undefined.

It pins four facts against real units, using the same `unit_sections` bar a wave submits
through. Run it after touching match/prepare_candidate/unit_sections/manifest_check:

    python3 tools/cpp_mode_check.py            # exit 0 = all good
    python3 tools/cpp_mode_check.py --json     # machine-readable
"""
from __future__ import annotations

import argparse
import json
import shutil
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import handlers.lanes as L  # noqa: E402
import handlers.units as U  # noqa: E402

# An installed C++ unit with a plain exported symbol and class definitions in the body.
CPP_UNIT = ("m4:fn_8_10AC", "src/GF7E01/m4/fn_8_10AC.cp")
# An installed C unit whose retail object owns extab (the case the exceptions retry covers).
EXTAB_C_UNIT = ("main:auto_fn_8000DDA0_text", "src/GF7E01/auto_fn_8000DDA0_text.c")


def _selftest(tmp: Path) -> list[dict]:
    checks: list[dict] = []

    def add(name: str, ok: bool, detail: object) -> None:
        checks.append({"check": name, "ok": bool(ok), "detail": detail})

    unit, src = CPP_UNIT
    a = U.unit_sections(unit, src)
    cm = a.get("cpp_mode") or {}
    add("installed .cp stays green", a.get("ok") and not cm.get("missing_exports"),
        {"ok": a.get("ok"), "pct": a.get("pct"), "missing": cm.get("missing_exports")})

    # The same body under a .c name: C++ syntax must be detected and compiled as .cp.
    alt = tmp / "alt_body.c"
    shutil.copy(ROOT / src, alt)
    b = U.unit_sections(unit, str(alt))
    bm = b.get("cpp_mode") or {}
    add("C++ body in a .c file is converted", b.get("ok") and bm.get("converted"),
        {"ok": b.get("ok"), "converted": bm.get("converted"), "reason": bm.get("reason")})

    # The same body as .cp with the exported function's extern "C" removed: sections still
    # match, but the retail symbol is not defined and the bar must refuse it.
    bad = tmp / "no_extern_c.cp"
    bad.write_text((ROOT / src).read_text().replace(
        'extern "C" void fn_8_10AC', "void fn_8_10AC"))
    c = U.unit_sections(unit, str(bad))
    cm3 = c.get("cpp_mode") or {}
    add("mangled export is refused", (not c.get("ok")) and cm3.get("missing_exports"),
        {"ok": c.get("ok"), "sections_match": c.get("sections_match"),
         "missing": cm3.get("missing_exports"), "verdict": (c.get("verdict") or "")[:160]})

    # A pure C body for a retail extab unit must stay measurable as .c (the retry emits extab).
    eunit, esrc = EXTAB_C_UNIT
    d = U.unit_sections(eunit, esrc)
    dm = d.get("cpp_mode") or {}
    add("pure C extab unit stays C", d.get("ok") and not dm.get("converted"),
        {"ok": d.get("ok"), "retail_extab": dm.get("retail_extab"),
         "converted": dm.get("converted")})
    return checks


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    # paths.input_path accepts the project and the exchange root (/tmp/opencode) only; a
    # vanilla temp dir would be refused before the compile this guard exists to test.
    tmp = Path(tempfile.mkdtemp(prefix="cpp-mode-check-", dir="/tmp/opencode"))
    try:
        checks = _selftest(tmp)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    failed = [c for c in checks if not c["ok"]]
    if a.json:
        print(json.dumps({"ok": not failed, "checks": checks}, indent=1))
    else:
        for c in checks:
            print(("PASS  " if c["ok"] else "FAIL  ") + c["check"]
                  + ("" if c["ok"] else "  " + json.dumps(c["detail"])[:300]))
        print(f"{len(checks) - len(failed)}/{len(checks)} checks passed")
    return 0 if not failed else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
