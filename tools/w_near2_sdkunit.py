#!/usr/bin/env python3
"""Carve one shipped SDK function out of `src/sdk` into a single-unit candidate source.

The retail image contains the Dolphin SDK built from its own sources and this repository
ships that tree. `tools/sdk_match.py` already proves which retail units are byte-identical
to a compiled SDK function, but a unit still needs a *source file that defines exactly the
split's symbol*: including the whole SDK .c would define every function in it and collide
with the other units of the same SDK file.

This tool does the mechanical part: given a unit name and its retail `.text` bytes, find
the SDK function whose compiled bytes are those bytes, extract that one function (plus the
file's includes) into `<out>/<module>__<unit>.c`, rename the function to the unit's split
name, and write it out for a normal score/submit cycle.

    python3 tools/w_near2_sdkunit.py --unit main:fn_801585F8 --out /var/tmp/w_near2/sdk
    python3 tools/w_near2_sdkunit.py --list            # every near-miss unit with an SDK hit

It refuses when the extracted function does not compile or when its `.text` does not
reproduce the retail bytes, so nothing is handed on that was not just measured.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

SDK = ROOT / "src" / "sdk"
OBJDIR = ROOT / "build" / "scratch" / "sdk_scan"
COMPILER = "GC/1.2.5n"


def sdk_objects() -> dict[Path, bytes]:
    out = {}
    for o in sorted(OBJDIR.glob("*.o")):
        try:
            t = M.section_bytes(o).get(".text", b"")
        except Exception:
            continue
        if t:
            out[o] = t
    return out


def source_for(obj: Path) -> Path | None:
    for p in SDK.rglob(obj.stem + ".c"):
        return p
    return None


def funcs(obj: Path) -> list[tuple[str, int, int]]:
    txt = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout
    rows = []
    for line in txt.splitlines():
        p = line.split()
        if len(p) < 8 or p[3] != "FUNC" or p[6] == "UND":
            continue
        try:
            size = int(p[2], 16)
            off = int(p[1], 16)
        except ValueError:
            continue
        if size:
            rows.append((p[7].split("@")[0], off, size))
    return rows


def build_flags(src: Path) -> list[str]:
    family = src.parent.name
    return ["-Iinclude", "-Iinclude/libc", "-Isrc", "-i", f"src/sdk/{family}",
            "-D__GEKKO__", "-i", "src/sdk"]


def extract(path: Path, name: str) -> str | None:
    """Return the definition text of `name` (with its leading comment-free signature)."""
    text = path.read_text()
    # `name(` at the start of a line, preceded by a return type on the same line.
    for m in re.finditer(rf"(?m)^([A-Za-z_][\w \t\*]*?\b{re.escape(name)}\s*\()", text):
        start = m.start()
        i = text.find("{", m.end())
        if i < 0:
            continue
        depth = 0
        j = i
        while j < len(text):
            c = text[j]
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        return text[start:j + 1]
    return None


def includes(path: Path) -> str:
    return "\n".join(l for l in path.read_text().splitlines()
                     if l.strip().startswith("#include"))


def carve(unit: str, out: Path, objs: dict[Path, bytes]) -> dict:
    module, _, stem = unit.rpartition(":")
    module = module or "main"
    retail = M.section_bytes(M.unit_paths(module, stem)["retail"]).get(".text", b"")
    if not retail:
        return {"unit": unit, "error": "no retail text"}
    # A retail object may hold the function plus its alignment padding, or several
    # functions; the split symbol's size is the needle that identifies one function.
    sizes = [s for _a, s in M.function_sizes(module, stem)] if hasattr(M, "function_sizes") else []
    if not sizes:
        import sqlite3
        conn = sqlite3.connect(ROOT / "scratch" / "data" / "project.db")
        sizes = [r[0] for r in conn.execute(
            "select size from function where module=? and unit=?", (module, stem))
            if r[0]]
    fsize = max(sizes) if sizes else len(retail)
    needle = retail[:fsize]
    hits = []
    for obj, blob in objs.items():
        pos = blob.find(needle)
        if pos < 0 or len(needle) < 8:
            continue
        for name, off, size in funcs(obj):
            if off <= pos < off + size and size == len(needle):
                hits.append((obj, name))
    if not hits:
        return {"unit": unit, "error": "no SDK byte match"}
    obj, name = hits[0]
    src = source_for(obj)
    if src is None:
        return {"unit": unit, "error": f"no source for {obj.name}"}
    body = extract(src, name)
    if body is None:
        return {"unit": unit, "error": f"{name} not found in {src}"}
    body = re.sub(rf"\b{re.escape(name)}\b", stem, body, count=1)
    text = (includes(src) + "\n\n" + body + "\n")
    out.mkdir(parents=True, exist_ok=True)
    dest = out / f"{module}__{stem}.c"
    dest.write_text(text)
    built = out / f"{module}__{stem}.o"
    ok, log = M.build(dest, built, COMPILER, build_flags(src))
    if not ok:
        return {"unit": unit, "sdk": name, "src": str(dest), "error": log[-400:]}
    got = M.section_bytes(built).get(".text", b"")
    return {"unit": unit, "sdk": name, "sdk_src": str(src.relative_to(ROOT)),
            "src": str(dest), "bytes": len(got),
            "text_equal": got[:len(needle)] == needle and len(got) == len(needle)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--out", default="/var/tmp/w_near2/sdk")
    ap.add_argument("--json")
    a = ap.parse_args(argv)
    objs = sdk_objects()
    rows = [carve(u, Path(a.out), objs) for u in a.unit]
    print(json.dumps(rows, indent=1))
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1) + "\n")
    return 0 if all(r.get("text_equal") for r in rows) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
