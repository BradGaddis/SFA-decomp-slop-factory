#!/usr/bin/env python3
"""Re-measure a candidate under other recipes: a unit is not "wrong flags", it is "some recipe".

Two findings drive this tool. First, `main:fn_801D87CC` sat at 90.00 % for every compiler
version and every `-opt` suboption because the residual was a *scheduler* swap (`lis/addi`
against the return-address store), and `-proc 604` closes it byte for byte. Second, the
registry's flags are *inferred* (from extab ownership and module defaults), so a unit whose
retail object was built with a different `-proc` or optimisation level has no way to say so
and its body gets blamed for a recipe error.

So: keep the body, sweep the recipe. `.text` equality is the cheap filter; a hit is then
confirmed with `unit_sections.one`, which is the installer's bar.

    python3 tools/w_small2_sweep.py --all -j 12
    python3 tools/w_small2_sweep.py --unit main:fn_801D87CC
"""
from __future__ import annotations

import argparse
import multiprocessing as mp
import os
import sqlite3
import sys
import time
import traceback
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_small2"
OUT = WORK / "sweep"

# Recipes in the order they are tried. The first is the registry default so a unit that is
# already right lands on it; the rest are the degrees of freedom this tool found: `-proc`
# changes scheduling, `-O` level changes constant folding, and the compiler version changes
# both. `-proc` goes last on the command line so it overrides the project default.
RECIPES: list[tuple[str, list[str]]] = [
    ("GC/2.6", ["-O4,p"]),
    ("GC/2.6", ["-O4,p", "-proc", "604"]),
    ("GC/2.6", ["-O4,p", "-proc", "750"]),
    ("GC/2.6", ["-O4,p", "-proc", "603"]),
    ("GC/2.6", ["-O3,p"]),
    ("GC/2.6", ["-O2,p"]),
    ("GC/2.6", ["-O3,p", "-proc", "604"]),
    ("GC/2.6", ["-O2,p", "-proc", "604"]),
    ("GC/2.5", ["-O4,p"]),
    ("GC/2.7", ["-O4,p"]),
    ("GC/2.5", ["-O4,p", "-proc", "604"]),
    ("GC/2.7", ["-O4,p", "-proc", "604"]),
]


def parse_flags_text(raw: str) -> list[str]:
    """A flags cell may be a JSON list or a plain string; both spellings appear."""
    raw = (raw or "").strip()
    if not raw:
        return []
    if raw.startswith("["):
        import json
        try:
            val = json.loads(raw)
            return [str(x) for x in val]
        except ValueError:
            pass
    from unit_sections import parse_flags
    return parse_flags(raw) or []


def recipes_for(unit: str) -> list[tuple[str, list[str]]]:
    """The unit's own recipe first, then the deviations that are still worth one compile.

    `mw_version` is per unit in build.ninja (GC/1.2.5n for the Dolphin SDK, GC/1.3 for m0,
    GC/2.6 for most game code), so a matrix that starts at GC/2.6 measures an SDK unit under
    the wrong compiler and calls the body wrong. Home first makes every hit interpretable.
    """
    import w_small2_registry as R  # noqa: PLC0415 - local, avoids a cycle at import
    comp, extras = R.home(unit)
    # `-i <path>` pairs are already in the base CFLAGS; carrying them here would only bloat
    # the tag and duplicate the include set.
    extras, skip = [], False
    for tok in (R.home(unit)[1] or []):
        if skip:
            skip = False
            continue
        if tok == "-i":
            skip = True
            continue
        extras.append(tok)
    out: list[tuple[str, list[str]]] = [
        (comp, extras),
        (comp, extras + ["-proc", "604"]),
        (comp, extras + ["-O3,p"]),
        (comp, extras + ["-O2,p"]),
        (comp, extras + ["-proc", "604", "-O3,p"]),
    ]
    for c2, f2 in RECIPES:
        out.append((c2, f2))
    seen, uniq = set(), []
    for c2, f2 in out:
        key = (c2, tuple(f2))
        if key not in seen:
            seen.add(key)
            uniq.append((c2, f2))
    return uniq


def tag_for(compiler: str, flags: list[str]) -> str:
    """A file-name-safe recipe tag.

    The tag ends up in a path: a comma splits the argument (mwcc), a slash makes a directory
    that does not exist, and `-i <abs path>` pairs put both in. The digest keeps two long
    recipes from colliding in the same directory.
    """
    import hashlib
    import re as _re
    raw = compiler + "|" + " ".join(flags)
    stem = " ".join(flags).replace(",", "-")
    return (_re.sub(r"[^A-Za-z0-9]+", "-", stem)[:40].strip("-")
            + "-" + hashlib.sha1(raw.encode()).hexdigest()[:8])


def src_path(unit: str, compiler: str, flags: list[str]) -> Path:
    """Where `measure` wrote the body it measured under this recipe."""
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    return OUT / f"{module}__{stem}" / f"{stem}__{tag_for(compiler, flags)}{M.source_suffix(module, stem, retail)}"


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=60)
    c.execute("""CREATE TABLE IF NOT EXISTS w_small2_recipe (
        unit TEXT, compiler TEXT, flags TEXT, pct REAL, verdict TEXT, ts REAL,
        PRIMARY KEY (unit, compiler, flags))""")
    c.commit()
    return c


