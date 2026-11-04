#!/usr/bin/env python3
"""w_s10y helper: verify measured candidates against every acceptance clause and emit a
wave manifest for `tools/integrate.py --submit`.

Acceptance (all of them, not just sections):
  * every allocatable section byte-identical to the split object
  * relocations equal (type, offset, target, addend)
  * defined text symbols equal retail's
  * pct 100

    python3 tools/w_s10y_verify.py --spec spec.json --manifest out.json [--jobs 3]

spec.json: [{"unit","src","compiler","flags":[...],"post"}...]
"""
from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

os.environ.setdefault("MWCC_TMP", "/var/tmp/w_s10y/tmp")
os.environ.setdefault("SFA_NO_RECORD", "1")

NM = ROOT / "build/tools/binutils/powerpc-eabi-nm"


def defined_text(path: Path) -> list[str]:
    out = subprocess.run([str(NM), "--defined-only", str(path)],
                         capture_output=True, text=True).stdout
    return sorted(line.split()[2] for line in out.splitlines()
                  if len(line.split()) >= 3 and line.split()[1] in ("T", "W"))


def one(e: dict) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    import match as M  # noqa: PLC0415

    unit = e["unit"]
    module, _, name = unit.rpartition(":")
    if not name:
        module, name = "main", unit
    try:
        r = prepare_candidate(unit, e["src"], e.get("compiler"), e.get("flags"),
                              e.get("post") or "")
    except Exception as exc:  # noqa: BLE001
        return {**e, "pass": False, "why": f"prepare: {exc}"}
    if not r.get("built"):
        return {**e, "pass": False, "why": "compile",
                "error": [l for l in (r.get("error") or "").splitlines() if "Error" in l][:2]}
    cand, retail = Path(r["obj"]), M.unit_paths(module, name)["retail"]
    a, b = M.section_bytes(cand), M.section_bytes(retail)
    diff = sorted(k for k in set(a) | set(b) if a.get(k) != b.get(k))
    sc = r.get("score") or {}
    syms = defined_text(cand) == defined_text(retail)
    ok = not diff and sc.get("reloc_equal") and syms and (sc.get("pct") or 0) >= 100.0
    return {**e, "pass": bool(ok), "sections": diff,
            "reloc_equal": sc.get("reloc_equal"), "pct": sc.get("pct"),
            "symbols": syms, "why": "" if ok else "measurement"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--spec", required=True)
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    spec = json.loads(Path(a.spec).read_text())
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows = list(ex.map(one, spec))
    good = [r for r in rows if r["pass"]]
    bad = [r for r in rows if not r["pass"]]
    for r in bad:
        print(f"FAIL {r['unit']:<22} {r.get('why')} {r.get('error') or ''} "
              f"sec={r.get('sections')} reloc={r.get('reloc_equal')} pct={r.get('pct')}")
    manifest = [{k: r[k] for k in ("unit", "module", "src", "compiler", "flags", "post")
                 if k in r} for r in good]
    Path(a.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
    print(f"\n{len(good)}/{len(rows)} pass every clause -> {a.manifest}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
