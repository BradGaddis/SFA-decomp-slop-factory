#!/usr/bin/env python3
"""Declare axes, generate source variants, score them all in parallel.

Every wave in this project has needed the same thing and each one wrote it again from
scratch: eleven `gen*.py` scripts under /var/tmp build a grid of source spellings with
`itertools.product` over string templates, write the variants into a directory, compile
them all and report the best. They differ only in the template and the axis values, so
the capability belongs here once:

    axes.json    {"decl": ["u32 a; u32 b;", "u32 b; u32 a;"],
                  "home": ["p = (T*)(base + 4);", "p = (T*)base; p++;" ]}

    python3 tools/variant_lab.py --base body.c --axes axes.json --unit m4:fn_8_42A3C

The base may use `{axis}` placeholders, or, if it has none, each variant is the base with
the axis's replacement applied where the axis names a `pattern` -> `replacement` pair.
Axes compose as a product; `--limit` caps the grid and `--jobs` keeps the machine sane.

Scoring is the build's own path: `match.build_like_install` (which retries with
`-Cpp_exceptions on` when retail owns `.extab`), then the module's addressing mode and
the post chain (link_alias, reloc_offset_alias, autopost), then `match.score`. A variant
is a hit only when text, relocations and sections all match, which is the install bar.
"""
from __future__ import annotations

import argparse
import itertools
import json
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import unit_sections  # noqa: E402  (parse_flags: one flag parser, not a second one)


def resolve_flags(raw: str) -> list[str]:
    """One flag list from every spelling a caller may use.

    `--flags` is a single string because argparse cannot take a value that begins with
    `-` (every mwcc flag) as a space-separated token: `--flags -O4,p -sdata 0` died with
    "unrecognized arguments". The comma/space tokenisation is `unit_sections.parse_flags`,
    the exact helper the installer's own `--flags` already uses.
    """
    return unit_sections.parse_flags(raw) or ["-O4,p"]


def load_axes(path: Path) -> list[tuple[str, list[dict]]]:
    """[{name, values}] where a value is either a string or {pattern, replacement}."""
    spec = json.loads(path.read_text())
    axes = []
    if isinstance(spec, dict):
        for name, values in spec.items():
            axes.append((name, [v if isinstance(v, dict) else {"text": v} for v in values]))
    else:
        raise ValueError("axes must be an object of name -> [values]")
    return axes


def apply_variant(base: str, axes: list[tuple[str, list[dict]]], choice: tuple[int, ...]) -> str:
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
    unit, source_text, compiler, flags, workdir, label = args
    path = Path(workdir) / f"{label}.c"
    path.write_text(source_text)
    module = unit.split(":")[0] if ":" in unit else "main"
    opts = M.with_module_flags(module, flags)
    retail = M.unit_paths(module, unit.split(":")[-1])["retail"]
    obj = Path(workdir) / f"{label}.o"
    ok, log, used = M.build_like_install(path, obj, compiler, opts, retail)
    if not ok:
        return {"label": label, "built": False, "error": log.strip().splitlines()[-1:] or ["?"]}
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
        script = ROOT / "tools" / tool
        if not script.is_file():
            continue
        argv = [sys.executable, str(script), str(obj)]
        if tool != "autopost.py":
            argv.append(str(retail))
        import subprocess
        subprocess.run(argv, cwd=ROOT, capture_output=True, check=False)
    score = M.score(module, unit.split(":")[-1], obj, retail)
    return {"label": label, "built": True, "pct": score.get("pct"),
            "ok": bool(score.get("ok")), "reloc_equal": score.get("reloc_equal"),
            "extra": score.get("extra_sections"), "flags": used, "size": score.get("size")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--base", required=True, help="source template (may contain {axis} slots)")
    ap.add_argument("--axes", required=True, help="JSON object: axis -> [values]")
    ap.add_argument("--unit", required=True, help="module:unit the variants are for")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p",
                    help="mwcc flags, one string (e.g. '-O4,p -sdata 0')")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--limit", type=int, default=0, help="cap the grid (0 = all)")
    ap.add_argument("--out", default="", help="directory for the generated sources")
    ap.add_argument("--keep", action="store_true", help="keep every variant, not only hits")
    a = ap.parse_args(argv)
    flags = resolve_flags(a.flags)

    base = Path(a.base).read_text()
    axes = load_axes(Path(a.axes))
    grid = list(itertools.product(*[range(len(v)) for _, v in axes]))
    if a.limit:
        grid = grid[: a.limit]
    workdir = a.out or tempfile.mkdtemp(prefix="varlab-")
    Path(workdir).mkdir(parents=True, exist_ok=True)
    print(f"variant_lab: {len(grid)} variants x {a.unit} at {a.compiler} "
          f"{' '.join(flags)}", flush=True)

    jobs = []
    for n, choice in enumerate(grid):
        label = f"v{n:04d}_" + "_".join(
            f"{name}{idx}" for (name, _v), idx in zip(axes, choice))
        try:
            text = apply_variant(base, axes, choice)
        except ValueError as exc:
            print(f"  skip {label}: {exc}")
            continue
        jobs.append((a.unit, text, a.compiler, flags, workdir, label))

    best, hits = [], []
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for row in pool.map(score_one, jobs):
            if not row.get("built"):
                continue
            best.append(row)
            if row["ok"]:
                hits.append(row)
                print(f"  EXACT {row['label']}  {row['size']}B", flush=True)
    best.sort(key=lambda r: -(r.get("pct") or 0))
    for row in best[:10]:
        print(f"  {row['pct']:6.2f}%  {row['label']}  reloc={row['reloc_equal']} "
              f"extra={row['extra']}", flush=True)
    if hits:
        manifest = Path(workdir) / "manifest.json"
        manifest.write_text(json.dumps(
            [{"unit": a.unit, "src": str(Path(workdir) / f"{h['label']}.c"),
              "compiler": a.compiler, "flags": h["flags"]} for h in hits], indent=1) + "\n")
        print(f"variant_lab: {len(hits)} exact -> {manifest}")
    else:
        print(f"variant_lab: 0 exact of {len(best)} built")
    return 0 if hits else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