def best_sources(c: sqlite3.Connection, unit: str | None) -> dict[str, str]:
    """Best measured candidate body per unit, with the extension retail demands."""
    rows = c.execute(
        "SELECT unit, source, MAX(pct) FROM w_small2_ledger "
        + ("WHERE unit=? " if unit else "")
        + "GROUP BY unit ORDER BY MAX(pct) DESC", ((unit,) if unit else ())).fetchall()
    out: dict[str, str] = {}
    for u, path, _pct in rows:
        p = Path(path or "")
        if p.is_file():
            out[u] = str(p)
    return out


def measure(job: dict) -> dict:
    unit, src, compiler, flags = job["unit"], job["src"], job["compiler"], job["flags"]
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    d = OUT / f"{module}__{stem}"
    d.mkdir(parents=True, exist_ok=True)
    retail = M.unit_paths(module, stem)["retail"]
    ext = M.source_suffix(module, stem, retail)
    # A comma in the *file name* is fatal: the compile wrapper splits it into two arguments
    # and mwcc reports "Unexpected additional argument 'p_-proc_604.c'", which reads like a
    # missing compiler. `-O4,p` in a tag is the one place that comma appears.
    tag = tag_for(compiler, flags)
    cpath = d / f"{stem}__{tag}{ext}"
    body = Path(src).read_text()
    # The stored body is already wrapped for .cp by w_small2_check; wrapping twice is a
    # no-op because wrap_cpp_linkage refuses a body that already has extern "C".
    if ext == ".cp":
        body = M.wrap_cpp_linkage(body)
    cpath.write_text(body)
    obj = d / f"{stem}__{tag}.o"
    extra = M.with_module_flags(module, list(flags))
    ok, log = M.build(cpath, obj, compiler, extra)
    res = {"unit": unit, "compiler": compiler, "flags": " ".join(extra),
           "src": str(cpath), "pct": 0.0, "verdict": "nocompile" if not ok else "near",
           "note": "" if ok else log[-300:]}
    if not ok:
        return res
    try:
        a = M.section_bytes(obj).get(".text", b"")
        b = M.section_bytes(retail).get(".text", b"")
    except Exception as exc:  # noqa: BLE001
        res["note"] = f"section read failed: {exc!r}"
        return res
    words = min(len(a), len(b)) // 4
    bad = [i for i in range(words) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4]]
    res["pct"] = 100.0 * (words - len(bad)) / words if words else 0.0
    if len(a) != len(b) or bad:
        res["note"] = f"size {len(a)}/{len(b)} diffs={len(bad)} first={hex(bad[0] * 4) if bad else None}"
        return res
    # Text is identical: confirm the sections, relocations and symbols the installer checks.
    import io
    from contextlib import redirect_stdout
    from unit_sections import one  # noqa: PLC0415 - after sys.path setup
    buf = io.StringIO()
    try:
        with redirect_stdout(buf):
            rc = one(unit, str(cpath), compiler, extra, "")
    except Exception as exc:  # noqa: BLE001
        rc, _ = 2, buf.write(f"raised {exc!r}\n{traceback.format_exc()[-400:]}")
    res["verdict"] = "exact" if rc == 0 else "sections"
    res["pct"] = 100.0
    res["note"] = buf.getvalue()[-500:]
    return res


def _init(root: str) -> None:
    os.environ["MWCC_TMP"] = root


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", default=None)
    ap.add_argument("--all", action="store_true")
    ap.add_argument("-j", "--jobs", type=int, default=max(2, os.cpu_count() - 4))
    ap.add_argument("--recipes", default="",
                    help="comma-separated recipe indexes, e.g. 1,2,3 (default: all)")
    a = ap.parse_args(argv)
    c = conn()
    srcs = best_sources(c, a.unit)
    if not srcs:
        print(f"no measured candidate for {a.unit or 'any unit'}")
        return 1
    jobs = []
    for u, s in sorted(srcs.items()):
        rs = recipes_for(u)
        idx = [int(x) for x in a.recipes.split(",") if x.strip()] or list(range(len(rs)))
        for i in idx:
            if i < len(rs):
                jobs.append({"unit": u, "src": s, "compiler": rs[i][0], "flags": rs[i][1]})
    tmp = WORK / ".tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    with mp.Pool(a.jobs, initializer=_init, initargs=(str(tmp),)) as pool:
        results = pool.map(measure, jobs, chunksize=1)
    best: dict[str, dict] = {}
    for r in results:
        c.execute("INSERT OR REPLACE INTO w_small2_recipe VALUES (?,?,?,?,?,?)",
                  (r["unit"], r["compiler"], r["flags"], r["pct"], r["verdict"], time.time()))
        if r["unit"] not in best or r["pct"] > best[r["unit"]]["pct"]:
            best[r["unit"]] = r
    c.commit()
    exact = {}
    for u, r in sorted(best.items(), key=lambda kv: -kv[1]["pct"]):
        if r["verdict"] == "exact":
            exact[u] = r
            print(f"EXACT {u:32s} {r['compiler']} {' '.join(r['flags'].split())}")
        elif r["pct"] >= 95:
            print(f"  {r['pct']:6.2f}% {u:32s} {r['compiler']} {' '.join(r['flags'].split())}"
                  f"  {r['note'][:90]}")
    print(f"\n{len(exact)} exact of {len(best)} unit(s), {len(jobs)} compile(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
