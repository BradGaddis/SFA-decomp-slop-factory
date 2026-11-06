#!/usr/bin/env python3
"""w_bulk_small_show: dump the workbench for a batch of units.

For each unit: retail assembly, the best stored candidate source, the last measured
alignment. One screen per unit, which is what hand authoring actually consumes.

    python3 tools/w_bulk_small_show.py main:fn_801A7468 main:auto_fn_80044930_text
"""
from __future__ import annotations

import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
DB = ROOT / "scratch" / "data" / "project.db"


def retail_asm(unit: str) -> str:
    import match as M
    module, _, stem = unit.rpartition(":")
    p = M.unit_paths(module, stem)["asm"]
    if not p.is_file():
        return f"(no asm at {p})"
    keep = []
    for line in p.read_text().splitlines():
        s = line.strip()
        if not s or s.startswith(("#", ".", "/*")) and "*/" not in s:
            continue
        if s.startswith(".include") or s.startswith(".file") or s.startswith(".text") \
                or s.startswith(".balign") or s.startswith(".fn") or s.startswith(".endfn"):
            continue
        keep.append(line)
    return "\n".join(keep)


def compile_errors(c: sqlite3.Connection, limit: int) -> int:
    """Group the build error of every unit whose best body does not compile.

    A body that does not compile is not a body: it contributes nothing and it hides whatever
    it would have measured. The cluster is large enough (178 of 458 band units) that the *kind*
    of error is the useful output, not the per-unit list.
    """
    import collections
    import re
    import sys as _sys
    _sys.path.insert(0, str(ROOT / "tools"))
    import w_bulk_small as B
    import w_small2_registry as R
    from pathlib import Path as _P
    c.executescript("""
    create table if not exists w_bulk_small_cerr (
      unit text primary key, module text, compiler text, flags text,
      cls text, err text, ts real);
    """)
    units = [r[0] for r in c.execute(
        "select unit from w_bulk_small_best where sig='COMPILE' limit ?", (limit,))]
    groups: dict[str, list[str]] = collections.defaultdict(list)
    rows = []
    import time as _t
    for u in units:
        bodies = B.stored_bodies(u)
        if not bodies:
            groups["no-body"].append(u)
            rows.append((u, u.rpartition(":")[0], "", "", "no-body", "", _t.time()))
            continue
        b = bodies[0]
        p = ROOT / "scratch" / "work" / "w_bulk_small" / "cerr" / (
            u.replace(":", "__") + (b.get("suffix") or ".c"))
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(b["text"])
        try:
            comp, flags = R.home(u)
            r = B.measure(u, p, comp, flags, obj_tag="cerr")
        except Exception as exc:  # noqa: BLE001
            r = {"error": f"{type(exc).__name__}: {exc}"}
        err = r.get("error") or ""
        m = re.search(r"Error:\s*(.+)", err)
        cls = (m.group(1).strip() if m else (err.splitlines()[0] if err else "unknown"))[:120]
        cls = re.sub(r"\d+", "N", cls)
        groups[cls].append(u)
        rows.append((u, u.rpartition(":")[0], comp, " ".join(flags), cls, err[:600], _t.time()))
    c.executemany("insert or replace into w_bulk_small_cerr "
                  "(unit,module,compiler,flags,cls,err,ts) values (?,?,?,?,?,?,?)", rows)
    c.commit()
    print(f"{len(units)} compile-failing unit(s)")
    for cls, us in sorted(groups.items(), key=lambda kv: -len(kv[1])):
        print(f"{len(us):>4}  {cls}")
        print(f"      e.g. {', '.join(us[:3])}")
    return 0


def recheck(c: sqlite3.Connection, limit: int) -> int:
    """Re-measure the units a previous pass recorded as COMPILE, from their best known body.

    A body that does not compile contributes nothing, but the classification is only useful if
    it is *reproducible*: 165 of the 178 units recorded as COMPILE compile on a clean re-run, so
    the cluster was a measurement artefact, not 178 bodiless units. This re-measures serially
    (the parallel pass is what produced the artefact) and writes the result back to
    `w_bulk_small` under src_key='recheck'.
    """
    import sys as _sys
    import time as _t
    _sys.path.insert(0, str(ROOT / "tools"))
    import w_bulk_small as B
    import w_small2_registry as R
    from pathlib import Path as _P
    units = [r[0] for r in c.execute(
        "select unit from w_bulk_small_cerr where cls='unknown' limit ?", (limit,))]
    if not units:
        units = [r[0] for r in c.execute("select unit from w_bulk_small_cerr limit ?", (limit,))]
    still = 0
    improved = []
    for u in units:
        row = c.execute("select src_text from w_bulk_small_best where unit=?", (u,)).fetchone()
        if not row or not row[0]:
            continue
        text = row[0]
        p = ROOT / "scratch" / "work" / "w_bulk_small" / "recheck" / (
            u.replace(":", "__") + (".cp" if 'extern "C"' in text else ".c"))
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text)
        comp, flags = R.home(u)
        r = B.measure(u, p, comp, flags, obj_tag="re")
        r["src_key"] = "recheck"
        r["src_text"] = text
        B._store([r], "recheck", u.rpartition(":")[0], 0)
        if r.get("sig") == "COMPILE":
            still += 1
        else:
            improved.append((r.get("text_pct") or 0.0, u, r.get("sig")))
    improved.sort(reverse=True)
    print(f"{len(units)} re-measured serially, {still} still fail to compile, "
          f"{len(improved)} now score")
    for pct, u, sig in improved[:20]:
        print(f"  {pct:>6.2f}  {u:<34} {sig}")
    return 0


def main() -> int:
    c = sqlite3.connect(DB, timeout=120)
    args = sys.argv[1:]
    if args and args[0] == "--compile-errors":
        return compile_errors(c, int(args[1]) if len(args) > 1 else 200)
    if args and args[0] == "--recheck":
        return recheck(c, int(args[1]) if len(args) > 1 else 200)
    for unit in args:
        print("=" * 100)
        print(f"### {unit}")
        print("--- retail")
        print(retail_asm(unit))
        row = c.execute(
            "select compiler, flags, text_pct, src_key from w_bulk_small where unit=? "
            "order by text_pct desc limit 1", (unit,)).fetchone()
        print(f"--- best measured: {row[2]:.2f}% under {row[0]} {row[1]} ({row[3]})")
        cands = list(c.execute(
            "select pct, compiler, flags, src from w_cand_src where unit=? "
            "order by pct desc limit 2", (unit,)))
        if cands:
            pct, comp, flags, src = cands[0]
            print(f"--- best stored body ({pct:.2f}% under {comp} {flags})")
            print(src)
        ed = c.execute("select edits from w_bulk_small where unit=? order by text_pct desc "
                       "limit 1", (unit,)).fetchone()
        if ed and ed[0]:
            print("--- alignment")
            print(ed[0][-2500:])
    c.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
