#!/usr/bin/env python3
"""Search statement order for the residuals that declaration order cannot move.

Some callee-saved colouring follows the order in which values are *computed*, not the order they
are declared: retail winds up with r31,r30,r29 where every declaration permutation gives
r29,r30,r31. Reordering independent statements is legal whenever they do not alias and have no
side effects that matter to the match, and it is exactly the axis a human does not want to try by
hand.

    python3 tools/stmt_permute.py --unit m4:fn_8_3C66C --source /var/tmp/w_alloc/fn_8_3C66C.cp
    python3 tools/stmt_permute.py --unit ... --source ... --block 0 --max 120

Only the chosen run of simple statements is permuted: lines that end in ';', contain no control
keyword and no '#' directive. A run is skipped when it contains a store through a pointer, a call
whose arguments are later read, or `++`/`--`, because reordering those changes behaviour; use
--force to override when you have checked the run yourself.
"""
from __future__ import annotations

import argparse
import itertools
import json
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import decl_permute  # noqa: E402  (reuses the build/score loop)
import match as M  # noqa: E402
import unit_sections  # noqa: E402  (the one `--flags` tokeniser, not a second one)

SIMPLE = re.compile(r"^(\s+)([^#;{}]*;)$")
HAZARD = re.compile(r"(\+\+|--|\*\s*\w+\s*=|->\s*\w+\s*=|\b(if|for|while|do|switch|return|goto|break|continue)\b)")


def statement_runs(text: str) -> list[tuple[int, int]]:
    """[(start, end)] line ranges of consecutive simple statements inside function bodies."""
    lines = text.splitlines()
    runs, i = [], 0
    while i < len(lines):
        if SIMPLE.match(lines[i]):
            j = i
            while j < len(lines) and SIMPLE.match(lines[j]):
                j += 1
            if j - i >= 2:
                runs.append((i, j))
            i = j
        else:
            i += 1
    return runs


def _join_dash_flags(argv: list[str], names=("--flags",)) -> list[str]:
    """Rewrite `--flags -O4,p` to `--flags=-O4,p` before argparse sees it.

    argparse reads a leading `-` as the next OPTION, so the documented
    `--flags -O4,p` died with "argument --flags: expected one argument" while every JSON-argument
    tool accepts the same text (lane188 #569). The value is unambiguous: the token after
    `--flags` belongs to it whatever it starts with.
    """
    out: list[str] = []
    i = 0
    while i < len(argv):
        tok = argv[i]
        if tok in names and i + 1 < len(argv):
            out.append(f"{tok}={argv[i + 1]}")
            i += 2
            continue
        out.append(tok)
        i += 1
    return out


def main(argv: list[str]) -> int:
    argv = _join_dash_flags(list(argv))
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler")
    # One flag string (or a bare token list, collected as unknown and tokenised by
    # `unit_sections.parse_flags`). `nargs="*"` refused `-sdata 0 -sdata2 0 -use_lmw_stmw off`
    # outright, and the tool then scored every order under flags the module never used.
    ap.add_argument("--flags", help="mwcc flags, one string (e.g. '-O4,p -sdata 0')")
    ap.add_argument("--block", type=int, default=-1,
                    help="which run to permute (default: the longest)")
    ap.add_argument("--max", type=int, default=120)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--force", action="store_true")
    # DEFECT #1015: this ranked every permutation by POSITIONAL pct, which the project's own
    # body_report documentation forbids as a target - pct is fixed-offset equality and FALLS
    # when a correction relocates a block, so on a body with an early size/order shift every
    # permutation scores ~26 and the pick is noise. Rank by the progress tuple instead, the
    # same one body_report/body_sweep/candidate_body use.
    ap.add_argument("--objective", choices=("progress", "pct"), default="progress",
                    help="progress = (size_equal, seq_exact, folded_exact); pct = legacy "
                         "fixed-offset equality")
    ap.add_argument("--out")
    args, unknown = ap.parse_known_args(argv)
    raw_flags = " ".join([args.flags or ""] + unknown).strip()

    module, _, unit = args.unit.rpartition(":")
    if not unit:
        module, unit = "main", args.unit
    text = Path(args.source).read_text()
    runs = statement_runs(text)
    if not runs:
        print("no run of simple statements found", file=sys.stderr)
        return 1
    if args.block >= 0:
        run = runs[args.block]
    else:
        run = max(runs, key=lambda r: r[1] - r[0])
    lines = text.splitlines()
    start, end = run
    block = [l.strip() for l in lines[start:end]]
    if not args.force:
        hazard = [b for b in block if HAZARD.search(b)]
        if hazard:
            print("refusing: the run contains side effects or control flow:\n  "
                  + "\n  ".join(hazard[:4]) + "\nuse --force after checking it", file=sys.stderr)
            return 1
    conf = ROOT / "config" / "GF7E01"
    try:
        mw = json.loads((conf / "unit_mw.json").read_text())
        fl = json.loads((conf / "unit_flags.json").read_text())
    except Exception:
        mw, fl = {}, {}
    compiler = args.compiler or mw.get(unit) or "GC/1.3"
    flags = (unit_sections.parse_flags(raw_flags)
             or fl.get(unit) or fl.get(f"{module}:{unit}") or ["-O4,p"])
    flags = M.with_module_flags(module, flags)

    variants = []
    for order in itertools.permutations(block):
        variants.append(lines[:start] + ["    " + s for s in order] + lines[end:])
        if len(variants) >= args.max:
            break
    print(f"{len(block)} statements -> {len(variants)} orders, compiler {compiler}",
          file=sys.stderr)
    results = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        suffix = Path(args.source).suffix or ".c"
        futures = [pool.submit(decl_permute.score_one, unit, module, v, i, compiler, flags, suffix)
                   for i, v in enumerate(variants)]
        for f in futures:
            results.append(f.result())
    if args.objective == "progress":
        results.sort(key=_progress_key, reverse=True)
    else:
        results.sort(key=lambda r: r["pct"], reverse=True)
    best = results[0] if results else None
    out = Path(args.out) if args.out else (
        ROOT / "build" / "scratch" / "stmt_permute" / f"{unit}.best.c")
    out.parent.mkdir(parents=True, exist_ok=True)
    if best:
        out.write_text(Path(best["src"]).read_text())
        _store(module, unit, out, compiler, flags, best["pct"])
    print(json.dumps({"attempts": len(results), "objective": args.objective, "best": best,
                      "best_written": str(out), "top": results[:5]}, indent=1))
    return 0 if best and best.get("ok") else 2


def _progress_key(r: dict) -> tuple:
    """(size_equal, seq_exact, folded_exact, pct): the project's ranking tuple.

    None means "not measured", which must sort BELOW a measured zero, not above it - the old
    `sort(key=pct)` put an unbuilt body (pct 0.0) beside a real measurement.
    """
    def num(v):
        return -1.0 if v is None else float(v)

    return (1 if r.get("size_equal") else 0, num(r.get("seq_exact")),
            num(r.get("folded_exact")), num(r.get("pct")))


def _store(module: str, unit: str, src: Path, compiler: str, flags, pct: float) -> None:
    try:
        import cand_store  # noqa: PLC0415
        cand_store.save(unit, src, compiler, flags, pct, module=module)
    except Exception as exc:  # noqa: BLE001 - persistence must not lose the best body
        print(f"stmt_permute: {unit}: candidate not stored ({exc})", file=sys.stderr)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
