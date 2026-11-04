#!/usr/bin/env python3
"""Re-measure every candidate draft for the unmatched units under the recipe the BUILD uses.

The build registers GC/2.6 for the whole `game` lib (configure.py) and `match.py` defaults to
GC/2.6 too, but waves were briefed to compile the units with no `unit_mw.json` entry at GC/1.3.
`main:auto_fn_800D2A50_text` measures 94.12 % at GC/1.3 and 100.00 % at GC/2.6, so every
measurement made at 1.3 for a 2.6 unit is a false negative.

This tool is a sweep, not an authoring lane:

    python3 tools/w_gc26_sweep.py index          # map every candidate on disk to an unmatched unit
    python3 tools/w_gc26_sweep.py sweep --jobs 3 # score the queue, submit hits as they land
    python3 tools/w_gc26_sweep.py report         # auditable counts out of the sweep database

The verdict for a row is the four-fact bar `tools/unit_sections.py` applies (sections equal,
pct 100, relocations equal, defined text symbols equal), computed by calling that module's own
`compare`/`_defined_text` against the object `prepare_candidate` built - i.e. the same code and
the same compile path an install takes, including the registered post chain and the module
memory-model flags. Nothing here writes to `src/`, `config/`, or the build tree.
"""
from __future__ import annotations

import argparse
import contextlib
import hashlib
import io
import json
import os
import re
import shutil
import sqlite3
import sys
import tempfile
import threading
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

WORK = Path("/var/tmp/w_gc26")
DB = WORK / "gc26.db"
CONF = ROOT / "config" / "GF7E01"
SRC_SUFFIXES = {".c", ".cp", ".cpp", ".cc"}
MODULE_RANK = {"main": 0, "m8": 1, "m9": 2, "m4": 3}

SCHEMA = """
create table if not exists candidate (
  unit text, module text, name text, path text, sha text, size int,
  has_asm int, prio int, text_size int,
  primary key (unit, sha));
create table if not exists seen (path text primary key, mtime real, size int);
create table if not exists score (
  ts real, unit text, path text, sha text, compiler text, flags text,
  pct real, sections_equal int, reloc_equal int, syms_equal int, built int,
  verdict text, note text);
create index if not exists score_uk on score(unit, sha, compiler, flags);
create table if not exists hit (
  ts real, unit text, path text, sha text, compiler text, flags text,
  text_bytes int, manifest text, submitted int, note text,
  primary key (unit, sha));
"""


def conn() -> sqlite3.Connection:
    WORK.mkdir(parents=True, exist_ok=True)
    c = sqlite3.connect(DB, timeout=60, check_same_thread=False)
    c.executescript(SCHEMA)
    return c


# ---------------------------------------------------------------- index


_local = threading.local()


def tdb() -> sqlite3.Connection:
    """A connection per worker thread; sqlite objects are not threadsafe.

    Sharing one connection between the three sweep threads raised
    `sqlite3.InterfaceError: bad parameter or other API misuse` in the middle of the
    second stage, which silently truncated the funnel at 930 candidates.
    """
    c = getattr(_local, "c", None)
    if c is None:
        WORK.mkdir(parents=True, exist_ok=True)
        c = sqlite3.connect(DB, timeout=60)
        c.executescript(SCHEMA)
        _local.c = c
    return c


def unmatched_units() -> dict[str, list[tuple[str, str, int]]]:
    """name -> [(module, name, text_size)] for every unit that is not matched."""
    c = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    out: dict[str, list[tuple[str, str, int]]] = {}
    for module, name, text_size in c.execute(
            "select module, name, text_size from unit where status != 'matched'"):
        out.setdefault(name, []).append((module, name, text_size))
    return out


def stems(stem: str) -> set[str]:
    """Every plausible unit name a candidate filename could carry."""
    got: set[str] = set()
    for chunk in re.split(r"[-.@+]", stem):
        if not chunk:
            continue
        got.add(chunk)
        for part in chunk.split("__"):
            if part:
                got.add(part)
        # `main__fn_80143DA8`, `m8__fn_11_500`
        m = re.match(r"(main|m\d+|mb\w+|md\d+)__(.+)$", chunk)
        if m:
            got.add(m.group(2))
    return got


