#!/usr/bin/env python3
"""Score one joined-TU source and blame the first divergences, member by member.

`tu_join.py --score` prices a cluster (one source, concatenated retail `.text`)
but never says which line to change. This tool compiles the same source, then
aligns the candidate words against the retail concatenation with a longest
common subsequence over 4-byte instructions, so an insertion or deletion is
reported as one block instead of desynchronising the rest of the function.

    python3 tools/w_tujoin_diff.py --units main:a,main:b --source tu.c \
        --compiler GC/2.6 --flags "-Cpp_exceptions on" --name myprobe
    python3 tools/w_tujoin_diff.py --units ... --source tu.c --sections

`--sections` additionally compares every allocatable section of the candidate
with the union of the members' retail sections, which is what `unit_sections.py`
does for a single unit and what the installer checks for a join.
"""
from __future__ import annotations

import argparse
import difflib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

try:
    from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs
except Exception:  # pragma: no cover - optional
    Cs = None

OUT = ROOT / "build" / "scratch" / "tujoin"


def disasm(code: bytes) -> list[str]:
    if Cs is None:
        return ["%08X" % int.from_bytes(code[i:i + 4], "big")
                for i in range(0, len(code) - 3, 4)]
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.detail = False
    md.skipdata = True
    return [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(code, 0)]


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - 3, 4)]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="")
    ap.add_argument("--name", default="probe")
    ap.add_argument("--limit", type=int, default=8)
    ap.add_argument("--context", type=int, default=2)
    ap.add_argument("--sections", action="store_true")
    ap.add_argument("--relocs", action="store_true")
    ap.add_argument("--symbols", action="store_true")
    ap.add_argument("--summary", action="store_true")
    a = ap.parse_args(argv)

    units = [u if ":" in u else f"main:{u}" for u in a.units.split(",")]
    module = units[0].rpartition(":")[0] or "main"
    stems = [u.rpartition(":")[2] for u in units]
    flags = a.flags.split() if a.flags else []
    obj = OUT / f"{module}__{a.name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(Path(a.source), obj, a.compiler, flags)
    if not ok:
        print("COMPILE FAIL\n" + (log or "")[-3000:])
        return 2
    sections = M.section_bytes(obj)
    got = sections.get(".text", b"")
    want = b"".join(M.section_bytes(M.unit_paths(module, s)["retail"]).get(".text", b"")
                    for s in stems)
    print(f"candidate {len(got)}B  retail {len(want)}B")
    if got == want:
        print("TEXT EXACT")
    g, w = words(got), words(want)
    sm = difflib.SequenceMatcher(a=w, b=g, autojunk=False)
    gd, wd = disasm(got), disasm(want)
    shown = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        if shown >= a.limit:
            print("  ...")
            break
        shown += 1
        print(f"  @0x{i1 * 4:04X} {tag}: retail {i2 - i1} word(s), candidate {j2 - j1}")
        lo = max(0, i1 - a.context)
        for k in range(lo, min(len(wd), i2 + a.context)):
            mark = " " if i1 <= k < i2 else "="
            c = gd[k + (j1 - i1)] if 0 <= k + (j1 - i1) < len(gd) else ""
            print(f"    {mark} {i1 * 4 + (k - i1) * 4 if False else k * 4:04X} "
                  f"retail {wd[k]:44s} cand {c}")
    if a.symbols:
        mine = {n for n, b, k, s in M.obj_symbol_table(obj) if b != "LOCAL"}
        ref = set()
        for stem in stems:
            ref |= {n for n, b, k, s in M.obj_symbol_table(
                M.unit_paths(module, stem)["retail"]) if b != "LOCAL"}
        print(f"SYMBOLS {'EXACT' if mine == ref else 'DIFFER'} "
              f"(cand {len(mine)}, retail {len(ref)})")
        for n in sorted(ref - mine):
            print("  retail only  ", n)
        for n in sorted(mine - ref):
            print("  cand only    ", n)
    if a.relocs:
        mine = M.reloc_list(obj)
        ref = []
        cum: dict[str, int] = {}
        for stem in stems:
            obj_r = M.unit_paths(module, stem)["retail"]
            sect = M.section_bytes(obj_r)
            for sec, off, typ, sym in M.reloc_list(obj_r):
                target = sec[len(".rela"):] if sec.startswith(".rela") else sec
                ref.append((sec, f"{int(off, 16) + cum.get(target, 0):08x}", typ, sym))
            for name, body in sect.items():
                cum[name] = cum.get(name, 0) + len(body)
        if sorted(mine) == sorted(ref):
            print(f"RELOCS EXACT ({len(mine)})")
        else:
            only_ref = [r for r in ref if r not in mine]
            only_mine = [r for r in mine if r not in ref]
            print("RELOCS DIFFER")
            for r in only_ref[:12]:
                print("  retail only  ", r)
            for r in only_mine[:12]:
                print("  cand only    ", r)
    if a.sections:
        print("sections:")
        for sec in sorted(set(sections) | {".text"}):
            mine = sections.get(sec, b"")
            ref = b"".join(M.section_bytes(M.unit_paths(module, s)["retail"]).get(sec, b"")
                           for s in stems)
            if not mine and not ref:
                continue
            print(f"  {sec:14s} cand {len(mine):6d}  retail {len(ref):6d}  "
                  f"{'ok' if mine == ref else 'DIFF'}")
    return 0 if got == want else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
