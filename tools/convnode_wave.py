#!/usr/bin/env python3
"""Work list for the conversion-node (register home) campaign, and the runner for it.

Two jobs, both keyed off the project database:

  python3 tools/convnode_wave.py build          # populate convnode_unit
  python3 tools/convnode_wave.py run [--units N]

`build` asks the database for every unmatched unit whose best recorded candidate
is >= 90% (attempt, wide_unit, shortpath, function), then *re-measures* every
candidate source it can find for that unit, because several recorded percentages
come from bodies whose .text length does not reproduce under the current
compiler narrowing. A unit only enters the run list when a candidate actually
reproduces retail's size with equal relocations, which is the population the
register-home rule can close.

`run` sweeps conversion-node placement (tools/convnode.py) over that list,
installs the exact ones through tools/install_units.py, and leaves the rest in
`convnode_unit` with the residual instruction that is still wrong.
"""
from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402
import db as DB  # noqa: E402

SCHEMA = """
CREATE TABLE IF NOT EXISTS convnode_unit (
    unit TEXT PRIMARY KEY,
    module TEXT,
    stem TEXT,
    best_pct REAL,
    base_diff INTEGER,
    size_match INTEGER,
    reloc_ok INTEGER,
    source TEXT,
    compiler TEXT,
    flags TEXT,
    candidates INTEGER,
    stage TEXT,
    residual TEXT,
    ts REAL
);
"""

SEARCH_ROOTS = ["/var/tmp", "/tmp/opencode", "build/scratch", "src"]


def parse_flags(cell: str) -> list[str]:
    """The flags column is a JSON list; older rows hold the comma-joined form."""
    if not cell:
        return []
    try:
        v = json.loads(cell)
        return [str(x) for x in v] if isinstance(v, list) else [str(v)]
    except Exception:
        return [x for x in cell.split(",") if x]


def connect():
    conn = DB.connect()
    conn.executescript(SCHEMA)
    return conn


def population(conn):
    """Unmatched units whose best recorded candidate is >= 90%."""
    unmatched = {r[0] for r in conn.execute(
        "SELECT module||':'||name FROM unit WHERE status!='matched'")}
    best = {}

    def put(unit, pct, src, compiler, flags):
        if unit not in unmatched:
            return
        cur = best.get(unit)
        if cur is None or pct > cur["pct"]:
            best[unit] = {"pct": pct, "src": src or "", "compiler": compiler or "",
                          "flags": flags or ""}

    for u, p in conn.execute("SELECT unit, MAX(match_pct) FROM attempt GROUP BY unit"):
        put(u, p, "", "", "")
    for u, p, c, f, s in conn.execute(
            "SELECT unit, best_pct, best_compiler, best_flags, best_src FROM wide_unit"):
        put(u, p, s, c, f)
    for mod, u, p in conn.execute(
            "SELECT module, unit, MAX(pct) FROM shortpath GROUP BY module, unit"):
        put(f"{mod}:{u}", p, "", "", "")
    for u, p in conn.execute(
            "SELECT unit, MAX(match_pct) FROM function GROUP BY unit"):
        put(u, p, "", "", "")
    # the unit row carries the split-level best; a `needs-tu` unit is only ever
    # recorded here, so leaving it out hides a third of the >=90 population
    for mod, u, p, c in conn.execute(
            "SELECT module, name, match_pct, c_path FROM unit "
            "WHERE status!='matched' AND match_pct>=90"):
        put(f"{mod}:{u}", p, c or "", "", "")
    return {u: v for u, v in best.items() if v["pct"] >= 90}


def source_index() -> dict[str, list[Path]]:
    """stem -> candidate files, built once. rglob per unit is what made the first
    version of this take minutes; the index is built in one pass and shared."""
    idx: dict[str, list[Path]] = {}
    for root in SEARCH_ROOTS:
        rp = Path(root) if os.path.isabs(root) else ROOT / root
        if not rp.is_dir():
            continue
        for p in list(rp.rglob("*.c")) + list(rp.rglob("*.cp")):
            s = str(p)
            if "/w_convnode/" in s or "build/scratch/convnode" in s:
                continue
            idx.setdefault(p.stem.split(".")[0], []).append(p)
    return idx


