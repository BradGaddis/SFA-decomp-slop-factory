#!/usr/bin/env python3
"""w_big2_shapes: try a list of source shapes for one site, report which one
zeroes the diff.  The unit of work is a *site*, not a file: one wrong statement
in a 2.5 KB body is one word, and the shapes that fix it are enumerated here.

    python3 tools/w_big2_shapes.py --unit mbg0:fn_19_51A4 --base /var/tmp/w_big2/try/51a4.base.c \
        --old 'n = 0;\n    j = n;' --file /var/tmp/w_big2/shapes/51a4.txt
"""
from __future__ import annotations
import argparse, json, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

WORK = Path("/var/tmp/w_big2/try")


def measure(module: str, stem: str, obj: Path) -> tuple[int, int, list[int]]:
    retail = M.unit_paths(module, stem)["retail"]
    a = M.section_bytes(obj).get(".text") or b""
    b = M.section_bytes(Path(retail)).get(".text") or b""
    d = [i for i in range(0, min(len(a), len(b)), 4) if a[i:i + 4] != b[i:i + 4]]
    return len(d) + abs(len(a) - len(b)) // 4, len(a), d


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--base", required=True)
    ap.add_argument("--old", required=True)
    ap.add_argument("--file", required=True,
                    help="JSON array of shapes, or one \\\\n-escaped shape per line")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[])
    args = ap.parse_args(argv)
    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    flags = M.with_module_flags(module, args.flag or ["-O4,p"])
    base = Path(args.base).read_text()
    old = args.old.encode().decode("unicode_escape")
    if base.count(old) != 1:
        print(f"old text occurs {base.count(old)} times; make it unique")
        return 2
    obj = WORK / f"{module}__{stem}.shape.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    best = None
    raw = Path(args.file).read_text()
    if raw.lstrip().startswith("["):
        shapes = json.loads(raw)
    else:
        shapes = [ln for ln in raw.splitlines() if ln.strip() and not ln.lstrip().startswith("#")]
    for i, line in enumerate(shapes):
        if not line.strip():
            continue
        new = line.encode().decode("unicode_escape")
        src = WORK / f"{module}__{stem}.shape{i}.c"
        src.write_text(base.replace(old, new, 1))
        ok, log = M.build(src, obj, args.compiler, flags)
        if not ok:
            print(f"[{i:2d}] COMPILE-FAIL  {line[:70]}")
            continue
        n, size, d = measure(module, stem, obj)
        print(f"[{i:2d}] diff={n:4d} size={size:5d} first={[hex(x) for x in d[:5]]}  {line[:70]}")
        if best is None or n < best[0]:
            best = (n, i, line, src)
    if best:
        print(f"\nBEST [{best[1]}] diff={best[0]}  {best[2]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
