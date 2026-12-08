#!/usr/bin/env python3
"""Turn 100 % factory bodies into either an install or a named handoff - never a stale row.

WHY THIS EXISTS
---------------
The factory keeps every body it measured, and `folded_exact >= 99.99` is its "this looks
installable" signal. Nothing consumed that signal systematically: the same rows reappeared in
every `factory_heartbeat` (pending_installable / installable_not_landed) long after their unit was
already installed, and a body that could NOT be installed sat there looking like work in hand
instead of a defect report. Measured 2026-11-11: 245 rows at 100 %, of which only 28 joined a unit
that was not matched - the rest were already-installed units being re-offered every pass.

WHAT IT DOES, per 100 % unit (the newest row wins):
  * MATCHED          -> prune: mark the row stale so no installable list offers it again (the
                        evidence stays for the record; nothing is deleted).
  * open + source    -> emit a manifest row (compiler/flags/post read from the row itself, flags
                        as a LIST, post as the named chain "all") for `land_manifest --confirm`.
  * open + no source -> record a handoff: the row's file is gone, so the unit needs a subagent.

    `needs-tu` is NOT a reason to hand off: it is a census label (179 of 425 such units sit in
    a one-member cluster) and no install path reads it, so a verifying body goes to the
    manifest and the link screen decides.

The manifest is written to scratch/work/installable_sweep/manifest.json and the handoffs to the
`installable_handoff` table, which is what a lane is given. Nothing is installed here: install is
`tools/land_manifest.py --confirm`, run by the orchestrator.

    python3 tools/installable_sweep.py [--manifest PATH] [--prune-only] [--limit N]
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "scratch" / "work" / "installable_sweep"


def _con() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=60)
    con.row_factory = sqlite3.Row
    return con


def _ensure(con: sqlite3.Connection) -> None:
    con.execute(
        "CREATE TABLE IF NOT EXISTS installable_handoff("
        " unit TEXT PRIMARY KEY, ts REAL, reason TEXT, detail TEXT, src TEXT,"
        " compiler TEXT, flags TEXT, folded REAL)")
    con.commit()


def best_rows(con: sqlite3.Connection) -> list[sqlite3.Row]:
    """The newest 100 % body for every unit, with the unit's status."""
    return list(con.execute(
        "SELECT c.unit, c.path AS src, c.compiler, c.flags, c.post, c.folded_exact,"
        "       c.seq_exact, c.wave, c.ts, u.status, u.module, u.name, u.text_size,"
        "       c.gate_clean"
        "  FROM candidate c"
        "  JOIN (SELECT unit, MAX(ts) AS ts FROM candidate"
        "         WHERE COALESCE(folded_exact,0) >= 99.99 GROUP BY unit) newest"
        "    ON newest.unit = c.unit AND newest.ts = c.ts"
        # A manifest may key a main unit as "main:fn_X" while `unit` stores it bare (and the
        # other way round); joining on only one spelling silently turned an installed unit into
        # an "open" row and re-offered it for install.
        "  LEFT JOIN unit u ON (u.module || ':' || u.name = c.unit OR c.unit = u.name)"
        " WHERE COALESCE(c.folded_exact,0) >= 99.99"
        " ORDER BY c.unit"))


_FOLDED_RE = re.compile(r"folded(?:_exact)?\s*[:=]?\s*([0-9]+(?:\.[0-9]+)?)")


def manifest_claim_folded(row: dict) -> float | None:
    """The folded score a lane-manifest row actually CLAIMS, or None if it claims nothing.

    `--manifests` used to take any row in any `w_lane*/manifest*.json` as a byte-exact claim
    and stamp it `folded = r.get("folded_exact") or 100.0`. The `or 100.0` fabricated the score:
    a row with no `folded_exact` (the common shape - lanes report `measured: {folded_exact: N}`
    or `measured: "499/463 words, ... folded_exact 45.49"`) became a 100 % claim without ever
    being measured, and a row that said `ok: false` / `exact: false` in so many words was
    ingested all the same. That is where all 28 `not-reproducible` handoff rows came from on
    2026-11-11: none of their units had ever reached 100 % (lane265/267/169 rows at 39-93 %,
    `ok: false`), so no lane could reproduce them and every wave that read the table re-derived
    the same dead end (lane289).

    A claim is only a claim when the row does not deny it (`ok`/`exact` are not False) AND it
    carries a folded number somewhere, from any of the three shapes lanes write. Missing
    evidence is None, never 100.
    """
    if row.get("ok") is False or row.get("exact") is False:
        return None
    value = row.get("folded_exact")
    if value is None:
        measured = row.get("measured")
        if isinstance(measured, dict):
            value = measured.get("folded_exact", measured.get("folded"))
        elif isinstance(measured, (int, float)):
            value = measured
        elif isinstance(measured, str):
            m = _FOLDED_RE.search(measured)
            if m:
                value = m.group(1)
    if value is None:
        # `pct` is the same measurement under an older spelling in some waves.
        value = row.get("pct")
    try:
        return float(value)
    except (TypeError, ValueError):
        return None


