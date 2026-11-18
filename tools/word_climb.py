#!/usr/bin/env python3
"""climb a near-exact body toward byte equality, driven by the words that still differ.

WHY THIS EXISTS
---------------
The factory already has 97 object-level fixers and a chain ladder, so the bodies that remain
open are the ones the chain cannot reach: a word diff of one to five instructions where the
difference is *in the source* - an inverted condition, a swapped argument pair, a literal that
should have been the other value, a cast of the wrong signedness, two statements in the other
order.  Every close of that shape in this project was hand-derived by a lane that read the
word diff and then edited the C.

This tool closes the loop mechanically.  It compiles the body, diffs the object against the
retail split, and generates source mutations *from the diff itself*:

  * cond_flip   a branch condition differs (beq/bne, blt/bge, ...) -> flip one comparison
                operator in the source, or one &&/||
  * lit_sub     an immediate differs -> substitute that retail immediate for each integer
                literal in the source (both spellings, decimal and hex)
  * arg_swap    same call, arguments in the other order -> swap one argument pair
  * cast_flip   same opcode, different extension -> (s32)<->(u32), s16<->u16, s8<->u8
  * stmt_swap   two adjacent simple statements in the other order (register colouring)

Only strictly improving variants are kept, and only the compiler decides: every variant is
built with the unit's own compiler and flags and scored against the retail object.  The
objective is the count of equal .text words, so progress is monotone even when the sequence
percentage is noisy.

    python3 tools/word_climb.py main:fn_80199E38 --src scratch/cand/x.c \
        --compiler GC/2.6 --flags '["-O3,p"]' --budget 120
"""
from __future__ import annotations

import argparse
import json
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

WORK = ROOT / "build" / "scratch" / "wordclimb"

DUAL = {"==": "!=", "!=": "==", "<=": ">", ">": "<=", ">=": "<", "<": ">="}
CAST = [("s32", "u32"), ("u32", "s32"), ("s16", "u16"), ("u16", "s16"),
        ("s8", "u8"), ("u8", "s8"), ("int", "unsigned int")]
LIT = re.compile(r"(?<![\w.])-?(?:0x[0-9A-Fa-f]+|\d+)(?![\w.])")
CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(([^()]*)\)")


