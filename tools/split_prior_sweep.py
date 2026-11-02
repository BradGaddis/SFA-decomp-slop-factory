#!/usr/bin/env python3
"""Score every prior body against its *new per-function* split unit, in one pass.

The split-repair lane broke 44 collapsed `.text` regions into per-function units.
233 of the new units already had a finished body on disk, but that body was scored
against the *collapsed* unit (one object holding 41 functions), so it measured ~0%
and was never reconsidered.  Re-pairing body -> per-function retail object is the
whole trick: nothing about the source has to change for it to be exact.

This driver does the re-pairing in the cheapest order that can still succeed:

  * one short staged copy of the body per unit (mwcc ignores a source basename
    after 63 characters, and a wave's scratch path is often longer than that);
  * `.text` compared before the post chain runs, because the post chain is three
    Python processes and the comparison is a byte slice -- a body whose `.text`
    already differs cannot be rescued by a relocation retarget;
  * the six recipes the corpus actually needs, then the remaining compilers in
    the order the retail prologue idiom implies (`prior_harvest.narrow_compilers`).

Results go to the project database (`split_score` per recipe, `split_sweep` per
unit), never to a text ledger, and `--manifest` emits the `integrate.py --submit`
shape for whatever is exact.

    MWCC_TMP=/var/tmp/w_new2/tmp python3 tools/split_prior_sweep.py \\
        --jobs 6 --manifest /var/tmp/w_new2/manifest.json
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import mwcomment  # noqa: E402
import prior_harvest as P  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
POST = ["link_alias.py", "reloc_offset_alias.py", "autopost.py"]

# The six recipes the lane's own measurements justify (order = cost order).
FLAGSETS = [
    ["-O4,p"],
    ["-O3,p"],
    ["-O4,p", "-opt", "nostrength"],
    ["-O4,p", "-opt", "nocse"],
    ["-O4,s", "-use_lmw_stmw", "off"],
    ["-O4,p", "-fp_contract", "off"],
]
# Compilers are only worth a second compile when the body is already close; a body
# at 20% under GC/1.3 is a different function, not a different code generator.
FLOOR = 40.0

SCHEMA = """
create table if not exists split_score (
  unit text, module text, src text, sha text, compiler text, flags text,
  pct real, text_equal int, ok int, extra text, ts real,
  primary key (module, unit, sha, compiler, flags));
create index if not exists split_score_unit on split_score(unit);
create table if not exists split_sweep (
  unit text, module text, bytes int, pct real, ok int, compiler text, flags text,
  src text, note text, tried int, ts real,
  primary key (module, unit));
