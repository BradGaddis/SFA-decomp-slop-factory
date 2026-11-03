#!/usr/bin/env python3
"""w_repair2: resolve a source for every refused unit and measure it the way an install would.

The 136 units in `build/scratch/queue/repair2_worklist.json` were refused by the
installer for a *section* reason, not a text reason. Their sources are not in
`src/` (they were reverted); they survive as the pinned copies the submit step
made under `build/scratch/queue/pending/src/`, and in the older reverted_sources*
backups. This tool finds every candidate body for a unit, compiles each through
`handlers.lanes.prepare_candidate` (registered post + the build's retarget chain),
and compares the object against retail in *every* section - the same rule
`unit_sections.py` and `install_units.verify` enforce.

    python3 tools/w_repair2_triage.py [--jobs 4] [--limit N] [--unit U] [--remake]
    python3 tools/w_repair2_triage.py --report

State lives in /var/tmp/w_repair2/repair2.db, never in a text ledger.
"""
from __future__ import annotations

import argparse
import collections
import json
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

WORK = Path("/var/tmp/w_repair2")
DB = WORK / "repair2.db"
QUEUE = ROOT / "build" / "scratch" / "queue"
WORKLIST = QUEUE / "repair2_worklist.json"
PENDING_SRC = QUEUE / "pending" / "src"
DROPPED = QUEUE / "preflight_dropped.json"
WORKTREES = Path("/var/tmp")
BACKUPS = [Path("/tmp/opencode/reverted_sources4"),
           Path("/tmp/opencode/reverted_sources3"),
           Path("/tmp/opencode/reverted_sources2"),
           Path("/tmp/opencode/reverted_sources")]

SCHEMA = """
create table if not exists cand (
  unit text not null, src text not null, origin text,
  compiler text, flags text, post int default 0,
  built int, pct real, reloc_equal int, sections_ok int,
  detail text, ts real,
  primary key (unit, src)
);
create table if not exists unit_state (
  unit text primary key, module text, stem text,
  best_src text, best_pct real, best_reloc int, best_sections int,
  class text, status text, note text, ts real
);
"""


def db() -> sqlite3.Connection:
    WORK.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(DB, timeout=120)
    conn.executescript(SCHEMA)
    return conn


def worklist() -> list[dict]:
    seen, out = set(), []
    for e in json.loads(WORKLIST.read_text()):
        if e["unit"] in seen:
            continue
        seen.add(e["unit"])
        out.append(e)
    return out


def dropped_index() -> dict[str, list[dict]]:
    idx: dict[str, list[dict]] = collections.defaultdict(list)
    if DROPPED.is_file():
        for e in json.loads(DROPPED.read_text()):
            idx[e["unit"]].append(e)
    return idx


def candidates(unit: str) -> list[dict]:
    """Every (src, compiler, flags) worth compiling for one unit, best guess first."""
    module, _, stem = unit.partition(":")
    if not stem:
        module, stem = "main", unit
    out: list[dict] = []
    seen: set[str] = set()

    def add(path: Path | str, comp=None, flags=None) -> None:
        p = Path(path)
        if not p.is_file() or str(p) in seen:
            return
        seen.add(str(p))
        out.append({"src": str(p), "compiler": comp, "flags": flags})

    for e in dropped_index().get(unit, []):
        add(e["src"], e.get("compiler"), e.get("flags"))
    # pinned queue copies: the exact bytes the installer refused, newest first
    pinned = []
    for f in PENDING_SRC.glob(f"*-{stem}.c*"):
        m = re.match(r"[0-9a-f]{10}-(.+)$", f.name)
        if m and Path(m.group(1)).stem == stem:
            pinned.append(f)
    for f in sorted(pinned, key=lambda p: -p.stat().st_mtime):
        add(f)
    for base in BACKUPS:
        for suffix in (".c", ".cp", ".cpp"):
            add(base / f"{stem}{suffix}")
    tree = ROOT / "src" / "GF7E01" / ("" if module == "main" else module)
    for suffix in (".c", ".cp"):
        add(tree / f"{stem}{suffix}")
    # older wave trees keep bodies the queue never pinned: the unit was refused in a
    # different wave and its source only survives there. Bounded and newest-first so a
    # pathological name cannot turn a triage into a filesystem crawl.
    if len(out) < 2:
        found: list[Path] = []
        for base in sorted(WORKTREES.glob("w_*"), key=lambda p: -p.stat().st_mtime)[:40]:
            if not base.is_dir():
                continue
            for pattern in (f"**/{stem}.c", f"**/{stem}.cp"):
                found.extend(base.glob(pattern))
            if len(found) > 24:
                break
        for f in sorted(found, key=lambda p: -p.stat().st_mtime)[:16]:
            add(f)
    return out


