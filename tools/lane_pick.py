#!/usr/bin/env python3
"""Pick the next wave of units for a lane, from the database only.

WHY THIS EXISTS
---------------
Lane selection was re-derived by hand in a shell heredoc every wave, and the copies
disagreed.  Two of them silently picked the SAME ten units for two live lanes because
`finding_unit.unit` stores the bare stem for `main` units while the unit table stores
`module:name`, so the "already worked recently" exclusion matched nothing for `main`
(seen this session: lane187 and lane189 were handed nine units in common).  A wave that
duplicates another lane's work costs a whole lane, so the rule lives in one place.

The ranking is the factory's own evidence: the best measured `folded_exact` per unit
(`candidate`), then `seq_exact`.  A unit is excluded when

  * it is already matched (`unit.status`),
  * another lane holds a live claim (`lane_claim`),
  * a lane claimed it within `--hours` (`lane_claim_event`; `claim`/`release`/`finish`),
  * a lane recorded a finding for it within `--hours` (`finding_unit`, prefixed here),
  * it is on the deny list (`config/GF7E01/unit_deny.json`),
  * it is named in a lane manifest written within `--hours` (`scratch/work/w_*/manifest*.json`
    `rows` and `best_bodies`; lanes leave near-miss bodies there).

    python3 tools/lane_pick.py --count 10            # the next wave
    python3 tools/lane_pick.py --count 10 --offset 10  # the wave after that

`--lane` only labels the report and is echoed in the JSON so a caller can log which lane
the wave was built for.  A JSON report goes to stdout unless `--units-only`.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
# A claim's holder beats on every tool call; 15 silent minutes is a returned lane, not a
# slow compile.  Mirrors handlers.protofast.BEAT_STALE_MINUTES.
BEAT_SILENT_MINUTES = 15.0
sys.path.insert(0, str(ROOT / "tools"))


def full(module: str, unit: str) -> str:
    return unit if ":" in unit else f"{module}:{unit}"


def deny_list() -> set[str]:
    """Every unit this project refuses to pursue: deny + blacklist + build-breaking.

    The picker used to read `unit_deny.json` only, so a blacklisted or build-breaking unit
    could be handed to a lane that then spent a wave on a body the install gate will refuse.
    """
    try:
        from blocked_units import blocked_units  # noqa: PLC0415
        return blocked_units()
    except Exception:  # noqa: BLE001 - a config read must never block a pick
        return set()


def manifest_units(cut: float) -> set[str]:
    out: set[str] = set()
    for p in (ROOT / "scratch" / "work").glob("w_*/manifest*.json"):
        try:
            if p.stat().st_mtime < cut:
                continue
            data = json.loads(p.read_text())
        except (OSError, ValueError):
            continue
        def _rows(v):
            """Lane manifests are hand-authored: `rows`/`best_bodies` may be a list of dicts,
            a dict keyed by unit, or absent (lane194's best_bodies is a dict)."""
            if isinstance(v, list):
                return [x for x in v if isinstance(x, dict)]
            if isinstance(v, dict):
                return [{"unit": k, **(x if isinstance(x, dict) else {})}
                        for k, x in v.items()]
            return []

        rows = (data if isinstance(data, list) else
                _rows(data.get("rows")) + _rows(data.get("best_bodies")))
        for r in rows:
            if isinstance(r, dict) and r.get("unit"):
                out.add(full("main", r["unit"]))
    return out


def pick(count: int, hours: float, offset: int, allow_asm: bool = False,
         allow_tu: bool = False, exclude_needs_tu: bool = False,
         exclude: set[str] | None = None) -> dict:
    cut = time.time() - hours * 3600
    explicit_exclude = {full("main", u.strip()) for u in (exclude or set()) if u.strip()}
    con = sqlite3.connect(DB)
    best = dict(con.execute(
        "select unit, max(folded_exact) from candidate "
        "where folded_exact is not null group by unit"))
    seq = dict(con.execute(
        "select unit, max(seq_exact) from candidate "
        "where seq_exact is not null group by unit"))
    open_units = [u for (u,) in con.execute(
        "select module||':'||name from unit where status!='matched'")]
    # A lease that has EXPIRED is not a live claim: a returned lane's rows linger in
    # lane_claim until something reaps them, and treating them as live shadowed those units for
    # every later wave (the orchestrator had to release them by hand).
    _now = time.time()
    live = set()
    expired = 0
    silent = 0
    for u, exp, beat in con.execute("select unit, expires_at, beat from lane_claim"):
        if exp is None or exp > _now:
            live.add(u)
            # A lease is live until it expires, but a claim whose holder has not beaten in
            # BEAT_SILENT_MINUTES is a dead lane in practice: it holds units for the rest of
            # the 90-minute TTL.  Do not free it here (that is lane_reap's decision and could
            # race a slow compile); report it so the caller can release or reap the lane.
            if beat and _now - beat > BEAT_SILENT_MINUTES * 60:
                silent += 1
        else:
            expired += 1
    claimed_recent = {full("main", u) for (u,) in con.execute(
        "select distinct unit from lane_claim_event where ts>?", (cut,))}
    recent = {full(m, u) for (m, u) in con.execute(
        "select distinct module, unit from finding_unit where ts>?", (cut,))}
    # A unit whose only bodies are asm transcriptions can never be installed from C, so
    # assigning it spends a lane slot on work the gate will refuse (lane193 #590: 13 of the 15
    # it probed). Keep it out of the default pick; --allow-asm asks for them deliberately.
    asm_only = {u for (u,) in con.execute(
        "select unit from candidate where asm_block=1 group by unit")}
    # A `tu_*` unit is a translation-unit cluster, not one function: closing it needs a TU
    # split first, which is not a lane's job (lane193 hit `main:tu_d10`: +136 words, "TU split
    # first"). Keep them out of the default pick; --allow-tu asks for them.
    tu_units = {u for u in open_units if u.split(":")[-1].startswith("tu_")}
    # `needs-tu` is a CENSUS LABEL, not an install gate: main:fn_801CD020 and main:fn_801CD17C
    # carry it and both installed once their source was self-contained (the real blocker was a
    # vtable slot being read as an unresolved symbol). So they stay in the pool by default;
    # --exclude-needs-tu drops them, and the count is always reported.
    needs_tu = {u for (m, n) in con.execute(
        "select module, name from unit where status='needs-tu'") for u in [f"{m}:{n}"]}
    con.close()
    denied = deny_list()
    _manifest = manifest_units(cut)
    busy = _manifest | claimed_recent | recent
    _pool = [u for u in open_units
             if u not in live and u not in denied and u not in busy
             and u not in explicit_exclude
             and (allow_asm or u not in asm_only)
             and (allow_tu or u not in tu_units)
             and (not exclude_needs_tu or u not in needs_tu)]
    ranked = sorted(((best.get(u) or 0.0, seq.get(u) or 0.0, u) for u in _pool), reverse=True)
    chosen = ranked[offset:] if not count else ranked[offset:offset + count]
    return {
        "units": [u for _f, _s, u in chosen],
        "ranked_total": len(ranked),
        "excluded": {"live_claims": len(live), "claimed_recent": len(claimed_recent),
                     "recent_findings": len(recent), "denied": len(denied),
                     "explicit_excluded": len(explicit_exclude),
                     "manifest_units": len(_manifest),
                     "expired_claims": expired,
                     "silent_claims": silent,
                     "asm_only_units": 0 if allow_asm else len(asm_only),
                     "tu_units": 0 if allow_tu else len(tu_units),
                     "needs_tu_units": len(needs_tu),
                     "needs_tu_excluded": exclude_needs_tu},
        "hours": hours,
        "offset": offset,
    }


def _policy_units(default: int = 0) -> int:
    """`lane_policy.units_per_lane`, or 0 (= THE WHOLE POOL) when the row is absent.

    There is no fixed wave size. A lane takes as many units as its mandate contains - the whole
    near-miss pool, the whole band - and the orchestrator splits that pool across lanes by
    bytes. The old `units_per_lane = 5` row was a habit recorded as policy and it capped every
    wave at five units however much work was available; it is gone.
    """
    try:
        con = db.connect()
        try:
            row = con.execute("SELECT value FROM lane_policy WHERE key='units_per_lane'")
            val = row.fetchone()
            return int((val or [default])[0] or default)
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - a policy read must never block a pick
        return default


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    # No fixed wave size: `--count 0` (the default when no policy row exists) means the WHOLE
    # pool, and the caller splits it across lanes. A lane mandate is a pool, not a quota.
    ap.add_argument("--count", type=int, default=None,
                    help="how many units to pick; 0 or absent = the whole pool")
    ap.add_argument("--offset", type=int, default=0)
    ap.add_argument("--hours", type=float, default=24.0,
                    help="how far back a claim/finding/manifest marks a unit as worked")
    ap.add_argument("--lane", default="")
    ap.add_argument("--allow-asm", action="store_true",
                    help="include units whose only bodies are asm transcriptions (they cannot "
                         "install from C, so they are excluded by default)")
    ap.add_argument("--allow-tu", action="store_true",
                    help="include translation-unit clusters (tu_*): they need a TU split first, "
                         "so they are excluded by default")
    ap.add_argument("--exclude-needs-tu", action="store_true",
                    help="drop `needs-tu` units (census label). NOT the default: it is a label, "
                         "not a gate - main:fn_801CD020 and main:fn_801CD17C both installed once "
                         "their source was self-contained. The real test is unit_sections.")
    ap.add_argument("--exclude", default="", metavar="UNITS",
                    help="comma-separated unit names to omit from this pick")
    ap.add_argument("--units-only", action="store_true",
                    help="print only the comma-joined unit list (for --units)")
    ap.add_argument("--claim", default=None, metavar="LANE",
                    help="claim the picked units for this lane in the SAME step, so two lanes "
                         "dispatched from the same pick cannot be handed the same units")
    a = ap.parse_args(argv)
    policy_n = _policy_units()
    count = a.count if a.count else policy_n
    report = pick(count, a.hours, a.offset, allow_asm=a.allow_asm,
                  allow_tu=a.allow_tu, exclude_needs_tu=a.exclude_needs_tu,
                  exclude=set(a.exclude.split(",")))
    report["units_per_lane_policy"] = policy_n
    if a.lane:
        report["lane"] = a.lane
    if a.claim:
        # The orchestrator picked and THEN spawned a lane, which claimed afterwards: a sibling
        # spawned from the same pick took the whole wave in that window and the second lane was
        # denied 10/10, burning a lane slot (lane192 #572). Reserve at pick time.
        import sys as _sys  # noqa: PLC0415
        _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
        from handlers.protofast import lane_claim  # noqa: PLC0415
        _res = lane_claim(units=report["units"], lane=a.claim)
        _granted = [g["unit"] if isinstance(g, dict) else g
                    for g in (_res.get("granted") or [])]
        _denied = [d.get("unit") if isinstance(d, dict) else d
                   for d in (_res.get("denied") or [])]
        report["claim"] = {"lane": a.claim, "granted": _granted, "denied": _denied,
                           **({"error": _res["error"]} if _res.get("error") else {})}
        report["units"] = _granted
    if a.units_only:
        print(",".join(report["units"]))
        return 0
    print(json.dumps(report, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
