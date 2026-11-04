#!/usr/bin/env python3
"""Verify candidate bodies with the full-section acceptance test and emit a wave manifest.

The extab class (1,073 units) was labelled a *section* blocker, but retail's tables are a
byproduct of the body: mwcc re-emits them whenever the compiled function's frame matches, and
the build already appends `-Cpp_exceptions on` for any unit whose retail object owns extab.
The class is therefore a body class, and the only cheap win inside it is a body that is already
text-exact but was measured with flags that never emitted the tables.

`unit_sections.py` is the single source of truth here (retail vs candidate, every allocatable
section, after the build's post chain). This tool runs it for a batch, keeps only exact units,
copies each verified source to a stable wave directory (so the queue pins the bytes this wave
actually measured), and writes a manifest for `integrate.py --submit`.

    python3 tools/w_extab_harvest.py --list /var/tmp/w_extab/candidates.json \
        --out /var/tmp/w_extab/manifest.json

The input list is a JSON array of `{unit, src, compiler, flags}`; `flags` may be a list or a
string. Results are appended to `w_extab_score` in the project database.
"""
from __future__ import annotations

import argparse
import json
import shutil
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WAVE = Path("/var/tmp/w_extab")

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_extab_score (
    ts REAL, unit TEXT, src TEXT, compiler TEXT, flags TEXT,
    pct REAL, sections TEXT, verdict TEXT, detail TEXT
)
"""


def _flags(v) -> list[str]:
    if isinstance(v, list):
        return [str(x) for x in v]
    return str(v or "").replace(",", " ").split()


def check(entry: dict) -> dict:
    """Compile and compare every section, exactly like the install preflight."""
    import match as M
    from handlers.lanes import prepare_candidate

    unit = entry["unit"]
    if ":" not in unit:
        unit = f"main:{unit}"
    module, _, stem = unit.rpartition(":")
    flags = _flags(entry.get("flags"))
    if "-Cpp_exceptions" not in flags:
        flags += ["-Cpp_exceptions", "on"]
    out = prepare_candidate(unit, entry["src"], entry.get("compiler"), flags)
    if not out.get("built"):
        return {**entry, "unit": unit, "pct": 0.0, "verdict": "compile-fail",
                "sections": "", "detail": (out.get("error") or "")[-400:]}
    a = M.section_bytes(Path(out["obj"]))
    b = M.section_bytes(M.unit_paths(module, stem)["retail"])
    diff = [f"{k}: {len(a.get(k) or b'')}/{len(b.get(k) or b'')}"
            for k in sorted(set(a) | set(b)) if a.get(k) != b.get(k)]
    pct = float((out.get("score") or {}).get("pct") or 0.0)
    return {**entry, "unit": unit, "pct": pct,
            "verdict": "exact" if not diff else "sections-differ",
            "sections": json.dumps(diff), "flags_used": out.get("flags") or flags,
            "detail": ""}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--list", required=True)
    ap.add_argument("--out", default=str(WAVE / "manifest.json"))
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--submit", action="store_true")
    a = ap.parse_args(argv)

    entries = json.loads(Path(a.list).read_text())
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        results = list(pool.map(check, entries))

    conn = sqlite3.connect(DB)
    conn.execute(SCHEMA)
    now = time.time()
    for r in results:
        conn.execute("insert into w_extab_score values (?,?,?,?,?,?,?,?,?)",
                     (now, r["unit"], r["src"], r.get("compiler") or "",
                      json.dumps(r.get("flags_used") or r.get("flags")), r["pct"],
                      r.get("sections", ""), r["verdict"], r.get("detail", "")))
    conn.commit()

    exact = [r for r in results if r["verdict"] == "exact"]
    (WAVE / "src").mkdir(parents=True, exist_ok=True)
    manifest = []
    for r in exact:
        # A distinct filename is required: `integrate.submit` pins by content digest *and*
        # original name, so re-submitting bytes the queue already holds under another name is
        # deduped away - which is exactly how a wave with a corrected compiler/flags recipe
        # gets silently discarded and the unit keeps failing the drain.
        name = r["unit"].split(":")[-1]
        dst = WAVE / "src" / f"{name}__w_extab2.c"
        shutil.copyfile(r["src"], dst)
        manifest.append({"unit": r["unit"], "src": str(dst),
                         "compiler": r.get("compiler"),
                         "flags": r.get("flags_used") or _flags(r.get("flags"))})
    Path(a.out).write_text(json.dumps(manifest, indent=1) + "\n")
    for r in results:
        print(f"{r['verdict']:16} {r['pct']:6.2f} {r['unit']:40} {r.get('sections','')}")
    print(f"\nexact {len(exact)}/{len(results)} -> {a.out}")
    if a.submit and manifest:
        import subprocess
        print(subprocess.run([sys.executable, str(ROOT / "tools" / "integrate.py"),
                              "--submit", a.out, "--wave", "w_extab"],
                             capture_output=True, text=True).stdout)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
