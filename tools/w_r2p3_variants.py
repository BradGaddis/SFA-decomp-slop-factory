#!/usr/bin/env python3
"""Score a set of source variants for one unit and report the closest shapes.

    python3 tools/w_r2p3_variants.py main:fn_X --dir /var/tmp/w_r2p3/v --glob '*.c'

Every file in the directory (or the explicit files listed) is compiled at the registered
recipe and the ladder, so a spelling search costs one command instead of one per file.
Add `--diff N` to print the instruction blame of the best variant.
"""
from __future__ import annotations

import argparse
import glob as _glob
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.environ.setdefault("MWCC_TMP", "/var/tmp/w_r2p3/wibo")
os.environ.setdefault("TMPDIR", "/var/tmp/w_r2p3/tmp")
os.environ.setdefault("SFA_NO_RECORD", "1")

import match as M  # noqa: E402

LADDER = ["GC/2.6", "GC/1.2.5n", "GC/1.3", "GC/1.3.2"]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("files", nargs="*")
    ap.add_argument("--dir", default="")
    ap.add_argument("--glob", default="*.c*")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--all", action="store_true",
                    help="sweep every installed GC compiler x opt level x lever")
    ap.add_argument("--levers", action="store_true")
    ap.add_argument("--diff", type=int, default=0)
    a = ap.parse_args(argv)
    module, _, stem = a.unit.partition(":")
    if not stem:
        module, stem = "main", a.unit
    files = a.files or sorted(_glob.glob(str(Path(a.dir) / a.glob)))
    ladder = LADDER
    bases = [a.flags.split()]
    if a.all:
        ladder = sorted(f"GC/{d.name}" for d in (ROOT / "build" / "tools" / "compilers"
                        / "GC").iterdir()
                        if (d / "mwcceppc.exe").is_file())
        bases = [x.split() for x in a.flags.split("|")]
        bases += [b + ["-opt", "nopropagation"] for b in list(bases)]
        bases += [b + ["-opt", "nocse"] for b in list(bases)]
    if a.levers:
        bases += [a.flags.split() + ["-opt", "nopropagation"],
                  a.flags.split() + ["-opt", "nocse"],
                  a.flags.split() + ["-opt", "nopropagation", "-opt", "nocse"]]
    out = Path("/var/tmp/w_r2p3/var")
    out.mkdir(parents=True, exist_ok=True)
    rows = []
    for f in files:
        for comp in ladder:
            for fl in bases:
                obj = out / (Path(f).stem + "_" + comp.replace("/", "_") + ".o")
                ok, log = M.build(Path(f), obj, comp, M.with_module_flags(module, fl))
                if not ok:
                    rows.append((-1.0, f, comp, " ".join(fl), 0, "COMPILE "
                                 + (log.strip().splitlines() or ["?"])[-1][:90]))
                    continue
                sc = M.score(module, stem, obj)
                rows.append((sc["pct"], f, comp, " ".join(fl),
                             len(M.section_bytes(obj).get(".text", b"")),
                             sc.get("sections")))
    rows = [r for r in rows if r[0] >= 0]
    rows.sort(key=lambda r: -r[0])
    for pct, f, comp, fl, size, extra in rows[:8]:
        print(f"{pct:6.2f}% {size:5d}B {comp:11s} {fl:22s} {Path(f).name}")
    if a.diff and rows:
        best = rows[0]
        print(f"-- blame for {Path(best[1]).name} at {best[2]} {best[3]}")
        obj = out / (Path(best[1]).stem + "_" + best[2].replace("/", "_") + ".o")
        subprocess_run = __import__("subprocess").run
        print(subprocess_run(
            [sys.executable, str(ROOT / "tools" / "insn_diff.py"), "--unit", a.unit,
             "--candidate", str(obj), "--retail",
             str(M.unit_paths(module, stem)["retail"]), "--limit", str(a.diff)],
            capture_output=True, text=True).stdout)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
