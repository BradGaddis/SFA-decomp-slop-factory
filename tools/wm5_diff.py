#!/usr/bin/env python3
"""w_main5: compile one candidate at a recipe and print the first diverging words.

    python3 tools/wm5_diff.py main:fn_X /var/tmp/w_main5/u/fn_X/a.c GC/2.6 '["-opt","nopropagation"]'

This is `tools/insn_diff.py` without the argument problem: an mwcc flag starts with '-', so
argparse's nargs='*' cannot carry it. Here the flag set is passed as one JSON list, which is
also what a manifest stores, so the exact recipe that a wave scores is the recipe it prints.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

def main(argv: list[str]) -> int:
    spec, src, comp = argv[0], argv[1], argv[2]
    flags = json.loads(argv[3]) if len(argv) > 3 else []
    module, _, unit = spec.rpartition(":")
    module = module or "main"
    work = Path("/var/tmp/w_main5/diff")
    work.mkdir(parents=True, exist_ok=True)
    obj = work / f"{unit}.o"
    retail = M.unit_paths(module, unit)["retail"]
    ok, log, used = M.build_like_install(Path(src), obj, comp, M.with_module_flags(module, flags), retail)
    if not ok:
        print("COMPILE FAILED", log[-800:])
        return 2
    r = M.score(module, unit, obj, retail)
    tb = M.section_bytes(retail).get(".text", b"")
    cb = M.section_bytes(obj).get(".text", b"")
    print(f"pct={r['pct']:.2f} size={len(cb)}/{len(tb)} reloc={r.get('reloc_equal')} "
          f"extra={r.get('extra_sections')} flags={used}")
    try:
        from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
        md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)

        def dis(b):
            return [f"{i.mnemonic} {i.op_str}" for i in md.disasm(b, 0)]
    except Exception:
        def dis(b):
            out = []
            for i in range(0, len(b), 4):
                out.append(b[i:i + 4].hex())
            return out
    td, cd = dis(tb), dis(cb)
    n = 0
    limit = int(argv[4]) if len(argv) > 4 else 30
    for i in range(max(len(td), len(cd))):
        t = td[i] if i < len(td) else "-"
        c = cd[i] if i < len(cd) else "-"
        if t != c:
            print(f"{i*4:#06x} R {t:34s} C {c}")
            n += 1
            if n >= limit:
                break
    return 0 if r.get("ok") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