def prune(con: sqlite3.Connection, units: list[str]) -> int:
    """Mark every 100 % row of an already-installed unit stale."""
    if not units:
        return 0
    q = ("UPDATE candidate SET stale=1 WHERE COALESCE(folded_exact,0)>=99.99"
         " AND unit IN (%s) AND stale=0" % ",".join("?" * len(units)))
    return con.execute(q, units).rowcount


def classify(row: dict, breakers: set[str], src_exists: bool) -> str:
    """What should happen to a 100 % body: install, prune, or a handoff with a named reason.

    Kept as one function so the decision can be tested without a database: "already installed"
    must never be offered again, and a body that cannot install must come back with a reason a
    lane can act on rather than sitting in the installable list forever.
    """
    if row.get("status") == "matched":
        return "prune"
    bare = str(row.get("unit") or "").rpartition(":")[2]
    if row.get("unit") in breakers or bare in breakers:
        return "handoff:known-build-breaking"
    if not src_exists:
        return "handoff:source-gone"
    # A row the asm gate has already judged UNPROVEN is a transcription, not an install. Offering
    # it wasted a whole queue this session: 58 rows built on asm_block=0 lost 23-24 at submit,
    # and laneB's 47-unit gap shrank to 12 once gate_clean was applied. `gate_clean` is NULL when
    # the body could not be judged (missing/malformed retail object) - that is UNKNOWN, not clean,
    # so it still goes through to the caller rather than being silently blessed.
    if row.get("gate_clean") == 0:
        return "handoff:unproven-asm"
    # NOT a reason to refuse: `needs-tu` is a census label, and 179 of the 425 needs-tu units
    # sit in a ONE-member cluster - there is nothing to join, so the label cannot be the
    # install decision.  No install path reads the status either: install_units, integrate and
    # unit_sections never mention it.  Refusing here meant a byte-exact body was written to the
    # handoff table as "needs a TU split" and never measured, while the drain - which is the
    # authority, and stages a real link - was never asked.  A body that survives verification
    # goes to the manifest; the link screen then refuses it if the placement is genuinely
    # impossible, with the failure named.
    return "install"


def prune_handoffs(con: sqlite3.Connection) -> int:
    """Drop the handoff rows nobody can act on: no unit, or a second key for the same unit.

    A handoff is a promise to a lane, so a row that names a symbol with no unit row is a broken
    promise, not work. Nine of them sat in the table: six functions had been merged into joined
    TUs (matched, and no longer present in `unit` under their own names), one carried a `.cpp`
    suffix that leaked into the unit name, and two were keyed without their module while the
    qualified row for the same unit sat next to them. Every lane that read the table had to
    re-derive that they were unfixable - and the audit's own "handoffs: N" count reported them
    as blocked installs. The delete is by resolution, not by list, so it stays right as TUs merge.
    """
    orphans = con.execute(
        "DELETE FROM installable_handoff"
        " WHERE NOT EXISTS (SELECT 1 FROM unit u"
        "                    WHERE u.module || ':' || u.name = installable_handoff.unit"
        "                       OR u.name = installable_handoff.unit)").rowcount
    # The same unit under two spellings is one promise: keep the qualified key, which is the one
    # a manifest remembers.
    dupes = con.execute(
        "DELETE FROM installable_handoff"
        " WHERE instr(unit, ':') = 0 AND EXISTS ("
        "   SELECT 1 FROM installable_handoff q"
        "    WHERE instr(q.unit, ':') > 0"
        "      AND substr(q.unit, instr(q.unit, ':') + 1) = installable_handoff.unit)"
    ).rowcount
    return orphans + dupes


def prune_stale_handoffs(con: sqlite3.Connection, started: float) -> int:
    """Drop handoff rows this sweep did not re-emit: the table is a snapshot, not a ledger.

    A handoff is a promise about a measurement, and a sweep of the whole corpus re-derives
    every 100 % row it can see. A row left over from an earlier run that was not re-emitted
    is therefore a promise about a measurement that no longer holds - the 12 `needs-tu` rows
    that outlived their bodies, and the 4-byte unit's row that outlived its install. Pruning
    at the end of the run (rather than only for matched units) is what keeps the table equal
    to what is actually blocked.
    """
    return con.execute("DELETE FROM installable_handoff WHERE ts < ?", (started,)).rowcount


