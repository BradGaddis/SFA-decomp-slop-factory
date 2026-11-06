#!/usr/bin/env python3
"""Turn verified rows into one manifest, re-verifying each body at submit time.

The wave's evidence lives in `w_small2_recipe` (unit, compiler, flags, pct, verdict) and
`w_small2_exact` (what is queued). A row is not evidence that the *bytes on disk* are still
the bytes that measured 100 %, so every entry is recompiled through `unit_sections.one`
immediately before the manifest is written: a body that drifted is dropped loudly instead of
being discovered by the drain, which is the expensive direction.

    python3 tools/w_small2_submit.py --dry-run
    python3 tools/w_small2_submit.py --wave w_small2

The manifest carries `compiler` and `flags` for each unit because the installer refuses an
entry without them (see integrate.submit) and because those two tokens are half of the four
facts a match is.
"""
from __future__ import annotations

import argparse
import io
import json
import os
import sqlite3
import sys
import time
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_small2_sweep as S  # noqa: E402
from unit_sections import one  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_small2"


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=60)
    c.execute("""CREATE TABLE IF NOT EXISTS w_small2_ship (
        unit TEXT PRIMARY KEY, src TEXT, compiler TEXT, flags TEXT,
        status TEXT, note TEXT, ts REAL)""")
    c.commit()
    return c


def pending(c: sqlite3.Connection) -> list[dict]:
    # Prefer a recipe that names an optimisation flag: integrate.submit refuses an entry with
    # an empty flag list, and an empty list means "the base CFLAGS" (-O4,p) - a fact worth
    # writing down rather than omitting. Ties prefer more flags, then the name, so the choice
    # is deterministic across runs.
    rows = c.execute(
        "SELECT unit, compiler, flags FROM w_small2_recipe WHERE verdict='exact' "
        "ORDER BY unit, length(flags) DESC, flags").fetchall()
    out = []
    shipped = {r[0] for r in c.execute(
        "SELECT unit FROM w_small2_ship WHERE status IN ('submitted','dry')")}
    picked: dict[str, tuple[str, str]] = {}
    for unit, compiler, flags in rows:
        if unit not in picked:          # rows are ordered best-first per unit
            picked[unit] = (compiler, flags)
    for unit, (compiler, flags) in sorted(picked.items()):
        if unit in shipped:
            continue
        f = flags.split() or ["-O4,p"]
        path = S.src_path(unit, compiler, flags.split())
        if not path.is_file():
            continue
        out.append({"unit": unit, "compiler": compiler, "flags": f, "src": str(path)})
    return out


def reverify(entry: dict) -> tuple[bool, str]:
    buf = io.StringIO()
    try:
        with redirect_stdout(buf):
            rc = one(entry["unit"], entry["src"], entry["compiler"], entry["flags"], "")
    except Exception as exc:  # noqa: BLE001
        return False, f"raised {exc!r}"
    return rc == 0, buf.getvalue().strip()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--wave", default="w_small2")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--unit", default=None)
    ap.add_argument("--allow-partial", action="store_true",
                    help="submit the entries that verify even when others fail")
    a = ap.parse_args(argv)
    c = conn()
    entries = pending(c)
    if a.unit:
        entries = [e for e in entries if e["unit"] == a.unit]
    if not entries:
        print("nothing to submit")
        return 0
    from faithful import ASM_BLOCK, ASM_DEF  # noqa: PLC0415
    good, bad = [], []
    for e in entries:
        text = Path(e["src"]).read_text(errors="replace")
        blocks = ASM_DEF.findall(text) + ASM_BLOCK.findall(text)
        if blocks:
            bad.append((e, f"asm block(s) {blocks[:2]} - a transcription is not a "
                           f"reconstruction"))
            print(f"DROP {e['unit']}: asm block(s) {blocks[:2]}")
            continue
        ok, msg = reverify(e)
        (good if ok else bad).append((e, msg))
        if not ok:
            print(f"DROP {e['unit']}: {msg[:200]}")
    if bad and not a.allow_partial:
        print(f"\n{len(bad)} of {len(entries)} entr(ies) no longer verify; nothing written. "
              f"Re-run with --allow-partial to ship the {len(good)} that do.")
        c.executemany("INSERT OR REPLACE INTO w_small2_ship VALUES (?,?,?,?,?,?,?)",
                      [(e["unit"], e["src"], e["compiler"], " ".join(e["flags"]), "dropped",
                        m[:400], time.time()) for e, m in bad])
        c.commit()
        return 1
    if not good:
        print("no entry verifies")
        return 1
    manifest = WORK / f"manifest_{a.wave}_{time.strftime('%H%M%S')}.json"
    manifest.write_text(json.dumps(
        [{"unit": e["unit"], "src": e["src"], "compiler": e["compiler"],
          "flags": e["flags"]} for e, _ in good], indent=1) + "\n")
    total = 0
    for e, _ in good:
        mod, _, stem = e["unit"].rpartition(":")
        obj = M.unit_paths(mod or "main", stem)["retail"]
        try:
            total += obj.stat().st_size
        except OSError:
            pass
    print(f"manifest {manifest.name}: {len(good)} unit(s), {total} retail byte(s)")
    if a.dry_run:
        print("(dry run - not queued)")
        return 0
    import integrate  # noqa: PLC0415 - its import runs a schema create only
    res = integrate.submit(manifest, a.wave)
    print(json.dumps(res))
    c.executemany("INSERT OR REPLACE INTO w_small2_ship VALUES (?,?,?,?,?,?,?)",
                  [(e["unit"], e["src"], e["compiler"], " ".join(e["flags"]), "submitted",
                    manifest.name, time.time()) for e, _ in good])
    c.commit()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