def compare_sections(cand: Path, retail: Path) -> list[str]:
    """Section *sizes* too: a NOBITS section that is 4 B too large moves the image."""
    import match as M  # noqa: PLC0415
    a = M.section_map(cand)
    b = M.section_map(retail)
    diff = []
    for key in sorted(set(a) | set(b)):
        ta, sa, da = a.get(key, ("", 0, b""))
        tb, sb, db = b.get(key, ("", 0, b""))
        if sa != sb:
            diff.append(f"{key}: cand {sa} B, retail {sb} B")
        elif da != db:
            diff.append(f"{key}: contents differ ({sa} B)")
    return diff


def measure(job: dict) -> dict:
    unit, c = job["unit"], job["cand"]
    rec = {"unit": unit, "src": c["src"], "origin": job.get("origin"),
           "compiler": c["compiler"], "flags": c["flags"], "post": 0,
           "built": 0, "pct": None, "reloc_equal": None, "sections_ok": None,
           "detail": ""}
    os.environ["MWCC_TMP"] = str(WORK / "tmp")
    try:
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        import match as M  # noqa: PLC0415
        out = prepare_candidate(unit, c["src"], c["compiler"], c["flags"], "")
    except Exception as exc:  # noqa: BLE001
        rec["detail"] = f"{type(exc).__name__}: {exc}"[:900]
        return rec
    if not out.get("built"):
        rec["detail"] = ("compile: " + (out.get("error") or ""))[-900:]
        return rec
    rec["built"] = 1
    rec["compiler"] = out.get("compiler")
    rec["flags"] = out.get("flags")
    score = out.get("score") or {}
    rec["pct"] = score.get("pct")
    rec["reloc_equal"] = int(bool(score.get("reloc_equal")))
    try:
        diff = compare_sections(Path(out["obj"]), Path(out["retail"]))
    except Exception as exc:  # noqa: BLE001
        rec["detail"] = f"compare: {exc}"[:900]
        return rec
    rec["sections_ok"] = int(not diff)
    bits = []
    if diff:
        bits.append("sections: " + "; ".join(diff[:6]))
    extra = score.get("extra_sections")
    if extra:
        bits.append(f"extra={extra}")
    if not score.get("reloc_equal"):
        bits.append("relocs differ")
    rec["detail"] = " | ".join(bits)[:1200]
    return rec


def classify(rec: dict) -> tuple[str, str]:
    if not rec["built"]:
        return "compile-fail", "compile"
    ok = rec["sections_ok"] and rec["reloc_equal"] and rec["pct"] == 100.0
    if ok:
        return "installable", "pass"
    d = rec["detail"]
    if rec["sections_ok"] and not rec["reloc_equal"]:
        return "reloc", "measure-only"
    if "extra=['.sdata2']" in d or "not in retail" in d:
        return "extra-section", "mechanical"
    if "sbind" in d or "binding" in d:
        return "binding", "mechanical"
    return "sections", "mechanical"


