#!/usr/bin/env python3
"""Re-score every prior wave's candidate source against the reachable REL units.

Previous waves name their attempts four different ways (`fn_19_3538.c`,
`mbg0_fn_19_3538.c`, `mbg0__fn_19_3538.c`, `...c.draft`) and `tools/recall_prior.py`
only recognises the first, so hundreds of finished bodies were never re-measured.
This lane matches all four spellings, keeps the newest distinct body per unit, and
scores it across the full CodeWarrior matrix, reporting only what the install path
would accept (text equal, relocations equal, no extra sections).

    python3 tools/prior_harvest.py --reach /var/tmp/w_rel5/reach.json \
        --manifest /var/tmp/w_rel5/harvest.json [--module mbg0] [--jobs 12]

`--schedule-off` adds `-schedule off` to every flag set in the matrix instead of
replacing one: retail's SDK code in this image is byte-exact only under it
(EXIGetID), and none of the earlier re-scores ever compiled with it. The probe
tries both orders so a body that only matches unscheduled is not pruned.

Three traps this tool closes, because each one has produced a false result before:

* mwcc stops reading a source basename after 63 characters, and at 66+ prints
  "is not compilable source ... ignoring" and exits **0** with no object. Every
  candidate is copied to a short, unique name (`--out`/src) before compiling, so a
  body's score no longer depends on how long its scratch path happens to be.
* The compile is `match.build_like_install` (the helper `install_units.verify` uses),
  not a bare `match.build`: it retries with `-Cpp_exceptions on` when the retail
  object owns `.extab` and the candidate does not.
* The post chain is the build's own (`link_alias`, `reloc_offset_alias`, `autopost`)
  wrapped in a `mwcomment` snapshot/resync, exactly as the build's postprocessing is.

Every score is written to a sqlite database (`--db`), never to a text ledger.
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

WORK = ROOT / "build" / "scratch" / "harvest"
POST = ["link_alias.py", "reloc_offset_alias.py", "autopost.py"]
DB = ROOT / "scratch" / "data" / "project.db"
SCHEMA = """
create table if not exists wide_score (
  unit text, module text, src text, sha text, compiler text, flags text,
  pct real, rt_len int, cand_len int, ts real,
  primary key (unit, sha, compiler, flags));
create index if not exists wide_score_unit on wide_score(unit);
create table if not exists wide_hit (
  unit text primary key, module text, src text, sha text, compiler text, flags text,
  pct real, ts real, status text default 'new');
create table if not exists wide_unit (
  unit text primary key, module text, cands int, best_pct real, best_compiler text,
  best_flags text, best_src text, blocker text, band int, bytes int, ts real);