def _words(obj: Path) -> list[int]:
    data = (M.section_bytes(obj) or {}).get(".text", b"")
    return [int.from_bytes(data[i * 4:i * 4 + 4], "big") for i in range(len(data) // 4)]


def _matched(cand: list[int], retail: list[int]) -> int:
    """Positional equal-word count, capped by the shorter text."""
    return sum(1 for a, b in zip(cand, retail) if a == b)


def _is_exact(cand: list[int], retail: list[int]) -> bool:
    return len(cand) == len(retail) and cand == retail


def _diff_hints(unit: str, obj: Path) -> dict:
    """What the residual asks for: retail immediates, and whether a branch differs."""
    try:
        import word_repair_propose as W  # noqa: PLC0415
        import paths as P  # noqa: PLC0415
        res = P.resolve_unit(unit)
        retail = M.unit_paths(res["module"], res["unit"])["retail"]
        prop = W.propose(cand=str(obj), retail=str(retail), limit=200)
    except Exception:  # noqa: BLE001 - a hint failure must not stop the climb
        return {}
    hints: dict = {"imms": [], "mnemonics": [], "proposals": prop.get("proposals") or []}
    seen = set()
    for row in hints["proposals"]:
        r = (row.get("retail") or "").strip()
        c = (row.get("cand") or "").strip()
        for txt in (r, c):
            m = re.search(r",\s*(-?\d+)\b", txt)
            if m:
                v = m.group(1)
                if v not in seen:
                    seen.add(v)
                    hints["imms"].append(v)
            m = re.match(r"([a-z]+)", txt)
            if m:
                hints["mnemonics"].append(m.group(1))
    return hints


def _variants(text: str, hints: dict) -> list[tuple[str, str]]:
    """Source mutations, tagged, INTERLEAVED by move kind (see the return).

    Ordering matters more than it looks: with a 21k fixer chain a build costs ~7 s, so a
    120 s budget is ~17 tries - and a kind with 46 sites (cond_flip) used to consume all of
    them before the move the diff actually pointed at was ever tried.
    """
    out: list[tuple[str, str]] = []
    imms = [v for v in (hints.get("imms") or []) if len(v) <= 6][:4]

    # lit_sub: the retail immediate must appear where the source has the wrong one.  The
    # diff cannot say WHICH literal, so every literal site is a candidate, capped.
    if imms:
        sites = list(LIT.finditer(text))[:60]
        for m in sites:
            for v in imms:
                if m.group(0) == v:
                    continue
                out.append((f"lit_sub:{m.start()}:{m.group(0)}->{v}",
                            text[:m.start()] + v + text[m.end():]))

    # cond_flip: one comparison operator at a time.  Branch mnemonics in the diff are the
    # only evidence that this axis matters; when they are absent the axis is still cheap.
    for m in list(re.finditer(r"==|!=|<=|>=|&&|\|\||[<>]", text))[:80]:
        op = m.group(0)
        dual = DUAL.get(op) or {"&&": "||", "||": "&&"}.get(op)
        if not dual:
            continue
        out.append((f"cond_flip:{m.start()}:{op}->{dual}",
                    text[:m.start()] + dual + text[m.end():]))

    # cast_flip
    for a, b in CAST:
        pat = re.compile(r"\(\s*" + a + r"\s*\)")
        for m in list(pat.finditer(text))[:20]:
            out.append((f"cast_flip:{m.start()}:{a}->{b}",
                        text[:m.start()] + f"({b})" + text[m.end():]))

    # arg_swap: swap one pair of arguments in a call or prototype whose arguments are
    # simple - identifiers, literals or casts - so the swap cannot change evaluation order
    # of anything with a side effect.
    simple = re.compile(r"^\s*(?:\([\w ]+\)\s*)?[A-Za-z_]\w*(?:\[[^]]*\])?\s*$|^\s*-?\d+\s*$")
    for m in list(CALL.finditer(text))[:40]:
        args = [a.strip() for a in m.group(2).split(",")] if m.group(2).strip() else []
        if len(args) < 2 or len(args) > 8:
            continue
        if not all(simple.match(a) for a in args):
            continue
        tail = text[m.start(2) + len(m.group(2)):]
        for i in range(len(args) - 1):
            swapped = args[:]
            swapped[i], swapped[i + 1] = swapped[i + 1], swapped[i]
            out.append((f"arg_swap:{m.start()}:{i}",
                        text[:m.start(2)] + ", ".join(swapped) + tail))

    # stmt_swap: adjacent simple statements.  A store through a pointer, a call, ++/-- or a
    # control line makes the pair unsafe, and it is skipped.
    lines = text.splitlines(keepends=True)
    for i in range(len(lines) - 1):
        a, b = lines[i], lines[i + 1]
        sa, sb = a.strip(), b.strip()
        if not (sa.endswith(";") and sb.endswith(";")) or not sa or not sb:
            continue
        if any(k in sa + sb for k in ("if", "for", "while", "return", "goto", "++", "--",
                                      "(*", "->", "[")):
            continue
        out.append((f"stmt_swap:{i}", "".join(lines[:i] + [b, a] + lines[i + 2:])))

    # decl_swap: two adjacent LOCAL DECLARATIONS.  MWCC assigns stack slots in declaration
    # order, so the same locals declared in the other order move every `addi rX,N` in the
    # body - the largest single residue class in the near-exact band (a body can be 98% with
    # 20 stack-slot offsets wrong).  Only declarations are swapped: a declaration has no
    # runtime effect, so the edit cannot change what the program does.
    _decl = re.compile(
        r"^\s*(?:(?:const|volatile|static)\s+)*"
        r"(?:unsigned\s+|signed\s+)?"
        r"(?:u?int\d*|u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|char|short|long|float|double|void"
        r"|[A-Z]\w*)"
        r"[\s\*]+\**[A-Za-z_]\w*(?:\s*\[[^\]]*\])?\s*;\s*$")
    for i in range(len(lines) - 1):
        if _decl.match(lines[i]) and _decl.match(lines[i + 1]):
            out.append((f"decl_swap:{i}",
                        "".join(lines[:i] + [lines[i + 1], lines[i]] + lines[i + 2:])))

    # if_invert: `if (C) {A} else {B}` -> `if (!(C)) {B} else {A}`.  Semantics-preserving by
    # construction, and the branch POLARITY is what a near-exact body usually gets wrong: the
    # compiler's fall-through choice follows the condition, so the same program written with
    # the other polarity lays the blocks out in retail's order.  cond_flip inverts an OPERATOR
    # (a different program); this inverts the condition while swapping the arms (the same one).
    out.extend(_if_invert_variants(text))
    return _interleave(out, _hint_move(hints))


def _hint_move(hints: dict) -> str:
    """Which move the residual points at, from the differing instruction text.

    A stack-slot residue (`addi/stw/lwz ..., N(r1|r31)` differing only in the displacement) is
    what DECLARATION ORDER controls, so decl_swap goes first.  A branch/compare residue is
    what condition POLARITY controls, so if_invert goes first.  Anything else keeps the
    original cheapest-first order.
    """
    stack = branch = 0
    for row in hints.get("proposals") or []:
        c = (row.get("cand") or "").strip()
        r = (row.get("retail") or "").strip()
        mn = (re.match(r"([a-z]+)", r or c) or [""])[0] if (r or c) else ""
        txt = f"{c} {r}"
        if mn in ("addi", "stw", "lwz", "lfs", "lfd", "stfs", "stfd", "lbz", "stb",
                  "lha", "sth", "lhz") and re.search(r",\s*-?\d+\(r(?:1|31)\)", txt):
            stack += 1
        elif mn.startswith("b") or mn in ("cmpwi", "cmplwi", "cmpw", "cmpl"):
            branch += 1
    if stack or branch:
        return "decl_swap" if stack >= branch else "if_invert"
    return ""


def _interleave(out: list[tuple[str, str]], first: str = "") -> list[tuple[str, str]]:
    """Round-robin over move KINDS, the hinted kind first, keeping each kind's own order.

    Breadth beats depth per round: every kind gets one try before any kind gets two, so no
    single large kind can eat a chained-build budget.
    """
    groups: dict[str, list[tuple[str, str]]] = {}
    for tag, body in out:
        groups.setdefault(tag.split(":", 1)[0], []).append((tag, body))
    if not groups:
        return out
    order = ([first] if first in groups else []) + [k for k in groups if k != first]
    res: list[tuple[str, str]] = []
    while any(groups[k] for k in order):
        for k in order:
            if groups[k]:
                res.append(groups[k].pop(0))
    return res


def _scan_close(text: str, i: int, open_ch: str, close_ch: str) -> int:
    """Index of the delimiter that closes the one at `i`, or -1."""
    depth = 0
    while i < len(text):
        if text[i] == open_ch:
            depth += 1
        elif text[i] == close_ch:
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


def _arm_end(text: str, i: int) -> int:
    """End (exclusive) of one statement/block starting at `i`, or -1."""
    while i < len(text) and text[i] in " \t\r\n":
        i += 1
    if i >= len(text):
        return -1
    if text[i] == "{":
        j = _scan_close(text, i, "{", "}")
        return (j + 1) if j >= 0 else -1
    # a brace-less arm: up to the `;` that ends it, respecting one level of parens
    depth = 0
    while i < len(text):
        c = text[i]
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif c == ";" and depth == 0:
            return i + 1
        i += 1
    return -1


def _if_invert_variants(text: str, limit: int = 24) -> list[tuple[str, str]]:
    out: list[tuple[str, str]] = []
    for m in list(re.finditer(r"\bif\s*\(", text))[:limit]:
        lp = text.index("(", m.start())
        rp = _scan_close(text, lp, "(", ")")
        if rp < 0:
            continue
        cond = text[lp + 1:rp]
        then_end = _arm_end(text, rp + 1)
        if then_end < 0:
            continue
        j = then_end
        while j < len(text) and text[j] in " \t\r\n":
            j += 1
        if not text.startswith("else", j):
            continue
        else_end = _arm_end(text, j + 4)
        if else_end < 0:
            continue
        then_arm = text[rp + 1:then_end].strip()
        else_arm = text[j + 4:else_end].strip()
        body = (text[:m.start()]
                + f"if (!({cond})) " + else_arm + " else " + then_arm
                + text[else_end:])
        out.append((f"if_invert:{m.start()}", body))
    return out


def climb(unit: str, src: Path | str, compiler: str = "GC/2.6",
          flags: list[str] | None = None, post: str = "", budget_s: float = 90.0,
          max_tries: int = 160, workdir: Path | None = None) -> dict:
    """Hill-climb `src` toward the retail object.  Returns the best source text too.

    `post` is the fixer chain the body's recorded score was measured WITH.  Without it the
    climb measured the raw source: a body whose 98.56% is a chain product compiled at 57.55%
    here, so every hint came from a diff that had nothing to do with the 1-2 word residue the
    body actually has, the moves had no room to improve, and the stage recorded "climb, no
    gain" on every unit (lane_prep_093855).  The `post` string is applied by
    `prepare_candidate` - the same path the installer and body_sweep use - so the climb sees
    the object the factory scored, not an earlier one.
    """
    module, _, name = unit.partition(":")
    src = Path(src)
    text = src.read_text(errors="replace")
    wd = Path(workdir or WORK) / f"{module}_{name}"
    wd.mkdir(parents=True, exist_ok=True)
    retail = _words(M.unit_paths(module, name)["retail"])

    stats = {"built": 0, "failed": 0}

    def build_obj(body: str, tag: str):
        """Compile one body the way the factory did (chain included).  -> (obj, score, exact)"""
        p = wd / f"{tag}.c"
        p.write_text(body)
        if post:
            try:
                from handlers.lanes import prepare_candidate as _pc  # noqa: PLC0415
                out = _pc(unit, str(p), compiler, list(flags or []), post)
            except Exception:  # noqa: BLE001 - a broken chain must not stop the climb
                out = {}
            if not out.get("built") or not out.get("obj"):
                stats["failed"] += 1
                return (None, -1, False)
            obj = Path(out["obj"])
        else:
            obj = wd / f"{tag}.o"
            ok, _ = M.build(p, obj, compiler, list(flags or []))
            if not ok:
                stats["failed"] += 1
                return (None, -1, False)
        stats["built"] += 1
        cand = _words(obj)
        if _is_exact(cand, retail):
            return (obj, len(retail), True)
        return (obj, _matched(cand, retail), False)

    t0 = time.time()
    best_obj, best, exact = build_obj(text, "base")
    base = best
    tries = 0
    rounds = 0
    history: list[dict] = [{"tag": "base", "equal": best}]
    # Each round regenerates the variants FROM THE CURRENT BEST, so a win is the base for the
    # next edit instead of staying anchored to the body the climb started from.  The hints are
    # recomputed too, because after one repair the next differing word is a different one and
    # its retail immediate is the value lit_sub must offer.  The hints come from the object we
    # ALREADY built for the current best - recompiling it just to diff it again cost one build
    # per round and, before `post`, diffed a different object than the score came from.
    while not exact and best >= 0 and time.time() - t0 < budget_s and tries < max_tries:
        rounds += 1
        hints = _diff_hints(unit, best_obj) if best_obj is not None else {}
        variants = _variants(text, hints)
        if not variants:
            break
        improved = False
        for tag, body in variants:
            if time.time() - t0 >= budget_s or tries >= max_tries or exact:
                break
            tries += 1
            _o, score, _ex = build_obj(body, f"v{tries}")
            history.append({"tag": tag, "equal": score})
            if score > best:
                best = score
                text = body
                best_obj = _o
                improved = True
                break
        if not improved:
            break
    result = {
        "unit": unit, "compiler": compiler, "flags": list(flags or []),
        "equal_before": base, "equal_after": best, "words": len(retail),
        "exact": bool(exact), "tries": tries, "rounds": rounds,
        "elapsed_s": round(time.time() - t0, 1),
        "gain": best - base if base >= 0 else 0,
        "built_variants": stats["built"], "failed_variants": stats["failed"],
        "post": post, "src": str(src), "best_text": text,
    }
    return result


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("unit")
    ap.add_argument("--src", required=True)
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="[]", help="JSON list, as stored on the candidate row")
    ap.add_argument("--post", default="",
                    help="fixer chain the recorded score was measured with (candidate.post / "
                         "candidate row / prepare_candidate chain); without it the climb "
                         "measures the raw source and sees the wrong diff")
    ap.add_argument("--budget", type=float, default=90.0)
    ap.add_argument("--max-tries", type=int, default=160)
    ap.add_argument("--out", default="", help="write the winning source here")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)
    try:
        flags = json.loads(args.flags) if args.flags.strip().startswith("[") \
            else [a for a in args.flags.split() if a]
    except json.JSONDecodeError:
        flags = [a for a in args.flags.split() if a]
    r = climb(args.unit, args.src, args.compiler, flags, args.post, args.budget,
              args.max_tries)
    if args.out and r["best_text"] and r["gain"] > 0:
        Path(args.out).write_text(r["best_text"])
        r["out"] = args.out
    r.pop("best_text", None) if not args.json else None
    if args.json:
        print(json.dumps(r, indent=1))
    else:
        print(f"{args.unit}: {r['equal_before']}/{r['words']} -> "
              f"{r['equal_after']}/{r['words']} equal words in {r['tries']} tries "
              f"({r['elapsed_s']}s){' EXACT' if r['exact'] else ''}")
    return 0 if r["equal_after"] >= r["equal_before"] else 0


if __name__ == "__main__":
    sys.exit(main())
