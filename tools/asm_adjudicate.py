#!/usr/bin/env python3
"""Adjudicate every inline-asm block in the project: GENUINE assembly or TRANSCRIPTION.

THE QUESTION
------------
An `asm` block inside a `.c`/`.cp`/`.cpp` translation unit is admissible if and only if it is
the ORIGINAL CODE THE DEVELOPERS WROTE. The bytes matching retail proves nothing on its own:
`w_s10y_asmblock.py` manufactures byte-exact transcriptions of compiler output, and 57 units
(36,312 B) were installed that way before the project noticed. So the decision is provenance,
not score, and it is made per BLOCK by `asm_provenance.block_verdicts`:

  GENUINE       at least one independent fact says the developers wrote assembly:
                  * the retail object has no CodeWarrior `.comment` (assembler-produced), or
                  * the object carries assembler-only relocations (ADDR16_HI / REL14), or
                  * the object carries the dead-write signature (standalone `addc` + dead GPR),
                  * the block executes an opcode no C compiler can emit (mfspr/mtspr/rfi/sc/
                    sync/dcbi/ps_*/psq_* ...), or
                  * the shipped vendor SDK source defines the routine as assembly, or
                  * it is an MSL runtime helper (`__ptmf_*`), or
                  * the body is the dead tail of a shipped vendor asm block.

  TRANSCRIPTION everything else. The retail object is compiler output and the block contains
                only instructions a C compiler emits, so the "asm" is ours, not NAMCO's.

WHAT IT DOES
------------
`--record` writes one row per block to `asm_verdict`. `--demote` acts on the transcriptions:
corrects the `candidate` rows that still call them installable, writes an `asm_demotion` row
so lanes can see the unit as C work, and un-parks a unit whose only park reason was "install
the proven-asm body later". An installed source that contains a transcription is a hard
failure (it is not a decompilation) and is reported, never silently rewritten.

    python3 tools/asm_adjudicate.py --record
    python3 tools/asm_adjudicate.py --record --demote
    python3 tools/asm_adjudicate.py --unit main:fn_801CC744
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
sys.path.insert(0, str(ROOT / "tools"))
import asm_provenance as A  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SRC = ROOT / "src" / "GF7E01"
PARKED = ROOT / "config" / "GF7E01" / "parked.json"

SCHEMA = """
create table if not exists asm_verdict(
  ts real, unit text not null, path text not null, sha1 text,
  function text not null, line int not null, verdict text not null,
  reasons text not null, evidence text not null,
  primary key (unit, path, function, line));
create table if not exists asm_demotion(
  ts real, unit text, path text, function text, line int, reason text, action text);
