#!/usr/bin/env python3
"""Index every per-wave artifact so a later wave starts from the best one, not from zero.

THE PROBLEM THIS SOLVES
-----------------------
Waves worked in `/var/tmp/w_<wave>/`, which is outside the project, outside git, and gone on
reboot. The most valuable object in this project is not a matched unit - it is the body that is
five words from exact, plus the 300 measured variants around it. Those were written to a
directory nobody indexes and nothing survives.

So wave work now lives in `scratch/work/<wave>/` (git-ignored, see .gitignore) and this tool
walks it, indexes every source, object and manifest into `scratch_artifact`, and answers the
question that actually saves time:

    which source for <unit> is already the best one we have?

That is the serendipity: a wave that died at 88 % left a body; the next wave should inherit it,
not rewrite it from the retail listing.

LAYOUT (convention, not enforced - the index follows the files)
    scratch/work/<wave>/src/    candidate sources, one per unit
    scratch/work/<wave>/man/    manifests submitted with integrate.py --submit
    scratch/work/<wave>/log/    run output

USAGE
    python3 tools/scratch_index.py --index                # (re)index scratch/work/
    python3 tools/scratch_index.py --index --legacy       # also /var/tmp/w_* work trees
    python3 tools/scratch_index.py --best fn_14_33E4      # best existing body for a unit
    python3 tools/scratch_index.py --unmatched            # reusable bodies for open units
    python3 tools/scratch_index.py --orphans              # rows for units that no longer exist
    python3 tools/scratch_index.py --dupes                # same unit, several distinct sources
    python3 tools/scratch_index.py --stats
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
# The index lives in its own database. 1.4 M artefact rows in project.db is 1.4 M rows that
# every authoritative query and every `integrity_check` also pays for, and project.db is the
# record the whole project reads. project.db is ATTACHed as `p` for unit lookups only.
DB = ROOT / "scratch" / "data" / "scratch_index.db"
PROJECT_DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work"
LEGACY_GLOB = "/var/tmp/w_*"

# A source/object/manifest by suffix. Anything else is skipped: the index is for artefacts a
# wave can reuse, not for a filesystem walk of 288 MB.
KINDS = {
    ".c": "source", ".cp": "source", ".cpp": "source", ".cc": "source",
    ".h": "header", ".o": "object", ".a": "archive", ".json": "manifest",
    ".log": "log", ".s": "asm", ".i": "preprocessed", ".diff": "diff",
}
MAX_BYTES = 4 * 1024 * 1024  # a 4 MB "source" is a mis-extensioned binary; skip it

# Unit names in this project: fn_80149DA0, auto_fn_800464D8_text, tu_800A6ED8,
# sdk_pad_Pad_c, mb01a-style module prefixes. A filename carries one of these; that is how
# an artefact written by a wave with no metadata is still attributable.
UNIT_RE = re.compile(
    r"(tu_[0-9A-Fa-f]{6,8}|auto_[0-9A-Za-z]+_(?:text|data|rodata|bss|sdata|sbss)"
    r"|(?:fn|gap|lbl)_[0-9A-Fa-f]{5,8}|sdk_[A-Za-z0-9_]+|fn_\d+_[0-9A-Fa-f]+)")
MODULES = ("main", "m0", "m1", "m2", "m3", "m4", "m5", "m6", "m7", "m8", "m9", "m10",
           "mb01a", "mb01b", "mb02", "mb05", "mb10a", "mbg0", "mbg1", "mbg2",
           "md0", "md1", "md2")


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=60)
    c.execute(f"attach database '{PROJECT_DB}' as p")
    c.execute("""create table if not exists scratch_artifact(
        id integer primary key, path text, wave text, kind text, unit text, module text,
        bytes integer, sha text, recipe text, score real, ts real, note text)""")
    c.execute("create index if not exists sa_unit on scratch_artifact(unit)")
    c.execute("create index if not exists sa_wave on scratch_artifact(wave)")
    c.commit()
    return c


def sha_of(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as fh:
        for chunk in iter(lambda: fh.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()[:16]


def split_name(stem: str) -> tuple[str, str]:
    """(module, unit) from a filename or a directory component, best effort.

    Wave directories name files every way: `main__fn_80149DA0.c`, `fn_80149DA0.c`,
    `m9/fn_12_193FC.c`, `main_auto_fn_800CDEF4_text/fn_800CDEF4.c`. The unit token is
    unambiguous; the module is only taken from a component that is exactly a module name, so
    `fn_8_513BC` does not become module `fn_8`.
    """
    text = stem.replace("__", "_").replace("-", "_")
    module = ""
    for part in re.split(r"[/_]", stem.replace("__", "/")):
        if part in MODULES:
            module = part
            break
    m = None
    for m in UNIT_RE.finditer(text):
        pass
    if not m:
        return module, ""
    # Prefer the LAST unit token: `<module>_<unit>` puts the unit last.
    unit = m.group(1)
    return module or "main", unit


def score_near(path: Path) -> float | None:
    """A score recorded next to the artefact, if any (wave tools write these as json)."""
    for cand in (path.with_suffix(".json"), path.parent / "score.json",
                 path.with_suffix(path.suffix + ".json")):
        if not cand.is_file():
            continue
        try:
            data = json.loads(cand.read_text(errors="replace"))
        except Exception:
            continue
        for key in ("pct", "score", "percent", "match"):
            if isinstance(data, (int, float)):
                return float(data)
            if isinstance(data, dict) and isinstance(data.get(key), (int, float)):
                return float(data[key])
    return None


def walk(roots: list[Path]):
    for root in roots:
        if not root.is_dir():
            continue
        for path in root.rglob("*"):
            if not path.is_file():
                continue
            kind = KINDS.get(path.suffix.lower())
            if not kind:
                continue
            try:
                if path.stat().st_size > MAX_BYTES:
                    continue
            except OSError:
                continue
            yield path, kind


def index(c: sqlite3.Connection, legacy: bool) -> int:
    roots = [WORK]
    if legacy:
        roots += [Path(p) for p in sorted(Path("/var/tmp").glob("w_*")) if p.is_dir()]
    c.execute("delete from scratch_artifact where path like ? or path like ?",
              (str(WORK) + "%", "/var/tmp/w_%"))
    n = 0
    for path, kind in walk(roots):
        rel = path
        parts = rel.parts
        wave = ""
        for i, p in enumerate(parts):
            if p in ("work", "w_" + p) or p.startswith("w_"):
                wave = p
                break
        if not wave:
            wave = parts[parts.index("work") + 1] if "work" in parts and \
                parts.index("work") + 1 < len(parts) else ""
        module, unit = split_name(path.stem)
        try:
            size = path.stat().st_size
        except OSError:
            continue
        c.execute("""insert into scratch_artifact
                     (path,wave,kind,unit,module,bytes,sha,recipe,score,ts,note)
                     values (?,?,?,?,?,?,?,?,?,?,?)""",
                  (str(path), wave, kind, unit, module, size,
                   sha_of(path) if kind in ("source", "header") else "",
                   "", score_near(path), path.stat().st_mtime,
                   path.suffix.lower()))
        n += 1
        if n % 500 == 0:
            c.commit()
    c.commit()
    return n


def show(c: sqlite3.Connection, rows) -> None:
    for r in rows:
        print("  " + "  ".join(str(x) for x in r))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--index", action="store_true")
    ap.add_argument("--legacy", action="store_true", help="also index /var/tmp/w_* trees")
    ap.add_argument("--best", default="", help="best existing body for a unit (name or suffix)")
    ap.add_argument("--unmatched", action="store_true")
    ap.add_argument("--orphans", action="store_true")
    ap.add_argument("--dupes", action="store_true")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--limit", type=int, default=30)
    a = ap.parse_args(argv)
    c = conn()

    if a.index:
        n = index(c, a.legacy)
        print(f"indexed {n} artefact(s)"
              f"{' including /var/tmp/w_* legacy trees' if a.legacy else ''}")
        return 0

    if a.best:
        pat = a.best
        rows = c.execute("""
            select a.unit, a.wave, a.bytes, coalesce(a.score, -1) sc, a.path
            from scratch_artifact a
            where a.kind='source' and (a.unit like ? or a.path like ?)
            order by sc desc, a.ts desc limit ?""",
            (f"%{pat}%", f"%{pat}%", a.limit))
        out = list(rows)
        if not out:
            print(f"no artefact for {pat!r} - index first (--index --legacy)")
            return 1
        print(f"bodies for {pat} (best first; score only when the wave recorded one):")
        show(c, out)
        return 0

    if a.unmatched:
        # The headline is the population, not the listing. `--limit` caps only the rows
        # shown; the count printed must be the total, with the shown/total split stated, so
        # a wave reading "30 open units" does not take 333 units that already have a body.
        total = c.execute("""
            select count(*) from (
                select 1 from scratch_artifact a
                join p.unit u on u.module=a.module and u.name=a.unit
                where a.kind='source' and u.status!='matched'
                group by a.unit, u.module)""").fetchone()[0]
        rows = list(c.execute("""
            select a.unit, u.module, u.text_size, u.status, count(*) n,
                   max(coalesce(a.score,-1)) best
            from scratch_artifact a
            join p.unit u on u.module=a.module and u.name=a.unit
            where a.kind='source' and u.status!='matched'
            group by a.unit, u.module order by u.text_size desc limit ?""", (a.limit,)))
        print(f"{total} open unit(s) that already have a body on disk "
              f"(showing {len(rows)}):")
        show(c, rows)
        return 0

    if a.orphans:
        rows = list(c.execute("""
            select a.wave, a.unit, count(*), sum(a.bytes)
            from scratch_artifact a
            left join p.unit u on u.module=a.module and u.name=a.unit
            where a.kind='source' and u.name is null and a.unit!=''
            group by a.wave, a.unit order by 4 desc limit ?""", (a.limit,)))
        print("artefacts whose unit is not in `unit` (renamed, joined away, or misparsed):")
        show(c, rows)
        return 0

    if a.dupes:
        rows = list(c.execute("""
            select unit, module, count(distinct sha) variants, count(*) files,
                   group_concat(distinct wave) waves
            from scratch_artifact where kind='source' and unit!=''
            group by unit, module having variants>1 order by variants desc limit ?""",
            (a.limit,)))
        print("units with more than one distinct source on disk (the variant corpus):")
        show(c, rows)
        return 0

    if a.stats:
        for label, q in (
            ("artefacts", "select count(*) from scratch_artifact"),
            ("sources", "select count(*) from scratch_artifact where kind='source'"),
            ("distinct units with a source",
             "select count(distinct unit) from scratch_artifact where kind='source'"),
            ("waves", "select count(distinct wave) from scratch_artifact where wave!=''"),
        ):
            print(f"  {label:32s} {c.execute(q).fetchone()[0]}")
        print("\n  by wave:")
        show(c, c.execute("""select wave, count(*), sum(bytes) from scratch_artifact
                             group by wave order by 2 desc limit 15"""))
        return 0

    print(__doc__)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
