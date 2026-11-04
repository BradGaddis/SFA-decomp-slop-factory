#!/usr/bin/env python3
"""w_m4b_score.py - compile+score one candidate and print the retail/candidate
word diff in the two forms a host reconstruction needs.

    python3 tools/w_m4b_score.py m4:fn_8_9114 /var/tmp/w_m4b/cand/fn_8_9114.c
    python3 tools/w_m4b_score.py m4:fn_8_9114 <src> --words 40
    python3 tools/w_m4b_score.py <dir>            # every *.c in a directory

Prints lint, pct, reloc_equal, section equality and then, on request, the first
differing word plus an alignment-aware edit-group list (so a single missing
instruction reads as 1 group, not as every later word).
"""
from __future__ import annotations

import argparse
import difflib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
import match as M  # noqa: E402

FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0"]
TMP = Path("/var/tmp/w_m4b/tmp")
TMP.mkdir(parents=True, exist_ok=True)


def stream(path: Path) -> list[str]:
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "-r", "--section=.text",
               str(path)])
    out: list[str] = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            try:
                bytes.fromhex(p[1].replace(" ", ""))
            except ValueError:
                continue
            out.append(re.sub(r"<[^>]*>", "", p[2].strip()).strip())
        elif len(p) >= 2 and p[0].strip().endswith(":") and "R_PPC" in p[-1]:
            if out:
                out[-1] += "   [" + p[-1].strip() + "]"
    return out


def score(unit: str, src: Path, words: int = 0, compiler: str | None = None,
          flags: list[str] | None = None) -> bool:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = prepare_candidate(unit, str(src), compiler, flags or FLAGS)
    if not out.get("built"):
        print(f"{unit}: COMPILE FAIL\n{(out.get('error') or '')[-1200:]}")
        return False
    sc = out["score"]
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    a, b = M.section_bytes(Path(out["obj"])), M.section_bytes(retail)
    sections_ok = all(a.get(k) == b.get(k) for k in set(a) | set(b))
    pct = sc.get("pct") or 0.0
    ok = sections_ok and sc.get("reloc_equal") and abs(pct - 100.0) < 1e-9
    print(f"{unit}: {pct:.2f}%  reloc_equal={sc.get('reloc_equal')}  "
          f"sections={'match' if sections_ok else 'DIFF'}  "
          f"{'ACCEPT' if ok else 'drop'}")
    if not sections_ok:
        for k in sorted(set(a) | set(b)):
            if a.get(k) != b.get(k):
                print(f"   section {k}: cand {len(a.get(k) or b'')} B, "
                      f"retail {len(b.get(k) or b'')} B")
    if words:
        ca, rb = stream(Path(out["obj"])), stream(retail)
        print(f"   words: candidate {len(ca)}, retail {len(rb)}")
        if words < 0:
            lo, hi = 0, -words
            for i in range(min(hi, max(len(ca), len(rb)))):
                a_ = ca[i] if i < len(ca) else ""
                b_ = rb[i] if i < len(rb) else ""
                mark = "  " if a_ == b_ else "! "
                print(f"   {mark}{i:4d} {a_:34s} | {b_}")
        first = sc.get("first_diff")
        print(f"   first_diff word index: {first}")
        sm = difflib.SequenceMatcher(a=ca, b=rb, autojunk=False)
        groups = 0
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                continue
            groups += 1
            if groups > words:
                print("   ...")
                break
            print(f"   [{tag}] cand {i1}:{i2} retail {j1}:{j2}")
            for k in range(i1, min(i2, i1 + 6)):
                print(f"      - {k:4d} {ca[k]}")
            for k in range(j1, min(j2, j1 + 6)):
                print(f"      + {k:4d} {rb[k]}")
        print(f"   edit groups: {groups}")
    return ok


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src", nargs="?")
    ap.add_argument("--words", type=int, default=0)
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default="")
    a = ap.parse_args()
    flags = a.flags.split() if a.flags else None
    if a.src is None:
        d = Path(a.unit)
        good = []
        for c in sorted(d.glob("*.c")) + sorted(d.glob("*.cp")):
            if score(f"m4:{c.stem}", c, a.words, a.compiler, flags):
                good.append(c.stem)
        print(f"\nready: {len(good)} -> {' '.join(good)}")
        return 0
    return 0 if score(a.unit, Path(a.src), a.words, a.compiler, flags) else 1


if __name__ == "__main__":
    sys.exit(main())
