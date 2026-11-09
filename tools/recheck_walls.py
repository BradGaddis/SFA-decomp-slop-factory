#!/usr/bin/env python3
"""Re-run every stored body of a walled unit through the CURRENT fixer chain.

WHY THIS EXISTS
---------------
A wall is a statement about the toolchain of the day. `w_base_materialise_fix` used to match
the first candidate cluster sharing (opcode, displacement) anywhere in a function and then
refuse at an unrelated site; once it preferred the cluster nearest the retail site, two units
parked as "every compiler folds it" closed without touching their source. The same is true of
`--allow-reorder` on `addr_form_pre`, of the update-form demotion in the unfold path, and of
every fixer added since.

`reuse.demand` already groups open units by their recorded wall. This tool takes one wall (or
all of them), pulls each unit's best stored body, and measures it through the canonical chain
with the unit's real recipe. It writes a manifest of the ones that now close, ready for
`tools/land_manifest.py`. Nothing is installed here.

    python3 tools/recheck_walls.py --wall form-other --limit 40 --jobs 4
    python3 tools/recheck_walls.py --all --min-seq 60 --out scratch/work/w_recheck/manifest.json

The manifest rows are ordinary lane rows: {"unit","src","compiler","flags","post","note"}, so
the orchestrator lands them with the same pipeline as a lane's manifest.

Exit codes: 0 = at least one unit closes (or none was expected), 1 = nothing closed.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools" / "mcp")]

DB = ROOT / "scratch" / "data" / "project.db"
OUT_DIR = ROOT / "scratch" / "work" / "w_recheck"

# The walls whose fixers have changed most: a stored body is the right input for all of them.
DEFAULT_WALLS = ("form-other", "body-mismatch", "instruction-placement", "folded-base",
                 "fpr-homes", "empty-then-branch-layout", "allocator-temp-reg")


def _split(key: str) -> tuple[str, str]:
    module, _, name = key.partition(":")
    return (module or "main", name or key)


def candidates(walls: tuple[str, ...], min_seq: float, limit: int | None) -> list[dict]:
    con = sqlite3.connect(DB, timeout=120)
    con.row_factory = sqlite3.Row
    try:
        marks = ",".join("?" for _ in walls)
        # Never take a unit a live lane holds: this tool re-tests STORED bodies, and a lane
        # may be mid-reconstruction on the same unit.
        held = {r[0] for r in con.execute("SELECT unit FROM lane_claim")}
        rows = [r for r in (dict(r) for r in con.execute(
            f"SELECT unit, module, text_size, seq_exact, wall FROM reuse_index "
            f"WHERE status != 'matched' AND wall IN ({marks}) "
            f"AND seq_exact IS NOT NULL AND seq_exact >= ? "
            f"ORDER BY seq_exact DESC, text_size DESC", (*walls, min_seq)))
            if r["unit"] not in held]
        # The best stored body for each unit, ordered by the aligned measure.
        for row in rows:
            bodies = [dict(r) for r in con.execute(
                "SELECT c.sha1, c.src, c.pct, c.compiler, c.flags, "
                "       (SELECT MAX(b.seq_exact) FROM body_measure b "
                "         WHERE b.unit = c.unit AND b.sha1 = c.sha1) AS seq_exact "
                "FROM w_cand_src c WHERE c.unit = ? "
                "ORDER BY COALESCE((SELECT MAX(b.seq_exact) FROM body_measure b "
                "  WHERE b.unit = c.unit AND b.sha1 = c.sha1), -1) DESC, c.pct DESC",
                (row["unit"],))]
            row["bodies"] = bodies[:3]
    finally:
        con.close()
    out = [r for r in rows if r["bodies"]]
    return out[:limit] if limit else out


def _last_line(text: str, limit: int = 180) -> str:
    """The last non-empty line, whole: a tail slice starts mid-word ("ed: need 1 copy ...")."""
    lines = [ln.strip() for ln in (text or "").splitlines() if ln.strip()]
    return (lines[-1] if lines else "")[:limit]


def _materialise(unit: str, body: dict) -> Path:
    module, name = _split(unit)
    d = OUT_DIR / f"{module}_{name}"
    d.mkdir(parents=True, exist_ok=True)
    path = d / f"{body['sha1'][:10]}.c"
    if not path.is_file():
        path.write_text(body["src"])
    return path


def check(unit: str, body: dict) -> dict:
    import handlers.lanes as L
    import handlers.protofast as PF
    import handlers.units as U

    module, name = _split(unit)
    path = _materialise(unit, body)
    try:
        comp, flags = L.resolve_recipe(module, name, None, None)
        chain = PF.post_chain(unit, str(path), compiler=comp, flags=flags)
        if not chain.get("after_ok"):
            return {"unit": unit, "closed": False, "stage": "chain",
                    "seq_exact": body.get("seq_exact"),
                    "why": ((chain.get("first_blocking_reason") or {}).get("reason")
                            or _last_line(chain.get("post_log_tail")
                                          or chain.get("post_log") or ""))}
        verdict = U.unit_sections(unit, str(path), compiler=comp, flags=flags,
                                  post=chain.get("command") or "", lane="recheck")
        if not verdict.get("ok"):
            return {"unit": unit, "closed": False, "stage": "sections",
                    "seq_exact": body.get("seq_exact"),
                    "why": _last_line(verdict.get("verdict") or "")}
        return {"unit": unit, "closed": True, "seq_exact": body.get("seq_exact"),
                "compiler": comp, "flags": flags, "post": chain.get("command"),
                "src": str(path.relative_to(ROOT)),
                "row": {"unit": unit, "src": str(path.relative_to(ROOT)),
                        "compiler": comp, "flags": flags,
                        "post": chain.get("command") or "",
                        "note": ("recheck_walls: the stored body closes under the current "
                                 "chain")}}
    except Exception as exc:  # noqa: BLE001 - one bad unit must not stop the sweep
        return {"unit": unit, "closed": False, "stage": "error",
                "why": f"{type(exc).__name__}: {exc}"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--wall", action="append", default=[])
    ap.add_argument("--all", action="store_true", help="every wall in DEFAULT_WALLS")
    ap.add_argument("--min-seq", type=float, default=70.0)
    ap.add_argument("--limit", type=int, default=None)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--out", default=str(OUT_DIR / "manifest.json"))
    a = ap.parse_args(argv)

    walls = tuple(a.wall) if a.wall else DEFAULT_WALLS
    if not a.all and not a.wall:
        print("recheck_walls: pass --wall NAME (repeatable) or --all", file=sys.stderr)
        return 2
    todo = candidates(walls, a.min_seq, a.limit)
    if not todo:
        print(json.dumps({"walls": walls, "candidates": 0,
                          "note": "no stored body reaches --min-seq for these walls"}))
        return 1
    t0 = time.time()
    results: list[dict] = []
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        futures = []
        for row in todo:
            for body in row["bodies"]:
                futures.append(pool.submit(check, row["unit"], body))
        for f in futures:
            results.append(f.result())
    closed = [r for r in results if r.get("closed")]
    stages: dict[str, int] = {}
    for r in results:
        key = "closed" if r.get("closed") else (r.get("stage") or "unknown")
        stages[key] = stages.get(key, 0) + 1
    reasons = [r.get("why") for r in results if not r.get("closed") and r.get("why")]
    reason_counts: dict[str, int] = {}
    for why in reasons:
        head = (why or "").strip().splitlines()
        line = head[0] if head else ""
        line = line.split(";")[0][:110]
        reason_counts[line] = reason_counts.get(line, 0) + 1
    top_reasons = sorted(reason_counts.items(), key=lambda kv: -kv[1])[:6]
    rows: list[dict] = []
    by_unit: dict[str, dict] = {}
    for r in closed:
        prev = by_unit.get(r["unit"])
        if prev is None or (r.get("seq_exact") or 0) > (prev.get("seq_exact") or 0):
            by_unit[r["unit"]] = r
    rows = [r["row"] for r in by_unit.values()]
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(rows, indent=1))
    print(json.dumps({
        "walls": list(walls), "units_checked": len(todo), "bodies": len(results),
        "closed_units": len(rows), "closed_bytes": sum(
            (next((u["text_size"] for u in todo if u["unit"] == r["unit"]), 0))
            for r in rows),
        "seconds": round(time.time() - t0, 1), "manifest": str(out),
        "closed": [r["unit"] for r in rows][:40],
        "stages": stages,
        "top_reasons": [{"reason": k, "bodies": v} for k, v in top_reasons],
        "still_walled": len(todo) - len(rows),
    }, indent=1))
    return 0 if rows else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
