#!/usr/bin/env python3
"""Replace the queue's four prose blockers with a class measured from the body it has.

`queue.blocker` is a *classification of the retail object* (does it own `.extab`, a jump
table, a pool?) and four waves have now shown that it does not predict what a body still
needs.  `blocker='extab'` is 1,033 units of which 1,026 own exactly the 8/12-byte tables
mwcc emits for any function with a call under `-Cpp_exceptions on`; `blocker='text'` and
`blocker='pool'` each contain exact bodies that failed only on relocations, and bodies that
never compiled.  The top level has been choosing lanes off that label, so this tool measures
every open unit against what the body actually is.

For each `queue` row:

    body       best stored candidate in `w_cand_src` (content-addressed, so it survives)
    compile    the stored compiler and flags, retried with exceptions on like the install
    score      `match.score`: section bytes, relocation equality, positional pct
    shape      `insn_seq.compare`: mnemonic LCS (order-sensitive, insertion-tolerant)

and writes one `queue_measured` row with one class:

    exact             every section, every relocation and every NOBITS layout equals retail
    data-symbol-only  `.text` is byte-identical; only data/relocation/symbol facts differ
    asm-only          the body contains an `asm` block that is not on the allow-list
    shape>=95         compiles, wrong statement somewhere, >95 % of the mnemonics align
    shape 75-95       compiles, the statement shape is off in the middle
    shape<75          compiles, the body is not the shipped body
    lift-fails        a body exists but mwcc refuses it (the m2c_repair class)
    no-body           no stored body at all

`exact` is new information: a unit in this class is installable now, and no lane should
have it in its work queue.

    python3 tools/queue_measure.py --init-db
    python3 tools/queue_measure.py --measure --jobs 6
    python3 tools/queue_measure.py --report
    python3 tools/queue_measure.py --unit m10:fn_13_16C8 --json

Every result is written as it arrives, not at the end of the batch: `w_relift` lost 231
compiled bodies because a wave wrote its ledger only after `pool.map` returned.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import insn_seq as S  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
HOME = ROOT / "scratch" / "work" / "w_dissolve" / "qm"

DDL = """
CREATE TABLE IF NOT EXISTS queue_measured (
  module TEXT NOT NULL,
  unit TEXT NOT NULL,
  bytes INTEGER NOT NULL,
  blocker_old TEXT NOT NULL,
  cls TEXT NOT NULL,
  detail TEXT NOT NULL DEFAULT '',
  body_kind TEXT NOT NULL DEFAULT '',   -- w_cand_src | lift_score_best | none
  compiler TEXT NOT NULL DEFAULT '',
  flags TEXT NOT NULL DEFAULT '',
  pct_pos REAL NOT NULL DEFAULT 0,
  shape REAL NOT NULL DEFAULT 0,
  seq REAL NOT NULL DEFAULT 0,
  bag REAL NOT NULL DEFAULT 0,
  text_equal INTEGER NOT NULL DEFAULT 0,
  sections_ok INTEGER NOT NULL DEFAULT 0,
  reloc_ok INTEGER NOT NULL DEFAULT 0,
  has_asm INTEGER NOT NULL DEFAULT 0,
  n_insn_retail INTEGER NOT NULL DEFAULT 0,
  n_insn_cand INTEGER NOT NULL DEFAULT 0,
  residual TEXT NOT NULL DEFAULT '',
  ts REAL NOT NULL,
  PRIMARY KEY (module, unit));
CREATE TABLE IF NOT EXISTS queue_measured_rollup (
  cls TEXT PRIMARY KEY,
  units INTEGER NOT NULL,
  bytes INTEGER NOT NULL,
  ts REAL NOT NULL);
CREATE TABLE IF NOT EXISTS queue_measured_tool (
  ts REAL NOT NULL, tool TEXT NOT NULL, what TEXT NOT NULL, status TEXT NOT NULL,
  note TEXT NOT NULL DEFAULT '', cmd TEXT NOT NULL DEFAULT '');