"""


def _db(write: bool = True) -> sqlite3.Connection:
    """Connection; schema only when this run will write.

    A read-only census must not need a write lock: the database is shared with every live lane
    and factory job, and `executescript(CREATE TABLE IF NOT EXISTS)` still asks for a writer
    lock. A census that dies on `database is locked` because it tried to create a table it
    does not use is a self-inflicted refusal.
    """
    if not write:
        con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True, timeout=60)
        con.execute("PRAGMA busy_timeout=60000")
        return con
    con = sqlite3.connect(DB, timeout=60)
    con.execute("PRAGMA busy_timeout=60000")
    con.executescript(SCHEMA)
    return con


def _sha1(path: Path) -> str:
    try:
        return hashlib.sha1(path.read_bytes()).hexdigest()
    except OSError:
        return ""


def _rel(path: Path) -> str:
    try:
        return str(path.resolve().relative_to(ROOT))
    except ValueError:
        return str(path)


def unit_of_installed(path: Path) -> str:
    rel = path.relative_to(SRC).parts
    module = ""
    if len(rel) > 1 and (ROOT / "config" / "GF7E01" / rel[0] / "splits.txt").is_file():
        module = rel[0]
    return f"{module}:{path.stem}" if module else path.stem


def _scratch_asm_sources() -> list[Path]:
    """Only the scratch bodies that CONTAIN an asm block.

    scratch/work and scratch/cand hold ~1.6 million files (10 GB) because every wave keeps
    every variant. Walking them to read each file costs hours; ripgrep finds the ~1,200 with a
    block in seconds. `--scratch` is a census of asm, so only those can contribute a row.
    """
    import subprocess  # noqa: PLC0415
    roots = [ROOT / "scratch" / "work", ROOT / "scratch" / "cand"]
    roots = [r for r in roots if r.is_dir()]
    if not roots:
        return []
    # rg uses Rust's regex engine, which has no look-behind; the alternation is enough
    # (`__asm` does not need a boundary before it, and `asm` must not match inside a word).
    pat = r"(?:__asm|\basm)\b"
    try:
        proc = subprocess.run(
            ["rg", "-l", "--no-messages", "--glob", "*.c", "--glob", "*.cp",
             "--glob", "*.cpp", "-e", pat, *[str(r) for r in roots]],
            capture_output=True, text=True, timeout=600)
        return [Path(x) for x in proc.stdout.splitlines() if x]
    except (OSError, subprocess.SubprocessError):
        out = []
        for r in roots:
            for ext in ("*.c", "*.cp", "*.cpp"):
                for p in r.rglob(ext):
                    try:
                        if re.search(pat, p.read_text(errors="replace")):
                            out.append(p)
                    except OSError:
                        continue
        return out


def sources(con: sqlite3.Connection, extra: list[str] | None = None,
            scratch: bool = False) -> dict[str, Path]:
    """path -> unit for every source this project could install from.

    Installed sources come first (a transcription there is a hard failure); then every source
    the databases point at, every explicit `--path`, and (with `--scratch`) every body in
    scratch/work and scratch/cand, including ones no row references any more. One path can be
    named by several units (a shared candidate), so the unit recorded is the one whose row owns
    it; the block verdict itself does not depend on it except for object/alias lookups.
    """
    out: dict[str, Path] = {}
    for p in sorted(list(SRC.rglob("*.c")) + list(SRC.rglob("*.cp"))
                    + list(SRC.rglob("*.cpp"))):
        out[str(p.resolve())] = p
    for raw in extra or []:
        p = Path(raw) if Path(raw).is_absolute() else (ROOT / raw)
        if p.is_file():
            out[str(p.resolve())] = p
    if scratch:
        for p in _scratch_asm_sources():
            out.setdefault(str(p.resolve()), p)
    # The BEST candidate per unit, not all 70,000 variants: a variant is only a work surface if
    # the factory could select it, and reading every historical spelling of every unit turned a
    # census into a 15-minute filesystem walk. `--scratch` covers the rest when it is wanted.
    queries = [
        "select unit, path from best_candidate where path<>''",
        "select unit, path from body_corpus where path<>''",
        "select unit, src from installable_handoff where src<>''",
        "select unit, src from w_asm_unit where src<>''",
    ]
    for q in queries:
        try:
            rows = list(con.execute(q))
        except sqlite3.OperationalError:
            continue
        for unit, path in rows:
            p = (ROOT / path) if not Path(path).is_absolute() else Path(path)
            if p.is_file():
                out.setdefault(str(p.resolve()), p)
    return out


def unit_for_path(con: sqlite3.Connection, path: Path, installed: bool) -> str:
    if installed:
        return unit_of_installed(path)
    rel = _rel(path)
    for q in ("select unit from candidate where path=? limit 1",
              "select unit from body_corpus where path=? limit 1",
              "select unit from installable_handoff where src=? limit 1",
              "select unit from w_asm_unit where src=? limit 1"):
        try:
            r = con.execute(q, (rel,)).fetchone()
        except sqlite3.OperationalError:
            r = None
        if r:
            return r[0]
    # A scratch path usually carries the unit in its file name; fall back to the stem so an
    # unregistered body is still adjudicated rather than skipped. The MODULE matters: a bare
    # stem would look up main's object and judge the wrong unit.
    for part in reversed(path.parts):
        if (ROOT / "config" / "GF7E01" / part / "splits.txt").is_file():
            return f"{part}:{path.stem}"
    return f"main:{path.stem}"


def has_asm_text(path: Path) -> str | None:
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return None
    return text if re.search(r"(?<![A-Za-z0-9_])(?:__asm|asm)\b", text) else None


def adjudicate(con, only_unit: str | None, extra: list[str] | None = None,
               scratch: bool = False) -> list[dict]:
    rows = []
    for raw, path in sorted(sources(con, extra, scratch).items()):
        installed = str(path).startswith(str(SRC))
        unit = unit_for_path(con, path, installed)
        if only_unit and unit != only_unit and unit.split(":")[-1] != only_unit.split(":")[-1]:
            continue
        text = has_asm_text(path)
        if text is None:
            continue
        gate = A.gate_text(unit, text)
        if not gate["has_asm"]:
            continue
        digest = _sha1(path)
        for b in gate["blocks"]:
            verdict = "genuine" if b["proven"] else "transcription"
            rows.append({
                "unit": unit, "path": _rel(path), "sha1": digest,
                "function": b["name"], "line": b["line"], "verdict": verdict,
                "reasons": "; ".join(b["reasons"]) or (
                    "compiler-stamped object with only compiled instructions; not a shipped "
                    "SDK/MSL asm routine; no assembler-only opcode, relocation or dead-write "
                    "signature"),
                "evidence": json.dumps({"object": b["object_reasons"],
                                        "block": b["block_reasons"]}, sort_keys=True),
                "installed": installed,
            })
    return rows


def record(con, rows: list[dict]) -> None:
    now = time.time()
    for r in rows:
        con.execute(
            """insert into asm_verdict(ts, unit, path, sha1, function, line, verdict,
                                      reasons, evidence)
               values (?,?,?,?,?,?,?,?,?)
               on conflict(unit, path, function, line) do update set
                 ts=excluded.ts, sha1=excluded.sha1, verdict=excluded.verdict,
                 reasons=excluded.reasons, evidence=excluded.evidence""",
            (now, r["unit"], r["path"], r["sha1"], r["function"], r["line"],
             r["verdict"], r["reasons"], r["evidence"]))
    con.commit()


def park_is_structural(why: str) -> bool:
    """A park for a structural build break survives; every other park yields to C work."""
    low = why.lower()
    return any(k in low for k in ("build-breaking", "breaks the build", "cannot rebuild",
                                  "deny", "tujoin", "tu join"))


def demote(con, rows: list[dict]) -> dict:
    """Turn transcriptions into C work, without touching a single source file.

    * candidate rows that point at a transcribing body are no longer installable (`asm_block`
      keeps its meaning "unproven transcription"); this is the same rule the sweeps now apply.
    * a unit parked because its asm body would be installed later is un-parked: the body is
      not a solution, so keeping it out of the producers only loses time.
    * `asm_demotion` records the decision for lanes and for the next census.
    """
    now = time.time()
    out = {"candidate_rows": 0, "unparked": [], "installed": []}
    by_path: dict[str, dict] = {}
    for r in rows:
        if r["verdict"] != "transcription":
            continue
        by_path.setdefault(r["path"], r)
        con.execute("""insert into asm_demotion(ts, unit, path, function, line, reason, action)
                       values (?,?,?,?,?,?,?)""",
                    (now, r["unit"], r["path"], r["function"], r["line"], r["reasons"],
                     "transcription: author the C body; the asm block is not the original code"))
        if r["installed"]:
            out["installed"].append(r)
    for path in by_path:
        n = con.execute("update candidate set asm_block=1, installable=0, "
                        "blocker=case when blocker='' or blocker='asm-block' "
                        "then 'asm-transcription' else blocker end "
                        "where path=?", (path,)).rowcount
        out["candidate_rows"] += max(n, 0)
    # Un-park units whose only reason was the deferred asm install.
    try:
        parked = json.loads(PARKED.read_text()) if PARKED.is_file() else {}
    except (OSError, ValueError):
        parked = {}
    changed = False
    for r in rows:
        if r["verdict"] != "transcription":
            continue
        for key in (r["unit"], r["unit"].split(":")[-1]):
            if key in parked and not park_is_structural(str(parked[key])):
                # The asm body is not a solution, so keeping the unit out of every producer
                # only guarantees it stays open. Un-park it as ordinary C work.
                print(f"  unpark {key}: asm body is a transcription - the unit is C work")
                out["unparked"].append(key)
                del parked[key]
                changed = True
    if changed:
        PARKED.write_text(json.dumps(parked, indent=1, sort_keys=True) + "\n")
    con.commit()
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--record", action="store_true", help="write asm_verdict rows")
    ap.add_argument("--demote", action="store_true", help="act on transcriptions")
    ap.add_argument("--unit", help="only this unit (or bare name)")
    ap.add_argument("--path", action="append", default=[],
                    help="adjudicate this source too (repeatable)")
    ap.add_argument("--scratch", action="store_true",
                    help="also every .c/.cp/.cpp under scratch/work and scratch/cand")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)
    con = _db(write=bool(args.record or args.demote))
    try:
        rows = adjudicate(con, args.unit, args.path, args.scratch)
        if args.record:
            record(con, rows)
        if args.demote:
            act = demote(con, rows)
        else:
            act = {}
    finally:
        con.close()
    genuine = [r for r in rows if r["verdict"] == "genuine"]
    trans = [r for r in rows if r["verdict"] == "transcription"]
    # A transcription on disk is a hard failure, and the exit status is its voice. This
    # was computed only inside the human-readable branch, so `--json` (and an empty
    # result) crashed with UnboundLocalError instead of reporting GENUINE/TRANSCRIPTION.
    installed_trans = [r for r in trans if r.get("installed")]
    units = {r["unit"] for r in rows}
    # A requested unit that resolves to zero blocks is a trap: an unattended provenance
    # audit reads "no TRANSCRIPTION rows" as clean. Say it out loud and carry it in the
    # JSON so a caller cannot mistake "not found" for "GENUINE".
    warning = ""
    if args.unit and not rows and not args.path and not args.scratch:
        warning = (f"no asm block found for {args.unit}; pass --path <source> if the "
                   f"body is not installed under that exact stem")
        print(f"asm_adjudicate: {warning}", file=sys.stderr)
    if args.json:
        print(json.dumps({"rows": rows, "action": act,
                          **({"warning": warning} if warning else {})},
                         indent=1, default=str))
    else:
        print(f"asm adjudication: {len(rows)} block(s) in {len(units)} unit(s) "
              f"from {len({r['path'] for r in rows})} source(s)")
        print(f"  GENUINE       {len(genuine)} block(s) {len({r['unit'] for r in genuine})} unit(s)")
        print(f"  TRANSCRIPTION {len(trans)} block(s) {len({r['unit'] for r in trans})} unit(s)")
        for r in trans[:40]:
            print(f"    TRANSCRIPTION {r['unit']} {r['function']} {r['path']}:{r['line']}")
        if len(trans) > 40:
            print(f"    ... {len(trans) - 40} more (query asm_verdict)")
        if act:
            print(f"  demoted: candidate rows updated {act.get('candidate_rows', 0)}, "
                  f"unparked {len(act.get('unparked', []))}")
            if act.get("installed"):
                print(f"  INSTALLED TRANSCRIPTIONS (not a decompilation): "
                      f"{len(act['installed'])} block(s)")
                for r in act["installed"][:10]:
                    print(f"    {r['unit']} {r['function']} {r['path']}:{r['line']}")
        # A transcription on disk is a hard, loud failure: the tree is claiming work it does
        # not have. (Every installed block is genuine today; this keeps it that way.)
        installed_trans = [r for r in trans if r["installed"]]
    return 1 if installed_trans else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
