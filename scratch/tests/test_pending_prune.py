#!/usr/bin/env python3
"""The pending set must be the units that still need work, not an archive of submissions.

Measured defect: a drain rewrites each manifest to keep only the units that did not install,
but the filter was `key not in hit`, and `hit` holds only the units installed *by that drain*.
An entry whose unit had already landed was therefore kept forever. The queue reached
115 pending manifests / 469 entries over 217 distinct units - and **210 of those 217 were
already matched**, while only 7 units were genuinely open. Every drain re-preflighted the
stale 210 (a compile, a link and a gate each to change nothing) and reported "dropped: 23",
which made the queue look deep and the drain look broken at the same time.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import integrate  # noqa: E402

TMP = ROOT / "scratch" / "tmp" / "tests" / "pending_prune"


def _fresh() -> Path:
    if TMP.exists():
        for p in sorted(TMP.rglob("*"), reverse=True):
            p.unlink() if p.is_file() else p.rmdir()
    (TMP / "pending").mkdir(parents=True)
    integrate.PENDING = TMP / "pending"
    integrate.DONE = TMP / "installed"
    integrate.QUEUE = TMP
    return TMP


def check_prune_drops_matched_entries_and_keeps_open_ones():
    root = _fresh()
    integrate.matched_keys = lambda: {"main:done1", "main:done2"}
    integrate.known_keys = lambda: {"main:done1", "main:done2", "main:open1"}
    (root / "pending" / "a.json").write_text(json.dumps(
        [{"unit": "main:done1"}, {"unit": "open1"}, {"unit": "done2", "module": "main"}]))
    out = integrate.prune_pending()
    left = json.loads((root / "pending" / "a.json").read_text())
    assert [e["unit"] for e in left] == ["open1"], left
    assert out["entries_removed"] == 2, out
    assert out["entries_kept"] == 1, out


def check_prune_drops_a_unit_the_split_no_longer_has():
    # `fn_80159928` was merged into `tu_80159928`; six manifests still named it. verify()
    # refuses it as "no such unit in the current split", so it can never install - but it was
    # never dropped and every drain retried it.
    root = _fresh()
    integrate.matched_keys = lambda: set()
    integrate.known_keys = lambda: {"main:real"}
    (root / "pending" / "d.json").write_text(json.dumps(
        [{"unit": "main:fn_80159928"}, {"unit": "real", "module": "main"}]))
    out = integrate.prune_pending()
    left = json.loads((root / "pending" / "d.json").read_text())
    assert left == [{"unit": "real", "module": "main"}], left
    assert out["unknown_removed"] == 1, out


def check_prune_retires_a_fully_installed_manifest():
    root = _fresh()
    integrate.matched_keys = lambda: {"main:done1"}
    integrate.known_keys = lambda: {"main:done1"}
    (root / "pending" / "b.json").write_text(json.dumps([{"unit": "main:done1"}]))
    out = integrate.prune_pending()
    assert not (root / "pending" / "b.json").exists()
    assert (root / "installed" / "b.json").exists(), "an empty manifest is filed, not deleted"
    assert out["retired"] == 1, out


def check_bare_stem_is_qualified_by_its_module():
    root = _fresh()
    integrate.matched_keys = lambda: {"m4:fn_8_1FC0"}
    integrate.known_keys = lambda: {"m4:fn_8_1FC0", "main:fn_8_1FC0"}
    (root / "pending" / "c.json").write_text(json.dumps(
        [{"unit": "fn_8_1FC0", "module": "m4"}, {"unit": "fn_8_1FC0"}]))
    integrate.prune_pending()
    left = json.loads((root / "pending" / "c.json").read_text())
    # The qualified one is matched and pruned; the bare one defaults to main and is not.
    assert left == [{"unit": "fn_8_1FC0"}], left


def check_prune_pending_matches_the_evaluated_keys():
    # prune_pending must use the same canonical key the preflight uses, or a manifest entry
    # survives in a spelling the drain already knows how to normalise.
    assert integrate.canonical_unit_key("main:fn_1") == integrate.canonical_unit_key("fn_1", "main")
    assert integrate.canonical_unit_key("m4:fn_1", "main") == "m4:fn_1"