def index(roots: list[Path]) -> None:
    units = unmatched_units()
    db = conn()
    known = db.execute("select path, mtime, size from seen").fetchall()
    already = {p: (m, s) for p, m, s in known}
    added = 0
    seen_files = 0
    for root in roots:
        if not root.is_dir():
            continue
        for dirpath, dirnames, filenames in os.walk(root):
            dirnames[:] = [d for d in dirnames
                           if d not in ("node_modules", ".git", "__pycache__")]
            for fn in filenames:
                suffix = os.path.splitext(fn)[1].lower()
                if suffix not in SRC_SUFFIXES:
                    continue
                path = os.path.join(dirpath, fn)
                try:
                    st = os.stat(path)
                except OSError:
                    continue
                prev = already.get(path)
                if prev and prev[0] == st.st_mtime and prev[1] == st.st_size:
                    continue
                seen_files += 1
                base = os.path.splitext(fn)[0]
                names = stems(base) & units.keys()
                if not names:
                    continue
                try:
                    raw = Path(path).read_bytes()
                except OSError:
                    continue
                text = raw.decode("utf-8", "replace")
                has_asm = 1 if ("asm void" in text or "nofralloc" in text) else 0
                sha = hashlib.sha256(raw).hexdigest()
                for name in names:
                    # a filename that names a module pins the unit to that module
                    pinned = None
                    for prefix in MODULE_RANK:
                        if f"{prefix}__{name}" in base:
                            pinned = prefix
                    for module, mname, tsize in units[name]:
                        if pinned and module != pinned:
                            continue
                        prio = MODULE_RANK.get(module, 4)
                        db.execute(
                            "insert or ignore into candidate values (?,?,?,?,?,?,?,?,?)",
                            (f"{module}:{mname}", module, mname, path, sha, len(raw),
                             has_asm, prio, tsize))
                        added += 1
                db.execute("insert or replace into seen values (?,?,?)",
                           (path, st.st_mtime, st.st_size))
            if added and added % 2000 < len(filenames):
                db.commit()
    db.commit()
    n, = db.execute("select count(*) from candidate").fetchone()
    asm, = db.execute("select count(*) from candidate where has_asm=1").fetchone()
    print(f"index: {seen_files} new source files scanned, {added} candidate rows, "
          f"{n} candidates on disk ({asm} carry an asm void block)")


# ---------------------------------------------------------------- recipes


def retail_extab(retail: Path) -> bool:
    import match as M  # noqa: PLC0415
    if not retail.is_file():
        return False
    secs = M.section_bytes(retail)
    return bool(secs.get("extab") or secs.get("extabindex"))


def ladder(module: str, name: str, mw: dict, fl: dict) -> list[dict]:
    """The recipes to try, in order, for one unit."""
    import match as M  # noqa: PLC0415
    registered_comp = mw.get(name)
    base_flags = list(fl.get(name) or [])
    if not base_flags:
        base_flags = ["-O4,p"]
        try:
            retail = M.unit_paths(module, name)["retail"]
        except Exception:  # noqa: BLE001
            retail = None
        if retail and retail_extab(retail):
            base_flags += ["-Cpp_exceptions", "on"]
    has_noprop = "nopropagation" in " ".join(base_flags)

    def with_noprop(flags: list[str]) -> list[str]:
        return list(flags) if has_noprop else list(flags) + ["-opt", "nopropagation"]

    out: list[dict] = []
    if registered_comp:
        out.append({"compiler": registered_comp, "flags": base_flags})
    # GC/2.6 first, then GC/1.3 (the recipe the waves actually used, kept so the
    # 1.3-vs-2.6 movement can be reported), then GC/1.3.2.
    for comp in ("GC/2.6", "GC/1.3", "GC/1.3.2"):
        out.append({"compiler": comp, "flags": list(base_flags)})
    # second pass: the same compilers with propagation off (parameter-home copies,
    # the unrolled-loop entry guard).
    for comp in ("GC/2.6", "GC/1.3", "GC/1.3.2") if not registered_comp else (registered_comp,):
        out.append({"compiler": comp, "flags": with_noprop(base_flags)})
    seen = set()
    uniq = []
    for r in out:
        key = (r["compiler"], tuple(r["flags"]))
        if key in seen:
            continue
        seen.add(key)
        uniq.append(r)
    return uniq


# ---------------------------------------------------------------- scoring


