#!/usr/bin/env python3
"""Mine the CORPUS'S OWN .text mismatches into an idiom table the factory can repair from.

WHY THIS EXISTS
---------------
Every stage in the factory searches for a body and then scores it. That works while the
answer is "somewhere in the space of compiles"; it stopped working because the remaining
1,042 open units already own 295,867 measured bodies between them and not one reaches
byte-exact. What is left is .text that differs, and the project has no mechanism that reads
the difference and says what to change - so the diff was only ever consumed by a human lane.

The difference is not random. Run over the corpus it is a small table: the same handful of
instruction-level idioms account for most differing blocks (`stmw rN,0x20(r1)` against
`stmw rM,0x24(r1)` - a callee-saved register home one slot lower; `mr rD,rA` against
`addi rD,rA,0`; `add rD,rA,rB; stw` against `addi rD,rA,imm; stwx`). 140 units carry the
stmw shift alone. An idiom that 140 units carry is worth ONE repair, not 140 searches.

This tool produces that table. For every open unit it compiles the best body the ledger
already holds, aligns candidate and retail .text as INSTRUCTION SEQUENCES (SequenceMatcher,
not positional - positional pairing turns one inserted word into 90 "differences"), cuts the
result into blocks, and normalises each side so register numbers become `%`. Identical
normalised blocks from different units then collapse to one row in `diff_idiom`.

    python3 tools/idiom_mine.py --limit 200            # sample first, see the table
    python3 tools/idiom_mine.py --workers 12           # whole open corpus
    python3 tools/idiom_mine.py --report               # print the aggregated table

The output is DATA, not a verdict: `tools/idiom_repair.py` consumes it. Nothing here installs
and nothing here edits a source.
"""
from __future__ import annotations

