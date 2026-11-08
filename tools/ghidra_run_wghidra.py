#!/usr/bin/env python3
"""ghidra_run with the project kept under a caller-chosen root, plus symbol seeding.

ghidra_run.py hardcodes its Ghidra project at /tmp/opencode/ghidra_project and runs the
original post script. A wave that must keep all of its scratch under one directory needs
the project there too, and the original script does not compile against Ghidra 12.1.4
(see wghidra_export.java). This wrapper:

  * imports a flat memory image (dol_flat_wghidra.py) so addresses are the DOL's real ones;
  * runs wghidra_seed.java as a pre-script, so every project function start and symbol name
    exists before analysis — otherwise the C is full of FUN_/DAT_ and bodies reachable only
    through tables are never found;
  * runs wghidra_export.java as a post-script;
  * keeps the full Ghidra log next to the output instead of truncating it to 2 KB (a
    truncated log is how a four-hour run reported a stale-script error as success).

    python3 tools/ghidra_run_wghidra.py --image /var/tmp/w_ghidra/main_flat.bin \\
        --seed /var/tmp/w_ghidra/seed.tsv --out /var/tmp/w_ghidra/ghidra_dol.c \\
        --project-root /var/tmp/w_ghidra
"""
from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GHIDRA = ROOT / "tools" / "ghidra_12.1.4_PUBLIC" / "support" / "analyzeHeadless"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--elf", action="store_true")
    ap.add_argument("--elf-file", default="",
                    help="import an arbitrary ELF (e.g. dtk rel merge output)")
    ap.add_argument("--image", default="",
                    help="flat memory image from dol_flat_wghidra.py")
    ap.add_argument("--seed", default="", help="TSV from wghidra_seed_tsv.py")
    ap.add_argument("--out", required=True)
    ap.add_argument("--project-root", required=True)
    ap.add_argument("--name", default="", help="project/dataset name for this run")
    ap.add_argument("--lo", default="0x0")
    ap.add_argument("--hi", default="0xffffffff")
    ap.add_argument("--secs", type=int, default=120, help="per-function decompile ceiling")
    ap.add_argument("--timeout", type=int, default=21600)
    ap.add_argument("--analysis-timeout", type=int, default=7200)
    a = ap.parse_args(argv)
    project = Path(a.project_root) / "ghidra_project"
    if not GHIDRA.is_file():
        print(f"ghidra_run_wghidra: no analyzeHeadless at {GHIDRA}", file=sys.stderr)
        return 2
    project.mkdir(parents=True, exist_ok=True)
    if a.elf:
        target = ROOT / "build" / "GF7E01" / "main.elf"
        loader = ["-loader", "ElfLoader"]
    elif a.elf_file:
        target = Path(a.elf_file)
        loader = ["-loader", "ElfLoader"]
    elif a.image:
        target = Path(a.image)
        loader = ["-loader", "BinaryLoader", "-loader-baseAddr", "0x80003100"]
    else:
        target = ROOT / "orig" / "GF7E01" / "sys" / "main.dol"
        loader = ["-loader", "BinaryLoader", "-loader-baseAddr", "0x80003100"]
    if not target.is_file():
        print(f"ghidra_run_wghidra: missing {target}", file=sys.stderr)
        return 2
    name = a.name or target.stem
    env = dict(os.environ, GHIDRA_OUT=a.out, GHIDRA_LO=a.lo, GHIDRA_HI=a.hi,
               GHIDRA_SECS=str(a.secs))
    if a.seed:
        env["GHIDRA_SEED"] = a.seed
    cmd = [str(GHIDRA), str(project), name,
           "-import", str(target),
           "-processor", "PowerPC:BE:32:Gekko", *loader,
           "-scriptPath", str(ROOT / "tools")]
    if a.seed:
        cmd += ["-preScript", "wghidra_seed.java"]
    cmd += ["-postScript", "wghidra_export.java",
            "-analysisTimeoutPerFile", str(a.analysis_timeout),
            "-deleteProject"]
    log = Path(a.out).with_suffix(".run.log")
    print(f"ghidra_run_wghidra: {target.name} -> {a.out} (log {log})", flush=True)
    with log.open("w") as fh:
        proc = subprocess.run(cmd, cwd=ROOT, env=env, stdout=fh, stderr=subprocess.STDOUT,
                              text=True, timeout=a.timeout)
    out = Path(a.out)
    size = out.stat().st_size if out.is_file() else 0
    tail = "\n".join(log.read_text(errors="replace").splitlines()[-25:])
    print(tail)
    print(f"ghidra_run_wghidra: exit {proc.returncode}, {size} bytes of C", flush=True)
    return 0 if size else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