def score_one(unit: str, source: Path, compiler: str, flags: list[str]) -> dict:
    """Measure one recipe: a cheap byte gate first, then the four-fact bar.

    A candidate whose `.text` is not byte-identical to retail's cannot be exact, and that
    check costs one compile + one readelf instead of the full compile/post-chain/score
    pipeline (four python subprocesses plus a second compile). Only the candidates that pass
    the gate go through `prepare_candidate`, i.e. the exact code path an install takes, and
    only they can produce an `OK` verdict - the gate is necessary, never sufficient.
    """
    import unit_sections as U  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate, _module_flags  # noqa: PLC0415

    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    opts = _module_flags(module, list(flags))
    gate_dir = Path(tempfile.mkdtemp(prefix="wgc26-", dir=str(WORK / "tmp")))
    obj = gate_dir / f"{stem}.o"
    ok, log, used = M.build_like_install(source, obj, compiler, opts, retail)
    if not ok:
        shutil.rmtree(gate_dir, ignore_errors=True)
        note = (log or "").strip().splitlines()
        return {"built": 0, "verdict": "compile-fail",
                "note": note[-1][:300] if note else "",
                "pct": None, "sections_equal": 0, "reloc_equal": 0, "syms_equal": 0}
    a = M.section_bytes(obj)
    b = M.section_bytes(retail)
    tw, cw = b.get(".text") or b"", a.get(".text") or b""
    words = len(tw) // 4
    matched = sum(1 for i in range(words) if tw[i * 4:i * 4 + 4] == cw[i * 4:i * 4 + 4])
    pct = (100.0 * matched / words) if words else 0.0
    if cw != tw or set(a) != set(b):
        diff = U.compare(module, stem, obj, retail)
        shutil.rmtree(gate_dir, ignore_errors=True)
        return {"built": 1, "verdict": "sections", "pct": pct,
                "sections_equal": 0, "reloc_equal": 0, "syms_equal": 0,
                "note": "; ".join(diff[:2])}
    shutil.rmtree(gate_dir, ignore_errors=True)

    # text is byte-identical: now the authoritative verdict, post chain and all.
    buf = io.StringIO()
    try:
        with contextlib.redirect_stdout(buf):
            out = prepare_candidate(unit, str(source), compiler, flags, "")
    except Exception as exc:  # noqa: BLE001
        return {"built": 1, "verdict": "error", "note": str(exc)[:300], "pct": pct,
                "sections_equal": 0, "reloc_equal": 0, "syms_equal": 0}
    if not out.get("built"):
        return {"built": 0, "verdict": "compile-fail", "pct": pct,
                "note": (out.get("error") or "")[-300:],
                "sections_equal": 0, "reloc_equal": 0, "syms_equal": 0}
    score = out.get("score") or {}
    obj2 = Path(out["obj"])
    diff = U.compare(module, stem, obj2, retail)
    got, want = U._defined_text(obj2), U._defined_text(retail)
    # `tools/unit_sections.py` only compares defined symbols when retail defines some
    # (`if want and got != want`); a unit whose functions are all local has an empty set on
    # both sides and is installable. Treating that as a difference marked four exact units
    # as near-misses.
    syms = int((not want) or got == want)
    sections_equal = int(not diff)
    pct = score.get("pct")
    ok = bool(sections_equal and syms and pct == 100.0 and score.get("reloc_equal"))
    verdict = ("OK" if ok else
               "sections" if not sections_equal else
               "syms" if not syms else
               "reloc" if not score.get("reloc_equal") else
               "pct")
    return {"built": 1, "verdict": verdict, "pct": pct,
            "sections_equal": sections_equal,
            "reloc_equal": int(bool(score.get("reloc_equal"))),
            "syms_equal": syms,
            "note": "; ".join(diff[:2]) if diff else ",".join(score.get("extra_sections") or [])}


# ---------------------------------------------------------------- submit


def submit_hit(db: sqlite3.Connection, unit: str, src: Path, sha: str, compiler: str,
               flags: list[str], text_bytes: int) -> str | None:
    """Copy the source aside, write a one-entry manifest, submit it as wave w_gc26."""
    hits_dir = WORK / "hits"
    hits_dir.mkdir(parents=True, exist_ok=True)
    module, _, name = unit.rpartition(":")
    dest = hits_dir / f"{module}__{name}{src.suffix}"
    dest.write_bytes(src.read_bytes())
    man_dir = WORK / "manifests"
    man_dir.mkdir(parents=True, exist_ok=True)
    manifest = man_dir / f"{module}__{name}.json"
    manifest.write_text(json.dumps([{"unit": unit, "src": str(dest),
                                     "compiler": compiler, "flags": flags}], indent=1))
    import subprocess  # noqa: PLC0415
    proc = subprocess.run([sys.executable, str(ROOT / "tools" / "integrate.py"),
                           "--submit", str(manifest), "--wave", "w_gc26"],
                          capture_output=True, text=True, cwd=str(ROOT))
    ok = proc.returncode == 0
    print(f"  SUBMIT {unit} {compiler} {' '.join(flags)}"
          f"{'' if ok else '  FAILED: ' + (proc.stderr or proc.stdout)[-300:]}")
    db.execute("insert or replace into hit values (?,?,?,?,?,?,?,?,?,?)",
               (time.time(), unit, str(dest), sha, compiler, json.dumps(flags),
                text_bytes, str(manifest), int(ok),
                (proc.stdout or proc.stderr).strip()[-300:]))
    db.commit()
    return str(manifest) if ok else None


