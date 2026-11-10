#!/usr/bin/env python3
"""Batch measurement that always goes through the install path (and the object cache).

`body_sweep` is the sweep front-end; this is the compact one a lane calls in code while
iterating: N bodies x M recipes in one call, one row per cell, with the install predicate and
the residual classes, and no silent loss of a cell that failed.

    python3 tools/measure_batch.py --unit m9:fn_12_156AC --src a.c --src b.c \
        --compilers GC/1.3,GC/2.6 --flags "-O4,p"
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def stored_post(unit: str) -> str:
    """The unit's registered post command, or "" when it has none."""
    import json  # noqa: PLC0415
    try:
        conf = json.loads((ROOT / "config" / "GF7E01" / "unit_post.json").read_text())
    except Exception:  # noqa: BLE001
        return ""
    module, _, name = unit.partition(":")
    if not name:
        module, name = "main", unit
    found = conf.get(f"{module}:{name}") or conf.get(name) or ""
    if found:
        return found
    # A lane's closed body often carries its own chain (a manifest post such as
    # `addr_form_pre`) that is NOT in unit_post.json; the candidate row is where that chain
    # is stored. Without this fallback the "registered" post is empty and a closed unit reads
    # as not installable.
    try:
        import sqlite3  # noqa: PLC0415
        con = sqlite3.connect(f"file:{ROOT / 'scratch' / 'data' / 'project.db'}?mode=ro",
                              uri=True)
        try:
            row = con.execute("SELECT post FROM candidate WHERE unit=? AND post<>'' "
                              "ORDER BY ts DESC LIMIT 1", (f"{module}:{name}",)).fetchone()
        finally:
            con.close()
        return (row[0] if row else "") or ""
    except Exception:  # noqa: BLE001
        return ""


_FLOAT_WORDS = ("f32", "f64", "double", "float")


def arity_warning(unit: str, text: str) -> str:
    """A body that declares FEWER arguments than retail reads is not the right lift.

    The folded score cannot see a DROPPED argument (the extra register is just unread), so a
    two-argument transcription of a three-argument function scored 90.32 and outranked the
    correct body (lane169 #483). Compare the declared parameter count with the registers the
    retail body reads before writing them.
    """
    try:
        from lift_context import _derive_signature  # noqa: PLC0415
        import re as _re  # noqa: PLC0415
        name = unit.partition(":")[2] or unit
        m = _re.search(r"\b" + _re.escape(name) + r"\s*\(([^)]*)\)", text)
        if not m:
            return ""
        params = [p.strip() for p in m.group(1).split(",") if p.strip()]
        if len(params) == 1 and params[0] == "void":
            params = []
        declared_fpr = sum(1 for p in params if any(w in p for w in _FLOAT_WORDS))
        declared_gpr = len(params) - declared_fpr
        d = _derive_signature(unit) or {}
        want_gpr, want_fpr = int(d.get("gpr") or 0), int(d.get("fpr") or 0)
        if declared_gpr < want_gpr or declared_fpr < want_fpr:
            return (f"the body declares {declared_gpr} integer / {declared_fpr} float "
                    f"argument(s) but retail reads {want_gpr} / {want_fpr} - a DROPPED "
                    f"argument is invisible to the folded score, so this row can outrank the "
                    f"correct body; add the missing parameter(s) before ranking it")
    except Exception:  # noqa: BLE001 - a hint must never fail a measurement
        return ""
    return ""


