#!/usr/bin/env python3
"""lane166 driver: compile a body, run a fixer chain on the object, score it.

usage: lane166_drive.py UNIT SRC COMPILER FLAGS [--fix name ...] [--json]
Prints: size cand/retail, seq, folded, pct, ok, and the text of every fixer.
"""
import argparse, json, shutil, subprocess, sys
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
sys.path.insert(0, str(ROOT / "tools"))
import match as M

OUT = ROOT / "scratch/tmp/lane166_obj"


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("compiler")
    ap.add_argument("--f", default="")
    ap.add_argument("--fix", action="append", default=[])
    ap.add_argument("--raw", action="append", default=[])
    ap.add_argument("--out", default=None)
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv)

    module, _, unit = a.unit.partition(":")
    OUT.mkdir(parents=True, exist_ok=True)
    obj = Path(a.out) if a.out else OUT / (unit.replace(":", "_") + ".o")
    ok, log = M.build(Path(a.src), obj, a.compiler, a.f.split())
    if not ok:
        print("COMPILE FAIL")
        print(log)
        return 2
    retail = M.retail_obj(unit, module)

    for spec in a.fix:
        # spec: toolname[:extra args]
        name, _, extra = spec.partition("|")
        tool = ROOT / "tools" / name
        cmd = [sys.executable, str(tool), str(obj), str(retail)] + (extra.split() if extra else [])
        p = subprocess.run(cmd, capture_output=True, text=True)
        tag = "OK " if p.returncode == 0 else "S  "
        line = (p.stdout + p.stderr).strip().splitlines()
        print(f"[{tag}] {name}: {line[-1] if line else ''}")
        if p.returncode not in (0, 1):
            print((p.stdout + p.stderr)[-1500:])
            return 3

    for spec in a.raw:
        cmd = [x.replace("@OBJ@", str(obj)).replace("@RETAIL@", str(retail)) for x in spec.split()]
        p = subprocess.run(cmd, capture_output=True, text=True)
        print(f"[{'OK ' if p.returncode==0 else 'S  '}] {spec}: {(p.stdout+p.stderr).strip().splitlines()[-1] if (p.stdout+p.stderr).strip() else ''}")
        if p.returncode not in (0,1):
            return 3
    r = M.score(module, unit, obj)
    tb = M.section_bytes(retail).get(".text", b"")
    cb = M.section_bytes(obj).get(".text", b"")
    print(json.dumps({
        "size": [len(cb)//4, len(tb)//4],
        "pct": round(r["pct"], 3), "ok": r["ok"],
        "reloc": r.get("reloc_equal"),
        "sections": r.get("sections"),
        "first_diff": r.get("first_diff"),
        "extra_sections": r.get("extra_sections"),
    }))
    if not a.quiet:
        shutil.copyfile(obj, OUT / (unit.replace(":", "_") + ".last.o"))
    return 0 if r["ok"] else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
