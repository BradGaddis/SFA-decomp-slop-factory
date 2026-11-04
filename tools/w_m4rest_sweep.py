#!/usr/bin/env python3
"""w_m4rest_sweep.py - exhaustive recipe sweep over the *best* prior body per unit.

`prior_harvest` prunes with a cheap probe cascade: a body that cannot reach 90 % at
six probe compilers is dropped before the full matrix is ever tried. On a slice where
the best body measures 20-90 % that prune is exactly backwards - the recipe that makes
a body exact is often one the probe never compiles. This tool reads the measured
scores out of a harvest database, keeps the bodies that scored highest, and spends the
whole compiler x flag matrix on those only.

    python3 tools/w_m4rest_sweep.py --harvest /var/tmp/w_m4rest/harvest.db \
        --reach /var/tmp/w_m4rest/reach.json --out /var/tmp/w_m4rest/sweep \
        --db /var/tmp/w_m4rest/sweep.db --top 2 --jobs 3

Exit 0 when at least one unit comes back byte-exact with equal relocations and no
extra sections; the manifest it writes is directly submittable.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sqlite3
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import mwcomment  # noqa: E402

POST = ["link_alias.py", "reloc_offset_alias.py", "autopost.py"]
COMPILERS = [f"GC/{v}" for v in
             ("1.0", "1.1", "1.1p1", "1.2.5", "1.2.5n", "1.3", "1.3.2", "1.3.2r",
              "2.0", "2.0p1", "2.5", "2.6", "2.7", "3.0a3", "3.0a3.2", "3.0a3.3",
              "3.0a3.4", "3.0a3p1", "3.0a5", "3.0a5.2")]
FLAGSETS = [
    ["-O4,p"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-use_lmw_stmw", "off"],
    ["-O3,p"],
    ["-O2,p"],
    ["-O4,p", "-opt", "nopropagation"],
    ["-O4,p", "-opt", "noloop"],
    ["-O4,p", "-opt", "nocommonsubs"],
    ["-O4,s", "-use_lmw_stmw", "off", "-func_align", "8"],
    ["-O4,s", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off", "-func_align", "8"],
    ["-O3,s", "-use_lmw_stmw", "off"],
    ["-O2,s"],
    ["-O4,p", "-schedule", "off"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0", "-schedule", "off"],
]

SCHEMA = """
create table if not exists probe (
  unit text, src text, compiler text, flags text, built int, pct real,
  cand_len int, retail_len int, extra text, reloc int, ts real,
  primary key (unit, src, compiler, flags));
create table if not exists best (
  unit text primary key, src text, compiler text, flags text, pct real, reloc int,
  extra text, ts real);