"""

ASM_RE = re.compile(r"^\s*(?:__asm\b|asm\s*(?:volatile\s*)?\()", re.MULTILINE)


def _has_asm(text: str) -> bool:
    """One reader for asm blocks: `faithful.find_asm`, the installer's own rule.

    A local regex missed the dominant spelling in this tree - `asm void fn_8000ECC8(void)`
    (a named GNU-style definition, not `asm {` or `asm(`) - so `tu_c16`'s byte-exact
    transcription measured as `data-symbol-only` instead of `asm-only`.
    """
    try:
        from faithful import find_asm  # noqa: PLC0415
        return bool(find_asm(text or ""))
    except Exception:  # noqa: BLE001
        return bool(ASM_RE.search(text or ""))


def db() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.execute("PRAGMA journal_mode=WAL")
    return c


def init_db() -> None:
    c = db()
    c.executescript(DDL)
    c.commit()
    c.close()


def candidates(c: sqlite3.Connection) -> dict[str, dict]:
    """Best stored body per open unit, plus the reason a unit has none.

    `w_cand_src` is the durable store.  `lift_score_best.best_src` is a path from an older
    wave and usually points at `/var/tmp`, so it is only used when the file still exists;
    when it does not, the unit is `no-body` - a body that cannot be read is not a body.
    """
    out: dict[str, dict] = {}
    for module, unit, nbytes, blocker in c.execute(
            "SELECT module, unit, bytes, blocker FROM queue"):
        out[f"{module}:{unit}"] = {"module": module, "unit": unit, "bytes": nbytes,
                                   "blocker_old": blocker, "body_kind": "none",
                                   "src": None, "compiler": "", "flags": "", "suffix": ".c"}
    for key, src, compiler, flags, suffix in c.execute(
            "SELECT unit, src, compiler, flags, suffix FROM w_cand_src "
            "ORDER BY pct DESC, ts DESC"):
        row = out.get(key)
        if row is not None and row["src"] is None:
            row.update(body_kind="w_cand_src", src=src, compiler=compiler,
                       flags=flags, suffix=suffix or ".c")
    for module, unit, best_src, compiler, flags in c.execute(
            "SELECT module, unit, best_src, '', '' FROM lift_score_best WHERE best_src <> ''"):
        key = f"{module}:{unit}"
        row = out.get(key)
        if row is None or row["src"] is not None:
            continue
        p = Path(best_src)
        if p.is_file():
            row.update(body_kind="lift_score_best", src=p.read_text(errors="replace"),
                       compiler=compiler or "GC/1.3", flags=flags,
                       suffix=p.suffix or ".c")
    return out


def _flags(raw: str) -> list[str]:
    import unit_sections as U  # noqa: PLC0415
    return list(U.parse_flags(raw or "") or [])


def classify(score: dict | None, seq: dict | None, has_asm: bool, compiled: bool) -> tuple[str, str]:
    if not compiled:
        return "lift-fails", ""
    if score is None:
        return "lift-fails", "no score"
    sec = score.get("sections") or {}
    if score.get("ok"):
        return "exact", ""
    if has_asm:
        # An asm body is a *permission* question before it is a byte question: `unit_sections`
        # refuses it whatever the sections say, so it cannot be finished by data work.
        return "asm-only", "body carries an asm block; not on the allow-list"
    text_equal = sec.get(".text") == "ok" and float(score.get("pct") or 0) >= 100.0
    if text_equal:
        bad = sorted(k for k, v in sec.items() if v != "ok")
        return "data-symbol-only", "text identical; differ: " + ",".join(bad)
    shape = float((seq or {}).get("shape_ratio") or 0.0)
    if shape >= 95.0:
        return "shape>=95", (seq or {}).get("residual", "")[:220]
    if shape >= 75.0:
        return "shape 75-95", (seq or {}).get("residual", "")[:220]
    return "shape<75", (seq or {}).get("residual", "")[:220]


def _boot(tmp_root: str) -> None:
    os.environ["MWCC_TMP"] = tmp_root


def _one(spec: dict) -> dict:
    """Compile one stored body and measure it. Runs in a worker process."""
    module, unit = spec["module"], spec["unit"]
    base = {k: spec[k] for k in ("module", "unit", "bytes", "blocker_old")}
    if spec["src"] is None:
        return {**base, "cls": "no-body", "detail": "no stored body", "body_kind": "none",
                "compiler": "", "flags": "", "pct_pos": 0.0, "shape": 0.0, "seq": 0.0,
                "bag": 0.0, "text_equal": 0, "sections_ok": 0, "reloc_ok": 0, "has_asm": 0,
                "n_insn_retail": 0, "n_insn_cand": 0, "residual": ""}
    work = HOME / "src"
    work.mkdir(parents=True, exist_ok=True)
    suffix = spec["suffix"] if spec["suffix"].startswith(".") else ".c"
    sp = work / f"{module}__{unit}{suffix}"
    sp.write_text(spec["src"])
    obj = HOME / "obj" / f"{module}__{unit}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    retail = M.unit_paths(module, unit)["retail"]
    compiler = spec["compiler"] or "GC/1.3"
    flags = M.with_module_flags(module, _flags(spec["flags"]))
    try:
        ok, log, used = M.build_like_install(sp, obj, compiler, flags, retail)
    except Exception as exc:  # noqa: BLE001
        return {**base, "cls": "lift-fails", "detail": f"build exception: {exc}",
                "body_kind": spec["body_kind"], "compiler": compiler, "flags": spec["flags"],
                "pct_pos": 0.0, "shape": 0.0, "seq": 0.0, "bag": 0.0, "text_equal": 0,
                "sections_ok": 0, "reloc_ok": 0, "has_asm": int(_has_asm(spec["src"])),
                "n_insn_retail": 0, "n_insn_cand": 0, "residual": ""}
    has_asm = int(_has_asm(spec["src"] or ""))
    if not ok:
        return {**base, "cls": "lift-fails", "detail": (log or "compile failed")[-400:],
                "body_kind": spec["body_kind"], "compiler": compiler,
                "flags": " ".join(used), "pct_pos": 0.0, "shape": 0.0, "seq": 0.0,
                "bag": 0.0, "text_equal": 0, "sections_ok": 0, "reloc_ok": 0,
                "has_asm": has_asm, "n_insn_retail": 0, "n_insn_cand": 0, "residual": ""}
    score = M.score(module, unit, obj, retail)
    try:
        seq = S.compare(obj, retail)
    except Exception as exc:  # noqa: BLE001
        seq = {"shape_ratio": 0.0, "seq_ratio": 0.0, "bag_ratio": 0.0, "residual": str(exc)}
    cls, detail = classify(score, seq, bool(has_asm), True)
    return {**base, "cls": cls, "detail": detail, "body_kind": spec["body_kind"],
            "compiler": compiler, "flags": " ".join(used),
            "pct_pos": float(score.get("pct") or 0.0),
            "shape": float(seq.get("shape_ratio") or 0.0),
            "seq": float(seq.get("seq_ratio") or 0.0),
            "bag": float(seq.get("bag_ratio") or 0.0),
            "text_equal": int((score.get("sections") or {}).get(".text") == "ok"),
            "sections_ok": int(bool(score.get("ok"))),
            "reloc_ok": int(bool(score.get("reloc_equal"))),
            "has_asm": has_asm,
            "n_insn_retail": int(seq.get("retail_instructions") or 0),
            "n_insn_cand": int(seq.get("candidate_instructions") or 0),
            "residual": (seq.get("residual") or "")[:400]}


COLUMNS = ("module", "unit", "bytes", "blocker_old", "cls", "detail", "body_kind",
           "compiler", "flags", "pct_pos", "shape", "seq", "bag", "text_equal",
           "sections_ok", "reloc_ok", "has_asm", "n_insn_retail", "n_insn_cand",
           "residual")


def store(rows: list[dict]) -> None:
    if not rows:
        return
    c = db()
    now = time.time()
    c.executemany(
        "INSERT OR REPLACE INTO queue_measured (" + ",".join(COLUMNS) + ",ts) VALUES ("
        + ",".join("?" for _ in COLUMNS) + ",?)",
        [tuple(r.get(k, 0) for k in COLUMNS) + (now,) for r in rows])
    c.commit()
    c.close()


def _persist(rows: list[dict]) -> None:
    """Store a fresh lift in the durable content-addressed body table.

    A body that exists only in this wave's work directory is a body the next wave has to
    re-derive; `w_cand_src` is why 683 open bodies survive in `/var/tmp` right now only by
    accident.  Failures here must not stop the measurement.
    """
    import cand_store  # noqa: PLC0415
    for r in rows:
        src = r.get("src")
        if not src or r.get("cls") == "lift-fails":
            continue
        try:
            cand_store.save(f"{r['module']}:{r['unit']}", src, r.get("compiler") or "GC/1.3",
                            r.get("flags") or "", float(r.get("pct_pos") or 0.0))
        except Exception:  # noqa: BLE001
            pass


def rollup() -> list[tuple[str, int, int]]:
    c = db()
    rows = list(c.execute(
        "SELECT cls, COUNT(*), SUM(bytes) FROM queue_measured GROUP BY cls ORDER BY 2 DESC"))
    c.execute("DELETE FROM queue_measured_rollup")
    now = time.time()
    c.executemany("INSERT INTO queue_measured_rollup VALUES (?,?,?,?)",
                  [(cls, n, b or 0, now) for cls, n, b in rows])
    c.commit()
    c.close()
    return rows


def _lift_job(spec: dict) -> dict:
    """m2c-lift one unit that has no stored body, then measure the lifted body."""
    module, unit = spec["module"], spec["unit"]
    out = HOME / "lift" / f"{module}__{unit}.c"
    out.parent.mkdir(parents=True, exist_ok=True)
    try:
        M.lift(module, unit, out=out)
    except Exception as exc:  # noqa: BLE001
        return {**{k: spec[k] for k in ("module", "unit", "bytes", "blocker_old")},
                "cls": "lift-fails", "detail": f"m2c lift exception: {exc}",
                "body_kind": "fresh-lift", "src": None}
    text = out.read_text(errors="replace") if out.is_file() else ""
    if not text.strip() or "Decompilation failure" in text:
        return {**{k: spec[k] for k in ("module", "unit", "bytes", "blocker_old")},
                "cls": "lift-fails", "detail": "m2c produced no body",
                "body_kind": "fresh-lift", "src": None}
    spec = dict(spec)
    spec.update(body_kind="fresh-lift", src=text, compiler="GC/1.3", flags="",
                suffix=".c")
    r = _one(spec)
    r["body_kind"] = "fresh-lift"
    r["src"] = text
    return r


def lift_missing(args) -> int:
    """Give every `no-body` unit an m2c body, so `no-body` means "lift cannot do it"."""
    init_db()
    c = db()
    rows = list(c.execute(
        "SELECT module, unit, bytes, blocker_old FROM queue_measured WHERE cls='no-body'"))
    c.close()
    specs = [{"module": m, "unit": u, "bytes": b, "blocker_old": bo} for m, u, b, bo in rows]
    if args.unit:
        specs = [s for s in specs if f"{s['module']}:{s['unit']}" == args.unit]
    print(f"lifting {len(specs)} no-body unit(s)", file=sys.stderr)
    HOME.mkdir(parents=True, exist_ok=True)
    tmp_root = str(HOME / "tmp")
    t0 = time.time()
    done = 0
    batch: list[dict] = []
    with ProcessPoolExecutor(max_workers=args.jobs, initializer=_boot,
                             initargs=(tmp_root,)) as pool:
        for r in pool.map(_lift_job, specs, chunksize=1):
            batch.append(r)
            done += 1
            if len(batch) >= 20:
                store(batch)
                _persist(batch)
                batch.clear()
            if done % 100 == 0 or done == len(specs):
                print(f"  {done}/{len(specs)}  {time.time() - t0:.0f}s", file=sys.stderr)
        store(batch)
        _persist(batch)
    rows = rollup()
    print("class                units     bytes")
    for cls, n, b in rows:
        print(f"{cls:20s} {n:6d} {b:10d}")
    return 0


def measure(args) -> int:
    init_db()
    c = db()
    cands = candidates(c)
    c.close()
    units = sorted(cands)
    if args.unit:
        units = [u for u in units if u == args.unit]
    print(f"measuring {len(units)} open unit(s)", file=sys.stderr)
    HOME.mkdir(parents=True, exist_ok=True)
    tmp_root = str(ROOT / "scratch" / "work" / "w_dissolve" / "qm" / "tmp")
    from concurrent.futures import as_completed
    done = 0
    t0 = time.time()
    with ProcessPoolExecutor(max_workers=args.jobs,
                             initializer=_boot, initargs=(tmp_root,)) as pool:
        futs = {pool.submit(_one, cands[u]): u for u in units}
        batch: list[dict] = []
        for fut in as_completed(futs):
            try:
                batch.append(fut.result())
            except Exception as exc:  # noqa: BLE001 - never lose the batch
                u = futs[fut]
                m, _, s = u.partition(":")
                batch.append({"module": m, "unit": s, "bytes": cands[u]["bytes"],
                              "blocker_old": cands[u]["blocker_old"], "cls": "lift-fails",
                              "detail": f"worker exception: {exc}", "body_kind": "?"})
            done += 1
            if len(batch) >= 40:
                store(batch)
                batch.clear()
            if done % 100 == 0 or done == len(units):
                print(f"  {done}/{len(units)}  {time.time() - t0:.0f}s", file=sys.stderr)
        store(batch)
    rows = rollup()
    c = db()
    c.execute("INSERT INTO queue_measured_tool VALUES (?,?,?,?,?,?)",
              (time.time(), "queue_measure", "measure", "ok",
               f"{len(units)} units", "python3 tools/queue_measure.py --measure"))
    c.commit()
    c.close()
    print("class                units     bytes")
    for cls, n, b in rows:
        print(f"{cls:20s} {n:6d} {b:10d}")
    return 0


def report() -> int:
    c = db()
    rows = list(c.execute("SELECT cls, units, bytes FROM queue_measured_rollup ORDER BY units DESC"))
    if not rows:
        print("no rollup - run --measure first")
        return 1
    total_n = sum(r[1] for r in rows)
    total_b = sum(r[2] for r in rows)
    print(f"open units {total_n}  bytes {total_b}")
    print("class                units     bytes")
    for cls, n, b in rows:
        print(f"{cls:20s} {n:6d} {b:10d}")
    # The old labels, measured the new way: how each one distributes.
    print("\nold blocker -> measured class")
    for old, cls, n, b in c.execute(
            "SELECT blocker_old, cls, COUNT(*), SUM(bytes) FROM queue_measured "
            "GROUP BY blocker_old, cls ORDER BY blocker_old, 3 DESC"):
        print(f"  {old:10s} -> {cls:18s} {n:5d} {b:9d}")
    c.close()
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--init-db", action="store_true")
    ap.add_argument("--measure", action="store_true")
    ap.add_argument("--lift-missing", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--unit", default=None)
    ap.add_argument("--jobs", type=int, default=max(2, (os.cpu_count() or 4) // 2))
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    if a.init_db:
        init_db()
        print("queue_measured ready")
        return 0
    if a.measure:
        return measure(a)
    if a.lift_missing:
        return lift_missing(a)
    if a.report:
        return report()
    if a.unit:
        c = db()
        cands = candidates(c)
        c.close()
        if a.unit not in cands:
            print(f"not an open unit: {a.unit}")
            return 1
        r = _one(cands[a.unit])
        print(json.dumps(r, indent=1) if a.json else r)
        return 0
    ap.print_help()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
