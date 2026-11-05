#!/usr/bin/env python3
"""Fingerprint the __GDCurrentDL family against the shipped SDK gd sources.

Every retail `.text` body in the family is looked up in an index built by compiling
`src/sdk/gd/*.c` (and any other requested sdk dirs) under a recipe.  A hit is a proof:
identical bytes at identical length.  Two write idioms exist in this image and the
project header only expresses one of them:

  chk     the SDK header as it stands: GDWrite_u32 does four byte stores, each with an
          overflow compare against `top` (fn_801827C4, GDSetTexprIndirect).
  direct  no overflow compare, one 32-bit store (fn_80184F1C, fn_8018507C); the header
          in `--inc direct` rebuilds GDBase.h that way.

    python3 tools/w_gd_scan.py --inc direct --compilers GC/1.3 GC/1.2.5n --flags -O4,p
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

WORK = Path("/var/tmp/w_gd/scan")


def base_flags(variant: str | None) -> list[str]:
    """M.CFLAGS with the include search path rebuilt, variant tree first."""
    incs, rest = [], []
    c = M.CFLAGS
    i = 0
    while i < len(c):
        if c[i] == "-i":
            incs.append(c[i + 1])
            i += 2
            continue
        rest.append(c[i])
        i += 1
    head = []
    if variant:
        head = ["-i", str(Path("/var/tmp/w_gd") / f"inc_{variant}")]
    return rest + head + [x for pair in (("-i", p) for p in incs) for x in pair]


def compile_one(src: Path, obj: Path, compiler: str, flags: list[str]) -> bool:
    exe = M.COMPILERS / compiler / "mwcceppc.exe"
    if not exe.is_file():
        return False
    obj.parent.mkdir(parents=True, exist_ok=True)
    cmd = [str(M.WIBO), str(exe), *flags, "-lang=c", "-c", "-o", str(obj), str(src)]
    par = os.environ.get("MWCC_TMP", "")
    env = dict(os.environ)
    if par:
        t = Path(par) / f"t{os.getpid()}"
        t.mkdir(parents=True, exist_ok=True)
        env["TMPDIR"] = str(t)
    cmd = ["nice", "-n", "10", *cmd]
    r = subprocess.run(cmd, capture_output=True, text=True, env=env, cwd=ROOT)
    return r.returncode == 0


def func_ranges(obj: Path) -> list[tuple[str, int, int]]:
    out = subprocess.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only", str(obj)],
                         capture_output=True, text=True).stdout
    rows = []
    for line in out.splitlines():
        p = line.split()
        if len(p) != 4 or p[2] not in ("T", "t"):
            continue
        rows.append((p[3], int(p[0], 16), int(p[1], 16)))
    rows.sort(key=lambda r: r[1])
    return rows


def build_index(srcs: list[Path], compilers: list[str], flags: list[str],
                variant: str | None) -> dict[bytes, list[dict]]:
    index: dict[bytes, list[dict]] = {}
    for cc in compilers:
        for src in srcs:
            obj = WORK / (cc.replace("/", "_") + ("-" + variant if variant else "")) / f"{src.stem}.o"
            if not compile_one(src, obj, cc, flags):
                print(f"skip {src} {cc}", file=sys.stderr)
                continue
            data = M.section_bytes(obj).get(".text", b"")
            for name, off, size in func_ranges(obj):
                body = data[off:off + size]
                if body:
                    index.setdefault(body, []).append(
                        {"file": str(src.relative_to(ROOT)), "func": name,
                         "compiler": cc, "variant": variant})
    return index


def family(db: Path) -> list[tuple[str, str, int]]:
    """(module, unit, text_size) for every unmatched unit referencing __GDCurrentDL."""
    paths = subprocess.run(
        "grep -l lbl_80386AF0 build/GF7E01/asm/*.s build/GF7E01/*/asm/*.s",
        shell=True, capture_output=True, text=True, cwd=ROOT).stdout.split()
    seen = []
    for p in paths:
        q = Path(p)
        mod = "main" if q.parent.name == "asm" and q.parent.parent.name == "GF7E01" \
            else q.parent.parent.name
        seen.append((mod, q.stem))
    conn = sqlite3.connect(f"file:{db}?mode=ro", uri=True)
    rows = {(m, n): t for m, n, t in conn.execute(
        "select module, name, text_size from unit where status != 'matched'")}
    conn.close()
    return [(m, n, rows[(m, n)]) for m, n in seen if (m, n) in rows]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--compilers", nargs="*", default=["GC/1.3"])
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--variant", default=None, choices=[None, "direct"])
    ap.add_argument("--dirs", nargs="*", default=["src/sdk/gd"])
    ap.add_argument("--json", default=str(WORK / "hits.json"))
    a = ap.parse_args(argv)
    flags = base_flags(a.variant) + a.flags.split()
    srcs = []
    for d in a.dirs:
        srcs += sorted((ROOT / d).rglob("*.c"))
    index = build_index(srcs, a.compilers, flags, a.variant)
    print(f"{len(index)} distinct bodies from {len(srcs)} files", file=sys.stderr)
    hits = []
    for mod, unit, size in family(ROOT / "scratch/data/project.db"):
        data = M.section_bytes(M.unit_paths(mod, unit)["retail"]).get(".text", b"")
        for cand in index.get(data, []):
            hits.append({"unit": unit, **cand})
            print(f"HIT {unit:26s} {size:6d}B  {cand['file']}  {cand['func']}  "
                  f"{cand['compiler']} variant={cand['variant']}")
            break
    out = Path(a.json)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(hits, indent=1) + "\n")
    print(f"{len(hits)} hit(s) -> {out}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