# ---------------------------------------------------------------- sweep


def prior_best() -> dict[str, float]:
    """Best pct any earlier wave recorded per unit - the near-miss ranking.

    A unit whose best prior attempt was 94 % at GC/1.3 is the strongest candidate for a
    GC/2.6 flip (main:auto_fn_800D2A50_text is exactly that: 94.12 -> 100.00), so the queue
    spends its compile budget on those first and takes only a couple of samples from the
    units that were never close.
    """
    c = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
    return {u: p for u, p in c.execute("select unit, max(match_pct) from attempt group by unit")}


def work_queue(db: sqlite3.Connection, modules: list[str] | None,
               max_per_unit: int, only_units: list[str] | None,
               prior: dict[str, float] | None = None) -> list[tuple]:
    q = ("select unit, module, name, path, sha, text_size from candidate "
         "where has_asm=0")
    args: list = []
    if modules:
        q += " and module in (%s)" % ",".join("?" * len(modules))
        args += modules
    if only_units:
        q += " and unit in (%s)" % ",".join("?" * len(only_units))
        args += only_units
    rows = db.execute(q, args).fetchall()
    prior = prior or {}
    # strongest near-miss units first, then the brief's module order, then by size
    rows.sort(key=lambda r: (-(prior.get(r[2]) or 0.0),
                             MODULE_RANK.get(r[1], 4), -r[5], r[0], r[3]))
    per_unit: dict[str, int] = {}
    out = []
    for r in rows:
        n = per_unit.get(r[0], 0)
        cap = max_per_unit if (prior.get(r[2]) or 0) >= 75 else min(max_per_unit, 2)
        if n >= cap:
            continue
        per_unit[r[0]] = n + 1
        out.append(r)
    return out


def _top_per_unit(db: sqlite3.Connection, k: int, floor: float) -> list[tuple]:
    """The k best candidates per unit at the first recipe - the funnel's second stage.

    Only units whose best candidate reached `floor` percent under the build's own compiler
    go into the second stage: a body that is 30 % under GC/2.6 does not become exact because
    propagation is off or the compiler is older, and the second stage is where the
    GC/1.3-vs-GC/2.6 movement is measured, so it has to stay affordable.
    """
    rows = db.execute("""
      select unit, module, name, path, sha, text_size, pct, prio from (
        select c.unit, c.module, c.name, c.path, s.sha, c.text_size, s.pct, c.prio,
               row_number() over (partition by c.unit order by s.pct desc) rn,
               max(s.pct) over (partition by c.unit) best
          from score s join candidate c on c.unit=s.unit and c.sha=s.sha
         where s.built=1 and s.verdict != 'OK') t
       where rn <= ? and best >= ? order by prio asc, text_size desc""",
                      (k, floor)).fetchall()
    return rows