def find_sources(conn, unit: str, recorded: str, idx) -> list[Path]:
    module, _, stem = unit.rpartition(":")
    out = []

    def add(p):
        p = Path(p)
        if p.is_file() and p not in out:
            out.append(p)

    if recorded:
        add(recorded)
    for row in conn.execute(
            "SELECT src FROM shortpath WHERE module=? AND unit=? AND pct>50",
            (module, stem)):
        add(row[0])
    for row in conn.execute(
            "SELECT src FROM lever_attr WHERE unit=?", (unit,)):
        add(row[0])
    for pat in (stem, stem.replace(":", "_")):
        for p in idx.get(pat, []):
            add(p)
    return out[:60]


def measure(unit, src, compiler, flags, retail, work, tag):
    obj = work / f"{tag}.o"
    ok, log = M.build(src, obj, compiler, flags)
    if not ok:
        return None
    d = D.diff(obj, retail, 3)
    return {"src": src, "compiler": compiler, "flags": flags,
            "diff": d["difference_count"], "bytes": d["candidate_bytes"],
            "retail_bytes": d["retail_bytes"], "size_match": d["size_match"],
            "reloc": d["relocations_equal"],
            "pct": 100.0 * (1 - d["difference_count"] / max(1, d["retail_bytes"] // 4)),
            "first": d["first_differences"][:2]}


def build_list(args):
    conn = connect()
    pop = population(conn)
    print(f"population: {len(pop)} unmatched units at >=90% recorded")
    work = Path("/var/tmp/w_convnode/measure")
    work.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_convnode/tmp")
    Path("/var/tmp/w_convnode/tmp").mkdir(parents=True, exist_ok=True)

    idx = source_index()
    jobs = []
    for unit, rec in sorted(pop.items(), key=lambda kv: -kv[1]["pct"]):
        module, _, stem = unit.rpartition(":")
        retail = Path(M.unit_paths(module, stem)["retail"])
        if not retail.is_file():
            continue
        srcs = find_sources(conn, unit, rec["src"], idx)
        recipes = []
        if rec["compiler"] and rec["flags"]:
            recipes.append((rec["compiler"], rec["flags"].split()))
        for c in ("GC/1.3", "GC/2.6", "GC/3.0a3"):
            recipes.append((c, ["-O4,p"]))
        for s in srcs:
            for c, f in recipes:
                jobs.append((unit, s, c, f, retail))

    def one(j):
        i, (unit, s, c, f, retail) = j
        r = measure(unit, s, c, f, retail, work, f"m{i:05d}")
        return (unit, r) if r else None

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results = [r for r in pool.map(one, list(enumerate(jobs))) if r]

    byUnit = {}
    for unit, r in results:
        byUnit.setdefault(unit, []).append(r)

    now = time.time()
    rows = []
    for unit, rec in pop.items():
        cands = byUnit.get(unit, [])
        sized = [c for c in cands if c["size_match"]]
        pool_ = sized or cands
        pool_.sort(key=lambda c: (c["diff"], not c["reloc"]))
        if not pool_:
            rows.append((unit, unit.rpartition(":")[0], unit.rpartition(":")[2], rec["pct"],
                         999, 0, 0, "", "", "", 0, "no-candidate", "", now))
            continue
        b = pool_[0]
        rows.append((unit, unit.rpartition(":")[0], unit.rpartition(":")[2], rec["pct"],
                     b["diff"], int(b["size_match"]), int(b["reloc"]), str(b["src"]),
                     b["compiler"], json.dumps(b["flags"]), len(cands),
                     "ready" if (b["size_match"] and b["reloc"]) else "blocked",
                     json.dumps(b["first"])[:400], now))
    with conn:
        conn.executemany(
            "INSERT OR REPLACE INTO convnode_unit VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)", rows)
    ready = [r for r in rows if r[11] == "ready"]
    print(f"measured {len(results)} builds over {len(byUnit)} units")
    print(f"ready (size+reloc reproduce): {len(ready)}")
    for r in sorted(ready, key=lambda r: r[4]):
        print(f"  {r[4]:3d} words  {r[0]:34s} {r[3]:6.2f}%  {r[8]} {' '.join(parse_flags(r[9]))}"
              f"  {r[7]}")
    blocked = [r for r in rows if r[11] != "ready"]
    print(f"blocked/no-candidate: {len(blocked)}")
    for r in blocked[:10]:
        print(f"  {r[11]:14s} {r[0]:34s} diff={r[4]} size={r[5]}")
    return 0


def run_sweep(args):
    """Sweep conversion nodes over every ready unit, in parallel processes."""
    conn = connect()
    q = ("SELECT unit, source, compiler, flags FROM convnode_unit "
         "WHERE stage='ready'")
    if args.kind:
        q += " AND residual LIKE ?"
    rows = list(conn.execute(q + " ORDER BY base_diff ASC, best_pct DESC",
                             (f'%"kind": "{args.kind}"%',) if args.kind else ()))
    if args.units:
        rows = rows[:args.units]
    cast = ["u32", "s32", "u16", "s16", "u8", "s8", "voidp", "charp",
            "u32p", "s32p"]

    def one(r):
        unit, src, comp, flags = r
        argv = [sys.executable, str(ROOT / "tools" / "convnode.py"),
                "--unit", unit, "--source", src, "--cast", *cast,
                "--remove", "--record", "--jobs", "6", "--top", "6"]
        for c in dict.fromkeys([comp, "GC/1.3", "GC/2.6"]):
            argv += ["--compiler", c]
        for f in parse_flags(flags):
            argv += [f"--flag={f}"]
        proc = subprocess.run(argv, capture_output=True, text=True, cwd=ROOT)
        return unit, proc.returncode, proc.stdout + proc.stderr

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        out = list(pool.map(one, rows))
    wins = 0
    for unit, code, text in out:
        head = [l for l in text.splitlines() if l.startswith("  ") or "baseline diff" in l][:4]
        print(f"[{ 'EXACT' if code == 0 else '     '}] {unit}")
        for h in head:
            print(h)
        wins += 1 if code == 0 else 0
    print(f"\n{len(out)} units swept, {wins} closed to exact")
    return 0


def classify(first):
    """Label a residual word: HOME when both sides agree on the mnemonic and only
    the register operand moved (the conversion-node rule's target), FORM when the
    mnemonic or the immediate changed."""
    out = []
    for x in first:
        r, c = x["retail"].split(), x["candidate"].split()
        same_mn = bool(r) and bool(c) and r[0] == c[0]
        out.append({"offset": x["offset"], "kind": "HOME" if same_mn else "FORM",
                    "retail": x["retail"], "candidate": x["candidate"]})
    return out


def report(args):
    """Re-measure every ready unit and store its residual class in the database,
    so the next campaign reads the classification instead of rediscovering it."""
    conn = connect()
    rows = list(conn.execute(
        "SELECT unit, source, compiler, flags FROM convnode_unit WHERE stage='ready'"))
    work = Path("/var/tmp/w_convnode/report")
    work.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_convnode/tmp")

    def one(i_r):
        i, (unit, src, comp, flags) = i_r
        module, _, stem = unit.rpartition(":")
        retail = Path(M.unit_paths(module, stem)["retail"])
        obj = work / f"r{i:04d}.o"
        ok, _ = M.build(Path(src), obj, comp, parse_flags(flags))
        if not ok:
            return unit, None
        return unit, D.diff(obj, retail, 8)

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        out = list(pool.map(one, list(enumerate(rows))))
    kinds = {"HOME": 0, "FORM": 0, "none": 0}
    with conn:
        for unit, d in out:
            if d is None:
                continue
            words = classify(d["first_differences"])
            k = ("HOME" if any(w["kind"] == "HOME" for w in words) else
                 "FORM" if words else "none")
            kinds[k] += 1
            print(f"{k:4s} {unit:34s} {d['difference_count']:2d}w "
                  f"{' | '.join(f'{w[chr(39)+chr(39)] if False else w['kind']}:{w['retail']} vs {w['candidate']}' for w in words[:2])}")
            conn.execute("UPDATE convnode_unit SET residual=? WHERE unit=?",
                         (json.dumps(words)[:1500], unit))
    print(f"\nHOME {kinds['HOME']}  FORM {kinds['FORM']}  clean {kinds['none']}")
    return 0


PROFILES = [
    # ';' separates flags ('-O4,p' keeps its comma).
    ("noprop", "-O4,p;-opt;nopropagation"),
    ("nocse", "-O4,p;-opt;nocse"),
    ("nolife", "-O4,p;-opt;nolifetimes"),
    ("nopeep", "-O4,p;-opt;nopeephole"),
    ("nodeadstore", "-O4,p;-opt;nodeadstore"),
    ("nosched", "-O4,p;-opt;noschedule"),
    ("nodeadcode", "-O4,p;-opt;nodeadcode"),
    ("noloop", "-O4,p;-opt;noloop"),
    ("nocomsub", "-O4,p;-opt;nocommonsubs"),
    ("nostrength", "-O4,p;-opt;nostrength"),
    ("noprop-nolife", "-O4,p;-opt;nopropagation;-opt;nolifetimes"),
    ("noprop-nocse", "-O4,p;-opt;nopropagation;-opt;nocse"),
    ("size", "-O4,s"),
    ("o3", "-O3,p"),
    ("o2", "-O2,p"),
    ("nofpcon", "-O4,p;-fp_contract;off"),
    ("nolmw", "-O4,p;-use_lmw_stmw;off"),
]


def run_flags(args):
    """Cross every ready unit's baseline body with the flag profiles and all
    compilers. A unit that closes here was a compiler/flag residual, not a
    register-home one, and the profile becomes part of its install manifest."""
    conn = connect()
    rows = list(conn.execute(
        "SELECT unit, source, compiler, flags FROM convnode_unit "
        "WHERE stage='ready' ORDER BY base_diff ASC"))
    if args.units:
        rows = rows[:args.units]

    def one(r):
        unit, src, comp, flags = r
        argv = [sys.executable, str(ROOT / "tools" / "convnode.py"),
                "--unit", unit, "--source", src, "--compiler", "all"]
        for f in parse_flags(flags):
            argv += [f"--flag={f}"]
        for name, spec in PROFILES:
            argv += ["--profile", f"{name}={spec}"]
        argv += ["--top", "3", "--jobs", "6"]
        proc = subprocess.run(argv, capture_output=True, text=True, cwd=ROOT)
        return unit, proc.returncode, proc.stdout

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        out = list(pool.map(one, rows))
    wins = 0
    for unit, code, text in out:
        hit = [l.strip() for l in text.splitlines() if "EXACT" in l]
        if hit:
            wins += 1
            print(f"[EXACT] {unit}  {hit[0]}")
        else:
            best = [l.strip() for l in text.splitlines() if "diff=" in l]
            print(f"[     ] {unit:34s} {best[0] if best else ''}")
    print(f"\n{len(out)} units, {wins} closed by a flag profile")
    return 0


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["build", "list", "run", "flags", "report"])
    ap.add_argument("--jobs", type=int, default=16)
    ap.add_argument("--units", type=int, default=0)
    ap.add_argument("--kind", choices=["HOME", "FORM"], help="only this residual class")
    args = ap.parse_args(argv)
    if args.mode == "build":
        return build_list(args)
    if args.mode == "run":
        return run_sweep(args)
    if args.mode == "flags":
        return run_flags(args)
    if args.mode == "report":
        return report(args)
    conn = connect()
    rows = list(conn.execute(
        "SELECT unit, source, compiler, flags, base_diff FROM convnode_unit "
        "WHERE stage='ready' ORDER BY base_diff ASC, best_pct DESC"))
    if args.mode == "list":
        for r in rows:
            print(f"{r[4]:3d} {r[0]:34s} {r[2]} {' '.join(parse_flags(r[3]))} {r[1]}")
        return 0
    print(f"{len(rows)} units ready for the conversion-node sweep")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
