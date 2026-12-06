#!/usr/bin/env python3
"""One fixed-schema progress report for a candidate body.

WHY THIS EXISTS
---------------
`match_score`/`unit_diff` report a fixed-offset percentage: the share of words that sit
at the same index in both streams. When a correction RELOCATES a block, every later word
shifts, so the percentage FALLS while the body gets better. Three lanes this session
re-diagnosed units for that reason:

  m8:fn_11_13240   9.03% -> 4.17% while the body improved (near60)
  m8:fn_11_1FCEC   "94.7% sequence" vs 43.25% positional
  main:tu_c15      same shape

The fix is not a better single number; it is to stop asking for one. This tool returns a
TUPLE of independent measures and says which ones actually matter for closing a unit:

  size        candidate .text words vs retail (a unit cannot close until these are equal)
  seq         sequence-aligned exact matches (blocks may move)
  folded      sequence matches with register names folded out (colouring removed)
  opcode bag  multiset delta per mnemonic (0 = reg_split can run)
  operand bag multiset delta per operand string
  branch bag  multiset delta per branch mnemonic (target count check)
  first_bad   first word where the (mnemonic, operands) pair differs structurally

Rank progress by (size == retail, opcode bag == 0, seq up) - never by the fixed-offset pct.

    python3 tools/body_report.py <unit> --src <path> [--compiler GC/1.3 --flags '-O4,p']
"""
from __future__ import annotations

import argparse
import collections
import difflib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

try:  # capstone is optional: the report degrades to raw-word comparison without it
    import wall_atlas as W  # noqa: E402
except Exception:  # noqa: BLE001
    W = None

REG = re.compile(r"\b(?:r|f|cr)\d+\b")


def _words(obj: Path) -> list[int]:
    data = (M.section_bytes(obj) or {}).get(".text", b"")
    n = len(data) // 4
    return [int.from_bytes(data[i * 4:i * 4 + 4], "big") for i in range(n)]


def _dis(w: int) -> tuple[str, str]:
    if W is None:
        return ("", "") if not w else (f"0x{w:08X}", "")
    raw = w.to_bytes(4, "big")
    return W.dis(raw)


def _fold(op: str) -> str:
    return REG.sub("#", op)


def _bag(words: list[int], key) -> collections.Counter:
    c = collections.Counter()
    for w in words:
        mn, op = _dis(w)
        k = key(mn, op)
        if k:
            c[k] += 1
    return c


def _exact(a: list[str], b: list[str]) -> float:
    """Fraction of words that sit in a sequence-aligned matching block.

    This is the measure lanes quote as "sequence-exact" (1971/3024 on m8:13240): blocks may
    move, so a relocated correction does not erase the words that did not change.
    """
    if not a and not b:
        return 1.0
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    same = sum(blk.size for blk in sm.get_matching_blocks())
    return same / max(len(a), len(b))


def _save_set(words: list[int]) -> tuple[list[int], list[int]]:
    """(callee-saved GPRs, callee-saved FPRs) the prologue actually saves.

    This is the measure two lanes found MISSING: a body at 744/744 words and 100 % folded can
    still be wrong because its prologue saves r22-r31 where retail saves r25-r31, and every
    downstream metric (size_equal, folded_exact, multiset) is blind to it - the live ranges
    are simply over-extended. Decoded from the prologue's own save instructions: `stmw rN`
    saves N..31, and the `stwux` form saves one register per `stw rN,-0x..(r12)`; `stfd` /
    `psq_st` name the saved FPRs. r0 (the LR slot) is not a callee-saved register.
    """
    gprs: set[int] = set()
    fprs: set[int] = set()
    for w in words[:24]:
        mn, op = _dis(w)
        if mn == "stmw":
            m = re.match(r"r(\d+)", op)
            if m:
                gprs.update(range(int(m.group(1)), 32))
        elif mn in ("stw", "stfd", "psq_st", "stfdu"):
            reg = op.split(",")[0].strip()
            if reg.startswith("r"):
                n = int(reg[1:] or 0)
                if n:
                    gprs.add(n)
            elif reg.startswith("f"):
                try:
                    fprs.add(int(reg[1:]))
                except ValueError:
                    pass
    return sorted(gprs), sorted(fprs)