def sweep(args) -> None:
    os.environ.setdefault("SFA_NO_RECORD", "1")
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.environ.setdefault("TMPDIR", str(WORK / "tmp"))
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / "tmp").mkdir(parents=True, exist_ok=True)
    mw = json.loads((CONF / "unit_mw.json").read_text())
    fl = json.loads((CONF / "unit_flags.json").read_text())
    db = conn()
    queue = work_queue(db, args.modules.split(",") if args.modules else None,
                       100000 if args.near else args.max_per_unit,
                       args.units.split(",") if args.units else None,
                       prior_best())
    if args.limit:
        queue = queue[:args.limit]
    if args.near:
        # every remaining candidate of the near-miss units: this is the population where a
        # compiler or propagation flip can actually close the last words.
        near = {r[0] for r in db.execute(
            "select unit from score where built=1 group by unit having max(pct) >= ?",
            (args.near,))}
        queue = [q for q in queue if q[0] in near]
    print(f"sweep: {len(queue)} candidates, {args.jobs} jobs")

    done = {r[0] for r in db.execute("select distinct unit||'|'||sha from score")}
    queue = [q for q in queue if f"{q[0]}|{q[4]}" not in done]
    print(f"sweep: {len(queue)} left after de-duplicating against the database")

    lock = threading.Lock()
    counter = {"n": 0, "hits": 0}

    def score_and_log(unit: str, src: Path, path: str, sha: str, recipe: dict) -> dict:
        r = score_one(unit, src, recipe["compiler"], recipe["flags"])
        d = tdb()
        d.execute("insert into score values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                  (time.time(), unit, path, sha, recipe["compiler"],
                   json.dumps(recipe["flags"]), r["pct"], r["sections_equal"],
                   r["reloc_equal"], r["syms_equal"], r["built"],
                   r["verdict"], r["note"]))
        d.commit()
        with lock:
            counter["n"] += 1
        return r

    def lane(row) -> None:
        """Stage 1: the build's own recipe (GC/2.6 unless the unit is registered)."""
        unit, module, name, path, sha, text_size = row
        if tdb().execute("select 1 from hit where unit=? and submitted=1",
                         (unit,)).fetchone():
            return          # the unit is already delivered; do not spend a compile on it
        src = Path(path)
        recipes = ladder(module, name, mw, fl)
        r = score_and_log(unit, src, path, sha, recipes[0])
        if r["verdict"] == "OK":
            with lock:
                counter["hits"] += 1
            submit_hit(tdb(), unit, src, sha, recipes[0]["compiler"], recipes[0]["flags"],
                       text_size)

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futs = [pool.submit(lane, row) for row in queue]
        for i, f in enumerate(as_completed(futs)):
            f.result()
            if (i + 1) % 500 == 0:
                print(f"  stage1 {i + 1}/{len(queue)} candidates, "
                      f"{counter['hits']} hits", flush=True)
    print(f"stage1: {counter['n']} measurements, {counter['hits']} exact hits submitted")

    # Stage 2: the full recipe ladder on the strongest bodies per unit. A body that is
    # nowhere near the retail bytes under the build's compiler does not become exact
    # because of propagation or an older mwcc, and this stage is also where the
    # GC/1.3-vs-GC/2.6 movement is measured.
    if args.top:
        funnel = _top_per_unit(db, args.top, args.floor)
        print(f"stage2: full ladder on {len(funnel)} funnel candidates", flush=True)

        def funnel_lane(row) -> None:
            unit, module, name, path, sha, text_size, _pct, _prio = row
            if tdb().execute("select 1 from hit where unit=? and submitted=1",
                             (unit,)).fetchone():
                return
            src = Path(path)
            for recipe in ladder(module, name, mw, fl)[1:]:
                have = tdb().execute(
                    "select 1 from score where unit=? and sha=? and compiler=? and flags=?",
                    (unit, sha, recipe["compiler"], json.dumps(recipe["flags"]))).fetchone()
                if have:
                    continue
                r = score_and_log(unit, src, path, sha, recipe)
                if r["verdict"] == "OK":
                    with lock:
                        counter["hits"] += 1
                    submit_hit(tdb(), unit, src, sha, recipe["compiler"], recipe["flags"],
                               text_size)
                    return

        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            futs = [pool.submit(funnel_lane, row) for row in funnel]
            for i, f in enumerate(as_completed(futs)):
                f.result()
                if (i + 1) % 100 == 0:
                    print(f"  stage2 {i + 1}/{len(funnel)}, {counter['hits']} hits",
                          flush=True)
        print(f"stage2: {counter['n']} total measurements, {counter['hits']} hits submitted")


# ---------------------------------------------------------------- report


def counterfactual(args) -> None:
    """Re-score every delivered hit at GC/1.3, so the flip is measured, not assumed.

    The wave that found `auto_fn_800D2A50_text` reported 94.12 % at GC/1.3 and 100.00 % at
    GC/2.6. This records that pair for every submitted unit instead of quoting one example.
    """
    os.environ.setdefault("SFA_NO_RECORD", "1")
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.environ.setdefault("TMPDIR", str(WORK / "tmp"))
    db = conn()
    rows = db.execute("select unit, path, sha, compiler, flags from hit").fetchall()
    lock = threading.Lock()

    def one_hit(row) -> None:
        unit, path, sha, compiler, flags = row
        flags = json.loads(flags)
        for comp in ("GC/1.3", "GC/2.6", "GC/1.3.2"):
            if comp == compiler:
                continue
            have = tdb().execute("select 1 from score where unit=? and sha=? and compiler=? "
                                 "and flags=?", (unit, sha, comp, json.dumps(flags))).fetchone()
            if have:
                continue
            r = score_one(unit, Path(path), comp, flags)
            d = tdb()
            d.execute("insert into score values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                      (time.time(), unit, path, sha, comp, json.dumps(flags), r["pct"],
                       r["sections_equal"], r["reloc_equal"], r["syms_equal"],
                       r["built"], r["verdict"], r["note"]))
            d.commit()

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for f in as_completed([pool.submit(one_hit, r) for r in rows]):
            f.result()
    print(f"counterfactual: {len(rows)} hits re-scored under the other compilers")


