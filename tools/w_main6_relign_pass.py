#!/usr/bin/env python3
"""Close units whose code is already byte-exact: fix the relocation names, then prove it.

`match.score` bundles three independent failures into one `ok=False`: the code bytes, the
relocation *kinds*, and the relocation *targets*. A body can have 100 % of .text and still be
thrown away because it says `CurrTvMode` where the split says `CurrTvMode_803866AC`, or because
it carries a private `.data` switch table that retail keeps in the data unit. Those are string
and section differences, not code differences, and `tools/w_main6_relign.py` repairs them from
the two objects.

This pass takes candidates that measure `pct == 100`, applies the repair as a manifest post
step, re-measures through the same preflight the installer uses, and emits only the units that
then match every section.

    python3 tools/w_main6_relign_pass.py --in cands.json --out manifest.json --jobs 4
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def _post(stem: str) -> str:
    # No `autopost.py` in this string: lanes._retarget_post appends the retail path to any post
    # command that *mentions* autopost, which turns the chain into
    # `relign.py <obj> <retail> <retail>` and makes relign exit on the extra argument. The
    # installer runs link_alias/reloc_offset_alias/autopost after the manifest post anyway.
    return (f"$python tools/w_main6_relign.py build/GF7E01/src/{stem}.o "
            f"build/GF7E01/obj/{stem}.o")


def _one(entry: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import re  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    unit = entry["unit"] if ":" in entry["unit"] else f"main:{entry['unit']}"
    stem = unit.split(":")[-1]
    module = unit.split(":")[0]
    try:
        text = Path(entry["src"]).read_text(errors="replace")
    except OSError:
        return {**entry, "unit": unit, "verdict": "nosrc"}
    if re.search(r"\b(__)?asm\s+(static\s+)?(void|u8|u16|u32|s8|s16|s32|f32|f64|int|char)\b", text):
        return {**entry, "unit": unit, "verdict": "asmblock"}
    try:
        base = prepare_candidate(unit, entry["src"], entry.get("compiler"), entry.get("flags"), "")
    except Exception as exc:  # noqa: BLE001
        return {**entry, "unit": unit, "verdict": "exception", "note": str(exc)[:160]}
    if not base.get("built"):
        return {**entry, "unit": unit, "verdict": "nobuild"}
    s0 = base.get("score") or {}
    if s0.get("pct") != 100.0:
        return {**entry, "unit": unit, "verdict": "notext", "note": f"{s0.get('pct'):.2f}%"}
    if s0.get("ok"):
        return {**entry, "unit": unit, "verdict": "already_exact"}
    post = _post(stem)
    try:
        out = prepare_candidate(unit, entry["src"], entry.get("compiler"), entry.get("flags"), post)
    except Exception as exc:  # noqa: BLE001
        return {**entry, "unit": unit, "verdict": "exception", "note": str(exc)[:160]}
    if not out.get("built"):
        return {**entry, "unit": unit, "verdict": "nobuild"}
    s = out.get("score") or {}
    if s.get("ok") and s.get("reloc_equal") and all(
            v == "ok" for v in (s.get("sections") or {}).values()):
        return {**entry, "unit": unit, "verdict": "exact", "post": post,
                "pct": 100.0, "compiler": out.get("compiler"),
                "flags": out.get("flags"), "src": entry["src"],
                "sections": s.get("sections")}
    return {**entry, "unit": unit, "verdict": "still", "note": json.dumps(s.get("sections"))[:200]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--in", dest="inp", required=True)
    ap.add_argument("--out", default="")
    ap.add_argument("--report", default="")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    entries = json.loads(Path(a.inp).read_text())
    if a.limit:
        entries = entries[:a.limit]
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_main6/mwcctmp")
    Path(os.environ["MWCC_TMP"]).mkdir(parents=True, exist_ok=True)
    results = []
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for r in pool.map(_one, entries, chunksize=1):
            results.append(r)
            if r["verdict"] == "exact":
                print(f"  EXACT {r['unit']} {r.get('compiler')} {' '.join(r.get('flags') or [])}",
                      flush=True)
    seen, manifest = set(), []
    for r in results:
        if r["verdict"] not in ("exact", "already_exact") or r["unit"] in seen:
            continue
        seen.add(r["unit"])
        e = {"unit": r["unit"], "src": r["src"]}
        if r.get("post"):
            e["post"] = r["post"]
        if r.get("compiler"):
            e["compiler"] = r["compiler"]
        if r.get("flags"):
            e["flags"] = r["flags"]
        manifest.append(e)
    if a.out:
        Path(a.out).write_text(json.dumps(manifest, indent=1) + "\n")
    if a.report:
        Path(a.report).write_text(json.dumps(results, indent=1) + "\n")
    counts: dict[str, int] = {}
    for r in results:
        counts[r["verdict"]] = counts.get(r["verdict"], 0) + 1
    print(f"w_main6_relign_pass: {len(manifest)} exact of {len(results)} {counts}")
    return 0 if manifest else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
