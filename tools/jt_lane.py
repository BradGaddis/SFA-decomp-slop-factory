#!/usr/bin/env python3
"""The jumptable lane: lift a queued `jumptable` unit, then explain exactly what still
separates it from retail instead of reporting one percentage.

A `switch` table is data, so the lane compares data: for every candidate it records which
*defect class* remains, because the five classes have five different mechanical fixes:

    T  .text differs                     -> the body is wrong (case order, sparse cases,
                                            masked value, integer type, flag set)
    O  retail owns tables this object    -> the source must define the sibling tables
       defines that the candidate lacks     (u8* array of `fn_X + addend`)
    N  own table, wrong name             -> `@N` instead of `jumptable_XXXXXXXX`;
                                            tools/local_sym_alias.py renames it
    S  table bytes/reach match but size  -> retail split gives the unit several
       or section shape differs            consecutive `.data` ranges; merge them in
                                            splits.txt so the object is comparable
    R  table retarget only               -> tools/jumptable_sym.py moves the private
                                            table onto the module symbol

A candidate that ends green with no extra sections and equal relocations is written to a
manifest in the shape tools/install_units.py takes.

    python3 tools/jt_lane.py --band 2048 --jobs 10
    python3 tools/jt_lane.py --unit main:fn_80114188 --explain
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import m2c_clean  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = Path("/var/tmp/w_jt3/jt")
CHAIN = ("link_alias.py", "reloc_offset_alias.py", "autopost.py")

COMPILERS = ["GC/1.3", "GC/1.2.5n", "GC/1.3.2", "GC/2.6", "GC/1.0", "GC/3.0a3"]
FLAGSETS = [
    ["-O4,p"],
    ["-O4,p", "-sdata", "0"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O4,s", "-use_lmw_stmw", "off", "-sdata", "0", "-sdata2", "0"],
]


def record(row: dict) -> None:
    conn = sqlite3.connect(DB, timeout=60)
    conn.execute("""create table if not exists jt_lane(
        ts text default current_timestamp, unit text, compiler text, flags text,
        pct real, text_ok int, data_ok int, reloc_ok int, extra text, klass text, note text)""")
    conn.execute("insert into jt_lane(unit,compiler,flags,pct,text_ok,data_ok,reloc_ok,"
                 "extra,klass,note) values(?,?,?,?,?,?,?,?,?,?)",
                 (row["unit"], row.get("compiler"), " ".join(row.get("flags") or []),
                  row.get("pct"),
                  int(row.get("text_ok", 0)), int(row.get("data_ok", 0)),
                  int(row.get("reloc_ok", 0)), ",".join(row.get("extra") or []),
                  row.get("klass"), row.get("note")))
    conn.commit()
    conn.close()


def post_chain(obj: Path, retail: Path) -> None:
    for tool in CHAIN:
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, cwd=ROOT, check=False)


def retail_tables(retail: Path) -> int:
    """How many `.data` ranges suppliers gave this unit (dtk makes one section each)."""
    out = subprocess.run([str(M.ROOT / "build/tools/binutils/powerpc-eabi-readelf"), "-SW",
                          str(retail)], capture_output=True, text=True).stdout
    return sum(1 for line in out.splitlines()
               if "PROGBITS" in line and " .data " in f" {line.split()[1]} ")


def classify(r: dict, obj: Path, retail: Path) -> tuple[str, str]:
    """(class, one-line measured note)."""
    secs = r.get("sections") or {}
    text_ok = secs.get(".text") == "ok"
    data_ok = secs.get(".data") == "ok" and not r.get("extra_sections")
    note = ""
    if not text_ok:
        return "T", f"text {r.get('pct'):.1f}%"
    if data_ok and r.get("reloc_equal"):
        return "OK", "exact"
    if data_ok:
        return "N", "sections equal, relocation names differ"
    # data differs: is the table ours to define?
    want = subprocess.run([str(M.ROOT / "build/tools/binutils/powerpc-eabi-readelf"),
                           "-sW", str(retail)], capture_output=True, text=True).stdout
    have = subprocess.run([str(M.ROOT / "build/tools/binutils/powerpc-eabi-readelf"),
                           "-sW", str(obj)], capture_output=True, text=True).stdout
    own = [ln.split()[-1] for ln in want.splitlines()
           if " OBJECT " in ln and ln.split() and ln.split()[-1].startswith("jumptable_")]
    missing = [n for n in own if n not in have]
    if missing and any("GLOBAL" in ln for ln in want.splitlines()
                       if ln.split() and ln.split()[-1] in missing):
        return "O", f"retail defines {len(missing)} sibling table(s): {', '.join(missing[:3])}"
    if missing:
        return "S", f"retail defines {len(missing)} table(s) named: {', '.join(missing[:2])}"
    return "R", "table lives in a sibling unit"


def _lift_fingerprint(module: str, unit: str) -> str:
    """A key for the cached lift: the toolchain that produced it, plus the retail object.

    The cache was `OUT/<module>__<unit>.c` with no invalidation, so after lift_frame /
    lift_scaffold / m2c_clean changed, a lane re-scored a 2025-era body (11.89% on
    m8:fn_11_3C64C while a fresh lift reached size equality) and concluded the unit was a
    wall (defect #945). The key is content-derived, so a cached body is reused only when
    the code that would produce it and the object it is lifted from are unchanged.
    """
    h = hashlib.sha1()
    for name in ("match.py", "lift_frame.py", "lift_scaffold.py", "m2c_clean.py",
                 "m2c_repair.py", "m2c_typefix.py"):
        p = ROOT / "tools" / name
        try:
            st = p.stat()
            h.update(f"{name}:{int(st.st_mtime)}:{st.st_size}".encode())
        except OSError:
            h.update(f"{name}:missing".encode())
    try:
        retail = M.unit_paths(module, unit)["retail"]
        st = retail.stat()
        h.update(f"{retail.name}:{int(st.st_mtime)}:{st.st_size}".encode())
    except Exception:  # noqa: BLE001 - a missing retail object fails later, loudly
        h.update(b"no-retail")
    return h.hexdigest()[:10]


def one(job: dict) -> dict:
    module, unit = job["module"], job["unit"]
    OUT.mkdir(parents=True, exist_ok=True)
    stem = f"{module}__{unit}"
    fp = _lift_fingerprint(module, unit)
    src = OUT / f"{stem}.{fp}.c"
    if not src.is_file():
        try:
            M.lift(module, unit, src)
        except (Exception, SystemExit):
            return {"unit": f"{module}:{unit}", "klass": "L", "note": "m2c lift failed"}
        if src.is_file():
            raw = src.read_text()
            fixed, counts = m2c_clean.clean(raw)
            if fixed != raw:
                src.write_text(fixed)
                (OUT / f"{stem}.raw.c").write_text(raw)
    if not src.is_file():
        return {"unit": f"{module}:{unit}", "klass": "L", "note": "m2c lift failed"}
    retail = M.unit_paths(module, unit)["retail"]
    obj = OUT / f"{stem}.o"
    used = src
    if not M.build(src, obj, "GC/1.3", ["-O4,p"])[0]:
        try:
            fixed = M.autofix_compile(src.read_text(),
                                      work=OUT / f"{stem}.autofix")
        except Exception:
            fixed = None
        if not fixed:
            row = {"unit": f"{module}:{unit}", "klass": "C",
                   "note": "lift does not compile and cannot be autofixed"}
            record(row)
            return row
        used = OUT / f"{stem}.fixed.c"
        used.write_text(fixed)
    best = None
    for comp in COMPILERS:
        for flags in FLAGSETS:
            ok, _log = M.build(used, obj, comp, flags)
            if not ok:
                continue
            post_chain(obj, retail)
            r = M.score(module, unit, obj)
            k, note = classify(r, obj, retail)
            cand = {"unit": f"{module}:{unit}" if module != "main" else unit,
                    "module": module, "stem": unit, "compiler": comp, "flags": flags,
                    "pct": r.get("pct"), "klass": k, "note": note,
                    "text_ok": (r.get("sections") or {}).get(".text") == "ok",
                    "data_ok": (r.get("sections") or {}).get(".data") == "ok",
                    "reloc_ok": bool(r.get("reloc_equal")),
                    "extra": r.get("extra_sections") or []}
            rank = (k == "OK", cand["text_ok"], cand["data_ok"], cand["reloc_ok"],
                    cand["pct"] or 0.0)
            if best is None or rank > best[0]:
                best = (rank, cand)
            if k == "OK":
                break
        if best and best[0][0]:
            break
    if best is None:
        row = {"unit": f"{module}:{unit}", "klass": "C",
               "note": "does not compile in any grid cell"}
        record(row)
        return row
    cand = best[1]
    record(cand)
    if cand["klass"] == "OK":
        keep = OUT / f"{stem}__exact.c"
        keep.write_text(used.read_text())
        cand["src"] = str(keep)
        cand["exact"] = True
    return cand


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--band", type=int, default=2048)
    ap.add_argument("--band-min", type=int, default=0)
    ap.add_argument("--unit")
    ap.add_argument("--limit", type=int, default=100)
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    ap.add_argument("--quick", action="store_true",
                    help="screen with two compilers only, to rank the slice cheaply")
    ap.add_argument("--skip", action="append", default=[],
                    help="unit to leave to another wave (repeatable)")
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=60)
    if args.unit:
        mod, _, stem = args.unit.rpartition(":")
        mod = mod or "main"
        rows = [(mod, stem, 0)]
    else:
        rows = conn.execute(
            # Filter on bytes, not band: the queue leaves band NULL for the largest
            # units, and `band <= ?` silently dropped them from the slice.
            "select module, unit, bytes from queue where blocker='jumptable' "
            "and bytes <= ? and bytes >= ? order by bytes asc limit ?",
            (args.band, args.band_min, args.limit)).fetchall()
    jobs = [{"module": m, "unit": u, "bytes": b} for m, u, b in rows]
    skip = set(args.skip)
    jobs = [j for j in jobs if f"{j['module']}:{j['unit']}" not in skip
            and j["unit"] not in skip]
    if not jobs:
        print("empty work list")
        return 0
    global COMPILERS, FLAGSETS
    if args.quick:
        COMPILERS, FLAGSETS = COMPILERS[:2], FLAGSETS[:1]
    hits, near = [], []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(one, jobs, chunksize=1):
            cls = res.get("klass")
            print(f"  {res['unit']:<28} {cls:<3} {res.get('note', '')}")
            if res.get("exact"):
                hits.append(res)
            else:
                near.append(res)
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(
        [{"unit": h["unit"], "src": h["src"], "compiler": h["compiler"],
          "flags": h["flags"], "post": None} for h in hits], indent=1) + "\n")
    print(f"{len(hits)} exact of {len(jobs)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
