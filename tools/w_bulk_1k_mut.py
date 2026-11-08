#!/usr/bin/env python3
"""Score named source variants of one unit, install-shaped, in one command.

Authoring a near miss is a sequence of small, named edits ("launder the parameter",
"declare the cursor u8*", "hoist the load"). Each edit is cheap and the measurement is the
only thing that decides, so the loop must be one command, not a shell session:

    python3 tools/w_bulk_1k_mut.py --unit main:fn_8019870C --base scratch/work/.../src.c \
        --spec scratch/work/w_bulk_1k/variants/fn_8019870C.json

The spec is a JSON list; each entry is one variant:

    [{"name": "decl_i_first",
      "edits": [["    int n;\n    int i;\n", "    int i;\n    int n;\n"]],
      "compiler": "GC/1.3", "flags": "-O4,p"}]

An edit is a literal (old, new) pair and the whole variant FAILS - loudly, before compiling -
if `old` is not present exactly once. That is deliberate: a silently-skipped edit measures a
body nobody wrote and is how a wave "confirms" a construct it never applied.

Every variant is compiled through `prepare_candidate`, the installer's own path (unit
suffix, module memory model, `-Cpp_exceptions` retry, post chain), so the number reported here
is the number a drain acts on. Rows land in `w_bulk_1k_var`; exact variants are printed first.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_bulk_1k"
VAR = WORK / "var"

SCHEMA = """
create table if not exists w_bulk_1k_var (
  module text, unit text, variant text, src text, text_size int,
  pct real, ok int, reloc int, extra text, first_diff int,
  compiler text, flags text, note text, ts real,
  primary key (module, unit, variant)
);
"""


def apply_edits(text: str, edits: list) -> tuple[str, str]:
    for old, new in edits:
        n = text.count(old)
        if n != 1:
            return text, f"edit matched {n} times (need 1): {old[:60]!r}"
        text = text.replace(old, new, 1)
    return text, ""


def score_variant(job: dict) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    text, err = apply_edits(job["base_text"], job["edits"])
    out = dict(job, pct=0.0, ok=0, reloc=0, extra="", first_diff=-1, note=err)
    out.pop("base_text", None)
    if err:
        return out
    VAR.mkdir(parents=True, exist_ok=True)
    src = VAR / f"{job['module']}__{job['unit']}__{job['name']}{job['suffix']}"
    src.write_text(text)
    out["src"] = str(src)
    try:
        res = prepare_candidate(f"{job['module']}:{job['unit']}", str(src),
                                job["compiler"] or None,
                                job["flags"].split() if job["flags"] else None)
    except Exception as exc:  # noqa: BLE001
        out["note"] = f"exception: {exc}"[:200]
        return out
    if not res.get("built"):
        out["note"] = "does not compile: " + (
            (res.get("error") or "").strip().splitlines()[-1][:160] if res.get("error") else "")
        return out
    sc = res["score"]
    out.update(pct=sc.get("pct") or 0.0, ok=int(bool(sc.get("ok"))),
               reloc=int(bool(sc.get("reloc_equal"))),
               extra=",".join(sc.get("extra_sections") or []),
               first_diff=sc.get("first_diff", -1),
               compiler=res.get("compiler") or job["compiler"],
               flags=" ".join(res.get("flags") or []))
    out["bag_missing"], out["bag_extra"] = bag_delta(job, res)
    out["bag_dist"] = sum(out["bag_missing"].values()) + sum(out["bag_extra"].values())
    return out


def bag_delta(job: dict, res: dict) -> tuple[dict, dict]:
    """Instruction-multiset delta, retail minus candidate.

    Positional percentage is not an objective once a body is missing an instruction: every
    correct insertion shifts the rest and lowers the score. The multiset is stable under
    insertion and under register renaming, so it is what authoring climbs.
    """
    import insn_diff as D  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    from pathlib import Path

    retail = M.unit_paths(job["module"], job["unit"])["retail"]
    rb: dict[str, int] = {}
    cb: dict[str, int] = {}
    for text in D.instructions(retail):
        m = text.split()[0] if text.split() else ""
        if m:
            rb[m] = rb.get(m, 0) + 1
    for text in D.instructions(Path(res["obj"])):
        m = text.split()[0] if text.split() else ""
        if m:
            cb[m] = cb.get(m, 0) + 1
    return ({k: rb[k] - cb.get(k, 0) for k in rb if rb[k] > cb.get(k, 0)},
            {k: cb[k] - rb.get(k, 0) for k in cb if cb[k] > rb.get(k, 0)})


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="module:unit")
    ap.add_argument("--base", required=True, help="base source to edit")
    ap.add_argument("--spec", required=True, help="JSON variant list")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--compiler", default="")
    ap.add_argument("--flags", default="")
    args = ap.parse_args(argv)
    os.environ.setdefault("SFA_NO_RECORD", "1")

    module, _, unit = args.unit.rpartition(":")
    if not unit:
        module, unit = "main", args.unit
    base = Path(args.base).read_text()
    spec = json.loads(Path(args.spec).read_text())
    suffix = "".join(Path(args.base).suffixes) or ".c"

    jobs, seen = [], set()
    for v in spec:
        name = v.get("name") or f"v{len(jobs)}"
        text, err = apply_edits(base, v.get("edits") or [])
        h = hashlib.sha1(text.encode()).hexdigest() if not err else f"err:{name}"
        if h in seen:
            print(f"  {name}: duplicate of an earlier variant, skipped")
            continue
        seen.add(h)
        jobs.append({"module": module, "unit": unit, "name": name,
                     "edits": v.get("edits") or [], "base_text": base,
                     "compiler": v.get("compiler") or args.compiler,
                     "flags": v.get("flags") or args.flags, "suffix": suffix,
                     "text_size": 0})

    readme = ROOT / "build" / "GF7E01" / "obj" / module
    _ = readme
    rows = []
    with ThreadPoolExecutor(args.jobs) as ex:
        for r in ex.map(score_variant, jobs):
            rows.append(r)
    con = sqlite3.connect(DB, timeout=60)
    con.executescript(SCHEMA)
    con.execute("create table if not exists w_bulk_1k_bag (module text, unit text, variant text, "
                "dist int, missing text, extra text, pct real, ts real, "
                "primary key (module, unit, variant))")
    for r in rows:
        con.execute("insert or replace into w_bulk_1k_var values "
                    "(?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (r["module"], r["unit"], r["name"], r.get("src", ""), r["text_size"],
                     r["pct"], r["ok"], r["reloc"], r["extra"], r["first_diff"],
                     r["compiler"], r["flags"], r["note"], time.time()))
        con.execute("insert or replace into w_bulk_1k_bag values (?,?,?,?,?,?,?,?)",
                    (r["module"], r["unit"], r["name"], r.get("bag_dist", -1),
                     ",".join(f"{k}x{v}" for k, v in sorted(r.get("bag_missing", {}).items())),
                     ",".join(f"{k}x{v}" for k, v in sorted(r.get("bag_extra", {}).items())),
                     r["pct"], time.time()))
    con.commit()
    rows.sort(key=lambda r: (r.get("bag_dist", 999), -r["ok"], -r["pct"]))
    for r in rows:
        flag = "EXACT" if r["ok"] else "     "
        miss = ",".join(f"{k}x{v}" for k, v in sorted(r.get("bag_missing", {}).items())) or "-"
        extra = ",".join(f"{k}x{v}" for k, v in sorted(r.get("bag_extra", {}).items())) or "-"
        print(f"  {flag} {r['name']:<34} bag={r.get('bag_dist', -1):3d}  miss[{miss}] "
              f"extra[{extra}]  pct={r['pct']:6.2f} reloc={r['reloc']}  {r['note']}")
    con.close()
    return 0 if any(r["ok"] for r in rows) else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