_STWU = 37  # stwu rD, d(rA): the frame-setup instruction


def _frame_setups(words: list[int]) -> int:
    return sum(1 for w in words if (w >> 26) == _STWU)


_R1_DISP = re.compile(r"(?P<d>-?(?:0x[0-9a-fA-F]+|\d+))\(r1\)")


def _r1_disps(words: list[int]) -> list[int]:
    out = []
    for w in words:
        _mn, op = _dis(w)
        for m in _R1_DISP.finditer(op or ""):
            try:
                v = int(m.group("d"), 0)
            except ValueError:
                continue
            if v > 0:
                out.append(v)
    return out


def _local_base(words: list[int]) -> dict:
    """The compiler's LOCAL AREA BASE, read from the r1 displacements it emits.

    DEFECT #1050: a body could pass size_equal, save_set and frame_setups and still have EVERY
    r1-relative operand wrong, because MWCC picks the local area base itself - reserving r1+16
    instead of retail's r1+32 once it needs one more callee-saved GPR - and nothing reported it.
    Measured on m8:fn_11_27304, where adding 0x10 to every sp_frame offset was the fix.

    The base is the most-used r1 displacement: the local area starts there, so the minimum
    displacement across the body's r1 operands is a stable proxy (a frame that ends at -N is
    not counted: only positive, i.e. above-r1, displacements are considered).
    """
    disps = []
    for w in words:
        _mn, op = _dis(w)
        for m in _R1_DISP.finditer(op or ""):
            try:
                v = int(m.group("d"), 0)
            except ValueError:
                continue
            if v > 0:
                disps.append(v)
    if not disps:
        return {"cand": None, "retail": None, "delta": None, "equal": None}
    disps.sort()
    return {"median": disps[len(disps) // 2], "min": disps[0], "count": len(disps)}


def metrics(obj, retail) -> dict:
    """The progress tuple for two objects, without compiling anything.

    Split out of report() so every tool that already has an object (probe_body, diff_report,
    post_chain, the memo) can record the SAME measures - size_equal, seq_exact, folded_exact -
    instead of each inventing its own ranking number.
    """
    obj, retail = Path(obj), Path(retail)
    cw, rw = _words(obj), _words(retail)
    cm = [_dis(w)[0] for w in cw]
    rm = [_dis(w)[0] for w in rw]
    cop = [_fold(_dis(w)[1]) for w in cw]
    rop = [_fold(_dis(w)[1]) for w in rw]

    # first structural difference: same index, not a register-only change
    first_bad = None
    for i in range(min(len(cw), len(rw))):
        if cw[i] == rw[i]:
            continue
        if cm[i] == rm[i] and cop[i] == rop[i]:
            continue  # colouring only
        first_bad = i
        break

    # DEFECT #1049: `Counter - Counter` KEEPS ONLY POSITIVE counts, so `opcode_bag` was
    # already candidate-only and `opcode_bag_retail_only` was its mirror - two one-sided maps
    # that both emptied out when a body was a words-short in one direction (measured: a body at
    # 1981 vs 1986 words reported opcode_bag = candidate_only = {bne:4, addi:1, ...} while
    # retail's 5 extra beq appeared NOWHERE). A signed delta needs `subtract`, which keeps the
    # negatives, and the two one-sided views are then its positive and negative parts.
    _cbag = _bag(cw, lambda mn, op: mn)
    _rbag = _bag(rw, lambda mn, op: mn)
    opcode_bag = collections.Counter(_cbag)
    opcode_bag.subtract(_rbag)
    opcode_bag_r = collections.Counter(_rbag)
    opcode_bag_r.subtract(_cbag)
    operand_bag = _bag(cw, lambda mn, op: f"{mn} {_fold(op)}") - _bag(
        rw, lambda mn, op: f"{mn} {_fold(op)}")
    operand_bag_r = _bag(rw, lambda mn, op: f"{mn} {_fold(op)}") - _bag(
        cw, lambda mn, op: f"{mn} {_fold(op)}")
    branches = re.compile(r"^b")
    branch_bag = (_bag(cw, lambda mn, op: mn if branches.match(mn) else "")
                  - _bag(rw, lambda mn, op: mn if branches.match(mn) else ""))

    exact = [f"{m} {o}" for m, o in zip(cm, [_dis(w)[1] for w in cw])]
    exact_r = [f"{m} {o}" for m, o in zip(rm, [_dis(w)[1] for w in rw])]
    folded = [f"{m} {o}" for m, o in zip(cm, cop)]
    folded_r = [f"{m} {o}" for m, o in zip(rm, rop)]
    seq_exact = _exact(exact, exact_r)
    folded_exact = _exact(folded, folded_r)

    def _fmt(bag: collections.Counter) -> dict:
        return {k: v for k, v in sorted(bag.items(), key=lambda kv: -abs(kv[1])) if v}

    def _save_report(cw_: list[int], rw_: list[int]) -> dict:
        cg, cf = _save_set(cw_)
        rg, rf = _save_set(rw_)
        return {"cand_gprs": cg, "retail_gprs": rg, "cand_fprs": cf, "retail_fprs": rf,
                "saved_cand": len(cg) + len(cf), "saved_retail": len(rg) + len(rf),
                "delta": (len(cg) + len(cf)) - (len(rg) + len(rf)),
                "equal": cg == rg and cf == rf}

    def _local_base_report(cw_: list[int], rw_: list[int]) -> dict:
        c = _local_base(cw_)
        r = _local_base(rw_)
        if c.get("median") is None or r.get("median") is None:
            return {}
        delta = c["median"] - r["median"]
        # DEFECT #1063: the MEDIAN is skewed by a handful of outlier operands - on
        # m8:fn_11_24EC4 the true local shift was +0x10 while the median said -0x12. Report the
        # MODE of the per-site difference as well (displacements sorted and paired), and say
        # which one to apply: the shift that the most operands agree on.
        mode = None
        try:
            _cd = sorted(d for d in _r1_disps(cw_))
            _rd = sorted(d for d in _r1_disps(rw_))
            if _cd and _rd and len(_cd) == len(_rd):
                diffs = collections.Counter(c2 - r2 for c2, r2 in zip(_cd, _rd))
                mode, n = diffs.most_common(1)[0]
                mode = {"delta": mode, "agreement": n, "sites": len(_cd)}
        except Exception:  # noqa: BLE001 - a diagnostic must never fail the report
            mode = None
        return {"cand_median_disp": c["median"], "retail_median_disp": r["median"],
                "cand_min_disp": c.get("min"), "retail_min_disp": r.get("min"),
                "delta": delta, **({"delta_mode": mode} if mode else {}),
                "delta_means": ("apply `delta_mode.delta` (the shift the most operands agree "
                                "on); `delta` is the median and a few outlier operands can skew "
                                "it - on one unit the median said -0x12 where the truth was "
                                "+0x10"),
                "equal": delta == 0,
                **({"note": (f"the local area sits {delta:+#x} from where retail's does; every "
                             f"r1-relative operand is shifted by that much. Add/subtract it in "
                             f"the sp_frame offsets rather than hunting individual words")
                   } if delta else {})}

    def _fmt_pos(bag: collections.Counter) -> dict:
        """Only the entries the CANDIDATE has more of (the positive part of the delta)."""
        return _fmt(collections.Counter({k: v for k, v in bag.items() if v > 0}))

    def _fmt_neg(bag: collections.Counter) -> dict:
        """Only the entries RETAIL has more of, as positive counts."""
        return _fmt(collections.Counter({k: -v for k, v in bag.items() if v < 0}))

    def _fmt_signed(bag: collections.Counter) -> dict:
        """Signed per-mnemonic delta: positive = retail carries more, negative = candidate."""
        return {k: v for k, v in sorted(bag.items(), key=lambda kv: -abs(kv[1])) if v}

    return {
        "size": {"cand": len(cw), "retail": len(rw), "delta": len(cw) - len(rw)},
        "size_equal": len(cw) == len(rw),
        "seq_exact": round(seq_exact * 100, 2),
        "folded_exact": round(folded_exact * 100, 2),
        # THE FIFTH RANKING TERM, MEASURED HERE SO EVERY PRODUCER GETS IT.
        # `residual_blocks` is the tuple's word-order distance, and it used to be computed
        # only by body_sweep.one.  Every other memo writer (protofast, lanes) stored a row
        # with blocks NULL, and `_prior_best_body`-style readers then served that row back
        # to the factory as the best body - so the post gate saw no block count on 256 of
        # cf07's 257 bodies and fell back to a size-gap heuristic.  It is one opcode pass
        # over lists metrics already built, so it costs nothing next to the compile.
        "residual_blocks": sum(
            1 for op in difflib.SequenceMatcher(None, exact, exact_r,
                                                autojunk=False).get_opcodes()
            if op[0] != "equal"),
        # The saved-register set is the one property size_equal/folded cannot see.
        "save_set": _save_report(cw, rw),
        **({"local_base": _local_base_report(cw, rw)} if _local_base_report(cw, rw) else {}),
        # ...and so is the frame setup count: a body carrying two prologues is the size of a
        # correct one, and the fixer wrapper (post_step) can only revert a step it saw happen.
        # Reporting it here makes a spliced prologue visible in every report.
        "frame_setups": {"cand": _frame_setups(cw), "retail": _frame_setups(rw),
                         "equal": _frame_setups(cw) == _frame_setups(rw)},
        "opcode_bag": _fmt(opcode_bag),
        "opcode_bag_retail_only": _fmt_pos(opcode_bag_r),
        # DEFECT #1031: the two bags above only ever say what RETAIL has more of (or what the
        # candidate lacks), so a body at the same size with a compensating multiset delta -
        # cand li+3 / retail mr-3 - read as "li:3 missing" and sent the reader in the wrong
        # direction. `opcode_bag_candidate_only` is the surplus the candidate carries.
        # The three keys answer three different questions and must not be conflated:
        #   opcode_bag                 signed delta (candidate - retail); can be negative
        #   opcode_bag_retail_only     retail's surplus (positive counts only)
        #   opcode_bag_candidate_only  the candidate's surplus (positive counts only)
        # laneWall50 found `_fmt(-opcode_bag)` here, which is exactly retail_only (my sign
        # error), and laneMbg50 then found `_fmt(opcode_bag)` giving candidate_only the SAME
        # map as the signed bag whenever every differing mnemonic is candidate-heavy
        # (#1038). Taking the positive part is the only spelling that answers the question.
        "opcode_bag_candidate_only": _fmt_pos(opcode_bag),
        "opcode_delta": _fmt_signed(opcode_bag),
        # The two deltas name the DIFFERENCE; a caller that wants the whole inventory (how many
        # `lwz`, how many `addi`) had to rebuild it (lane243 #733). Both full bags are here.
        "opcode_counts_candidate": dict(sorted(
            _bag(cw, lambda mn, op: mn).items())),
        "opcode_counts_retail": dict(sorted(_bag(rw, lambda mn, op: mn).items())),
        "opcode_counts_means": ("full per-mnemonic counts; opcode_bag/opcode_bag_retail_only "
                                "are the DELTAS between them"),
        "operand_bag": _fmt(operand_bag),
        "operand_bag_retail_only": _fmt(operand_bag_r),
        "branch_bag": _fmt(branch_bag),
        "multiset_equal": not any(opcode_bag.values()) and not any(opcode_bag_r.values()),
        "first_structural": (None if first_bad is None else {
            "off": hex(first_bad * 4),
            "retail": "{mn} {op}".format(mn=rm[first_bad], op=rop[first_bad]),
            "cand": "{mn} {op}".format(mn=cm[first_bad], op=cop[first_bad]),
        }),
        "grading": (
            "rank by (size_equal, multiset_equal, seq_exact). positional_pct is fixed-offset "
            "equality and will FALL when a correction relocates a block - ignore it."),
    }


def report(unit: str, src: str | None = None, compiler: str | None = None,
           flags: list[str] | None = None, post: str | None = None) -> dict:
    """Compile the body the way an install would, then measure it five ways."""
    import handlers.lanes as L  # noqa: PLC0415

    out = L.prepare_candidate(unit, src, compiler, flags, post or "")
    if not out.get("built"):
        # Preserve the compile path's specific diagnostic (e.g. defect #1760:
        # "__declspec(align) needs GC/3.0a3"); dropping it here replaced the one
        # actionable hint with a bare compiler error.
        return {"unit": unit, "built": False,
                "error": (out.get("error") or "")[-800:],
                **({"hint": out["hint"]} if out.get("hint") else {})}
    obj, retail = Path(out["obj"]), Path(out["retail"])
    m = metrics(obj, retail)
    score = out.get("score") or {}
    return {"unit": unit, "built": True, "_obj": str(obj), "_retail": str(retail),
            # The post that produced THIS object, so a caller can name it instead of guessing
            # from the metrics (the MCP handler used to read a field that was never here and
            # reported "none (raw body)" for a body whose post had run).
            "post_requested": post or "",
            "post_command": out.get("post_command") or "",
            # Per-fixer outcome of a caller-supplied --post chain: name, status and whether the
            # object changed. Without it a fixer that applied was indistinguishable from one
            # never invoked (lane115 #271).
            "post_steps": out.get("post_steps") or [],
            "post_ran": out.get("post") or [],
            "post_ok": out.get("post_ok", True),
            # The build/registered chain's own outcome. A named `post:"all"` runs through the
            # build chain, so `post_steps` could be empty and `post_log_tail` blank while a step
            # had refused - a lane could not see which (lane219 #659).
            **({"post_failures": out["post_failures"],
                "post_failures_means": out.get("post_failures_means")}
               if out.get("post_failures") else {}),
            "post_log_tail": ((out.get("post_log") or "").strip()[-400:] or
                              ("; ".join(out["post_failures"]) if out.get("post_failures")
                               else "")),
            **m,
            "positional_pct": score.get("pct"),
            "reloc_equal": score.get("reloc_equal")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--src", required=True)
    ap.add_argument("--compiler")
    ap.add_argument("--flags", default="")
    ap.add_argument("--post", default="")
    # The CLI twin is what a lane actually runs, and it printed the whole expanded post chain
    # (~6-12 KB for `--post all`) plus every post_steps row (lane228 #689, lane226 #683). Compact
    # by default, exactly like the MCP tool; `--full` restores the raw payload.
    ap.add_argument("--fields", default=None,
                    help="comma list: return only these keys (plus built/unit/obj)")
    ap.add_argument("--full", action="store_true", help="do not compact")
    from argvutil import parse  # --flags -O4,p
    a = parse(ap, argv)
    flags = a.flags.split() if a.flags else None
    r = report(a.unit, a.src, a.compiler, flags, a.post)
    if not a.full:
        cmd = r.get("post_command") or ""
        if isinstance(cmd, str) and len(cmd) > 300:
            r["post_command"] = cmd[:160] + f" ... [{len(cmd)} chars; --full for all]"
        steps = r.get("post_steps") or []
        if steps:
            r["post_steps_summary"] = {
                "steps": len(steps),
                "applied": [st.get("step") for st in steps if st.get("applied")],
                "failed": [st.get("step") for st in steps
                           if str(st.get("status", "")).startswith("failed")],
                "skipped": sum(1 for st in steps if str(st.get("status")) == "skipped"),
                "note": "per-step rows dropped: pass --full",
            }
            r.pop("post_steps", None)
    if a.fields:
        want = [f.strip() for f in a.fields.split(",") if f.strip()]
        keep = {"unit", "built", "obj", "retail_obj", "installable", "not_installable"}
        r = {k: v for k, v in r.items() if k in keep or k in want}
        r["fields_means"] = "only the requested fields (plus identity/verdict keys)"
    print(json.dumps(r, indent=1))
    return 0 if r.get("built") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
