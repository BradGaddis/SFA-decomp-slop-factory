#!/usr/bin/env python3
"""Close SDK-seam units with the seam's own move: keep helper *functions*, extern all *data*.

`tools/sdk_statics.py` climbs a ladder whose rungs are "extern everything" and "reproduce the
whole TU". Neither is the shipped translation unit for a carved SDK function:

  * level 0 declares a same-TU `static` helper extern, so MWCC stops inlining it into the
    function retail inlined it into and the body collapses (GXInit measures 11%);
  * level 1 reproduces the TU's file-scope *objects* as well, which is byte-right but gives
    the object its own `.data`/`.sdata`/`.bss`, so retail's relocation list can never equal
    the candidate's and the unit needs a `data_extern` post step.

The seam move is the middle rung: reproduce the helper definitions so the compiler repeats
retail's inlining decision, and declare every file-scope object `extern` so this object owns
no storage. Relocations are then paired by `(section, offset)` against the unit's own retail
object, and each candidate-local name is renamed to the retail name at that offset - which is
also how an SDK static's retail name is recovered from the sibling that references it.

This is a policy wrapper around `sdk_statics.attempt`, not a second implementation: the
extern/alias fixpoint, the build's post chain and the acceptance bar are that tool's.

    python3 tools/seam_close.py --runs /var/tmp/w_seam/runs.json \\
        --out /var/tmp/w_seam/close --manifest /var/tmp/w_seam/close.json \\
        --report /var/tmp/w_seam/close_report.json --jobs 8
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sdk_emit  # noqa: E402
import sdk_statics as ST  # noqa: E402

_ORIG_VERBATIM = ST.verbatim_def
_ORIG_DEFN = ST.defn_for


def _kind(text: str, name: str, decls: dict | None) -> str:
    if decls is None:
        decls = ST.file_scope_decls(text)
    return (decls.get(name) or {}).get("kind", "")


def verbatim_def_funcs_only(text: str, name: str, decls: dict | None = None) -> str | None:
    return _ORIG_VERBATIM(text, name, decls) if _kind(text, name, decls) == "func" else None


def defn_for_funcs_only(text: str, name: str, decls: dict | None = None) -> str | None:
    return _ORIG_DEFN(text, name, decls) if _kind(text, name, decls) == "func" else None


ST.verbatim_def = verbatim_def_funcs_only
ST.defn_for = defn_for_funcs_only


def retail_has_extab(module: str, unit: str) -> bool:
    return bool(M.section_bytes(M.unit_paths(module, unit)["retail"]).get("extab"))


def drop_unused_helper_bodies(res: dict, out_dir: Path) -> dict:
    """Replace a `trim_dead` post step with `static inline` on the reproduced helpers.

    A reproduced same-TU helper is what makes MWCC take retail's inlining decision, but the
    compiler also emits a standalone copy that retail's split unit does not own; `sdk_statics`
    removes it with a `trim_dead` post. Marking those definitions `inline` lets the compiler
    keep the inlining and drop the unused out-of-line body, so the source is installable with
    no post step at all. The unit is only accepted if the object is still byte-exact.
    """
    if not res.get("done") or not res.get("post_trim") or res.get("post_args"):
        return res
    recipe = res.get("recipe") or {}
    funcs = []
    for block in recipe.get("func") or []:
        funcs.append(re.sub(r"^(\s*)(?:asm\s+)?static\s+",
                            r"\1static inline ", str(block), count=1))
    if not funcs:
        return res
    r2 = dict(recipe)
    r2["func"] = funcs
    module, unit = res["module"], res["unit"]
    sdk = ROOT / res["file"]
    src = Path(res["src"])
    obj = Path(res["obj"])
    retail = M.unit_paths(module, unit)["retail"]
    src.write_text(sdk_emit.emit(sdk, res["func"], unit, r2,
                                 globalise=sdk_emit.retail_symbol_type(module, unit) == "T"))
    ok, _log = M.build(src, obj, res["compiler"], res["flags"])
    if not ok:
        return res
    ST.apply_chain(obj, retail)
    score = M.score(module, unit, obj, retail=retail)
    if score.get("ok") and score.get("reloc_equal") and not score.get("extra_sections"):
        res = dict(res)
        res.update({"post_trim": [], "post_args": [], "recipe": r2,
                    "move": "inline-helper"})
    return res


def close_one(run: dict, out_dir: Path, flags: list[str]) -> dict:
    module = run.get("module") or "main"
    unit = run["units"][0]
    res = ST.try_unit(run, out_dir, flags)
    res.update({"unit": unit, "module": module, "size": run["size"],
                "file": run.get("file"), "func": (run.get("funcs") or [None])[0]})
    if res.get("done"):
        res = drop_unused_helper_bodies(res, out_dir)
        res["move"] = res.get("move") or "data-extern-source"
        return res
    # The install verifier retries `-Cpp_exceptions on` when retail owns .extab; a lane that
    # does not makes the unit look relocation-blocked when it is one flag short.
    if retail_has_extab(module, unit) and not any(f == "-Cpp_exceptions" for f in flags):
        res2 = ST.try_unit(run, out_dir, flags + ["-Cpp_exceptions", "on"])
        if res2.get("done"):
            res2.update({"unit": unit, "module": module, "size": run["size"],
                         "file": run.get("file"),
                         "func": (run.get("funcs") or [None])[0],
                         "move": "cpp-exceptions-on"})
            return res2
    return res


def key_of(res: dict) -> str:
    return res["unit"] if res.get("module") in (None, "", "main") else f"{res['module']}:{res['unit']}"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--runs", required=True)
    ap.add_argument("--out", default="/var/tmp/w_seam/close")
    ap.add_argument("--manifest", default="")
    ap.add_argument("--report", default="")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--unit", action="append", default=[])
    args = ap.parse_args(argv)

    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_seam/wibo")
    flags = args.flags[7:].split() if args.flags.startswith("--flags=") else args.flags.split()
    runs = json.loads(Path(args.runs).read_text())["runs"]
    singles = [r for r in runs if len(r["units"]) == 1]
    if args.unit:
        want = set(args.unit)
        singles = [r for r in singles if r["units"][0] in want]
    out_dir = Path(args.out)
    out_dir.mkdir(parents=True, exist_ok=True)

    def work(r: dict) -> dict:
        res = close_one(r, out_dir, flags)
        print(f"  {'ready' if res.get('done') else 'miss ':5s} {key_of(res):20s} "
              f"{r['size']:5d}B  {'' if res.get('done') else res.get('why', '')}", flush=True)
        return res

    with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        results = list(pool.map(work, singles))
    hits = [r for r in results
            if r.get("done") and not r.get("post_args") and not r.get("post_trim")]
    posted = [r for r in results
              if r.get("done") and (r.get("post_args") or r.get("post_trim"))]
    fails = [r for r in results if not r.get("done")]
    if args.manifest:
        entries = []
        for h in hits:
            e = {"unit": key_of(h), "src": h["src"], "compiler": h["compiler"],
                 "flags": h["flags"]}
            entries.append(e)
        Path(args.manifest).write_text(json.dumps(entries, indent=1) + "\n")
    if args.report:
        Path(args.report).write_text(json.dumps({
            "ready_postfree": [{"unit": key_of(h), "module": h["module"], "size": h["size"],
                                "src": h["src"], "file": h.get("file"), "func": h.get("func"),
                                "move": h.get("move"),
                                "recipe": {k: len(v) for k, v in (h.get("recipe") or {}).items()
                                           if isinstance(v, (list, dict))}}
                               for h in hits],
            "ready_posted": [{"unit": key_of(h), "module": h["module"], "size": h["size"],
                              "why": "needs data_extern post", "post": h.get("post_args")}
                             for h in posted],
            "failed": [{"unit": key_of(f), "module": f["module"], "size": f["size"],
                        "why": f.get("why"), "detail": f.get("detail"),
                        "file": f.get("file")} for f in fails]}, indent=1) + "\n")
    by_cause: dict[str, int] = {}
    for f in fails:
        import re
        cause = re.sub(r"\d+(\.\d+)?", "N", str(f.get("why", "")))
        by_cause[cause] = by_cause.get(cause, 0) + 1
    print(json.dumps({"attempted": len(singles), "ready_postfree": len(hits),
                      "bytes_postfree": sum(h["size"] for h in hits),
                      "ready_posted": len(posted),
                      "posted_bytes": sum(h["size"] for h in posted),
                      "failed": len(fails), "failed_bytes": sum(h["size"] for h in fails),
                      "by_cause": dict(sorted(by_cause.items(), key=lambda kv: -kv[1]))},
                     indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
