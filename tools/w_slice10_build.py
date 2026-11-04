#!/usr/bin/env python3
"""w_slice10 helper: compile one candidate at a stable path and show the full word diff.

    python3 tools/w_slice10_build.py main:fn_801B018C /var/tmp/w_slice10/src/fn_801B018C.c \
        --compiler GC/1.3 --flags -O4,p [--tail 200] [--quiet]

Nothing here is authoritative: `unit_sections.py` remains the acceptance test. This tool exists
to make iteration cheap - one build, one aligned dump of every differing word, and the
relocation lists side by side, so a fix is one glance away instead of a re-run per hypothesis.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

OUT = Path("/var/tmp/w_slice10/obj")


def resolve_recipe(unit: str, compiler: str | None, flags: str | None):
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    mw = json.loads((ROOT / "config/GF7E01/unit_mw.json").read_text())
    fl = json.loads((ROOT / "config/GF7E01/unit_flags.json").read_text())
    comp = compiler or mw.get(f"{module}:{stem}") or mw.get(stem) or "GC/1.3"
    if flags:
        import re
        raw: list[str] = []
        for chunk in re.split(r",(?=-)", flags):
            for token in chunk.split():
                if "," in token and not re.fullmatch(r"-O\d+,[a-z]", token):
                    raw.extend(p for p in token.split(",") if p)
                else:
                    raw.append(token)
        opts = raw
    else:
        opts = list(fl.get(f"{module}:{stem}") or fl.get(stem) or ["-O4,p"])
    return module, stem, comp, opts


def insn_list(code: bytes) -> list[str]:
    try:
        from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
    except Exception:
        return []
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.detail = False
    md.skipdata = True
    return [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(code, 0)]


def relocs(obj: Path) -> list[str]:
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-r", str(obj)]).stdout
    rows = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1].startswith("R_PPC"):
            rows.append(f"{parts[0]} {parts[1]} {parts[2]}")
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None)
    ap.add_argument("--tail", type=int, default=400)
    ap.add_argument("--quiet", action="store_true")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)

    module, stem, comp, opts = resolve_recipe(a.unit, a.compiler, a.flags)
    OUT.mkdir(parents=True, exist_ok=True)
    obj = OUT / f"{module}__{stem}.o"
    if obj.exists():
        obj.unlink()
    ok, log = M.build(Path(a.source), obj, comp, opts)
    if not ok:
        print(f"BUILD FAILED ({comp} {opts})\n{log[-2000:]}")
        return 1
    retail = M.unit_paths(module, stem)["retail"]
    score = M.score(module, stem, obj)
    sec_a, sec_b = M.section_bytes(obj), M.section_bytes(retail)
    sec_bad = {k: (len(sec_a.get(k) or b""), len(sec_b.get(k) or b""))
               for k in sorted(set(sec_a) | set(sec_b)) if sec_a.get(k) != sec_b.get(k)}
    ca, cb = sec_a.get(".text", b""), sec_b.get(".text", b"")
    ia, ib = insn_list(ca), insn_list(cb)
    ndiff = 0
    if len(ia) == len(ib) and ca != cb:
        ndiff = sum(1 for x, y in zip(ia, ib) if x != y)
    ra, rb = relocs(obj), relocs(retail)
    if a.json:
        print(json.dumps({"compiler": comp, "flags": opts, "pct": score.get("pct"),
                          "reloc_equal": score.get("reloc_equal"),
                          "sections_differ": {k: list(v) for k, v in sec_bad.items()},
                          "insn_differ": ndiff, "obj": str(obj)}))
        return 0
    print(f"{a.unit}  {comp} {' '.join(opts)}  pct={score.get('pct'):.2f} "
          f"reloc_equal={score.get('reloc_equal')} text={len(ca)}/{len(cb)} insn_diff={ndiff}")
    if sec_bad:
        print("sections: " + ", ".join(f"{k} {v[0]}B vs {v[1]}B" for k, v in sec_bad.items()))
    if ra != rb:
        print("--- relocations differ ---")
        for i in range(max(len(ra), len(rb))):
            x = ra[i] if i < len(ra) else ""
            y = rb[i] if i < len(rb) else ""
            print(("  " if x == y else "* ") + f"{x:<40} | {y}")
    if not a.quiet and len(ia) == len(ib):
        shown = 0
        for i, (x, y) in enumerate(zip(ia, ib)):
            if x != y:
                print(f"@{i*4:04x} cand: {x:<40} retail: {y}")
                shown += 1
                if shown >= a.tail:
                    print(f"... ({ndiff - shown} more)")
                    break
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