"""


def has_extab(retail: Path) -> bool:
    try:
        out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(retail)]).stdout
    except Exception:  # noqa: BLE001
        return False
    return bool(re.search(r"\]\s+extab\s", out))


def post_chain(obj: Path, retail: Path) -> None:
    snap = mwcomment.snapshot(obj)
    for tool in POST:
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)
    mwcomment.resync(snap, obj)


def pick(harvest: str, top: int, reach: dict) -> dict[str, list[str]]:
    """unit -> the `top` distinct sources with the highest measured .text score."""
    con = sqlite3.connect(f"file:{harvest}?mode=ro", uri=True)
    best: dict[str, list[tuple[float, str]]] = {}
    for unit, src, pct in con.execute(
            "select unit, src, max(pct) from wide_score where pct is not null "
            "group by unit, src"):
        best.setdefault(unit, []).append((-pct, src))
    # a body that never compiled has cand_len -1 and cannot be exact
    for unit, cand in con.execute(
            "select unit, max(cand_len) from wide_score where cand_len > 0 group by unit"):
        pass
    con.close()
    out = {}
    for unit, rows in best.items():
        if unit not in reach:
            continue
        rows.sort()
        out[unit] = [s for _, s in rows[:top]]
    return out


def verify(unit: str, src: Path, obj: Path, compiler: str, flags: list[str],
           retail: Path, extab: bool) -> dict:
    f = list(flags)
    if extab:
        f = f + ["-Cpp_exceptions", "on"]
    ok, _log, used = M.build_like_install(src, obj, compiler, f, retail)
    if not ok:
        return {"built": 0, "pct": None, "cand_len": -1}
    a = M.section_bytes(obj)
    b = M.section_bytes(retail)
    n = len(a.get(".text", b""))
    rt = len(b.get(".text", b""))
    if n != rt:
        return {"built": 1, "pct": None, "cand_len": n, "retail_len": rt}
    sc = M.score(unit.split(":")[0], unit.split(":")[1], obj, retail)
    extra = sc.get("extra_sections")
    reloc = sc.get("reloc_equal")
    pct = sc["pct"]
    if pct == 100.0 and (extra or not reloc):
        post_chain(obj, retail)
        sc = M.score(unit.split(":")[0], unit.split(":")[1], obj, retail)
        pct, extra, reloc = sc["pct"], sc.get("extra_sections"), sc.get("reloc_equal")
    elif pct == 100.0:
        post_chain(obj, retail)
        sc = M.score(unit.split(":")[0], unit.split(":")[1], obj, retail)
        pct, extra, reloc = sc["pct"], sc.get("extra_sections"), sc.get("reloc_equal")
    sections = all(a.get(k) == b.get(k) for k in set(a) | set(b))
    return {"built": 1, "pct": pct, "cand_len": n, "retail_len": rt,
            "extra": extra, "reloc": reloc, "sections": sections, "flags": used}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--harvest", required=True)
    ap.add_argument("--reach", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--db", required=True)
    ap.add_argument("--manifest", default="")
    ap.add_argument("--top", type=int, default=2)
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)

    reach = {r["name"]: f'{r["module"]}:{r["name"]}'
             for r in json.loads(Path(a.reach).read_text())["reachable"]}
    todo = [(reach[k], v) for k, v in pick(a.harvest, a.top, reach).items()]
    work = Path(a.out)
    (work / "src").mkdir(parents=True, exist_ok=True)
    (work / "obj").mkdir(parents=True, exist_ok=True)

    con = sqlite3.connect(a.db)
    con.executescript(SCHEMA)

    def run(item):
        unit, srcs = item
        module, _, name = unit.partition(":")
        retail = M.unit_paths(module, name)["retail"]
        extab = has_extab(retail)
        rows, best = [], None
        for src in srcs:
            p = Path(src)
            if not p.is_file():
                continue
            tag = hashlib.sha1(f"{src}:{p.stat().st_mtime_ns}".encode()).hexdigest()[:14]
            suf = ".cp" if p.suffix.lower() in (".cp", ".cpp", ".cc") else ".c"
            staged = work / "src" / f"b{tag}{suf}"
            if not staged.exists():
                staged.write_bytes(p.read_bytes())
            obj = work / "obj" / f"{module}__{name}.o"
            for cc in COMPILERS:
                for flags in FLAGSETS:
                    r = verify(unit, staged, obj, cc, flags, retail, extab)
                    rows.append((unit, src, cc, " ".join(flags), r["built"],
                                 r["pct"], r.get("cand_len", -1),
                                 r.get("retail_len", 0), json.dumps(r.get("extra") or []),
                                 1 if r.get("reloc") else 0, time.time()))
                    if r.get("pct") == 100.0 and r.get("reloc") and not r.get("extra"):
                        best = {"unit": unit, "src": src, "compiler": cc,
                                "flags": flags, "sections": r.get("sections")}
                        break
                if best:
                    break
            if best:
                break
        if not best:
            scored = [x for x in rows if x[5] is not None]
            if scored:
                top = max(scored, key=lambda x: x[5])
                best = {"unit": unit, "pct": top[5], "src": top[1], "compiler": top[2],
                        "flags": top[3].split(), "sections": False}
        return rows, best

    hits, report = [], []
    t0 = time.time()
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for i, (rows, best) in enumerate(ex.map(run, sorted(todo)), 1):
            con.executemany("insert or replace into probe values (?,?,?,?,?,?,?,?,?,?,?)",
                            rows)
            if best:
                con.execute("insert or replace into best values (?,?,?,?,?,?,?,?)",
                            (best["unit"], best["src"], best.get("compiler", ""),
                             " ".join(best.get("flags", [])), best.get("pct", 0.0),
                             1 if best.get("reloc") or best.get("sections") else 0,
                             json.dumps(best.get("extra") or []), time.time()))
                report.append(best)
                if best.get("pct") == 100.0 and best.get("sections"):
                    hits.append(best)
                    print(f"  HIT {best['unit']} {best['compiler']} "
                          f"{' '.join(best['flags'])}", flush=True)
            con.commit()
            if i % 20 == 0:
                print(f"  {i}/{len(todo)} units, {len(hits)} hits, "
                      f"{round(time.time() - t0)}s", flush=True)
    con.commit()
    con.close()
    print(f"{len(hits)} hits of {len(todo)} units in {round(time.time() - t0)}s")
    report.sort(key=lambda r: -(r.get("pct") or 0))
    for r in report[:15]:
        print(f"  {r.get('pct', 0):6.2f} {r['unit']:22s} {r.get('compiler', ''):10s} "
              f"{' '.join(r.get('flags', []))}")
    if a.manifest and hits:
        Path(a.manifest).write_text(json.dumps(hits, indent=1) + "\n")
    return 0 if hits else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