def handoff(con: sqlite3.Connection, row: dict) -> None:
    con.execute(
        "INSERT OR REPLACE INTO installable_handoff"
        "(unit, ts, reason, detail, src, compiler, flags, folded)"
        " VALUES(?,?,?,?,?,?,?,?)",
        (row["unit"], time.time(), row["reason"], row["detail"], row.get("src"),
         row.get("compiler"), json.dumps(row.get("flags") or []), row.get("folded")))


def known_breakers() -> set[str]:
    """Units every gate already refuses, in both bare and qualified spellings."""
    try:
        import sys as _sys  # noqa: PLC0415
        _sys.path.insert(0, str(ROOT / "tools"))
        from unit_sections import KNOWN_BUILD_BREAKING as K  # noqa: PLC0415
        return {str(k) for k in K}
    except Exception:  # noqa: BLE001 - a missing list is not an error
        return set()


def flag_tokens(raw) -> list[str]:
    """A candidate row stores flags as JSON TEXT (`'["-O4,s", "-opt", "nocse"]'`).

    `flags.split()` on that produced `['["-O4,s",', '"-opt",', ...]` - a recipe no compiler can
    read, so every factory row failed verification as if its body were wrong. The column is
    text in SQLite whatever the caller wrote, so parse it here, once, for every reader.
    """
    if isinstance(raw, str):
        text = raw.strip()
        if text.startswith("["):
            try:
                return [str(x) for x in json.loads(text)]
            except (ValueError, TypeError):
                pass
        return text.split()
    return [str(x) for x in (raw or [])]


