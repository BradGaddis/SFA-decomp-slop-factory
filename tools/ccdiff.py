#!/usr/bin/env python3
"""Aligned retail-vs-candidate instruction diff: the tight authoring loop.

`wdiff.py` compares by index, which falls apart the moment one word is inserted: every later
word reads as different and a lane chasing a 3-word residual sees 200. This tool aligns the
two instruction streams (difflib over (mnemonic, operands)) and prints only the blocks that
do not match, so an inserted/deleted word shows up as ONE block instead of a cascade.

Defects #1012 / #1021: every lane brief named `tools/ccdiff.py` as the ~0.4 s aligned diff
and the file did not exist, so each lane wrote its own aligner. This is that aligner, and it
takes the command line the brief and the `tool` table already advertise:

    python3 tools/ccdiff.py m8:fn_11_13240 scratch/work/body.c
    python3 tools/ccdiff.py m8:fn_11_13240 body.c GC/1.3 -O4,p -sdata 0 -sdata2 0
    python3 tools/ccdiff.py m8:fn_11_13240 body.c --mask regs --max 20
    python3 tools/ccdiff.py m8:fn_11_13240 body.c --json

Exit status: 0 when the aligned streams are identical (i.e. the body is worth installing),
1 when they differ, 2 when the body did not compile. Everything is measured through
`relift.measure`, so the object and the pct are the installer's own.
"""
from __future__ import annotations

import argparse
import difflib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import relift as R  # noqa: E402
from wdiff import words  # noqa: E402

# `addi r3,r31,8` -> `addi #,#,8` : the register home is what a colour/allocator residual
# changes, and it is the single most common "different but the same shape" pair. Masking it
# turns a 40-block colour cascade into the handful of real structural blocks.
REG = re.compile(r"\br(\d+)\b")
FPR = re.compile(r"\bf(\d+)\b")
CR = re.compile(r"\bcr(\d)\b")


def mask_ops(ops: str, regs: bool, fpr: bool, cr: bool) -> str:
    if regs:
        ops = REG.sub("r#", ops)
    if fpr:
        ops = FPR.sub("f#", ops)
    if cr:
        ops = CR.sub("cr#", ops)
    return ops


def masked(seq, regs: bool, fpr: bool, cr: bool):
    if not (regs or fpr or cr):
        return seq
    return [(mn, mask_ops(op, regs, fpr, cr)) for mn, op in seq]


def split_args(argv: list[str]) -> tuple[list[str], list[str]]:
    """Accept the brief's positional form: UNIT SRC [COMPILER] [FLAGS...].

    A lane that copies the brief must not have to rewrite its command, and a lane that
    wants the full spelling uses the flags. Anything starting with '-' is a flag; the first
    bare token after the source is the compiler when it looks like one (GC/1.3, GC/2.0...).
    """
    if "--" in argv:
        i = argv.index("--")
        return argv[:i], argv[i + 1:]
    head, tail = [], []
    for tok in argv:
        if tok.startswith("-") or re.match(r"^GC/\d", tok):
            tail.append(tok)
        else:
            head.append(tok)
    return head, tail


def parse(argv: list[str]):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None,
                    help="override the recipe; otherwise positional flags after SRC are used")
    ap.add_argument("--post", default="",
                    help="post chain to apply before diffing ('' = none, 'all' = registered)")
    ap.add_argument("--mask", default="",
                    help="comma list of regs,fpr,cr to mask before aligning")
    ap.add_argument("--context", type=int, default=0,
                    help="matching words to show around each block")
    ap.add_argument("--max", type=int, default=40, help="max differing blocks to print")
    ap.add_argument("--multiset", action="store_true",
                    help="print the register-masked instruction-multiset delta "
                         "(cand-minus-retail and retail-minus-cand) instead of the block diff; "
                         "this is what names the extra statements when the candidate is BIGGER")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--quiet", action="store_true", help="summary line only")
    a, extra = ap.parse_known_args(argv)
    flags: list[str] = []
    if a.flags:
        flags = a.flags.split()
    else:
        # The brief's form: `ccdiff.py UNIT SRC GC/1.3 -O4,p -sdata 0 -sdata2 0`. Everything
        # argparse did not claim is the compiler and/or the raw flag list.
        for tok in extra:
            if re.match(r"^GC/\d", tok) and a.compiler is None:
                a.compiler = tok
            else:
                flags.append(tok)
    if a.compiler is None:
        a.compiler = "GC/1.3"
    if not flags:
        # DEFECT #1174: the fallback was the REL-module memory model ('-sdata 0 -sdata2 0'),
        # which for a MAIN unit rewrites every sda21 global load as lis+lfs and makes a good
        # body look wrong (and vice versa). Use the unit's registered recipe, the same one
        # unit_sections/unit_diff measure with.
        try:
            import sys as _sys  # noqa: PLC0415

            _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
            from handlers.lanes import resolve_recipe as _rr  # noqa: PLC0415

            _mod, _, _stem = a.unit.rpartition(":")
            _comp, _opts = _rr(_mod or "main", _stem or a.unit, None, None)
            if _opts:
                a.compiler = a.compiler if a.compiler != "GC/1.3" else (_comp or a.compiler)
                flags = list(_opts)
                a.flags_source = "registered recipe"
        except Exception:  # noqa: BLE001 - fall through to the old default
            pass
        if not flags:
            flags = ["-O4,p", "-sdata", "0", "-sdata2", "0"]
            a.flags_source = "fallback (REL memory model)"
    a.flag_list = flags
    return a


