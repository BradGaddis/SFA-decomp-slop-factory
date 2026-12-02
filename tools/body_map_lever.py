#!/usr/bin/env python3
"""body_map_lever.py -- ask where a wall's LAST-MILE words come from, on the post-chained body.

THE GAP THIS FILLS
------------------
A gated wall (`source_wall_handoff`) is a unit whose measured body is at 99 % of retail's
sequence with the right size and still does not install: one or two instruction words differ
in kind.  The factory has two mechanisms for that population and neither reads the words:

  * `post` chains rewrite the OBJECT structurally, so they only fix classes a fixer exists
    for; measured on the gated population they buy 0 installs in every score band
    (1,195 tries / 24,168 CPU-s hot, 3,172 / 57,437 warm, 6,444 / 62,869 cold);
  * `piece_lever_seed` swaps single source lines from DONORS, chosen by a corpus ranking
    that never looks at which word is wrong: 13 published bodies in 150 calls, none
    installable.

`body_piece_map` already answers the missing question for ONE body: which source line owns
each differing word, in which class (opcode/rd/ra/rb/imm/branch).  What it needs to answer
it for a wall is the wall's own recipe -- above all the POST CHAIN, because the stored
99.15 % tuple is the post-chained object, not the raw compile (the same body raw is 77.34 %
with 257 residual words).  Mapping the raw object therefore answers the wrong question and
points at lines that are already fixed downstream.

This tool is that call: it reads the incumbent recipe from `best_candidate` (path, compiler,
flags, post, suffix), maps the post-chained object, and prints the top hot lines with the
class and register each residual word falls in.  `--try N` then runs the project's
registered source-shape transforms on the top N hot lines and reports which variants moved
the tuple, with the measured body path for each.  One compile per map, one per variant.

    python3 tools/body_map_lever.py main:auto_fn_8003F224_text --limit 8
    python3 tools/body_map_lever.py main:auto_fn_8003F224_text --try 3 --budget 8

Read-only with respect to src/: it writes only scratch/granular bodies and publishes
nothing.  `--publish` is deliberately absent: publishing goes through `experiment`, the
install path, so the factory and the lanes share one gate.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(TOOLS / "mcp"))

import paths  # noqa: E402

ROOT = paths.ROOT


def _flags(raw) -> list[str]:
    if isinstance(raw, str):
        try:
            raw = json.loads(raw)
        except (TypeError, ValueError):
            raw = []
    return [str(x) for x in (raw or [])]


def incumbent(unit: str) -> dict:
    """The body and recipe the wall is actually measured under."""
    import db  # noqa: PLC0415

    con = db.connect()
    try:
        row = con.execute(
            "SELECT path, sha1, suffix, compiler, flags, post, seq_exact, size_equal,"
            " multiset_equal, residual_blocks, installable, wave"
            " FROM best_candidate WHERE unit=?", (unit,)).fetchone()
    finally:
        con.close()
    if row is None:
        raise SystemExit(f"no best_candidate row for {unit}")
    return {"path": str(row[0] or ""), "sha1": str(row[1] or ""),
            "suffix": str(row[2] or ""), "compiler": str(row[3] or ""),
            "flags": _flags(row[4]), "post": str(row[5] or ""),
            "seq_exact": float(row[6] or 0.0), "size_equal": int(row[7] or 0),
            "multiset_equal": int(row[8] or 0), "residual_blocks": int(row[9] or 0),
            "installable": int(row[10] or 0), "wave": str(row[11] or "")}


def map_wall(unit: str, limit: int = 12, focus: str | None = None,
             row: dict | None = None) -> dict:
    """Map the post-chained incumbent body.  Returns the piece map plus the recipe used."""
    from handlers.piece import body_piece_map  # noqa: PLC0415

    row = row or incumbent(unit)
    if not row["path"]:
        return {"unit": unit, "error": "incumbent row has no path", "recipe": row}
    # `limit` slices the map by START OFFSET, so asking for `limit` pieces returns the first
    # `limit` source lines, not the hot ones -- and on a post-chained body the hot lines are
    # whatever the post steps moved, anywhere in the function.  Ask for the whole map and let
    # the caller rank it.
    got = body_piece_map(unit, source=row["path"], compiler=row["compiler"] or None,
                         flags=row["flags"], post=row["post"], suffix=row["suffix"] or None,
                         limit=2000, focus=focus, feedback="none")
    got["recipe"] = row
    return got


def try_lines(unit: str, lines: list[int], row: dict,
              budget: int = 8) -> list[dict]:
    """Run the registered source-shape transforms on each named line; keep the movers."""
    from handlers.piece import piece_strategies  # noqa: PLC0415

    out: list[dict] = []
    for line in lines:
        got = piece_strategies(unit, line=int(line), expand=True, source=row["path"],
                               compiler=row["compiler"] or None, flags=row["flags"],
                               post=row["post"], suffix=row["suffix"] or None,
                               budget=int(budget))
        summary = got.get("summary") or {}
        out.append({"line": int(line), "span": summary.get("span"),
                    "in_span": summary.get("in_span"), "tried": summary.get("tried"),
                    "base_tuple": summary.get("base_tuple"),
                    "best": summary.get("best"),
                    "error": got.get("error", ""),
                    "movers": [r for r in (got.get("diff") or {}).get("results") or []
                               if r.get("improved")]})
    return out


def _piece_view(piece: dict) -> dict:
    return {k: piece.get(k) for k in
            ("line", "span", "role", "residual", "defect", "missing", "extra", "classes",
             "registers", "levers", "source", "instructions") if k in piece}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("unit")
    ap.add_argument("--limit", type=int, default=12, help="hot lines to report")
    ap.add_argument("--focus", default=None,
                    choices=["any", "register", "immediate", "branch", "opcode"])
    ap.add_argument("--try", dest="try_n", type=int, default=0,
                    help="run source-shape transforms on the top N hot lines")
    ap.add_argument("--budget", type=int, default=8, help="compiles per tried line")
    ap.add_argument("--json", action="store_true", help="whole record, not the digest")
    args = ap.parse_args(argv)

    row = incumbent(args.unit)
    got = map_wall(args.unit, limit=max(args.limit, 1), focus=args.focus, row=row)
    if got.get("error"):
        print(json.dumps({"unit": args.unit, "error": got["error"],
                          "recipe": {k: row[k] for k in ("path", "compiler", "flags")}},
                         indent=1))
        return 2
    summary = got.get("summary") or {}
    pieces = (got.get("diff") or {}).get("pieces") or []
    # Rank the way `body_piece_map` ranks: body lines first, then by defect count.
    hot = sorted([p for p in pieces if p.get("defect")],
                 key=lambda p: (p.get("role") != "body", -(p.get("defect") or 0)))
    hot_lines = [p["line"] for p in hot if p.get("line")][:max(args.try_n, 0)]
    tried = try_lines(args.unit, hot_lines, row, budget=args.budget) if args.try_n else []
    if args.json:
        print(json.dumps({"summary": summary, "recipe": row,
                          "pieces": [_piece_view(p) for p in pieces],
                          "tried": tried}, indent=1))
        return 0
    print(json.dumps({
        "unit": args.unit,
        "recipe": {"wave": row["wave"], "sha1": row["sha1"][:12], "compiler": row["compiler"],
                   "flags": row["flags"], "suffix": row["suffix"],
                   "post_steps": row["post"].count("post_step.py"),
                   "stored": {"seq": round(row["seq_exact"], 2),
                              "size_equal": row["size_equal"],
                              "multiset_equal": row["multiset_equal"],
                              "installable": row["installable"]}},
        "mapped": {"tuple": summary.get("tuple"), "hot": summary.get("hot"),
                   "residual_words": summary.get("residual_words"),
                   "pieces": summary.get("pieces"),
                   "hot_lines": summary.get("hot_lines")},
        "classes": {k: v for k, v in sorted(
            ((c, sum(p.get("classes", {}).get(c, 0) for p in pieces))
             for c in ("opcode", "rd", "ra", "rb", "imm", "branch")), key=lambda kv: -kv[1])
            if v},
        "pieces": [_piece_view(p) for p in hot][:args.limit],
    }, indent=1))
    if tried:
        print(json.dumps({"tried": tried}, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
