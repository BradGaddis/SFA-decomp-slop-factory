#!/usr/bin/env python3
"""clone_convert's manifest must be project-local and never merge a previous wave's rows.

Journal defect (`w_clone_tool` 5): the manifest defaulted to /var/tmp/w_clone/manifest.json
(outside the project, shared across waves) and the run merged stale entries from it, so a
submission built from the default path shipped units this wave never measured ("9 in
manifest" for 1 exact hit). The default lives under scratch/work/, and a pre-existing
manifest is only read when `--merge` is passed.
"""
from __future__ import annotations

import json
import tempfile
from pathlib import Path

import clone_convert


def _entry(module, unit):
    return {"module": module, "unit": unit, "src": f"{module}__{unit}.c",
            "compiler": "GC/1.3", "flags": ["-O4,p"]}


def check_default_manifest_is_project_local():
    man = Path(clone_convert.MANIFEST)
    assert str(man).startswith(str(clone_convert.ROOT / "scratch" / "work")), man
    assert not str(man).startswith("/var/tmp"), man
    assert not str(man).startswith("/tmp"), man


def check_new_run_does_not_merge_stale():
    d = Path(tempfile.mkdtemp(prefix="ccman-"))
    man = d / "manifest.json"
    man.write_text(json.dumps([_entry("mbg0", "fn_9_DEAD")]) + "\n")
    wins = [_entry("main", "fn_1_XXXX")]
    n_new, n_total = clone_convert.write_manifest(wins, man)
    assert n_new == 1 and n_total == 1, \
        f"a stale manifest entry was merged by default: {n_new} new, {n_total} total"
    kept = json.loads(man.read_text())
    assert kept == wins, f"the manifest should be exactly this run's wins, got {kept}"


def check_merge_is_opt_in():
    d = Path(tempfile.mkdtemp(prefix="ccman-"))
    man = d / "manifest.json"
    stale = _entry("mbg0", "fn_9_DEAD")
    man.write_text(json.dumps([stale]) + "\n")
    wins = [_entry("main", "fn_1_XXXX")]
    n_new, n_total = clone_convert.write_manifest(wins, man, merge_existing=True)
    assert n_new == 1 and n_total == 2, \
        f"--merge should keep the previous entries and the new win ({n_total})"
    units = {(e["module"], e["unit"]) for e in json.loads(man.read_text())}
    assert units == {("mbg0", "fn_9_DEAD"), ("main", "fn_1_XXXX")}, units