"""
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
]
# Flag sets that a default sweep can never reach. Measured this session:
# `-fp_contract off` is a PER-UNIT recipe (retail separates fmuls/fadds/fsubs, the
# project default fuses them, capping a body at 47.69%), and a body that needs
# `-opt nopeephole` scores under the 40% probe floor and used to be dropped before
# the flag set that matches it was ever tried. `--widen` adds them to both the probe
# cascade and the full matrix; the default matrix is unchanged, because widening it
# for every unit costs compiles on units that never need it.
WIDE_FLAGSETS = [
    ["-O4,p", "-fp_contract", "off"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-fp_contract", "off", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-fp_contract", "off", "-opt", "nopeephole"],
    ["-O3,p", "-fp_contract", "off"],
    # `-opt nopropagation` is what leaves a constant-count loop *unrolled with its entry
    # test still emitted* (`li r0,0 / cmpwi r0,32 / bge`) and keeps each `p += N` as its
    # own `addi` instead of folding the whole run into one base plus displacements.
    # Measured on main:fn_801B99A8 (644 B): the same body is 568 B at -O4,p, 644 B and
    # 100% under this set. The playbook already recorded the flag for the big
    # table-initialiser TUs, but the matrix never compiled with it.
    ["-O4,p", "-opt", "nopropagation"],
    # A space-optimised build is what emits the shared-save prologue family
    # (`stwu / mflr / stw r0,K / addi r11 / bl _savegpr_N`): a 23-compiler sweep of one
    # source under -O4,p/-O3,p/-O2,p produced `_savegpr_28` zero times and -O4,s on
    # every GC 1.3-3.0 version. `-func_align 8` emits the `nop` that pad-aligns an
    # interior bdnz loop (160/164 B -> 164/164 B on the same source and compiler).
    ["-O4,s", "-use_lmw_stmw", "off", "-func_align", "8"],
    ["-O4,s", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off", "-func_align", "8"],
    ["-O3,s", "-use_lmw_stmw", "off"],
    ["-O2,s"],
]
LEGACY = ("GC/1.0", "GC/1.1", "GC/1.1p1", "GC/1.2.5", "GC/1.2.5n")
MODERN = ("GC/1.3", "GC/1.3.2", "GC/1.3.2r", "GC/2.0", "GC/2.0p1", "GC/2.5",
          "GC/2.6", "GC/2.7", "GC/3.0a3", "GC/3.0a3.2", "GC/3.0a3.3", "GC/3.0a3.4",
          "GC/3.0a3p1", "GC/3.0a5", "GC/3.0a5.2")

ASM_DEF = re.compile(r"^\s*(?:static\s+)?asm\s+(?:static\s+)?void\s+(\w+)\s*\(", re.M)


def narrow_compilers(compilers: list[str], asm: Path) -> tuple[list[str], str]:
    """Cut the compiler list from the prologue idiom, which dates a TU for free.

    Measured: `stfd` next to `psq_st` means GC/1.3 or later, a bare `stfd` means
    GC/1.2.5n or earlier, and `_savegpr_`/`_restgpr_` means 1.3+ while `stmw`/`lmw`
    means 1.2.5n or earlier. One read of the split asm replaces a 20-compiler sweep
    on every unit whose idiom is decisive, which is most of them.
    """
    try:
        text = asm.read_text()
    except OSError:
        return compilers, "no asm"
    modern = "psq_st" in text or "_savegpr_" in text or "_restgpr_" in text
    legacy = "stmw" in text or "lmw " in text
    if modern and not legacy:
        keep = [c for c in compilers if c in MODERN]
        return (keep or compilers), "modern (psq_st/_savegpr)"
    if legacy and not modern:
        keep = [c for c in compilers if c in LEGACY]
        return (keep or compilers), "legacy (stmw/lmw)"
    return compilers, "undated"


def name_keys(path: Path) -> list[str]:
    """Every unit stem a candidate file could be talking about."""
    n = path.name
    for suf in (".draft", ".c", ".cp"):
        if n.endswith(suf):
            n = n[: -len(suf)]
            break
    keys = [n]
    m = re.match(r"^(m[0-9a-z]+?)__?(.+)$", n)
    if m:
        keys.append(m.group(2))
    return keys


def collect(roots: list[str], wanted: dict[str, str]) -> dict[str, list[Path]]:
    """unit key -> candidate paths (newest first)."""
    out: dict[str, list[Path]] = {}
    for root in roots:
        if not Path(root).is_dir():
            continue
        for dirpath, dirs, files in os.walk(root):
            # Every wave keeps its own bodies somewhere different, and `src/` is not a
            # staging artefact: 29,008 candidate sources in this corpus live in a
            # directory called `src` (a wave's own work dir, or a scratch checkout),
            # and skipping the name silently made them invisible to every sweep. The
            # only true staging dirs are prior_harvest's own `obj/src` slots, whose
            # basenames are content hashes (`b<sha1>.c`) and therefore key to no unit.
            dirs[:] = [d for d in dirs if d not in ("obj", "__pycache__", ".git")]
            for f in files:
                if not (f.endswith(".c") or f.endswith(".cp") or f.endswith(".c.draft")):
                    continue
                p = Path(dirpath) / f
                for k in name_keys(p):
                    if k in wanted:
                        out.setdefault(k, []).append(p)
                        break
    for k in out:
        # Hand-authored bodies (any wave's own work) outrank a machine lift of the same
        # unit: the lift is the fallback, not the first thing to spend compiles on.
        out[k].sort(key=lambda p: ("scratch/lift" in str(p), -p.stat().st_mtime))
    return out


def dedupe(paths: list[Path]) -> list[Path]:
    seen: dict[str, Path] = {}
    for p in paths:
        try:
            text = p.read_text(errors="replace")
        except OSError:
            continue
        if ASM_DEF.search(text):
            continue
        h = hashlib.sha256(text.encode()).hexdigest()
        if h not in seen:
            seen[h] = p
    return list(seen.values())


def stage_source(src: Path) -> Path:
    """Copy a candidate to a basename short enough for the mwcc driver.

    The tag carries mtime and size so an edited body gets a fresh slot instead of
    being measured through a stale copy.
    """
    st = src.stat()
    tag = hashlib.sha1(f"{src}:{st.st_mtime_ns}:{st.st_size}".encode()).hexdigest()[:16]
    suf = ".cp" if src.suffix.lower() in (".cp", ".cpp", ".cc") else ".c"
    dst = WORK / "src" / f"b{tag}{suf}"
    if not dst.exists():
        dst.parent.mkdir(parents=True, exist_ok=True)
        tmp = dst.with_suffix(dst.suffix + f".{os.getpid()}.tmp")
        tmp.write_bytes(src.read_bytes())
        tmp.replace(dst)
    return dst


def post_chain(obj: Path, retail: Path) -> None:
    """The build's postprocessing, with the comment array kept in step."""
    snap = mwcomment.snapshot(obj)
    for tool in POST:
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)
    mwcomment.resync(snap, obj)