def report(args) -> None:
    db = conn()
    tot, = db.execute("select count(*) from candidate").fetchone()
    asm, = db.execute("select count(*) from candidate where has_asm=1").fetchone()
    units, = db.execute("select count(distinct unit) from candidate").fetchone()
    swept, = db.execute("select count(distinct unit||'|'||sha) from score").fetchone()
    swept_units, = db.execute("select count(distinct unit) from score").fetchone()
    rows, = db.execute("select count(*) from score").fetchone()
    print(f"candidates on disk {tot} over {units} unmatched units "
          f"({asm} carry an asm void block, refused not scored)")
    print(f"swept {swept} distinct (unit, source) pairs over {swept_units} units, "
          f"{rows} recipe measurements")
    print("verdicts:", db.execute(
        "select verdict, count(*) from score group by verdict order by 2 desc").fetchall())
    pairs = db.execute("""
      select a.unit, a.sha, a.flags, a.pct, b.pct
        from score a join score b
          on a.unit=b.unit and a.sha=b.sha and a.flags=b.flags
       where a.compiler='GC/1.3' and b.compiler='GC/2.6'
         and a.built=1 and b.built=1""").fetchall()
    improved = sum(1 for *_, x, y in pairs if y > x)
    worse = sum(1 for *_, x, y in pairs if y < x)
    same = sum(1 for *_, x, y in pairs if y == x)
    cross = [p for p in pairs if p[3] < 100 and p[4] >= 100]
    print(f"GC/1.3 vs GC/2.6 on {len(pairs)} identical (unit, source, flags) triples: "
          f"{improved} improved, {worse} worse, {same} equal; {len(cross)} crossed 100 at 2.6")
    print("hits by compiler:", db.execute(
        "select compiler, count(*) from hit group by compiler").fetchall())
    print("hits by module:", db.execute(
        "select substr(unit,1,instr(unit,':')-1) m, count(*) from hit group by m "
        "order by 2 desc").fetchall())
    hits = db.execute("select unit, compiler, flags, text_bytes, submitted, path, sha "
                      "from hit order by text_bytes desc").fetchall()
    print(f"hits {len(hits)} ({sum(1 for h in hits if h[4])} submitted), "
          f"{sum(h[3] for h in hits)} bytes")
    for h in hits:
        base = db.execute("select pct from score where unit=? and sha=? and "
                          "compiler='GC/1.3' limit 1", (h[0], h[6])).fetchone()
        print(f"  {h[0]:28s} {h[1]:10s} {' '.join(json.loads(h[2])):34s} {h[3]:5d}B "
              f"submitted={h[4]}  GC/1.3={base[0] if base else 'n/a'}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    pi = sub.add_parser("index")
    pi.add_argument("--root", action="append", default=None)
    ps = sub.add_parser("sweep")
    ps.add_argument("--jobs", type=int, default=3)
    ps.add_argument("--modules", default="")
    ps.add_argument("--units", default="")
    ps.add_argument("--max-per-unit", type=int, default=40)
    ps.add_argument("--top", type=int, default=8,
                    help="candidates per unit taken into the full-ladder stage")
    ps.add_argument("--limit", type=int, default=0)
    ps.add_argument("--floor", type=float, default=60.0,
                    help="minimum best pct for a unit to reach the full-ladder stage")
    ps.add_argument("--near", type=float, default=0.0,
                    help="sweep every candidate of units whose best pct is at least this")
    sub.add_parser("report")
    pc = sub.add_parser("counterfactual")
    pc.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    if a.cmd == "index":
        roots = [Path(p) for p in (a.root or ["/var/tmp", "/tmp/opencode",
                                              str(ROOT / "build" / "scratch")])]
        index(roots)
        return 0
    if a.cmd == "sweep":
        sweep(a)
        return 0
    if a.cmd == "counterfactual":
        counterfactual(a)
        return 0
    report(a)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