def measure(unit: str, srcs: list[str], compilers: list[str] | None = None,
            flagsets: list[list[str]] | None = None, post: str | None = None,
            flags: list[str] | str | None = None) -> dict:
    """Compile every (source, compiler, flags) cell and report the install verdict per cell.

    `post` defaults to the unit's REGISTERED chain (None) because that is what an install
    runs; `post=""` measures the raw body on purpose. Measuring a closed unit without its
    chain labelled it "not installable" with a section verdict the build never produces
    (lane127 #312).
    """
    # `flags` is the SINGLE-set spelling, accepted because it is the obvious sibling of
    # `compilers` and a caller that passed it was measured under the REGISTERED recipe with
    # flags:null and no error - a wrong-recipe score in a green row (lane174 #507).
    flags_note = None
    if flags is not None:
        single = ([t for t in (str(flags).split() if isinstance(flags, str) else flags)]
                  if not isinstance(flags, str) else str(flags).split())
        if flagsets:
            flags_note = ("both `flags` and `flagsets` were passed; `flagsets` wins "
                          f"(the `flags` set {single} was ignored)")
        else:
            flagsets = [single]
            flags_note = f"`flags` was read as one flag set {single}; `flagsets` takes a list of sets"
    post_source = "registered" if post is None else ("explicit" if post else "none")
    if post is None:
        post = stored_post(unit)
    import body_report as BR  # noqa: PLC0415
    import handlers.lanes as L  # noqa: PLC0415
    import unit_sections as US  # noqa: PLC0415
    from pathlib import Path as P  # noqa: PLC0415

    if not srcs:
        raise ValueError("need at least one source")
    comps = compilers or [None]
    # Split whole-string flag sets into tokens: "-sdata 0" as one element aborts mwcc with
    # `Unknown option 'sdata 0'` (body_sweep already split; this did not).
    fls = [([t for item in f for t in (str(item).split() if any(c.isspace()
           for c in str(item)) else [str(item)])] if f is not None else None)
           for f in (flagsets or [None])]
    rows = []
    for src in srcs:
        for comp in comps:
            for fl in fls:
                cell = {"src": str(src), "compiler": comp, "flags": fl, "post": post}
                try:
                    out = L.prepare_candidate(unit, str(src), comp, fl, post or "")
                except Exception as exc:  # noqa: BLE001 - a bad cell is data
                    cell.update(built=False, error=f"{type(exc).__name__}: {exc}",
                                size=None, seq_exact=None, folded_exact=None,
                                multiset_equal=False, reloc_equal=False,
                                installable=False, not_installable=["compile failed"],
                                classes={}, classes_retail_only={})
                    rows.append(cell)
                    continue
                cell["cached"] = bool(out.get("cached"))
                if not out.get("built"):
                    # A failed cell used to carry ONLY {built, error}: a caller ranking cells
                    # by size/seq or filtering on not_installable read an absent key as a pass
                    # (lane112 #263).
                    cell.update(built=False, error=(out.get("error") or "")[-400:],
                                size=None, seq_exact=None, folded_exact=None,
                                multiset_equal=False, reloc_equal=False,
                                installable=False, not_installable=["compile failed"],
                                classes={}, classes_retail_only={})
                    rows.append(cell)
                    continue
                m = BR.metrics(P(out["obj"]), P(out["retail"]))
                ok, why = US.verdict(unit, str(src), out, post or "")
                try:
                    _warn = (arity_warning(unit, P(str(src)).read_text(errors="replace"))
                             if P(str(src)).is_file() else "")
                except Exception:  # noqa: BLE001 - a hint must never fail a cell
                    _warn = ""
                cell.update(built=True, size=m["size"], seq_exact=m["seq_exact"],
                            folded_exact=m["folded_exact"],
                            multiset_equal=m["multiset_equal"],
                            reloc_equal=(out.get("score") or {}).get("reloc_equal"),
                            installable=bool(ok), not_installable=why[:3],
                            # `classes` is the CANDIDATE-ONLY opcode delta; without the other
                            # side `{mr: 3}` on a +3-word body is ambiguous (defect #328).
                            classes=m.get("opcode_bag") or {},
                            classes_retail_only=m.get("opcode_bag_retail_only") or {},
                            classes_means=("classes = candidate-only opcode counts; "
                                           "classes_retail_only = retail-only"),
                            effective_compiler=out.get("compiler"),
                            effective_flags=out.get("flags"),
                            **({"arity_warning": _warn} if _warn else {}))
                rows.append(cell)
    made = [r for r in rows if r.get("built")]
    made.sort(key=lambda r: (0 if r.get("installable") else 1,
                             0 if r.get("size", {}).get("delta") == 0 else 1,
                             -(r.get("seq_exact") or -1)))
    # `cells`/`built` used to be COUNTS while the rows lived under `ranked`, so a caller that
    # read the tool's own words as lists got `TypeError: 'int' object is not iterable`.
    # Counts are named *_count; `cells` and `rows` are the per-cell lists.
    return {"unit": unit, "cell_count": len(rows), "built_count": len(made),
            "cells": rows, "rows": rows,
            "installable": [r for r in made if r.get("installable")],
            "ranked": made, "failures": [r for r in rows if not r.get("built")],
            "cache_hits": sum(1 for r in rows if r.get("cached")),
            "post_source": post_source, "post_used": post,
            **({"flags_note": flags_note} if flags_note else {}),
            "grading": "install predicate first, then size equal, then seq_exact"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", action="append", required=True)
    ap.add_argument("--compilers")
    # REMAINDER: a flag value starts with a dash (`-O4,p`), which argparse reads as an
    # option; the documented `--flags "-O4,p"` invocation failed with "expected one
    # argument".
    ap.add_argument("--flags", nargs=argparse.REMAINDER)
    ap.add_argument("--post", default=None,
                    help="post chain; default = the unit's registered chain, '' = raw body")
    a = ap.parse_args(argv)
    # `--flags` is REMAINDER (a value starts with a dash), so everything written AFTER it -
    # including `--post` and a second `--flags` - was swallowed and handed to mwcc (#247):
    # the documented call `... --flags "-O4,p" --post all` compiled with `--post all` as
    # compiler flags. Split the remainder back out. Compiler flags are single-dash; only a
    # DOUBLE-dash token is a tool option, so `-O4,p`/`-opt` are never mistaken for one.
    sets: list[list[str]] = []
    cur: list[str] = []
    post = a.post
    toks = list(a.flags or [])
    i = 0
    while i < len(toks):
        tok = toks[i]
        if tok == "--flags":
            if cur:
                sets.append(cur)
            cur = []
        elif tok == "--post":
            if i + 1 >= len(toks):
                raise SystemExit("measure_batch: --post needs a value")
            post = toks[i + 1]
            i += 1
        elif tok.startswith("--"):
            raise SystemExit(f"measure_batch: {tok} must come BEFORE --flags "
                             f"(that option consumes the rest of the line)")
        else:
            cur.append(tok)
        i += 1
    if cur:
        sets.append(cur)
    out = measure(a.unit, a.src,
                  [c for c in (a.compilers or "").split(",") if c] or None,
                  sets or None, post)
    out.setdefault("post_source", "explicit" if post else "none")
    print(json.dumps(out, indent=1, default=str))
    return 0 if out["installable"] else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