def has_extab(retail: Path) -> bool:
    try:
        out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(retail)]).stdout
    except Exception:  # noqa: BLE001 - a missing section list just means "no extab"
        return False
    return bool(re.search(r"\]\s+extab\s", out))


def try_unit(module: str, unit: str, srcs: list[Path], retail: Path,
             compilers: list[str], flagsets: list[list[str]],
             probe: list[tuple[list[str], list[list[str]], float]] | None = None,
             probe_min: float = 90.0, max_src: int = 6) -> tuple[dict, list[tuple]]:
    """Score each candidate across the matrix.

    `probe` is a cascade of cheap compiler/flag subsets, each with its own floor.
    When given, every source climbs the cascade first; a source that cannot reach a
    stage's floor is dropped instead of paying for the next stage or the full matrix.
    On a slice where most candidates are a machine lift of a function it got wrong,
    that prunes ~95% of the compiles and changes nothing that could have matched:
    the full matrix still runs for every plausible source. The first stage is one
    compiler and both schedule orders, which is the cheapest possible filter.

    Returns the best result for the unit and every score that was measured, so the
    caller can put the whole matrix in the database rather than just the winner.
    """
    best = {"unit": f"{module}:{unit}", "module": module, "pct": 0.0, "hit": False}
    rows: list[tuple] = []
    obj = WORK / "obj" / f"{module}__{unit}.o"
    extab = has_extab(retail)
    rt_len = len(M.section_bytes(retail).get(".text", b""))
    if not rt_len:
        # A unit with no code cannot be closed by a C body; leave it to the data lanes.
        return {**best, "why": "no retail text"}, rows

    for src in srcs[:max_src]:
        staged = stage_source(src)
        sha = hashlib.sha256(staged.read_bytes()).hexdigest()

        def measure(cc: str, flags: list[str]) -> dict | None:
            flags = M.with_module_flags(module, flags)
            f = flags + (["-Cpp_exceptions", "on"] if extab else [])
            ok, _log, used = M.build_like_install(staged, obj, cc, f, retail)
            if not ok:
                # A candidate that does not compile is not "a candidate that scored 0":
                # 73% of this corpus is m2c output that never compiled standalone, and
                # without a row for it the database cannot tell that class from a body
                # that simply differs. cand_len -1 is the marker.
                rows.append((unit, module, str(src), sha, cc, " ".join(f),
                             None, rt_len, -1))
                return None
            # Byte equality implies equal length, so a build whose .text is the wrong
            # size cannot be exact and does not deserve a full score: one readelf
            # instead of four, on 180 builds per source. This prune is sound in a way
            # the old pct probe was not - it does not depend on which compiler or flag
            # set happens to be a good predictor for this body.
            n = len(M.section_bytes(obj).get(".text", b""))
            if n != rt_len:
                rows.append((unit, module, str(src), sha, cc, " ".join(used),
                             None, rt_len, n))
                return None
            sc = M.score(module, unit, obj, retail)
            # The post chain only rewrites relocation symbols; it cannot change a
            # single .text word. Running three subprocesses on every one of the
            # hundreds of thousands of non-matching builds is what made a
            # whole-slice re-measure take hours, so gate it on text equality.
            if sc["pct"] == 100.0:
                post_chain(obj, retail)
                sc = M.score(module, unit, obj, retail)
            rows.append((unit, module, str(src), sha, cc, " ".join(used), sc["pct"],
                         rt_len, n))
            return sc

        if probe:
            drop = False
            for pcc, pflags, floor in probe:
                top = 0.0
                for cc in pcc:
                    for flags in pflags:
                        sc = measure(cc, flags)
                        if sc:
                            top = max(top, sc["pct"])
                if top < floor:
                    drop = True
                    break
            if drop:
                continue
        for cc in compilers:
            for flags in flagsets:
                sc = measure(cc, flags)
                if sc is None:
                    continue
                if sc["pct"] > best["pct"]:
                    best = {"unit": f"{module}:{unit}", "module": module,
                            "pct": sc["pct"], "hit": False, "src": str(src),
                            "sha": sha, "compiler": cc, "flags": flags,
                            "reloc_equal": sc["reloc_equal"],
                            "extra": sc["extra_sections"]}
                if sc["pct"] == 100.0 and sc["reloc_equal"] and not sc["extra_sections"]:
                    best.update({"hit": True, "src": str(src), "sha": sha,
                                 "compiler": cc, "flags": flags, "reloc_equal": True,
                                 "extra": []})
                    return best, rows
    return best, rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--reach", default="/var/tmp/w_rel5/reach.json")
    ap.add_argument("--roots", nargs="*",
                    default=["/var/tmp", "/tmp/opencode"])
    ap.add_argument("--module", default="")
    ap.add_argument("--manifest", default="")
    ap.add_argument("--json", default="")
    ap.add_argument("--db", default="", help="sqlite file for every measured score")
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--max-srcs", type=int, default=6,
                    help="bodies to score per unit, newest first (0 = every body). The cap "
                         "is how a body that ranks 7th or worse is never measured: four of "
                         "the units this lane closed had their exact body there")
    ap.add_argument("--min-size", type=int, default=0,
                    help="only units whose text size is >= this (chunking aid)")
    ap.add_argument("--max-size", type=int, default=1 << 30)
    ap.add_argument("--skip-db", default="",
                    help="skip units already recorded as hits in this database")
    ap.add_argument("--compilers", nargs="*", default=COMPILERS)
    ap.add_argument("--flagsets", type=int, default=len(FLAGSETS))
    ap.add_argument("--schedule-off", action="store_true",
                    help="add -schedule off to every flag set (retail's SDK recipe)")
    ap.add_argument("--out", default="",
                    help="scratch directory for candidate objects (default "
                         "build/scratch/harvest); give a private one so concurrent "
                         "lanes cannot overwrite each other's objects")
    ap.add_argument("--probe-compilers", nargs="*",
                    default=["GC/1.0", "GC/1.2.5n", "GC/1.3", "GC/2.6", "GC/2.7",
                             "GC/3.0a3"],
                    help="cheap compiler subset every source must clear --probe-min on")
    ap.add_argument("--widen", action="store_true",
                    help="also try -fp_contract off and -opt nopeephole sets, in the probe "
                         "and in the full matrix (a body needing either used to be dropped "
                         "by the 40%% probe floor)")
    ap.add_argument("--narrow-compilers", action="store_true",
                    help="drop compilers the unit's prologue idiom rules out "
                         "(psq_st/_savegpr => 1.3+, stmw/lmw => 1.2.5n or earlier)")
    ap.add_argument("--max-src", type=int, default=6,
                    help="candidate bodies scored per unit (418 units in this corpus keep "
                         "more than 6, and the tail was never measured)")
    ap.add_argument("--probe-min", type=float, default=90.0,
                    help="text pct a source must reach under the probe before the full "
                         "matrix is spent on it (0 disables the cascade)")
    a = ap.parse_args(argv)

    if a.out:
        global WORK
        WORK = Path(a.out)

    reach = json.loads(Path(a.reach).read_text())["reachable"]
    rows = [r for r in reach if (not a.module or r["module"] == a.module)
            and a.min_size <= r["text_size"] <= a.max_size]
    meta = {}
    if a.db:
        con = sqlite3.connect(a.db)
        con.executescript(SCHEMA)
        # Queue metadata lives in the project database; the wide database is this
        # lane's own record of what was measured.
        q = sqlite3.connect(DB)
        for mod, unit, bytes_, band, blocker in q.execute(
                "select module, unit, bytes, band, blocker from queue"):
            meta[(mod, unit)] = (bytes_, band, blocker)
        q.close()
        if a.skip_db:
            done = {r[0] for r in con.execute("select unit from wide_hit")}
            rows = [r for r in rows if r["unit"] not in done]
        con.commit()
        con.close()
    wanted = {r["name"]: r["unit"] for r in rows}
    found = collect(a.roots, wanted)
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / "obj").mkdir(parents=True, exist_ok=True)
    todo = [(r, dedupe(found.get(r["name"], []))) for r in rows]
    todo = [(r, s) for r, s in todo if s]
    if a.limit:
        todo = todo[: a.limit]
    print(f"{len(rows)} reachable units, {len(todo)} with prior candidates", flush=True)
    t0 = time.time()
    manifest, report = [], []
    scored: list[tuple] = []

    def work(item):
        r, srcs = item
        probe = None
        if a.probe_min > 0:
            both = [["-O4,p"], ["-O4,p", "-schedule", "off"],
                    ["-O4,p", "-sdata", "0", "-sdata2", "0"]]
            wide = both + (WIDE_FLAGSETS if a.widen else [])
            if a.widen:
                # A widened sweep must not judge a body by a flag set we now know is
                # wrong for some bodies: stage 1 used to score only the three default
                # shapes, so a body that is exact under `-fp_contract off` or
                # `-opt nopeephole` measured ~0 there and was dropped before the
                # matching flag set was ever tried -- precisely the lever this run
                # exists to reach. Stage 1 now covers every shape the matrix can
                # produce (all of FLAGSETS + WIDE_FLAGSETS) at one compiler, and its
                # floor is 1.0, i.e. it is a sound *length* gate: `try_unit` scores a
                # build only when its `.text` length already equals retail's, and a 0
                # row means no shape on this compiler even reproduced retail's length.
                shapes = wide + [["-O3,p"], ["-O2,p"],
                                 ["-O4,p", "-use_lmw_stmw", "off"]]
                probe = [(a.probe_compilers[:1], shapes, 1.0),
                         (a.probe_compilers, shapes, a.probe_min)]
            else:
                probe = [(a.probe_compilers[:1], both, max(40.0, a.probe_min - 30.0)),
                         (a.probe_compilers, wide, a.probe_min)]
        flagsets = FLAGSETS[: a.flagsets]
        if a.widen:
            flagsets = flagsets + WIDE_FLAGSETS
        if a.schedule_off:
            # schedule-off first: `try_unit` skips the rest of a compiler's matrix once a
            # build measures under 40%, so a recipe that only matches unscheduled must be
            # tried before the scheduled ones rather than after them.
            flagsets = [
                ["-O4,p", "-schedule", "off"],
                ["-O4,p", "-sdata", "0", "-sdata2", "0", "-schedule", "off"],
                ["-O4,p", "-opt", "nopeephole", "-schedule", "off"],
            ] + flagsets
        compilers = a.compilers
        if a.narrow_compilers:
            asm = M.unit_paths(r["module"], r["name"])["asm"]
            compilers, why = narrow_compilers(compilers, asm)
            if why not in ("undated", "no asm"):
                print(f"  {r['module']}:{r['name']} narrowed to {len(compilers)} compilers "
                      f"({why})", flush=True)
        return try_unit(r["module"], r["name"], srcs,
                        M.unit_paths(r["module"], r["name"])["retail"],
                        compilers, flagsets, probe, a.probe_min, a.max_src)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for res, rows_ in ex.map(work, todo):
            report.append(res)
            scored.extend(rows_)
            if res["hit"]:
                manifest.append({"unit": res["unit"], "src": res["src"],
                                 "sha": res.get("sha", ""),
                                 "compiler": res["compiler"], "flags": res["flags"],
                                 "post": ""})
                print(f"  HIT {res['unit']} {res['compiler']} {' '.join(res['flags'])}",
                      flush=True)
            if len(report) % 100 == 0:
                print(f"  {len(report)}/{len(todo)} units, {len(manifest)} hits, "
                      f"{round(time.time() - t0)}s", flush=True)
                if a.db:
                    flush(a.db, scored, report, manifest, meta)
                    scored.clear()
    report.sort(key=lambda x: -x["pct"])
    print(f"{len(manifest)} hits, {round(time.time() - t0, 1)}s")
    for r in report[:15]:
        print(f"  {r['pct']:6.2f} {r['unit']:24s} {r.get('compiler','')} "
              f"{' '.join(r.get('flags', []))} reloc={r.get('reloc_equal')}")
    if a.db:
        flush(a.db, scored, report, manifest, meta)
    if a.manifest:
        Path(a.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
    if a.json:
        Path(a.json).write_text(json.dumps(report, indent=1) + "\n")
    return 0 if manifest else 2


def flush(db: str, scored: list[tuple], report: list[dict], manifest: list[dict],
          meta: dict) -> None:
    """Write what has been measured so far; a killed run keeps its evidence."""
    con = sqlite3.connect(db)
    con.executescript(SCHEMA)
    now = time.time()
    con.executemany(
        "insert or replace into wide_score values (?,?,?,?,?,?,?,?,?,?)",
        [tuple(r) + (now,) for r in scored])
    for r in report:
        key = tuple(r["unit"].split(":", 1))
        bytes_, band, blocker = meta.get((r["module"], r["unit"].split(":", 1)[1]),
                                         (0, 0, ""))
        con.execute(
            "insert or replace into wide_unit values (?,?,?,?,?,?,?,?,?,?,?)",
            (r["unit"], r["module"], 0, r["pct"], r.get("compiler", ""),
             " ".join(r.get("flags", [])), r.get("src", ""), blocker, band, bytes_, now))
    for h in manifest:
        mod, unit = h["unit"].split(":", 1)
        con.execute("insert or ignore into wide_hit values (?,?,?,?,?,?,?,?,?)",
                    (h["unit"], mod, h["src"], h.get("sha", ""), h["compiler"],
                     " ".join(h["flags"]), 100.0, now, "new"))
    con.commit()
    con.close()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
