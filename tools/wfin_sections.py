#!/usr/bin/env python3
"""w_sdkfin: why a text-exact candidate is not installable (sections + relocations)."""
from __future__ import annotations
import argparse, json, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
import match as M  # noqa: E402


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="+")
    ap.add_argument("--dir", default="/var/tmp/w_sdkfin/fin")
    a = ap.parse_args(argv)
    fin = {r["unit"]: r for r in json.load(open("/var/tmp/w_sdkfin/finish.json"))}
    for unit in a.units:
        stem = unit.split(":")[-1]
        r = fin.get(unit) or fin.get(f"main:{stem}")
        src = Path(a.dir) / f"{stem}.c"
        obj = Path(a.dir) / f"{stem}_dbg.o"
        retail = M.unit_paths("main", stem)["retail"]
        flags = list(r.get("flags") or ["-O4,p"])
        comp = r.get("compiler") or "GC/1.2.5n"
        ok, log = M.build(src, obj, comp, flags)
        print(f"===== {unit} build={ok}")
        if not ok:
            print(log[-600:]); continue
        cb, rb = M.section_bytes(obj), M.section_bytes(retail)
        for sec in sorted(set(cb) | set(rb)):
            a_, b_ = cb.get(sec), rb.get(sec)
            if a_ == b_:
                continue
            print(f"  {sec:10} cand={None if a_ is None else len(a_)} "
                  f"retail={None if b_ is None else len(b_)}")
            if sec.startswith(".rela"):
                ca = M.relocations(obj).get(sec[6:], [])
                ra = M.relocations(retail).get(sec[6:], [])
                for x in ca:
                    if x not in ra:
                        print("    cand-only ", x)
                for x in ra:
                    if x not in ca:
                        print("    retail-only", x)
            elif a_ is not None and b_ is not None and len(a_) <= 64:
                print("    cand  ", a_.hex())
                print("    retail", b_.hex())
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
