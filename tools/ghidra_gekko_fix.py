#!/usr/bin/env python3
"""Reapply the Gekko language packaging fix after a Ghidra re-download.

The Ghidra install lives under `tools/ghidra_12.1.4_PUBLIC/`, which is gitignored, so the
fix that made this project's paired-single code readable is not in the repository. Without
it `PowerPC:BE:32:Gekko_Broadway` is registered but unloadable, because the copy Ghidra
actually resolves lives in a nested `PowerPC/data/languages/languages/` directory that lacks
the five `@include` siblings its slaspec needs:

    lmwInstructions.sinc  lswInstructions.sinc  stmwInstructions.sinc
    stswiInstructions.sinc  ppc_embedded.sinc

Why it matters: the `Gekko` variant's pcode is deliberately approximate, and it returns
numerically wrong C on paired-single code (`PSQUATDotProduct` comes back as `x*x + 2.0*(y*y)`
with the z term dropped). `Gekko_Broadway` splits each ps register into `ps0`/`ps1` and is
semantically correct; it is the one to use whenever a body's meaning is in question.

    python3 tools/ghidra_gekko_fix.py            # copy the includes and compile the .sla
    python3 tools/ghidra_gekko_fix.py --check    # report only, non-zero if not fixed
"""
from __future__ import annotations

import argparse
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GHIDRA = ROOT / "tools" / "ghidra_12.1.4_PUBLIC"
LANGS = GHIDRA / "Ghidra" / "Processors" / "PowerPC" / "data" / "languages"
# Ghidra resolves the ldefs recursively, and the nested copy wins.
TARGETS = [LANGS / "languages", GHIDRA / "Ghidra" / "Processors" / "languages"]
SPEC = "ppc_gekko_broadway.slaspec"


def includes_needed(spec: Path) -> set[str]:
    """Every `@include` reachable from the spec and its instruction file."""
    seen: set[str] = set()
    queue = [spec, spec.with_name("ppc_instructions_gekko_broadway.sinc")]
    while queue:
        p = queue.pop()
        if not p.is_file():
            continue
        for name in re.findall(r'@include\s+"([^"]+)"', p.read_text(errors="replace")):
            if name not in seen:
                seen.add(name)
                queue.append(spec.parent / name)
    return seen


def status() -> tuple[bool, list[str]]:
    if not SPEC and not (TARGETS[0] / SPEC).is_file():
        return False, ["ghidra install not found"]
    spec = TARGETS[0] / SPEC
    if not spec.is_file():
        return False, [f"{spec} missing"]
    missing = sorted(n for n in includes_needed(spec) if not (spec.parent / n).is_file())
    sla = spec.with_suffix(".sla")
    problems = [f"missing include {n}" for n in missing]
    if not sla.is_file() or sla.stat().st_mtime < spec.stat().st_mtime:
        problems.append(f"{sla.name} stale or absent")
    return not problems, problems


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args(argv)

    spec0 = TARGETS[0] / SPEC
    if not spec0.is_file():
        print(f"ghidra Gekko module not present ({spec0}) - nothing to fix")
        return 1 if args.check else 0

    ok, problems = status()
    if args.check:
        print("gekko packaging: " + ("OK" if ok else "; ".join(problems)))
        return 0 if ok else 1

    copied = 0
    for target in TARGETS:
        spec = target / SPEC
        if not spec.is_file():
            continue
        for name in sorted(includes_needed(spec)):
            if (spec.parent / name).is_file():
                continue
            src = LANGS / name
            if not src.is_file():
                print(f"  cannot supply {name}: missing from {LANGS}")
                return 1
            for dest in TARGETS:
                if (dest / SPEC).is_file() and not (dest / name).is_file():
                    shutil.copyfile(src, dest / name)
                    copied += 1
                    print(f"  copied {name} -> {dest.relative_to(ROOT)}")
    sleigh = GHIDRA / "support" / "sleigh"
    if not sleigh.is_file():
        print("  support/sleigh missing - cannot compile the .sla")
        return 1
    for target in TARGETS:
        spec = target / SPEC
        if not spec.is_file():
            continue
        r = subprocess.run([str(sleigh), SPEC], cwd=str(target),
                           capture_output=True, text=True)
        if r.returncode != 0:
            print(f"  sleigh failed in {target}: {(r.stdout + r.stderr)[-300:]}")
            return 1
        print(f"  compiled {target.relative_to(ROOT)}/{SPEC[:-8]}.sla "
              f"({(target / 'ppc_gekko_broadway.sla').stat().st_size} B)")

    ok, problems = status()
    print(f"copied {copied} include(s); packaging " + ("OK" if ok else "; ".join(problems)))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