def run(a) -> int:
    conn = db()
    todo = worklist()
    if a.unit:
        todo = [t for t in todo if t["unit"] == a.unit]
    if a.limit:
        todo = todo[:a.limit]
    drop = dropped_index()
    jobs: list[dict] = []
    for t in todo:
        cands = candidates(t["unit"])
        if not cands:
            conn.execute("insert or replace into unit_state values (?,?,?,?,?,?,?,?,?,?,?)",
                         (t["unit"], t["unit"].partition(":")[0],
                          t["unit"].partition(":")[2], None, None, None, None,
                          "nosource", "nosource", t["reason"][:400], time.time()))
            conn.commit()
            continue
        if a.remake:
            conn.execute("delete from cand where unit=?", (t["unit"],))
        have = {r[0] for r in conn.execute("select src from cand where unit=?", (t["unit"],))}
        for c in (cands if not a.cand_limit else cands[:a.cand_limit]):
            if c["src"] in have:
                continue
            origin = next((e.get("origin") for e in drop.get(t["unit"], [])
                           if e.get("src") == c["src"]), None)
            jobs.append({"unit": t["unit"], "cand": c, "origin": origin})
    print(f"measuring {len(jobs)} candidate(s) for {len(todo)} unit(s) with {a.jobs} workers",
          flush=True)
    t0 = time.time()
    done = 0
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        futs = {pool.submit(measure, j): j for j in jobs}
        for fut in as_completed(futs):
            j = futs[fut]
            try:
                rec = fut.result()
            except Exception as exc:  # noqa: BLE001
                rec = {"unit": j["unit"], "src": j["cand"]["src"], "origin": j.get("origin"),
                       "compiler": None, "flags": None, "post": 0, "built": 0,
                       "pct": None, "reloc_equal": None, "sections_ok": None,
                       "detail": f"worker: {exc}"[:900]}
            conn.execute("insert or replace into cand values (?,?,?,?,?,?,?,?,?,?,?,?)",
                         (rec["unit"], rec["src"], rec["origin"], rec["compiler"],
                          json.dumps(rec["flags"]) if rec["flags"] else None, rec["post"],
                          rec["built"], rec["pct"], rec["reloc_equal"],
                          rec["sections_ok"], rec["detail"], time.time()))
            conn.commit()
            done += 1
            print(f"[{done}/{len(jobs)}] {rec['unit']}: pct={rec['pct']} "
                  f"reloc={rec['reloc_equal']} sec={rec['sections_ok']} {rec['detail'][:140]}",
                  flush=True)
    # roll up the best candidate per unit
    for t in todo:
        rows = conn.execute(
            "select src, pct, reloc_equal, sections_ok, detail, built from cand "
            "where unit=? order by (built and sections_ok and reloc_equal and pct=100) desc,"
            " (built and sections_ok) desc, (built and reloc_equal) desc, pct desc",
            (t["unit"],)).fetchall()
        if not rows:
            continue
        src, pct, rel, sec, detail, built = rows[0]
        rec = {"built": built, "pct": pct, "reloc_equal": rel, "sections_ok": sec,
               "detail": detail or ""}
        cls, status = classify(rec)
        conn.execute("insert or replace into unit_state values (?,?,?,?,?,?,?,?,?,?,?)",
                     (t["unit"], t["unit"].partition(":")[0], t["unit"].partition(":")[2],
                      src, pct, rel, sec, cls, status, (detail or "")[:600] + " | " + t["reason"][:200],
                      time.time()))
    conn.commit()
    print(f"done in {time.time()-t0:.0f}s", flush=True)
    return report(conn, quiet=True)


def report(conn: sqlite3.Connection, quiet: bool = False) -> int:
    rows = conn.execute("select class, status, count(*), sum(1) from unit_state "
                        "group by class, status").fetchall()
    for r in rows:
        print(f"{r[0]:16s} {r[1]:14s} {r[2]}")
    tot = conn.execute("select count(*), sum(case when status='pass' then 1 else 0 end) "
                       "from unit_state").fetchone()
    print(f"units {tot[0]}, installable {tot[1] or 0}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--cand-limit", type=int, default=0)
    ap.add_argument("--unit", default="")
    ap.add_argument("--remake", action="store_true")
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args(argv)
    if a.report:
        return report(db())
    return run(a)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
