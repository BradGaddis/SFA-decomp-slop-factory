#!/usr/bin/env python3
"""Re-verify a submission manifest the way the integrator's preflight does.

Independent of how the entries were found: compiles each source with its recorded
compiler/flags through `prepare_candidate` (build_like_install + post chain) and
reports whether it is still byte-exact. Cheap enough to run before every submit,
and it is the step that keeps a stale entry out of a 25-minute link.
"""
from __future__ import annotations

import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

from handlers.lanes import prepare_candidate  # noqa: E402


def one(e: dict) -> tuple[dict, bool, str]:
    name = e["unit"]
    unit = name if ":" in name else f"{e.get('module', 'main')}:{name}"
    try:
        out = prepare_candidate(unit, e["src"], e.get("compiler"), e.get("flags"),
                                e.get("post") or "")
    except Exception as exc:  # noqa: BLE001
        return e, False, f"{type(exc).__name__}: {exc}"
    if not out.get("built"):
        return e, False, "does not compile"
    sc = out["score"]
    return e, bool(sc.get("ok")), f"{sc.get('pct'):.2f}%"


def main(argv: list[str]) -> int:
    src = Path(argv[0])
    entries = json.loads(src.read_text())
    clean: list[dict] = []
    bad: list[dict] = []
    with ThreadPoolExecutor(4) as pool:
        for e, ok, note in pool.map(one, entries):
            (clean if ok else bad).append({**e, "note": note})
    good = Path(argv[1]) if len(argv) > 1 else src.with_suffix(".clean.json")
    good.write_text(json.dumps(clean, indent=1) + "\n")
    print(json.dumps({"checked": len(entries), "clean": len(clean), "bad": len(bad),
                      "clean_manifest": str(good),
                      "bad_examples": bad[:10]}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