import argparse
import difflib
import hashlib
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import db  # noqa: E402
import insn_diff  # noqa: E402
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
CREATE TABLE IF NOT EXISTS diff_idiom (
    unit        TEXT NOT NULL,
    block_idx   INTEGER NOT NULL,
    tag         TEXT NOT NULL,       -- replace | delete | insert | reshape
    cand_len    INTEGER NOT NULL,
    ret_len     INTEGER NOT NULL,
    cand_text   TEXT NOT NULL,       -- normalised, newline-joined
    ret_text    TEXT NOT NULL,
    klass       TEXT NOT NULL,       -- regperm | alias | displacement | opcode | reshape | one-sided
    seq         REAL,
    body_sha    TEXT,
    compiler    TEXT,
    ts          REAL NOT NULL,
    PRIMARY KEY (unit, block_idx)
);
CREATE INDEX IF NOT EXISTS diff_idiom_sig ON diff_idiom (tag, cand_text, ret_text);
CREATE INDEX IF NOT EXISTS diff_idiom_unit ON diff_idiom (unit);
"""

# Instruction families where the two spellings are the SAME operation with the same operands.
# A block that only differs inside one family is a spelling the compiler chose, and the other
# spelling is reachable from C (`x = y` emits `mr`, `x = y + 0` emits `addi rD,rA,0`).
_ALIAS = {
    frozenset(("mr", "addi")): "mr/addi0",
    frozenset(("mr", "or")): "mr/or",
    frozenset(("nop", "ori")): "nop/ori",
    frozenset(("add", "addi")): "add/addi",
    frozenset(("lwz", "lwzx")): "lwz/lwzx",
    frozenset(("stw", "stwx")): "stw/stwx",
    frozenset(("lbz", "lbzx")): "lbz/lbzx",
    frozenset(("stb", "stbx")): "stb/stbx",
}

_REGNUM = re.compile(r"\b([rf]|cr|fp)(\d+)\b", re.I)
_HEX = re.compile(r"^[+-]?(0x[0-9a-f]+|-?\d+)$", re.I)
_MEM = re.compile(r"^([+-]?0x[0-9a-f]+|-?\d+)?\(([rf])(\d+)\)$", re.I)
_BRANCH = frozenset(("b", "bl", "ba", "bla", "bdnz", "bdnz-", "bdz", "bc", "bcl",
                     "beq", "bne", "blt", "bge", "bgt", "ble", "beq-", "bne-", "blt-",
                     "bge-", "bgt-", "ble-", "bso", "bns"))

# Instruction families where the two spellings are the SAME operation with the same operands.
# A block that only differs inside one family is a spelling the compiler chose, and the other
# spelling is reachable from C (`x = y` emits `mr`, `x = y + 0` emits `addi rD,rA,0`).
_ALIAS = {
    frozenset(("mr", "addi")): "mr/addi0",
    frozenset(("mr", "or")): "mr/or",
    frozenset(("nop", "ori")): "nop/ori",
    frozenset(("add", "addi")): "add/addi",
    frozenset(("lwz", "lwzx")): "lwz/lwzx",
    frozenset(("stw", "stwx")): "stw/stwx",
    frozenset(("lbz", "lbzx")): "lbz/lbzx",
    frozenset(("stb", "stbx")): "stb/stbx",
}


def _norm(text: str) -> str:
    """Register numbers become `%` so equal SHAPES aggregate across units.

    Immediates and relocation markers are KEPT: `addi r3,r4,0` and `addi r3,r4,@reloc` are a
    different fact (a folded address versus a relocated one), and collapsing them hid the
    distinction this table exists to show.
    """
    return _REGNUM.sub(lambda m: m.group(1) + "%", text)


def _mnem(text: str) -> str:
    return (text.split(" ", 1)[0] if text else "").strip()


def _tokens(insn: str) -> tuple[str, list[tuple[str, str]]]:
    """(mnemonic, [(kind, value)]) with kind in R (register), I (immediate), REL, M (memory),
    T (branch target). Comparing kinds separates 'the allocator picked a different register'
    from 'the source folded a constant differently' - two completely different repairs."""
    parts = insn.replace(",", " ").split()
    if not parts:
        return "", []
    mn = parts[0]
    out: list[tuple[str, str]] = []
    for tok in parts[1:]:
        if tok.startswith("@reloc"):
            out.append(("REL", tok))
            continue
        if _REGNUM.fullmatch(tok):
            out.append(("R", _REGNUM.sub(lambda m: m.group(1), tok)))
            continue
        m = _MEM.match(tok)
        if m:
            out.append(("M", f"{m.group(1) or '0'}({m.group(2)})"))
            continue
        if mn in _BRANCH and (_HEX.match(tok) or tok == "%"):
            out.append(("T", tok))
            continue
        if _HEX.match(tok):
            out.append(("I", tok))
            continue
        out.append(("X", tok))
    return mn, out


def _classify(cand: list[str], ret: list[str]) -> str:
    if not cand or not ret:
        return "one-sided"
    if len(cand) != len(ret):
        return "reshape"
    mc = [_mnem(x) for x in cand]
    mr = [_mnem(x) for x in ret]
    if mc != mr:
        pair = frozenset((mc[0], mr[0])) if len(cand) == 1 else None
        if pair in _ALIAS:
            return "alias"
        if all(frozenset((a, b)) in _ALIAS or a == b for a, b in zip(mc, mr)):
            return "alias"
        return "opcode"
    # Same mnemonics everywhere: which FIELD differs decides the repair.
    kinds: set[str] = set()
    for a, b in zip(cand, ret):
        _, ta = _tokens(a)
        _, tb = _tokens(b)
        if len(ta) != len(tb):
            return "opcode"
        for (ka, va), (kb, vb) in zip(ta, tb):
            if ka != kb:
                # `addi r3,r4,0` against `addi r3,r4,@reloc` is not an opcode change: one side
                # carries a RELOCATION where the other folded a literal.  That is the single
                # most common structural difference in the corpus and it has its own repair
                # (the pool/address-form family), so it gets its own class.
                if {ka, kb} <= {"I", "REL", "M"}:
                    kinds.add("reloc")
                    continue
                return "opcode"
            if va == vb:
                continue
            kinds.add(ka)
    if not kinds:
        return "identical"          # same text, bytes differ: an encoding difference, report it
    if kinds == {"R"}:
        return "regperm"
    if kinds <= {"T"}:
        return "branch"
    if kinds == {"reloc"}:
        return "reloc"
    if kinds <= {"I", "REL", "M"}:
        return "displacement"
    if "R" in kinds:
        return "regperm"
    return "opcode"


def _blocks(ca: list[str], re_: list[str]) -> list[tuple[str, list[str], list[str]]]:
    sm = difflib.SequenceMatcher(None, ca, re_, autojunk=False)
    out = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        out.append((tag, ca[i1:i2], re_[j1:j2]))
    return out


def _flags(raw) -> list[str]:
    """body_measure.flags is JSON in newer rows and a bare flag string in older ones."""
    if isinstance(raw, (list, tuple)):
        return [str(t) for t in raw]
    text = str(raw or "").strip()
    if text.startswith("["):
        try:
            return [str(t) for t in json.loads(text)]
        except ValueError:
            pass
    return text.split()


def best_body(con: sqlite3.Connection, unit: str) -> dict | None:
    row = con.execute(
        "SELECT sha1, compiler, flags, post, seq_exact, folded_exact FROM body_measure "
        "WHERE unit=? AND sha1 IS NOT NULL "
        "ORDER BY coalesce(size_equal,0) DESC, coalesce(multiset_equal,-1) DESC, "
        "         coalesce(seq_exact,-1) DESC, coalesce(folded_exact,-1) DESC LIMIT 1",
        (unit,)).fetchone()
    if not row:
        return None
    sha, compiler, flags, post, seq, folded = row
    # `recover_lost.find_source` already resolves a body sha1 across the content-addressed
    # corpus, every scratch tree and cand_store. Re-implementing the search here missed three
    # of the six units in the first smoke test.
    import recover_lost  # noqa: PLC0415
    path = recover_lost.find_source(unit, sha)
    if path is None:
        return None
    return {"src": path, "compiler": compiler, "flags": _flags(flags),
            "post": post or "", "seq": seq, "sha": sha}


def mine_one(unit: str, dry: bool) -> list[dict]:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    con = db.connect()
    con.row_factory = sqlite3.Row
    try:
        b = best_body(con, unit)
    finally:
        con.close()
    if not b:
        return []
    out = prepare_candidate(unit, str(b["src"]), b["compiler"], b["flags"], b["post"])
    if not out.get("built"):
        raise RuntimeError(f"build failed: {(out.get('error') or '')[-160:]}")
    module, _, stem = unit.partition(":")
    retail = M.unit_paths(module, stem)["retail"]
    cand_obj = Path(out["obj"])
    ca = insn_diff.instructions(cand_obj)
    re_ = insn_diff.instructions(retail)
    rows = []
    for idx, (tag, c, r) in enumerate(_blocks(ca, re_)):
        klass = "one-sided" if tag != "replace" else _classify(c, r)
        rows.append({
            "unit": unit, "block_idx": idx, "tag": tag,
            "cand_len": len(c), "ret_len": len(r),
            "cand_text": "\n".join(_norm(x) for x in c),
            "ret_text": "\n".join(_norm(x) for x in r),
            "klass": klass, "seq": b["seq"], "body_sha": b["sha"],
            "compiler": b["compiler"], "ts": time.time(),
        })
    return rows


def _worker(args: tuple[str, str]) -> tuple[str, int, str]:
    unit, mode = args
    try:
        rows = mine_one(unit, False)
    except Exception as exc:  # noqa: BLE001 - one unit must never stop the corpus
        return unit, -1, f"{type(exc).__name__}: {exc}"
    if not rows:
        return unit, 0, "no body / does not compile"
    con = sqlite3.connect(str(DB), timeout=120)
    con.execute("PRAGMA synchronous=NORMAL")
    try:
        con.executemany(
            "INSERT OR REPLACE INTO diff_idiom (unit, block_idx, tag, cand_len, ret_len, "
            "cand_text, ret_text, klass, seq, body_sha, compiler, ts) "
            "VALUES (:unit,:block_idx,:tag,:cand_len,:ret_len,:cand_text,:ret_text,:klass,"
            ":seq,:body_sha,:compiler,:ts)", rows)
        con.commit()
    finally:
        con.close()
    return unit, len(rows), ""


def open_units(limit: int) -> list[str]:
    con = sqlite3.connect(str(DB), timeout=120)
    try:
        rows = [f"{m}:{n}" for m, n in con.execute(
            "SELECT module, name FROM unit WHERE status='asm' ORDER BY module, name")]
    finally:
        con.close()
    return rows[:limit] if limit else rows


def report(top: int) -> int:
    con = sqlite3.connect(str(DB), timeout=120)
    con.row_factory = sqlite3.Row
    try:
        n_units = con.execute("SELECT count(DISTINCT unit) FROM diff_idiom").fetchone()[0]
        n_blocks = con.execute("SELECT count(*) FROM diff_idiom").fetchone()[0]
        print(f"units mined {n_units}   differing blocks {n_blocks}")
        print("\n--- by class")
        for r in con.execute("SELECT klass, count(*) n, count(DISTINCT unit) u "
                             "FROM diff_idiom GROUP BY klass ORDER BY n DESC"):
            print(f"{r['n']:7d}  {r['u']:5d} units  {r['klass']}")
        print("\n--- top REPAIRABLE idioms (alias / regperm / displacement), by units affected")
        for r in con.execute(
                "SELECT tag, klass, cand_text, ret_text, count(*) n, count(DISTINCT unit) u "
                "FROM diff_idiom WHERE klass IN ('alias','regperm','displacement','reloc','identical') "
                "GROUP BY tag, klass, cand_text, ret_text ORDER BY u DESC, n DESC LIMIT ?",
                (top,)):
            print(f"\n[{r['u']:4d} units / {r['n']:4d} blocks]  {r['klass']}  ({r['tag']})")
            for line in (r["cand_text"] or "").splitlines()[:3]:
                print(f"    cand  {line}")
            for line in (r["ret_text"] or "").splitlines()[:3]:
                print(f"    retl  {line}")
        print("\n--- top OPCODE idioms (need a source change, not a spelling)")
        for r in con.execute(
                "SELECT cand_text, ret_text, count(*) n, count(DISTINCT unit) u "
                "FROM diff_idiom WHERE klass='opcode' AND cand_len=ret_len AND cand_len<=2 "
                "GROUP BY cand_text, ret_text ORDER BY u DESC, n DESC LIMIT ?", (top,)):
            print(f"\n[{r['u']:4d} units / {r['n']:4d} blocks]")
            for line in (r["cand_text"] or "").splitlines():
                print(f"    cand  {line}")
            for line in (r["ret_text"] or "").splitlines():
                print(f"    retl  {line}")
    finally:
        con.close()
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--workers", type=int, default=1)
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--top", type=int, default=25)
    a = ap.parse_args(argv)

    con = sqlite3.connect(str(DB), timeout=120)
    con.executescript(SCHEMA)
    con.commit()
    con.close()

    if a.report:
        return report(a.top)

    units = [u.strip() for u in a.units.split(",") if u.strip()] or open_units(a.limit)
    if not units:
        print("no units", file=sys.stderr)
        return 2
    t0 = time.time()
    done = failed = 0
    if a.workers > 1:
        from multiprocessing import Pool  # noqa: PLC0415
        with Pool(a.workers) as pool:
            for i, (unit, n, why) in enumerate(
                    pool.imap_unordered(_worker, [(u, "mine") for u in units]), 1):
                if n > 0:
                    done += 1
                else:
                    failed += 1
                    if failed <= 25:
                        print(f"  skip {unit}: {why}", file=sys.stderr)
                if i % 50 == 0:
                    print(f"[{i}/{len(units)}] {done} mined, {failed} skipped, "
                          f"{time.time() - t0:.0f}s", file=sys.stderr)
    else:
        for i, unit in enumerate(units, 1):
            _u, n, why = _worker((unit, "mine"))
            if n > 0:
                done += 1
            else:
                failed += 1
                print(f"  skip {unit}: {why}", file=sys.stderr)
            if i % 25 == 0:
                print(f"[{i}/{len(units)}] {done} mined, {failed} skipped, "
                      f"{time.time() - t0:.0f}s", file=sys.stderr)
    print(json.dumps({"units": len(units), "mined": done, "skipped": failed,
                      "seconds": round(time.time() - t0)}, indent=1))
    return 0 if done else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