"""


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=60)
    c.executescript(SCHEMA)
    return c


def pairs(only: list[str] | None = None) -> list[dict]:
    """The 233 new units that already have a prior body, biggest first."""
    c = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    rows = c.execute(
        "select d.module, d.unit, d.bytes, p.path from split_repair_detail d "
        "join split_prior p on p.module=d.module and p.func=d.unit "
        "where d.has_prior=1 order by d.bytes desc, d.unit").fetchall()
    out = []
    for module, unit, nbytes, path in rows:
        if only and unit not in only:
            continue
        out.append({"module": module, "unit": unit, "bytes": nbytes, "src": Path(path)})
    return out


def stage(src: Path) -> tuple[Path, str]:
    """A short, immutable copy: mwcc truncates a source basename after 63 chars."""
    data = src.read_bytes()
    sha = hashlib.sha256(data).hexdigest()
    suf = ".cp" if src.suffix.lower() in (".cp", ".cpp", ".cc") else ".c"
    dst = Path("/var/tmp/w_new2/src") / f"b{sha[:16]}{suf}"
    if not dst.exists():
        dst.parent.mkdir(parents=True, exist_ok=True)
        tmp = dst.with_name(dst.name + f".{os.getpid()}.tmp")
        tmp.write_bytes(data)
        tmp.replace(dst)
    return dst, sha


def post_chain(obj: Path, retail: Path) -> None:
    snap = mwcomment.snapshot(obj)
    for tool in POST:
        t = ROOT / "tools" / tool
        if t.is_file():
            import subprocess  # noqa: PLC0415
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False, cwd=ROOT)
    mwcomment.resync(snap, obj)


def compilers_for(module: str, unit: str) -> list[str]:
    """Default compiler first, then whatever the retail prologue idiom allows."""
    asm = Path(M.unit_paths(module, unit)["asm"])
    narrowed, why = P.narrow_compilers(list(P.COMPILERS), asm)
    first = ["GC/1.3"] if "GC/1.3" in narrowed else []
    rest = [c for c in narrowed if c not in first]
    return first + rest, why


def sweep_unit(p: dict) -> dict:
    module, unit = p["module"], p["unit"]
    src, sha = stage(p["src"])
    paths = M.unit_paths(module, unit)
    retail = Path(paths["retail"])
    rt_text = M.section_bytes(retail).get(".text", b"")
    comps, why = compilers_for(module, unit)
    work = Path("/var/tmp/w_new2/obj") / f"{module}__{unit}"
    work.mkdir(parents=True, exist_ok=True)
    obj = work / "c.o"
    rows: list[tuple] = []
    best = {"pct": -1.0, "ok": False, "compiler": "", "flags": ""}
    tried = 0
    nocompile = False
    log_tail = ""
    for ci, comp in enumerate(comps):
        for flags in FLAGSETS:
            tried += 1
            if obj.exists():
                obj.unlink()
            ok, log, used = M.build_like_install(src, obj, comp, list(flags), retail)
            if not ok:
                nocompile = True
                log_tail = (log or "").strip().splitlines()[-1:] or [""]
                log_tail = log_tail[0][:200]
                continue
            cb = M.section_bytes(obj)
            ct = cb.get(".text", b"")
            text_equal = ct == rt_text
            # Word-match percent without the post chain (which cannot change .text).
            words = len(rt_text) // 4
            eq = sum(1 for i in range(min(words, len(ct) // 4))
                     if rt_text[i * 4:i * 4 + 4] == ct[i * 4:i * 4 + 4])
            pct = 100.0 * eq / words if words else (100.0 if text_equal else 0.0)
            okk = False
            extra = ""
            if text_equal:
                post_chain(obj, retail)
                sc = M.score(module, unit, obj, retail)
                pct = sc["pct"]
                okk = bool(sc["ok"])
                extra = ",".join(sc.get("extra_sections") or [])
            rows.append((unit, module, str(p["src"]), sha, comp,
                         " ".join(flags), pct, int(text_equal), int(okk), extra,
                         time.time()))
            if pct > best["pct"] or (okk and not best["ok"]):
                best = {"pct": pct, "ok": okk, "compiler": comp,
                        "flags": " ".join(flags)}
            if okk:
                return {"unit": unit, "module": module, "bytes": p["bytes"],
                        "best": best, "rows": rows, "tried": tried,
                        "note": "exact", "why": why, "src": str(p["src"])}
        # A different compiler only matters when the body is already plausible.
        if best["pct"] < FLOOR:
            break
    note = "nocompile" if best["pct"] < 0 else "near" if best["pct"] >= 90 else "no-match"
    return {"unit": unit, "module": module, "bytes": p["bytes"], "best": best,
            "rows": rows, "tried": tried, "note": note + (f" ({log_tail})" if nocompile else ""),
            "why": why, "src": str(p["src"])}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--manifest", default="")
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv)
    if not os.environ.get("MWCC_TMP"):
        os.environ["MWCC_TMP"] = "/var/tmp/w_new2/tmp"
    todo = pairs(a.unit or None)
    if not todo:
        raise SystemExit("no (unit, prior body) pairs to sweep")
    t0 = time.time()
    results = []
    with ThreadPoolExecutor(a.jobs) as ex:
        for r in ex.map(sweep_unit, todo):
            results.append(r)
            if not a.quiet:
                b = r["best"]
                print(f"{r['module']}:{r['unit']:24s} {r['bytes']:5d}B "
                      f"{b['pct']:7.2f}% {r['note'][:40]:40s} "
                      f"{b['compiler'] or '-':10s} {b['flags']}", flush=True)
    c = conn()
    for r in results:
        c.executemany(
            "insert or replace into split_score values (?,?,?,?,?,?,?,?,?,?,?)", r["rows"])
        c.execute("insert or replace into split_sweep values (?,?,?,?,?,?,?,?,?,?,?)",
                  (r["unit"], r["module"], r["bytes"], r["best"]["pct"],
                   int(r["best"]["ok"]), r["best"]["compiler"], r["best"]["flags"],
                   r["src"], r["note"], r["tried"], time.time()))
    c.commit()
    c.close()
    exact = [r for r in results if r["best"]["ok"]]
    man = [{"unit": r["unit"], "module": r["module"], "src": r["src"],
            "compiler": r["best"]["compiler"],
            "flags": r["best"]["flags"].split()} for r in exact]
    if a.manifest:
        Path(a.manifest).write_text(json.dumps(man, indent=1) + "\n")
    by = {}
    for r in results:
        band = ("<=64" if r["bytes"] <= 64 else "65-256" if r["bytes"] <= 256
                else "257-1k" if r["bytes"] <= 1024 else ">=1k")
        e = by.setdefault(band, [0, 0, 0])
        e[0] += 1
        if r["best"]["ok"]:
            e[1] += 1
            e[2] += r["bytes"]
    print(json.dumps({
        "units": len(results), "exact": len(exact),
        "exact_bytes": sum(r["bytes"] for r in exact),
        "bands": by, "seconds": round(time.time() - t0, 1),
        "manifest": a.manifest}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
