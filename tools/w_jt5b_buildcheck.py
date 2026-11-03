#!/usr/bin/env python3
"""w_jt5b: compile a unit exactly as configure.py would, then score it.

handlers.lanes.prepare_candidate is the installer's preflight, but it takes its compiler from
`unit_mw.json`/the knowledge hint and its flags from whatever the caller passes, and it appends
`-sdata 0 -sdata2 0` itself. That is close enough to *measure* a candidate and not close enough
to *install* one: the build gets its flags from `cflags_base`/`cflags_rel` in configure.py and its
compiler from that module's `mw_version` (GC/1.3.2 for a game REL, GC/2.6 for main) unless
`unit_mw.json` overrides it.

This reproduces that recipe, then runs the same post chain install_units.verify runs
(link_alias, reloc_offset_alias, autopost, then jumptable_sym/pool_sym when the unit has no
registered post) and scores. A green result here means the unit's *build* object is retail's.

    python3 tools/w_jt5b_buildcheck.py <module>:<unit> <src> [--flags "-O4,p"]
"""
from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

CONF = ROOT / "config" / "GF7E01"

# Subset of configure.py's cflags_base that decides codegen. The include paths and -D flags are
# not needed here because the candidate is compiled through M.build, which already carries the
# project's include set (see match.CFLAGS).
BASE = ["-nodefaults", "-proc", "gekko", "-align", "powerpc", "-enum", "int", "-fp", "hardware",
        "-Cpp_exceptions", "off", "-O4,p", "-inline", "auto", "-pragma", "cats off",
        "-pragma", "warn_notinlined off", "-maxerrors", "1", "-nosyspath", "-RTTI", "off",
        "-fp_contract", "on", "-str", "reuse", "-multibyte", "-use_lmw_stmw", "on", "-DNDEBUG=1"]
REL_EXTRA = ["-sdata", "0", "-sdata2", "0"]


def load(name):
    p = CONF / name
    try:
        return json.loads(p.read_text())
    except Exception:  # noqa: BLE001
        return {}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--flags", default="")
    ap.add_argument("--compiler", default="")
    a = ap.parse_args(argv)
    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem, a.unit = "main", a.unit, "main:" + a.unit
    mw = load("unit_mw.json")
    uf = load("unit_flags.json")
    up = load("unit_post.json")
    key = None if module == "main" else f"{module}:{stem}"
    compiler = (a.compiler or (mw.get(key) if key else None) or mw.get(stem)
                or ("GC/2.6" if module == "main" else "GC/1.3.2"))
    flags = (a.flags.split() if a.flags
             else (uf.get(key) if key else None) or uf.get(stem) or [])
    extra = list(flags)
    if module != "main" and not any(f.startswith("-sdata") for f in extra):
        extra += REL_EXTRA
    retail = M.unit_paths(module, stem)["retail"]
    obj = Path(tempfile.mkdtemp(prefix="bc-")) / f"{stem}.o"
    ok, log = M.build(Path(a.src), obj, compiler, extra)
    used = extra
    if ok and "-Cpp_exceptions" not in extra and M.section_bytes(retail).get("extab") \
            and not M.section_bytes(obj).get("extab"):
        ok2, _ = M.build(Path(a.src), obj, compiler, extra + ["-Cpp_exceptions", "on"])
        if ok2:
            ok, used = True, extra + ["-Cpp_exceptions", "on"]
    if not ok:
        print(f"COMPILE FAILED ({compiler} {' '.join(extra)})\n{log[-1200:]}", file=sys.stderr)
        return 2
    post = (up.get(key) if key else None) or up.get(stem)
    chain = []
    if post:
        cmd = post.replace("$python", sys.executable)
        for spelling in (f"build/GF7E01/src/{stem}.o", f"build/GF7E01/{module}/src/{stem}.o"):
            cmd = cmd.replace(spelling, str(obj))
        chain.append(cmd)
        subprocess.run(cmd, shell=True, capture_output=True, check=False, cwd=ROOT)
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)
    if not post:
        for tool in ("jumptable_sym.py", "pool_sym.py"):
            t = ROOT / "tools" / tool
            if t.is_file():
                subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                               capture_output=True, check=False)
    score = M.score(module, stem, obj)
    bad = {k: v for k, v in (score.get("sections") or {}).items() if v != "ok"}
    print(f"{module}:{stem} compiler={compiler} flags={' '.join(used)}")
    print(f"  pct={score.get('pct')} ok={score.get('ok')} reloc_equal={score.get('reloc_equal')}")
    print(f"  sections={score.get('sections')}")
    if bad:
        print(f"  NON-OK: {bad}")
    return 0 if (score.get("ok") and score.get("reloc_equal") and not bad) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