def _verifies(row: sqlite3.Row) -> bool:
    """Does this body still pass the install predicate, INCLUDING its post chain?

    `auto_close` takes no `post`: verifying a row without its chain measures the raw body, so a
    unit whose exactness lives in the chain was reported "not-reproducible" and written to the
    handoff table - `main:auto_fn_800F4DE0_text` (280 B) was a 44 % body without its 32-step
    chain and a byte-exact unit with it. `prepare_candidate` is the installer's own predicate:
    it compiles, retargets the chain at the staged object, runs it, and scores the result.
    """
    try:
        import sys as _sys  # noqa: PLC0415
        _sys.path.insert(0, str(ROOT / "tools"))
        _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        flags = row["flags"]
        toks = flag_tokens(flags)
        out = prepare_candidate(row["unit"], row["src"], row["compiler"], toks,
                                row["post"] or "")
        if not out.get("built") or not out.get("post_ok", True):
            return False
        return bool((out.get("score") or {}).get("ok"))
    except Exception:  # noqa: BLE001 - an unverifiable row is a handoff, not a crash
        return False


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    ap.add_argument("--prune-only", action="store_true",
                    help="only mark already-installed rows stale")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--manifests", action="store_true",
                    help="also consider every row in scratch/work/w_lane*/manifest*.json whose "
                         "unit is not matched - a lane's close is only real if it verifies")
    ap.add_argument("--verify", action="store_true",
                    help="run the install predicate (protofast.auto_close) on each candidate row "
                         "before offering it; a body that no longer reproduces becomes a "
                         "'not-reproducible' handoff instead of a manifest row that the drain "
                         "rejects")
    args = ap.parse_args(argv)

    con = _con()
    _ensure(con)
    # Rows written before this instant belong to an earlier sweep: anything this run does not
    # re-emit is pruned at the end (see prune_stale_handoffs).
    started = time.time()
    rows = best_rows(con)
    skipped_manifest: list[dict] = []
    if args.manifests:
        import glob as _glob  # noqa: PLC0415
        seen = {r["unit"] for r in rows}
        for path in sorted(_glob.glob(str(ROOT / "scratch/work/w_lane*/manifest*.json"))):
            try:
                data = json.loads(Path(path).read_text())
            except (OSError, ValueError):
                continue
            rs = data.get("rows") if isinstance(data, dict) else data
            if not isinstance(rs, list):
                continue
            for r in rs:
                unit = r.get("unit")
                if not unit or unit in seen:
                    continue
                st = con.execute(
                    "SELECT status FROM unit WHERE module||':'||name=? OR name=?",
                    (unit, unit.rpartition(":")[2])).fetchone()
                if st is not None and st[0] == "matched":
                    continue
                folded = manifest_claim_folded(r)
                if folded is None or folded < 99.99:
                    # The row does not claim byte-exactness: either it says so (`ok:false`,
                    # `exact:false`) or it never carried a folded number. 28 of the
                    # `not-reproducible` handoffs on 2026-11-11 were exactly these rows.
                    skipped_manifest.append({"unit": unit, "src": r.get("src"),
                                             "folded": folded})
                    continue
                seen.add(unit)
                rows.append({"unit": unit, "src": r.get("src"), "compiler": r.get("compiler"),
                             "flags": r.get("flags"), "post": r.get("post"),
                             "folded_exact": folded,
                             "status": (st[0] if st else ""), "wave": "lane-manifest"})
    matched = [r for r in rows if r["status"] == "matched"]
    open_rows = [r for r in rows if r["status"] != "matched"]

    pruned = prune(con, [r["unit"] for r in matched])
    # Release the write lock NOW. Holding the connection open across the verification loop kept a
    # write transaction alive for minutes, which is what killed the monkey ("database is locked")
    # and timed out lane_claim while the audit ran.
    con.commit()
    manifest: list[dict] = []
    handoffs: list[dict] = []
    for r in open_rows:
        if args.prune_only:
            continue
        src = Path(r["src"]) if r["src"] else None
        kb = known_breakers()
        verdict = classify(dict(r), kb, bool(src and src.is_file()))
        if verdict.startswith("handoff:"):
            reason = verdict.split(":", 1)[1]
            handoffs.append({"unit": r["unit"], "src": r["src"], "compiler": r["compiler"],
                             "flags": r["flags"], "folded": r["folded_exact"],
                             "reason": reason,
                             "detail": {
                                 "known-build-breaking":
                                     "byte-exact, but the unit is in "
                                     "unit_sections.KNOWN_BUILD_BREAKING: no gate will install it "
                                     "until that cause is fixed",
                                 "unproven-asm":
                                    "the body is an inline-asm transcription with no provenance; "
                                    "the install gate refuses it, so it needs C authored by hand",
                                "source-gone":
                                     f"the recorded row names {r['src']}, which is no longer on "
                                     f"disk; the body must be re-authored",
                             }.get(reason, reason)})
        elif verdict == "install" and args.verify and not _verifies(r):
            handoffs.append({"unit": r["unit"], "src": r["src"], "compiler": r["compiler"],
                             "flags": r["flags"], "folded": r["folded_exact"],
                             "reason": "not-reproducible",
                             "detail": ("the recorded body no longer reproduces retail through "
                                        "the install predicate (stale row, deleted artifact, or "
                                        "a fixer changed); it must be re-measured")})
        elif verdict == "install":
            flags = r["flags"]
            toks = flag_tokens(flags)
            manifest.append({"unit": r["unit"], "src": str(src), "compiler": r["compiler"],
                             "flags": toks, "post": (r["post"] or "all"), "ok": True,
                             "gate_clean": r["gate_clean"]})
        if args.limit and len(manifest) >= args.limit:
            break

    for h in handoffs:
        handoff(con, h)
    # A handoff is a promise to a lane: drop the rows whose unit has since been installed, or the
    # table fills with "not reproducible" entries for units that are already matched and green.
    stale = con.execute(
        "DELETE FROM installable_handoff WHERE unit IN ("
        "  SELECT h.unit FROM installable_handoff h JOIN unit u"
        "    ON (u.module||':'||u.name = h.unit OR h.unit = u.name)"
        "  WHERE u.status='matched')").rowcount
    stale += prune_handoffs(con)
    stale += prune_stale_handoffs(con, started)
    con.commit()

    # `--prune-only` must not clobber a manifest another step is about to land: it collects no
    # rows, so writing an empty one would silently discard the previous batch.
    if not args.prune_only:
        OUT.mkdir(parents=True, exist_ok=True)
        Path(args.manifest).write_text(json.dumps({"rows": manifest}, indent=1) + "\n")
    print(json.dumps({
        "rows_at_100pct": len(rows),
        "already_installed_pruned": pruned,
        "installable_rows": len(manifest),
        "manifest_claims_skipped": len(skipped_manifest),
        "handoffs": len(handoffs),
        "handoff_reasons": {k: sum(1 for h in handoffs if h["reason"] == k)
                            for k in {h["reason"] for h in handoffs}},
        "manifest": args.manifest,
        "handoff_table": "installable_handoff",
        "next": "run tools/land_manifest.py <manifest> --confirm; then hand the handoff rows to a lane",
    }, indent=1))
    return 0 if not handoffs else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
