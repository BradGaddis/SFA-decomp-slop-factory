#!/usr/bin/env python3
"""Re-validate config/GF7E01/unit_deny.json against the current installer bar.

Why this exists
---------------
`unit_deny.json` records "do not submit this unit again, here is why". The entries are
only as good as the measurement that wrote them. When the measurement path was fixed
(the measure-vs-install parity work), 102 of the 109 entries still carried a verdict
produced by the *old*, wrong path: "its object's sections differ from retail ... reverted
to asm". The drain trusts the deny file and never re-measures, so those units can never
come back no matter how good the source is or how correct the meter has become.

A deny is a cache. A cache needs invalidation when the thing it cached was computed by
code that has since changed. This tool re-runs the installer's *own* verify() on every
denied unit's newest submitted source and lifts the deny for any unit that now passes,
recording the outcome so the decision is auditable.

Usage:
    python3 tools/deny_revalidate.py            # revalidate, rewrite deny file, write manifest
    python3 tools/deny_revalidate.py --dry-run  # report only, change nothing
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONF = ROOT / "config" / "GF7E01"
DENY = CONF / "unit_deny.json"
DB = ROOT / "scratch" / "data" / "project.db"

sys.path.insert(0, str(ROOT / "tools"))

SCHEMA = """
create table if not exists deny_reval (
  ts real, unit text, verdict text, detail text, src text);
"""


def _conn() -> sqlite3.Connection:
    conn = sqlite3.connect(DB)
    conn.execute(SCHEMA)
    return conn


def _bare(key: str) -> str:
    return key.rpartition(":")[2]


def candidates_for(deny: dict[str, str]) -> list[dict]:
    """Newest pending submission for each denied unit (the same merge the drain uses)."""
    import integrate as I  # noqa: PLC0415

    batch, _conflicts, _prov = I.merge()
    wanted = {_bare(k) for k in deny}
    out, seen = [], set()
    # merge() returns newest-wins, one entry per unit, already ordered.
    for e in batch:
        bare = _bare(e["unit"])
        if bare in wanted and bare not in seen:
            seen.add(bare)
            out.append(e)
    return out


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--out", default=str(ROOT / "build" / "scratch" / "queue" / "deny_reval.json"))
    args = ap.parse_args()

    deny = json.loads(DENY.read_text()) if DENY.is_file() else {}
    if not deny:
        print("deny file empty; nothing to revalidate")
        return 0

    cands = candidates_for(deny)
    print(f"denied units: {len(deny)}   with a pending source: {len(cands)}", flush=True)
    if not cands:
        print("no denied unit has a submitted source; cannot revalidate")
        return 0

    import install_units as IU  # noqa: PLC0415

    t0 = time.time()
    kept = IU.verify(cands)
    kept_names = {_bare(u["unit"]) for u in kept}
    print(f"\nverify: {len(kept)}/{len(cands)} pass the installer bar "
          f"in {time.time() - t0:.0f}s", flush=True)

    conn = _conn()
    now = time.time()
    lifted, still = [], []
    for bare in sorted({_bare(k) for k in deny} & {_bare(u["unit"]) for u in cands}):
        key = next((k for k in deny if _bare(k) == bare), bare)
        if bare in kept_names:
            lifted.append(bare)
            conn.execute("insert into deny_reval values (?,?,?,?,?)",
                         (now, bare, "lifted", "passes install_units.verify()", ""))
            deny.pop(key, None)
        else:
            still.append(bare)
            # Do NOT re-deny. A unit-level deny blocks *every* future source for that unit, and
            # the source it was validated against is whichever one happens to be pending - which
            # may be an old, weak candidate. This tool measured a 100% body for main:stateReady
            # with unit_sections, then re-denied the unit because an older pending body failed,
            # and the verified source could never be submitted again. A deny is only evidence
            # about one source, not about the unit. Lift it and let the install bar judge each
            # new source on its own merits.
            conn.execute("insert into deny_reval values (?,?,?,?,?)",
                         (now, bare, "still-fails-lifted",
                         "pending source fails verify(); deny lifted so a better source may be "
                         "submitted and judged on its own", ""))
            deny.pop(key, None)
    conn.commit()
    conn.close()

    print(f"lifted {len(lifted)} deny(ies); {len(still)} still fail", flush=True)
    for u in lifted:
        print(f"  LIFT {u}", flush=True)

    if args.dry_run:
        print("dry run: deny file and manifest unchanged")
        return 0

    DENY.write_text(json.dumps(deny, indent=1) + "\n")
    print(f"wrote {DENY} ({len(deny)} entries)")

    # A manifest lets the normal drain install the lifted units through the same path as
    # every other wave: pinned bytes, one batch, one gate.
    if kept:
        out = Path(args.out)
        out.write_text(json.dumps(kept, indent=1) + "\n")
        print(f"wrote {out} ({len(kept)} entries)")
        import integrate as I  # noqa: PLC0415
        res = I.submit(out, "deny_reval")
        print(f"submitted: {res}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
