#!/usr/bin/env python3
"""w_repair2: build and verify the manifest post that makes an extra-data unit exact.

The mechanical class - `extra=['.sdata2']`, `extra=['.data']`, `.sbss not in retail`,
`tuple owned by another unit` - is one operation: derive, from the candidate object and
the retail object, which defined data symbols the retail unit does not own, externalise
the ones the split names, strip the ones nothing references, and drop the section itself
so `unit_sections.py` sees retail's section set. This tool does that derivation, re-runs
the candidate through `prepare_candidate` with the resulting post, and only reports a
unit when the acceptance triple holds (section_map equal, pct 100, reloc_equal).

    python3 tools/w_repair2_fix.py <module:unit> <src> [--post-prefix "cmd && cmd"]
        [--compiler C] [--flags ...] [--json-out DIR]
"""
from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

WORK = Path("/var/tmp/w_repair2")


def section_problems(cand: Path, retail: Path) -> list[str]:
    import match as M  # noqa: PLC0415
    a, b = M.section_map(cand), M.section_map(retail)
    out = []
    for name in sorted(set(a) | set(b)):
        if name not in b:
            if a[name][1]:
                out.append(f"{name} not in retail ({a[name][1]} B)")
            continue
        if name not in a:
            out.append(f"{name} missing (retail {b[name][1]} B)")
            continue
        if a[name][1] != b[name][1]:
            out.append(f"{name} {a[name][1]} B vs retail {b[name][1]} B")
        elif a[name][2] != b[name][2]:
            out.append(f"{name} contents differ")
    return out


def derive(obj: Path, retail: Path, build_path: str) -> str | None:
    proc = subprocess.run([sys.executable, str(ROOT / "tools" / "w_repair2_data_clean.py"),
                           "--cand", str(obj), "--retail", str(retail),
                           "--command", build_path],
                          capture_output=True, text=True, cwd=ROOT)
    if proc.returncode != 0:
        return None
    return proc.stdout.strip()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--post-prefix", default="")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", nargs="*", default=None)
    ap.add_argument("--json-out", default=str(WORK / "parts"))
    a = ap.parse_args(argv)
    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    os.environ["MWCC_TMP"] = str(WORK / "tmp")
    os.environ["TMPDIR"] = str(WORK / "lanes")
    (WORK / "lanes").mkdir(parents=True, exist_ok=True)
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    build_path = (f"build/GF7E01/src/{stem}.o" if module == "main"
                  else f"build/GF7E01/{module}/src/{stem}.o")
    stage1 = prepare_candidate(a.unit, a.src, a.compiler, a.flags, a.post_prefix)
    if not stage1.get("built"):
        print(f"{a.unit}: stage1 compile failed\n{(stage1.get('error') or '')[-800:]}")
        return 1
    extra = derive(Path(stage1["obj"]), Path(stage1["retail"]), build_path)
    if not extra:
        print(f"{a.unit}: no extra data section to derive")
        return 1
    post = (a.post_prefix + " && " + extra) if a.post_prefix else extra
    stage2 = prepare_candidate(a.unit, a.src, a.compiler, a.flags, post)
    if not stage2.get("built"):
        print(f"{a.unit}: stage2 compile failed\n{(stage2.get('error') or '')[-800:]}")
        return 1
    score = stage2["score"]
    probs = section_problems(Path(stage2["obj"]), Path(stage2["retail"]))
    ok = not probs and score.get("pct") == 100.0 and score.get("reloc_equal")
    print(f"{a.unit}: pct={score.get('pct')} reloc_equal={score.get('reloc_equal')} "
          f"sections={'ok' if not probs else probs}")
    if not ok:
        print(f"  post: {post}")
        return 1
    entry = {"unit": a.unit, "src": a.src, "post": post}
    if a.compiler:
        entry["compiler"] = a.compiler
    if a.flags:
        entry["flags"] = a.flags
    out = Path(a.json_out)
    out.mkdir(parents=True, exist_ok=True)
    (out / f"{stem}.json").write_text(json.dumps(entry, indent=1) + "\n")
    print(f"  entry -> {out / (stem + '.json')}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