def main() -> int:
    a = parse(sys.argv[1:])
    src = Path(a.source)
    if not src.is_absolute():
        src = ROOT / src
    if not src.is_file():
        print(f"source missing: {src}", file=sys.stderr)
        return 2
    m = R.measure(a.unit, src, a.compiler, a.flag_list, a.post, seq=True)
    if not m.get("built"):
        # DEFECT #1299: with --json a body that does not compile printed a plain-text banner, so
        # any caller doing json.loads(stdout) died with a JSONDecodeError on exactly the rows it
        # most needed to see. The --json contract is "always one JSON object on stdout".
        if a.json:
            print(json.dumps({"unit": a.unit, "built": False, "identical": False,
                              "why": m.get("why"),
                              "report": (m.get("report") or "")[-3000:],
                              "compiler": a.compiler, "flags": a.flag_list,
                              "post": a.post}, indent=1))
            return 2
        print(f"NOT BUILT: {m.get('why')}", file=sys.stderr)
        print((m.get("report") or "")[-3000:], file=sys.stderr)
        return 2
    module, _, stem = a.unit.rpartition(":")
    retail = M.unit_paths(module or "main", stem)["retail"]
    rw, cw = words(retail), words(Path(m["obj"]))

    seq = folded = size_equal = None
    try:
        import body_report as _BR  # noqa: PLC0415

        mt = _BR.metrics(Path(m["obj"]), retail)
        seq, folded, size_equal = (mt.get("seq_exact"), mt.get("folded_exact"),
                                   mt.get("size_equal"))
    except Exception:  # noqa: BLE001 - the block diff is still the answer
        pass

    want = {s.strip() for s in a.mask.split(",") if s.strip()}
    # DEFECT #1278: every lane brief tells the lane to "find the extra statements first
    # (multiset delta)" when the candidate is bigger than retail, and the aligned diff hides a
    # 16-word excess inside 49 replace-blocks. Mask registers by default in this mode: the
    # question is which instructions are surplus, not which register holds them.
    if a.multiset and not want:
        want = {"regs", "fpr"}
    key_r, key_c = masked(rw, "regs" in want, "fpr" in want, "cr" in want), masked(
        cw, "regs" in want, "fpr" in want, "cr" in want)

    sm = difflib.SequenceMatcher(a=key_r, b=key_c, autojunk=False)
    blocks = [op for op in sm.get_opcodes() if op[0] != "equal"]
    diff_words = sum(max(i2 - i1, j2 - j1) for _, i1, i2, j1, j2 in blocks)
    raw_equal = rw == cw

    summary = {
        "unit": a.unit, "retail_words": len(rw), "cand_words": len(cw),
        "pct": m.get("pct"), "seq_exact": seq, "folded_exact": folded,
        "size_equal": size_equal, "identical": raw_equal,
        "aligned_blocks": len(blocks), "diff_words": diff_words,
        "compiler": a.compiler, "flags": a.flag_list, "post": a.post,
        "flags_source": getattr(a, "flags_source", "caller"),
        "pct_means": "positional (fixed-offset); rank on seq_exact/folded_exact",
    }

    if a.multiset:
        from collections import Counter

        cr, cc = Counter(key_r), Counter(key_c)
        surplus = cc - cr      # instructions the candidate has and retail does not
        missing = cr - cc      # instructions retail has and the candidate does not
        out_r = [{"insn": k, "n": v} for k, v in
                 sorted(missing.items(), key=lambda kv: (-kv[1], kv[0]))]
        out_c = [{"insn": k, "n": v} for k, v in
                 sorted(surplus.items(), key=lambda kv: (-kv[1], kv[0]))]
        equal = not surplus and not missing and len(rw) == len(cw)
        if a.json:
            print(json.dumps({**summary, "multiset_equal": equal,
                              "cand_only": out_c, "retail_only": out_r,
                              "cand_only_words": sum(surplus.values()),
                              "retail_only_words": sum(missing.values()),
                              "mask": sorted(want)}, indent=1))
            return 0 if equal else 1
        print(f"{a.unit}: multiset {len(rw)} retail / {len(cw)} cand words  "
              f"seq={seq} folded={folded}  mask={sorted(want) or 'none'}  "
              f"[{a.compiler} {' '.join(a.flag_list)}"
              f"{(' post=' + a.post) if a.post else ''}]")
        if equal:
            print("MULTISET EQUAL: the two streams hold the same instructions "
                  "(a pure order/register difference)")
            return 0
        for label, rows in (("retail only", out_r), ("cand only", out_c)):
            print(f"## {label}  ({sum(r['n'] for r in rows)} word(s), "
                  f"{len(rows)} distinct)")
            for r in rows[:a.max]:
                print(f"   {r['n']:4d} x  {r['insn']}")
            if len(rows) > a.max:
                print(f"   ... {len(rows) - a.max} more distinct instruction(s) "
                      f"suppressed by --max")
        return 1

    if a.json:
        rows = [{"kind": k, "retail_index": i1, "retail_off": f"0x{i1 * 4:X}",
                 "cand_index": j1, "cand_off": f"0x{j1 * 4:X}",
                 "retail": [f"{mn} {op}".strip() for mn, op in rw[i1:i2]],
                 "cand": [f"{mn} {op}".strip() for mn, op in cw[j1:j2]]}
                for k, i1, i2, j1, j2 in blocks]
        print(json.dumps({**summary, "blocks": rows}, indent=1))
        return 0 if raw_equal else 1

    print(f"{a.unit}: retail {len(rw)} / cand {len(cw)} words  "
          f"pct={m.get('pct')} (positional - rank on seq/folded)  "
          f"seq={seq} folded={folded} size_equal={size_equal}  "
          f"[{a.compiler} {' '.join(a.flag_list)}"
          f"{(' post=' + a.post) if a.post else ''}"
          f"{(' flags=' + getattr(a, 'flags_source', '')) if getattr(a, 'flags_source', '') else ''}]")
    if raw_equal:
        # DEFECT #1176: this object is the POST-APPLIED one (relift.measure runs the registered
        # chain), so "install this body" was a claim about an object the raw body does not
        # produce. Say which object was equal and what the gate still has to agree to.
        print("IDENTICAL: the aligned streams are equal"
              + (" on the POST-APPLIED object (relift.measure ran the registered chain - "
                 "unit_sections(ok:true) is still the install verdict)"
                 if a.post else " (pass post='all' before treating this as an install verdict)"))
        return 0
    if a.quiet:
        print(f"-- {len(blocks)} block(s), {diff_words} word(s) off")
        return 1

    shown = 0
    for kind, i1, i2, j1, j2 in blocks:
        if shown >= a.max:
            print(f"... {len(blocks) - shown} more block(s) suppressed by --max")
            break
        shown += 1
        where = f"R 0x{i1 * 4:04X}/{i1}  C 0x{j1 * 4:04X}/{j1}"
        print(f"## {kind}  {where}")
        if a.context and i1:
            for k in range(max(0, i1 - a.context), i1):
                print(f"     R {k:5d}  {rw[k][0]:10s} {rw[k][1]}")
        for mn, op in rw[i1:i2]:
            print(f"   - R {mn:10s} {op}")
        for mn, op in cw[j1:j2]:
            print(f"   + C {mn:10s} {op}")
        if a.context and i2 < len(rw):
            for k in range(i2, min(len(rw), i2 + a.context)):
                print(f"     R {k:5d}  {rw[k][0]:10s} {rw[k][1]}")
    print(f"-- {len(blocks)} block(s), {diff_words} word(s) off, "
          f"retail {len(rw)} / cand {len(cw)}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
