#!/usr/bin/env python3
"""Compile a source and print an LCS diff of the candidate .text against retail's.

Usage: lane160_diff.py <unit> <src> <compiler> [flags...] [--post a,b,c] [--ctx N]
Prints aligned pairs where retail and candidate words differ.
"""
import argparse
import difflib
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

DIS = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"


def insns(obj: Path):
    out = subprocess.run([str(DIS), "-d", "--no-show-raw-insn", "-EB", str(obj)],
                         capture_output=True, text=True).stdout
    res = []
    for line in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+(.*?)\s*$", line)
        if not m:
            continue
        body = m.group(2)
        body = re.sub(r"\s+", " ", body).strip()
        res.append(body)
    return res


def norm(s: str) -> str:
    s = re.sub(r"\br\d+\b", "rN", s)
    s = re.sub(r"\bf\d+\b", "fN", s)
    s = re.sub(r"\bcr\d\b", "crN", s)
    s = re.sub(r"0x[0-9a-f]+", "IMM", s)
    s = re.sub(r"<[^>]*>", "", s).strip()
    return s


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("compiler")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--post", default="")
    ap.add_argument("--ctx", type=int, default=3)
    a = ap.parse_args()
    a.flags = a.flag
    module, name = a.unit.split(":", 1)
    retail = M.unit_paths(module, name)["retail"]
    obj = Path("/tmp/opencode/l160_cand.o")
    ok, log = M.build(Path(a.src), obj, a.compiler, a.flags)
    if not ok:
        print("BUILD FAILED")
        print(log[:4000])
        return 1
    if a.post:
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        out = prepare_candidate(a.unit, a.src, a.compiler, a.flags, a.post)
        print("score", out.get("pct"), "size", out.get("size_cand"), "/", out.get("size_retail"),
              "sections_ok", out.get("sections_match"))
        obj = Path(out["obj"])
    ra = insns(retail)
    ca = insns(obj)
    print(f"retail {len(ra)} insns, candidate {len(ca)} insns")
    sm = difflib.SequenceMatcher(a=[norm(x) for x in ra], b=[norm(x) for x in ca], autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        print(f"--- {tag} retail[{i1}:{i2}] cand[{j1}:{j2}]")
        for k in range(max(0, i1 - a.ctx), i1):
            print(f"  R{k:4d}  {ra[k]}")
        for k in range(i1, i2):
            print(f"  R{k:4d}- {ra[k]}")
        for k in range(j1, j2):
            print(f"  C{k:4d}+ {ca[k]}")
        for k in range(i2, min(len(ra), i2 + a.ctx)):
            print(f"  R{k:4d}  {ra[k]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
