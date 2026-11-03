#!/usr/bin/env python3
"""w_big2_try: rebuild a candidate from a base file with one textual substitution,
score it, and print the differing words. Cheap enough to run a dozen times a minute.

    python3 tools/w_big2_try.py mbg0:fn_19_51A4 /var/tmp/w_big2/base.c \
        --sub "n = 0;\n    j = n;" "j = n = 0;" 
"""
from __future__ import annotations
import argparse, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

WORK = Path("/var/tmp/w_big2/try")


def score(unit: str, src: Path, comp: str, flags: list[str], tag: str = "t") -> dict | None:
    module, _, stem = unit.rpartition(":")
    obj = WORK / f"{module}__{stem}.{tag}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(src, obj, comp, flags)
    if not ok:
        return {"error": log[-600:]}
    retail = M.unit_paths(module, stem)["retail"]
    r = M.score(module, stem, obj)
    a = M.section_bytes(obj).get(".text") or b""
    b = M.section_bytes(Path(retail)).get(".text") or b""
    d = [i for i in range(0, min(len(a), len(b)), 4) if a[i:i + 4] != b[i:i + 4]]
    return {"pct": r.get("pct"), "text": len(a), "retail": len(b),
            "diffs": len(d) + abs(len(a) - len(b)) // 4,
            "first": [hex(x) for x in d[:8]], "reloc": r.get("reloc_equal"),
            "obj": str(obj)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("base")
    ap.add_argument("--sub", nargs=2, action="append", default=[])
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--tag", default="t")
    args = ap.parse_args(argv)
    module = args.unit.rpartition(":")[0] or "main"
    flags = args.flag or ["-O4,p"]
    flags = M.with_module_flags(module, flags)
    text = Path(args.base).read_text()
    for old, new in args.sub:
        old = old.encode().decode("unicode_escape")
        new = new.encode().decode("unicode_escape")
        if old not in text:
            print(f"NOT FOUND: {old!r}")
            return 2
        text = text.replace(old, new, 1)
    src = WORK / f"{args.unit.replace(':', '__')}.{args.tag}.c"
    src.parent.mkdir(parents=True, exist_ok=True)
    src.write_text(text)
    r = score(args.unit, src, args.compiler, flags, args.tag)
    print(r)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
