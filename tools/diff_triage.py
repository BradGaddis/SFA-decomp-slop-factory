#!/usr/bin/env python3
"""Triage an aligned retail-vs-candidate diff into BRANCH-TARGET NOISE vs STRUCTURE.

`ccdiff.py` reports "N blocks / M words off". Most of those blocks are branch
instructions whose displacement moved because ONE word was inserted earlier in the
function: fixing them is not work. The work is the handful of blocks whose opcode or
non-target operand actually differs. This tool separates the two so a lane (or the
candidate factory) can rank near-misses by REAL residual size instead of by the
cascade it causes.

    python3 tools/diff_triage.py main:fn_801840E0 scratch/w.c --post all
    python3 tools/diff_triage.py mb10a:fn_18_2D0C w.c --compiler GC/1.3 \
        --flags "-O4,p -opt nocse" --post all --json

Exit 0 when the streams are identical, 1 when structure remains, 2 when it does not
compile. Every measurement goes through relift.measure, the installer's own path.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import relift as R  # noqa: E402
from wdiff import words  # noqa: E402

import difflib  # noqa: E402

BRANCH = re.compile(r"^(b|ba|bl|bla|bc|bcl|beq|bne|blt|bge|bgt|ble|bso|bns|bun|"
                    r"bdnz|bdz|bf|bt|b[0-9]|crnot|crnor)")
TARGET = re.compile(r"<[^>]*>")


def is_branch_target_only(rlist, clist) -> bool:
    if len(rlist) != len(clist) or not rlist:
        return False
    for (rm, ro), (cm, co) in zip(rlist, clist):
        if rm != cm or not BRANCH.match(rm):
            return False
        if TARGET.sub("T", ro) != TARGET.sub("T", co):
            return False
    return True


def nonbranch(seq):
    """Drop branch instructions: their displacement moves with any insertion, so a
    block that pairs them with real work is pure cascade. Control-flow shape is
    reported separately as a branch-count delta."""
    return [x for x in seq if not BRANCH.match(x[0])]


def parse(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None)
    ap.add_argument("--post", default="all")
    ap.add_argument("--json", action="store_true")
    return ap.parse_args(argv)


def main(argv) -> int:
    a = parse(argv)
    src = Path(a.source)
    if not src.is_absolute():
        src = ROOT / src
    if not src.is_file():
        print(f"source missing: {src}", file=sys.stderr)
        return 2
    compiler, flags = a.compiler, a.flags.split() if a.flags else None
    if compiler is None or flags is None:
        sys.path.insert(0, str(ROOT / "tools" / "mcp"))
        from handlers.lanes import resolve_recipe  # noqa: PLC0415

        module, _, stem = a.unit.rpartition(":")
        rc, rf = resolve_recipe(module or "main", stem or a.unit, compiler, flags)
        compiler = compiler or rc
        flags = flags or list(rf)
    m = R.measure(a.unit, src, compiler, flags, a.post, seq=True)
    if not m.get("built"):
        print(f"NOT BUILT: {m.get('why')}", file=sys.stderr)
        return 2
    module, _, stem = a.unit.rpartition(":")
    retail = M.unit_paths(module or "main", stem)["retail"]
    rw, cw = words(retail), words(Path(m["obj"]))
    rb, cb = nonbranch(rw), nonbranch(cw)
    sm = difflib.SequenceMatcher(a=rb, b=cb, autojunk=False)
    noise, structure = [], []
    for kind, i1, i2, j1, j2 in sm.get_opcodes():
        if kind == "equal":
            continue
        rlist, clist = rb[i1:i2], cb[j1:j2]
        row = {
            "kind": kind,
            "retail_off": f"0x{i1 * 4:X}",
            "cand_off": f"0x{j1 * 4:X}",
            "retail": [f"{mn} {op}".strip() for mn, op in rlist],
            "cand": [f"{mn} {op}".strip() for mn, op in clist],
        }
        (noise if is_branch_target_only(rlist, clist) else structure).append(row)
    from collections import Counter  # noqa: PLC0415

    def norm(seq):
        # registers are the allocator's business: fold them for the multiset test so a
        # pure colouring difference is not reported as a semantic one.
        return [re.sub(r"\br\d+\b", "r#", re.sub(r"\bf\d+\b", "f#", f"{mn} {op}"))
                for mn, op in seq]

    rms, cms = Counter(norm(rb)), Counter(norm(cb))
    out = {
        "unit": a.unit,
        "multiset_equal": rms == cms,
        "multiset_only_retail": [f"{k} x{v}" for k, v in (rms - cms).items()],
        "multiset_only_cand": [f"{k} x{v}" for k, v in (cms - rms).items()],
        "retail_words": len(rw),
        "cand_words": len(cw),
        "seq_exact": m.get("seq_exact"),
        "size_equal": len(rw) == len(cw),
        "branch_words_retail": len(rw) - len(rb),
        "branch_words_cand": len(cw) - len(cb),
        "aligned_blocks": len(noise) + len(structure),
        "branch_target_only_blocks": len(noise),
        "structural_blocks": len(structure),
        "structural_words": sum(max(len(b["retail"]), len(b["cand"])) for b in structure),
        "structure": structure[:60],
        "compiler": compiler,
        "flags": flags,
        "post": a.post,
    }
    if a.json:
        print(json.dumps(out, indent=1))
    else:
        print(f"{a.unit}: {len(rw)}/{len(cw)} words  seq={out['seq_exact']}  "
              f"branches r{out['branch_words_retail']}/c{out['branch_words_cand']}  "
              f"NON-BRANCH residual: {out['structural_words']} words in "
              f"{len(structure)} block(s)  multiset_equal={out['multiset_equal']}")
        if not out["multiset_equal"]:
            print(f"  retail-only: {out['multiset_only_retail'][:8]}")
            print(f"  cand-only  : {out['multiset_only_cand'][:8]}")
        for b in structure[:40]:
            print(f"  {b['retail_off']:>8} {b['kind']:<8} "
                  f"- {'; '.join(b['retail'])[:70]}")
            print(f"  {'':>8} {'':<8} + {'; '.join(b['cand'])[:70]}")
    return 0 if not structure else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
