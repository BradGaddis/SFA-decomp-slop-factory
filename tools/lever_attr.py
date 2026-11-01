#!/usr/bin/env python3
"""Attribute each widened harvest hit to the lever that actually closed it.

A hit list says "this body matches under `-fp_contract off`", which is not the same
claim as "the default matrix could not match it". This lane re-scores every hit's
winning body through the same chain (`match.build_like_install` + the build's post
steps) under a ladder of flag sets, cheapest first, and records the first rung that
reaches text *and* relocation equality:

    default      every default matrix flag set (no exotic flag)
    probe-only   no flag set from the default *matrix* closes it, so only the
                 widened probe's extra shapes reached it -- recorded separately,
                 because that is a probe/floor artefact, not a recipe
    fp_contract  closes only with `-fp_contract off`
    nopeephole   closes only with `-opt nopeephole`
    both         needs both

It also records the compiler narrowing decision: whether the winning compiler is in
the prologue-narrowed list, how many compilers the unit's idiom rules out, and the
compiles that narrowing saves for the full matrix. A hit whose winner is *outside*
the narrowed list would mean narrowing is unsound for that unit and is reported.

    python3 tools/lever_attr.py --manifests /var/tmp/w_wide2/man_*.json \\
        --db scratch/data/project.db --json /var/tmp/w_wide2/attr.json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import prior_harvest as PH  # noqa: E402

SCHEMA = """
create table if not exists lever_attr (
  unit text primary key, module text, src text, sha text, compiler text,
  winning_flags text, verdict text, closing_flags text,
  narrowed int, compilers_kept int, compilers_dropped int, idiom text,
  text_only int, ts real);
"""

DEFAULT_SHAPES = [f for f in PH.FLAGSETS]
FP = ["-fp_contract", "off"]
NP = ["-opt", "nopeephole"]


def rung_shapes(winning: list[str]) -> list[tuple[str, list[str]]]:
    """Cheapest-first ladder. The winning flag set is always the last rung."""
    shapes: list[tuple[str, list[str]]] = []
    seen: set[str] = set()

    def add(tag: str, flags: list[str]) -> None:
        key = " ".join(flags)
        if key in seen:
            return
        seen.add(key)
        shapes.append((tag, flags))

    for f in DEFAULT_SHAPES:
        add("default", f)
    # One exotic flag at a time, on the base recipe, then together: that ordering is
    # what makes the attribution a *minimal* claim rather than "it matched this once".
    add("fp_contract", ["-O4,p"] + FP)
    add("nopeephole", ["-O4,p"] + NP)
    add("both", ["-O4,p"] + FP + NP)
    add("fp_contract", ["-O4,p", "-sdata", "0", "-sdata2", "0"] + FP)
    add("nopeephole", ["-O4,p", "-sdata", "0", "-sdata2", "0"] + NP)
    add("both", ["-O4,p", "-sdata", "0", "-sdata2", "0"] + FP + NP)
    add("winning", list(winning))
    return shapes


def attr_one(hit: dict) -> dict:
    unit = hit["unit"]
    module, _, name = unit.partition(":")
    module = module or "main"
    paths = M.unit_paths(module, name)
    retail = paths["retail"]
    src = Path(hit["src"])
    obj = PH.WORK / "obj" / f"attr_{module}__{name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    staged = PH.stage_source(src)
    narrowed, idiom = PH.narrow_compilers(PH.COMPILERS, paths["asm"])
    compilers = [hit.get("compiler") or "GC/1.3"]
    # Try the winning compiler first, then the rest of the narrowed list, so a hit
    # that needs a different flag under another compiler is still explained.
    for c in narrowed:
        if c not in compilers:
            compilers.append(c)
    out = {"unit": unit, "module": module, "src": str(src),
           "sha": hit.get("sha", ""), "compiler": compilers[0],
           "winning_flags": " ".join(hit.get("flags") or []),
           "idiom": idiom, "compilers_kept": len(narrowed),
           "compilers_dropped": len(PH.COMPILERS) - len(narrowed),
           "verdict": "", "closing_flags": "", "text_only": 0, "narrowed": 0}
    rt_len = len(M.section_bytes(retail).get(".text", b""))
    for tag, flags in rung_shapes(hit.get("flags") or ["-O4,p"]):
        for cc in compilers:
            ok, _log, used = M.build_like_install(staged, obj, cc, flags, retail)
            if not ok:
                continue
            n = len(M.section_bytes(obj).get(".text", b""))
            if n != rt_len:
                continue
            sc = M.score(module, name, obj, retail)
            if sc["pct"] == 100.0:
                # The post chain only rewrites relocation symbols (the split's names for
                # the SDK's own helpers, `label+4` vs the label, private jump tables and
                # pool constants); text equality is already proven, so this is the only
                # place a text-exact body stops being text-only.
                PH.post_chain(obj, retail)
                sc = M.score(module, name, obj, retail)
            if sc["pct"] != 100.0:
                continue
            if not (sc["reloc_equal"] and not sc["extra_sections"]):
                # text-exact, relocations differ: the residual class this run has to
                # report, not a hit. Keep looking for a rung that is fully clean.
                out["text_only"] = 1
                continue
            tag2 = tag if tag != "winning" else "matrix"
            out.update({"verdict": tag2, "closing_flags": " ".join(used),
                        "compiler": cc,
                        "narrowed": int(cc in narrowed)})
            return out
    if not out["verdict"]:
        out["verdict"] = "text-only" if out["text_only"] else "unreproduced"
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifests", nargs="+", required=True)
    ap.add_argument("--out", default="/var/tmp/w_wide2/obj")
    ap.add_argument("--db", default="")
    ap.add_argument("--json", default="")
    ap.add_argument("--jobs", type=int, default=6)
    a = ap.parse_args(argv)
    PH.WORK = Path(a.out)
    hits: list[dict] = []
    for m in a.manifests:
        try:
            hits.extend(json.loads(Path(m).read_text()))
        except Exception as exc:  # noqa: BLE001
            print(f"  skip {m}: {exc}", file=sys.stderr)
    print(f"{len(hits)} hits to attribute")
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows = list(ex.map(attr_one, hits))
    if a.db:
        con = sqlite3.connect(a.db)
        con.executescript(SCHEMA)
        import time
        now = time.time()
        for r in rows:
            con.execute("insert or replace into lever_attr values "
                        "(?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                        (r["unit"], r["module"], r["src"], r["sha"], r["compiler"],
                         r["winning_flags"], r["verdict"], r["closing_flags"],
                         r["narrowed"], r["compilers_kept"], r["compilers_dropped"],
                         r["idiom"], r["text_only"], now))
        con.commit()
        con.close()
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1) + "\n")
    from collections import Counter
    print(Counter(r["verdict"] for r in rows))
    for r in rows:
        if r["verdict"] not in ("fp_contract",):
            print(f"  {r['verdict']:14s} {r['unit']:28s} {r['compiler']:10s} "
                  f"{r['closing_flags']} narrowed={r['narrowed']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
