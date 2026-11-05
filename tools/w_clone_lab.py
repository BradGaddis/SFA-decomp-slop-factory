#!/usr/bin/env python3
"""Score a grid of source spellings against retail on the installer's own path.

`tools/variant_lab.py` is the project's variant grid, but its `--flags` argument is
`nargs='*'`, so argparse refuses every real mwcc flag set (`-O4,p -sdata 0` is parsed as
options) and the one spelling it does accept (`--flags=-O4,p,-sdata,0`) reaches the
compiler as a single token: the run prints `0 exact of 0 built`. This tool takes the flag
string exactly the way `tools/unit_sections.py` takes it (one string, split by
`unit_sections.parse_flags`) and reports the first build error when a variant does not
compile, so a grid never fails silently.

Scoring is `match.build_like_install` + the module's post chain + `match.score`, which is
the same bar `unit_sections.py` applies.

    python3 tools/w_clone_lab.py --unit mbg0:fn_19_7E60 --base base.c \\
        --axes axes.json --compiler GC/1.3 --flags "-O4,p -sdata 0" --jobs 3

`axes.json` is `{axis: [string | {"text": "..."} | {"pattern": "...", "replacement": "..."}]}`;
`{axis}` slots in the base are substituted, otherwise the pattern replacement is applied.
Exit 0 when a variant is byte-exact in every section with equal relocations.
"""
from __future__ import annotations

import argparse
import itertools
import json
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import unit_sections as US  # noqa: E402  (one definition of the flag spelling)


def load_axes(path: Path) -> list[tuple[str, list[dict]]]:
    spec = json.loads(path.read_text())
    out = []
    for name, values in spec.items():
        out.append((name, [v if isinstance(v, dict) else {"text": v} for v in values]))
    return out


def apply_variant(base: str, axes, choice) -> str:
    text = base
    for (name, values), idx in zip(axes, choice, strict=True):
        value = values[idx]
        slot = "{" + name + "}"
        if slot in base:
            text = text.replace(slot, value.get("text", ""))
        elif "pattern" in value:
            before = text
            text = text.replace(value["pattern"], value.get("replacement", ""))
            if text == before:
                raise ValueError(f"axis {name}: pattern not found: {value['pattern']!r}")
        else:
            text = text.replace(slot, value.get("text", ""))
    return text


def score_one(args) -> dict:
    unit, text, compiler, flags, workdir, label = args
    path = Path(workdir) / f"{label}.c"
    path.write_text(text)
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    obj = Path(workdir) / f"{label}.o"
    ok, log, _used = M.build_like_install(path, obj, compiler, flags, retail)
    if not ok:
        err = [ln for ln in log.strip().splitlines() if "Error" in ln or "error" in ln]
        return {"label": label, "built": False, "error": (err or log.strip().splitlines()[-1:])}
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
        script = ROOT / "tools" / tool
        if not script.is_file():
            continue
        argv = [sys.executable, str(script), str(obj)]
        if tool != "autopost.py":
            argv.append(str(retail))
        subprocess.run(argv, cwd=ROOT, capture_output=True, check=False)
    score = M.score(module, stem, obj, retail)
    diff = US.section_diff(Path(obj), retail)
    exact = (score.get("pct") == 100.0 and score.get("reloc_equal") and not diff)
    return {"label": label, "built": True, "pct": score.get("pct"),
            "reloc": score.get("reloc_equal"), "diff": diff, "exact": exact,
            "src": str(path)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--base", required=True)
    ap.add_argument("--axes", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p -sdata 0")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--out", default="")
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)
    flags = US.parse_flags(a.flags) or ["-O4,p"]
    base = Path(a.base).read_text()
    axes = load_axes(Path(a.axes))
    grid = list(itertools.product(*[range(len(v)) for _, v in axes]))
    if a.limit:
        grid = grid[:a.limit]
    out = Path(a.out or (ROOT / "scratch" / "work" / "w_clone" / "lab"))
    out.mkdir(parents=True, exist_ok=True)
    print(f"w_clone_lab: {len(grid)} variants x {a.unit} at {a.compiler} {flags}")
    jobs = []
    for i, choice in enumerate(grid):
        label = "v" + "_".join(str(c) for c in choice)
        jobs.append((a.unit, apply_variant(base, axes, choice), a.compiler, flags,
                     str(out), label))
    hits, errs, best = [], [], []
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for r in ex.map(score_one, jobs):
            if not r["built"]:
                errs.append(r)
            else:
                best.append(r)
                if r["exact"]:
                    hits.append(r)
    best.sort(key=lambda r: -(r.get("pct") or 0))
    for r in best[:5]:
        print(f"  {r['pct']:.2f}% reloc={r['reloc']} {r['label']} {r['diff'][:2]}")
    if errs:
        print(f"  {len(errs)} did not compile; first: {errs[0]['label']}: "
              f"{errs[0]['error']}")
    for r in hits:
        final = Path(a.base).with_suffix(".hit.c")
        final.write_text(Path(r["src"]).read_text())
        print(f"EXACT {r['label']} -> {final}")
    return 0 if hits else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
