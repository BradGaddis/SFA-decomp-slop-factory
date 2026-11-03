#!/usr/bin/env python3
"""w_m4_5: score a batch of source variants for one unit, in parallel, compactly.

The authoring loop is "write a variant, compile, read the first differing word, edit".
Doing that one file per shell round trip costs a round trip per variant; this takes
every candidate at once, scores each through the installer's own preflight
(`handlers.lanes.prepare_candidate`, so module flags / unit_mw / post chain apply),
and prints one line per variant sorted by score, with the diff around the first
mismatch for the best one.

    python3 tools/w_m4_5_v.py m4:fn_8_42A3C /var/tmp/w_m4_5/v/*.c --jobs 8
    python3 tools/w_m4_5_v.py m4:fn_8_42A3C v1.c --flags "-O4,p -sdata 0 -sdata2 0"
    python3 tools/w_m4_5_v.py m4:fn_8_42A3C v1.c --all-compilers

Exit 0 when a variant is byte-exact with equal relocations and no extra sections.
"""
from __future__ import annotations

import argparse
import glob
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

COMPILERS = ["GC/1.3", "GC/1.2.5n", "GC/1.3.2", "GC/2.6", "GC/3.0a3",
             "GC/1.0", "GC/1.1p1", "GC/2.0"]

FLAGSETS = [
    ["-O4,p", "-Cpp_exceptions", "off", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-Cpp_exceptions", "off", "-sdata", "0", "-sdata2", "0", "-opt", "noloop"],
    ["-O4,p", "-Cpp_exceptions", "off", "-sdata", "0", "-sdata2", "0",
     "-opt", "nocommonsubs"],
    ["-O4,p", "-Cpp_exceptions", "off", "-sdata", "0", "-sdata2", "0",
     "-opt", "nopeephole"],
    ["-O4,p", "-Cpp_exceptions", "off", "-sdata", "0", "-sdata2", "0",
     "-opt", "noproppagation"],
    ["-O3,p", "-Cpp_exceptions", "off", "-sdata", "0", "-sdata2", "0"],
]


def _one(args: tuple) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    unit, src, compiler, flags = args
    try:
        out = prepare_candidate(unit, src, compiler, flags)
    except Exception as exc:  # noqa: BLE001
        return {"src": src, "built": False, "error": str(exc)}
    if not out.get("built"):
        return {"src": src, "built": False, "compiler": out.get("compiler"),
                "flags": out.get("flags"),
                "error": (out.get("error") or "").strip().splitlines()[-2:]}
    sc = out["score"]
    return {"src": src, "built": True, "pct": sc.get("pct") or 0.0,
            "ok": bool(sc.get("ok")), "reloc": sc.get("reloc_equal"),
            "extra": sc.get("extra_sections"), "obj": out.get("obj"),
            "compiler": out.get("compiler"), "flags": out.get("flags")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src", nargs="+")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default="")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--all-compilers", action="store_true")
    ap.add_argument("--flagmatrix", action="store_true")
    ap.add_argument("--diff", action="store_true", help="listing of the best variant")
    a = ap.parse_args(argv)

    files: list[str] = []
    for s in a.src:
        files.extend(sorted(glob.glob(s)) or [s])
    flags = a.flags.replace(", ", " ").split() or None
    jobs = []
    if a.flagmatrix and a.compiler:
        comps = [a.compiler]
        fset = FLAGSETS
    elif a.all_compilers:
        comps = COMPILERS
        fset = [flags or ["-O4,p", "-Cpp_exceptions", "off", "-sdata", "0",
                          "-sdata2", "0"]]
    else:
        comps = [a.compiler]
        fset = [flags]
    for f in files:
        for c in comps:
            for fs in fset:
                jobs.append((a.unit, f, c, fs))

    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        res = list(pool.map(_one, jobs))

    res.sort(key=lambda r: (-(r.get("pct") or -1), r["src"]))
    best = None
    for r in res:
        tag = "EXACT" if r.get("ok") else "     "
        if r.get("built"):
            print(f"{tag} {Path(r['src']).name:28s} {r['pct']:6.2f}% "
                  f"reloc={r['reloc']} extra={r['extra']} "
                  f"[{r['compiler']} {' '.join(r['flags'] or [])}]")
            if best is None:
                best = r
        else:
            print(f"FAIL  {Path(r['src']).name:28s} {r.get('error')}")
    if a.diff and best and best.get("obj"):
        import m89b_score  # noqa: PLC0415
        r = m89b_score.one(a.unit, best["src"], best["compiler"], best["flags"],
                           ctx=4, show=60, listing=True)
        m89b_score.report(r, quiet=True)
        obj = m89b_score.disasm(Path(r["obj"]))
        ref = m89b_score.disasm(Path(r["retail"]))
        n = max(len(obj), len(ref))
        for i in range(n):
            rw = ref[i] if i < len(ref) else "<end>"
            cw = obj[i] if i < len(obj) else "<end>"
            print(f"{i:4d} {'  ' if rw == cw else '!!'} R {rw:40s} | C {cw}")
    exact = [r for r in res if r.get("ok")]
    print(f"# {len(exact)}/{len(res)} exact")
    return 0 if exact else 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
