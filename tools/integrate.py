#!/usr/bin/env python3
"""One installer for every wave: submit manifests, drain them in one batch.

The bottleneck this removes is structural, not tuning. Each wave used to run
`install_units.py --apply` itself, and an install holds a global lock and rebuilds
the whole link, so N waves meant N serialised full links with N-1 of them blocked,
each also polling `pgrep` and each keeping a ninja alive. Measured: five install
processes queued on one lock, one of them 34 minutes in, with every other wave
idle behind it.

A wave now submits a manifest and stops working on installs:

    python3 tools/integrate.py --submit /var/tmp/w_x/manifest.json --wave w_x
    python3 tools/integrate.py --status

`--drain` merges everything pending into ONE batch, runs the installer once, and
records the outcome per submission. That makes the cost of integration per drain
instead of per wave, and it puts the decision about what to install in one place,
so a manifest that would break the gate is bisected there rather than thrashing
four other waves.
"""
from __future__ import annotations

import argparse
import hashlib
import shutil
import json
import os
import queue as _queue
import re  # used by the submit guards (bare post names)
import signal  # noqa: F401
import threading
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
QUEUE = ROOT / "build" / "scratch" / "queue"
PENDING = QUEUE / "pending"
DONE = QUEUE / "done"
REJECTED = QUEUE / "rejected"
BATCH = QUEUE / "batch.json"
LOG = QUEUE / "drain.log"
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists integration (
  ts real, wave text, manifest text, units int, installed int, verdict text, note text);
"""


def _conn() -> sqlite3.Connection:
    # With five lanes plus the factory the submit's lane guard hit "database is locked" and the
    # whole install was dropped after its rows had already been verified and proven (lane282).
    # Wait for the writer instead of failing; the default timeout is 5 s.
    conn = sqlite3.connect(DB, timeout=120)
    conn.execute("PRAGMA busy_timeout=120000")
    conn.execute(SCHEMA)
    return conn


def _valid(entries) -> list[dict]:
    # land_manifest accepts {"rows": [...]} (and several lanes write it), but submit only
    # accepted a bare list, so a lane manifest with a header object could not be submitted at
    # all - it died with "a manifest must be a JSON list" (laneNear2).
    if isinstance(entries, dict):
        entries = entries.get("rows") or entries.get("units") or entries.get("closed") or []
    if not isinstance(entries, list):
        raise ValueError("a manifest must be a JSON list or an object with rows/units")
    out = []
    for e in entries:
        if not isinstance(e, dict) or not e.get("unit") or not e.get("src"):
            raise ValueError(f"entry needs 'unit' and 'src': {e!r}")
        out.append(e)
    return out


def submit(path: Path, wave: str, lane: str | None = None,
           force: bool = False, screen: bool = True) -> dict:
    """Copy a manifest into the queue, pinning each source's bytes. Duplicates are kept.

    A manifest stores a *path*, and the wave's scratch directory is writable: one wave overwrote
    a source between submitting and draining and had to resubmit, because the drain measured a
    body the wave never validated. Pinning the bytes at submit time makes the queue a record of
    what was actually scored.
    """
    entries = _valid(json.loads(path.read_text()))
    # LINK-BLOCKED UNITS, AT SUBMISSION.  A unit can pass every object-level check and still
    # make the LINK fail (multiply-defined data it does not own, or an undefined compiler-private
    # pool label), which rolls the whole batch back after a full rebuild. Re-submitting it every
    # wave is the check in the wrong place; the ledger names the cause. Filtered here, at the one
    # boundary every submission crosses, and dropped loudly rather than silently.
    try:
        import install_block as _IB  # noqa: PLC0415 - one ledger, project.db
        blocked = _IB.blocked()
    except Exception:  # noqa: BLE001 - a missing ledger must not stop a submission
        blocked = {}
    if blocked:
        dropped = [e for e in entries
                   if (e.get("unit") or e.get("cluster") or e.get("name")) in blocked]
        if dropped:
            for e in dropped:
                unit = e.get("unit") or e.get("cluster") or e.get("name")
                print(f"submit: dropping {unit} - blocked from install: {blocked[unit]}",
                      file=sys.stderr)
            entries = [e for e in entries
                       if (e.get("unit") or e.get("cluster") or e.get("name")) not in blocked]
            if not entries:
                raise SystemExit("submit: every entry is blocked from install; clear the "
                                 "cause with tools/install_block.py clear <unit> first")
    # A lane writes the REGISTRY spelling of its chain ("all", or "dead_word && reg_split"),
    # but the installer runs `post` as a SHELL command: `/bin/sh: all: command not found` and
    # three verified rows were dropped after passing link_screen (laneNear2). land_manifest
    # expands before submitting; wave_submit and a hand-written manifest do not - so expand
    # here, at the one boundary every submission crosses.
    _bare = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
    _expand_error = ""
    try:
        import register_recipe as _RR  # noqa: PLC0415
        for e in entries:
            post = e.get("post")
            if not isinstance(post, str) or not post.strip():
                continue
            if "/" in post or "$" in post:
                continue  # already a command
            unit = e.get("unit") or e.get("cluster") or e.get("name") or ""
            expanded = _RR.expand_chain(post, unit)
            if expanded and expanded != post:
                e["post"] = expanded
                e.setdefault("post_registered_name", post)
    except Exception as exc:  # noqa: BLE001 - reported below, never swallowed
        _expand_error = f"{type(exc).__name__}: {exc}"
    # A BARE NAME THAT SURVIVED EXPANSION KILLS THE INSTALL, so refuse it here. `post: "all"`
    # reached the installer unexpanded in wave 29 because the expansion import failed and this
    # block swallowed the exception: `/bin/sh: line 1: all: command not found`, rc=127, the row
    # dropped after verification, and the batch's remaining units skipped. The installer cannot
    # tell a chain name from a command, so the submitter must.
    unexpanded = []
    for e in entries:
        post = e.get("post")
        if not isinstance(post, str):
            continue
        unit = e.get("unit") or e.get("cluster") or e.get("name") or "?"
        text = post.strip()
        if _bare.match(text) and text not in ("true", ":"):
            unexpanded.append(f"{unit}: post is the bare name {text!r}")
    if unexpanded:
        raise SystemExit(
            "submit: refusing manifests whose post is a bare fixer/chain name that was not "
            "expanded - the installer runs it with /bin/sh and dies with 'command not found' "
            "AFTER the unit verifies.\n  " + "\n  ".join(unexpanded[:8])
            + (f"\n  expansion error: {_expand_error}" if _expand_error else "")
            + "\n  write the expanded command, or fix tools/register_recipe.py so the name "
              "resolves.")
    # THE RECIPE THE BUILD USES IS THE REGISTERED ONE. A manifest row that says GC/2.6 while
    # config/GF7E01/unit_mw.json says GC/1.3 makes the build compile a DIFFERENT object than the
    # lane measured, and every downstream refusal then looks like a body defect. Measured on
    # m2:fn_6_3654: the manifest carried GC/2.6 against the registered GC/1.3, the object came out
    # 1464 B against retail's 1492 B, `.sdata2` differed, and @67/@70 could not be stripped - three
    # rows were reported closed and installed 0. Refuse the mismatch and name the unit.
    recipe_mismatch: list[str] = []
    try:
        import json as _mj  # noqa: PLC0415
        _mw = _mj.loads((ROOT / "config" / "GF7E01" / "unit_mw.json").read_text())
        _fl = _mj.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text())
    except Exception:  # noqa: BLE001 - no registry, nothing to compare
        _mw, _fl = {}, {}
    if _mw or _fl:
        for e in entries:
            unit = str(e.get("unit") or e.get("cluster") or e.get("name") or "")
            stem = unit.rpartition(":")[2] or unit
            reg_c = _mw.get(stem) or _mw.get(unit)
            reg_f = _fl.get(stem) or _fl.get(unit)
            if reg_c and e.get("compiler") and str(e.get("compiler")) != str(reg_c):
                recipe_mismatch.append(f"{unit}: manifest compiler {e.get('compiler')} != "
                                       f"registered {reg_c}")
                continue
            if reg_f and e.get("flags"):
                want = [str(x) for x in reg_f] if isinstance(reg_f, (list, tuple)) else [str(reg_f)]
                got = [str(x) for x in (e["flags"] if isinstance(e["flags"], (list, tuple))
                                        else [e["flags"]])]
                if want != got:
                    recipe_mismatch.append(f"{unit}: flags {got} != registered {want}")
    if recipe_mismatch:
        # REPORT, do not refuse and do not write config. The installer registers the manifest
        # recipe itself at stage time, and the drain then RESTORES config/GF7E01/unit_mw.json and
        # unit_flags.json as drift ("restored ... left dirty by an earlier drain"), so a write from
        # here is thrown away and a refusal blocks legitimate rows. Say it once and let the
        # installer be the authority.
        for line in recipe_mismatch[:8]:
            print(f"submit: note - declared recipe differs from the registry (the installer takes "
                  f"the manifest's): {line}", file=sys.stderr)
    # Seven m4 destructor units were verified `sections match` under `-Cpp_exceptions off`,
    # submitted without a `flags` field, and then installed at 3-45 % with `.extab` the unit
    # does not own - four separate stops in one drain, each looking like a bad body. The
    # recipe is part of the evidence, so a submission without one is refused here rather
    # than silently recompiled with the default.
    # An ASSEMBLY row's recipe IS the assembler: `compiler: "as"` with an empty flag list is a
    # complete recipe, and `not e.get("flags")` on [] refused the fn_*_1DEC triple (17,316 B)
    # with "carries no compiler/flags" after it had been proven object-exact. Only a row with
    # neither a compiler nor an explicit asm marker is a missing recipe.
    # A manifest that omits its recipe was measured with flags the installer will not use.
    missing = [e.get("unit") or e.get("src", "?") for e in entries
               if not e.get("compiler")
               or (str(e.get("compiler")) != "as" and not e.get("flags"))]
    # A REGISTERED post_after IS PART OF THE RECIPE. install_units writes
    # config/GF7E01/unit_post_after.json for steps that must run AFTER the build's own post chain
    # (sym_dedup after link_alias, w_sym_bind_fix for a LOCAL UND reference). A row regenerated
    # from a measurement database carries only `post`, so submitting it --force REPLACED the
    # hand-built link-fix rows and main:OS went back to "multiply-defined __OSVersion" three
    # waves running: the recipe that made it link was silently dropped by the submitter, not by
    # the installer. Re-attach it here, at the one boundary every submission crosses.
    try:
        import json as _json  # noqa: PLC0415
        _pa = _json.loads((ROOT / "config" / "GF7E01" / "unit_post_after.json").read_text())
    except Exception:  # noqa: BLE001 - no registry, nothing to preserve
        _pa = {}
    if _pa:
        for e in entries:
            unit = str(e.get("unit") or e.get("cluster") or e.get("name") or "")
            stem = unit.rpartition(":")[2] or unit
            known = _pa.get(stem) or _pa.get(unit)
            if known and not e.get("post_after"):
                e["post_after"] = known
                print(f"submit: re-attached the registered post_after chain to {unit} "
                      f"(it is part of the unit's recipe)", file=sys.stderr)
    # A manifest whose post still carries the tool doc's placeholders is a TEMPLATE, not a
    # command: `/bin/sh: -c: line 1: ... w_ins_word_fix.py <obj> <retail> --max-ins 13` failed the
    # whole batch after it had verified (main:fn_801AEEC0). The shell treats `<obj>` as a
    # redirect, so the failure is confusing rather than diagnostic, and it costs a full rebuild.
    templated = []
    for e in entries:
        post = e.get("post")
        if isinstance(post, str) and ("<obj>" in post or "<retail>" in post
                                      or "<candidate" in post):
            templated.append((e.get("unit") or e.get("src", "?"),
                              "<obj>/<retail> placeholder in post"))
    if templated:
        raise SystemExit(
            "submit: refusing a manifest whose post commands still contain the doc placeholders - "
            "the shell reads `<obj>` as a redirection, so the batch verifies and then dies.\n  "
            "offending: " + ", ".join(f"{u}: {w}" for u, w in templated[:8])
            + "\n  write the real build/GF7E01/src/<unit>.o and build/GF7E01/obj/<unit>.o paths.")
    if missing:
        raise SystemExit(
            "submit: refusing a manifest whose entries carry no compiler/flags - the "
            "measurement cannot be reproduced by the installer.\n  missing on: "
            + ", ".join(str(m) for m in missing[:10])
            + (f" (+{len(missing) - 10} more)" if len(missing) > 10 else "")
            + "\n  add \"compiler\": \"GC/1.3\" and the exact \"flags\" list that "
              "unit_sections accepted.")
    # A transcribed `asm void f(){ nofralloc ... }` block reproduces the bytes without
    # reconstructing the source, so it is not a decompilation. The installer refuses such a
    # unit unless the block is on the curated allow-list - and the way around that is to add
    # the unit to the allow-list, which is what happened once: 68 transcribed units were
    # installed that way and inflated the score by 226,624 B before being reverted. The rule
    # belongs here, at the submission, before any wave can build on it.
    from faithful import reject_reason  # noqa: PLC0415 - one rule, provenance
    offending = []
    for e in entries:
        src = Path(e.get("src", ""))
        if not src.is_file() or src.suffix.lower() not in (".c", ".cp", ".cpp", ".cc"):
            continue
        text = src.read_text(errors="replace")
        why = reject_reason(text, e.get("unit", ""))
        if why:
            offending.append(f"{e.get('unit', '')}: {why}")
    if offending:
        # DROP, do not veto the wave. One transcription in a 14-row manifest refused the whole
        # submission (SUBMIT_EXIT=1), so thirteen installable rows never reached the queue and
        # the drain reported "nothing pending" - the failure looked like an empty wave. The rule
        # still bans the offending bodies; it just must not take the others down with it.
        for line in offending:
            print(f"submit: dropping {line} - a transcription is not a reconstruction",
                  file=sys.stderr)
        entries = [e for e in entries
                   if not any(line.startswith(str(e.get("unit", "")) + ":") for line in offending)]
        if not entries:
            raise SystemExit("submit: every entry is an unproven asm transcription - write C, or "
                             "bring proof the original was hand-written assembly.")
    # THE IMAGE SCREEN, AT SUBMISSION.  A unit can pass every per-unit check (sections,
    # relocations, symtab) and still fail to reproduce the linked artifact: two units in one
    # drain differed from retail only in four REL relocation-record fields (0x44 vs 0x3C, i.e.
    # a symbol 8 bytes off), same file size, all unit gates green.  The drain screens for this
    # (link_screen) but only AFTER the unit is queued, so the wave learns minutes later and the
    # drain churns.  Screening here moves the failure to the submitter, where the fix is.
    if screen:
        import link_screen as _LS  # noqa: PLC0415 - only paid when a manifest is submitted
        before = [dict(e) for e in entries]
        kept = _LS.screen_entries([dict(e) for e in before])
        kept_ids = {(e.get("unit") or e.get("cluster") or e.get("name")) for e in kept}
        dropped = [e for e in before
                   if (e.get("unit") or e.get("cluster") or e.get("name")) not in kept_ids]
        for e in dropped:
            unit = e.get("unit") or e.get("cluster") or e.get("name")
            why = _LS.LAST_ERRORS.get(unit) or "image hash differs"
            if "NOT-ATTRIBUTABLE" in why:
                # The screen rebuilt the image and the differing bytes are not inside this
                # unit: the TREE moved (uncommitted config/recipe or another agent's staged
                # work), not the candidate.  Refusing here would reject every submission for
                # a reason the submitter cannot fix, so keep the unit and say so.
                print(f"  image screen: {unit} NOT screened (tree not at its green baseline; "
                      f"the image moved outside the unit): {why[:160]}", flush=True)
                kept.append(e)
            else:
                print(f"  image screen: {unit} refused: {why}", flush=True)
        if dropped:
            entries = kept
        if not entries:
            raise SystemExit("submit: no entry reproduces the image hash - nothing queued; "
                             "see the refusal above for what moved")
    # The claim is the unit of submission too, not just of dispatch: a body that another lane
    # holds a live lease on cannot be filed without saying who is submitting it (or forcing).
    # Expired leases never block - a lane that outlived its lease may still submit.
    try:
        sys.path.insert(0, str(ROOT / "tools" / "mcp"))
        import handlers.protofast as PF  # noqa: PLC0415
        conflicts = []
        for e in entries:
            unit = e.get("unit") or ""
            if ":" not in unit:
                unit = f"{e.get('module', 'main')}:{unit}"
            got = PF.lane_claim([], lane or "", ttl_minutes=0) if False else None
            held = PF.lane_claims()
            row = next((r for r in held["claims"] if r["unit"] == unit), None)
            if not row:
                continue
            if row["verdict"] != "expired" and row["lane"] != lane:
                conflicts.append(f"{unit} held by {row['lane']} ({row['verdict']}, "
                                 f"fence {row['fence']})")
            elif row["lane"] == lane:
                e["fence"] = row["fence"]
        if conflicts and not force:
            raise SystemExit(
                "submit: refusing units another lane holds a live lease on - pass "
                "--lane <your lane> (and claim them) or --force if the lease is stale.\n  "
                + "\n  ".join(conflicts[:8])
                + (f"\n  (+{len(conflicts) - 8} more)" if len(conflicts) > 8 else ""))
        for line in conflicts:
            print(f"  lane: {line} (forced)", flush=True)
    except SystemExit:
        raise
    except Exception as exc:  # noqa: BLE001 - the guard must not break submitting
        print(f"  lane guard skipped: {type(exc).__name__}: {exc}", flush=True)
    pinned = PENDING / "src"
    pinned.mkdir(parents=True, exist_ok=True)
    for e in entries:
        src = Path(e["src"])
        if not src.is_file():
            continue  # the drain reports a missing source with the unit's name
        digest = hashlib.sha1(src.read_bytes()).hexdigest()[:10]
        copy = pinned / f"{digest}-{src.name}"
        if not copy.is_file():
            shutil.copyfile(src, copy)
        e["origin"] = str(src)
        e["src"] = str(copy)
    # Drop entries this queue already holds with the same bytes. Waves resubmit each other's work
    # constantly - one wave's 45-unit delivery was 100% duplicates of units queued up to five times
    # already - and each copy costs a preflight measurement plus a line in every later audit. A
    # *different* source for the same unit is kept, because newest-wins is how a repair supersedes
    # an earlier attempt.
    def _rec_key(e: dict) -> tuple:
        # Key on the UNIT, not on the pinned source copy: every submission copies its body to
        # PENDING/src/<digest>-<name>, so the filename always differs and a stale entry for the
        # same unit could never be superseded. The queue holds at most one entry per unit.
        unit = e.get("unit", "")
        key = unit if ":" in unit else f"{e.get('module', 'main')}:{unit}"
        return (key,)

    def _recipe(e: dict) -> tuple:
        return (e.get("post") or "", e.get("compiler") or "",
                tuple(e.get("flags") or []))

    # An entry is a duplicate only when it is the SAME RECIPE too. A resubmission that fixes a
    # broken post was previously dropped as "already queued" because the source bytes matched,
    # so the stale entry (post="reg_split", a shell command that does not exist) kept failing
    # while the corrected manifest never reached the queue. Newest wins for the same unit.
    seen: dict[tuple, tuple] = {}
    for old in PENDING.glob("*.json"):
        try:
            data = json.loads(old.read_text())
        except (OSError, ValueError):
            continue
        for e in data:
            k = _rec_key(e)
            if k[0]:
                seen[k] = _recipe(e)
    unique = []
    replaced = 0
    drop_from: dict[Path, set[tuple]] = {}
    for e in entries:
        k = _rec_key(e)
        recipes = {rk: rv for rk, rv in ((kk, vv) for kk, vv in seen.items() if kk[0] == k[0])}
        if k in seen and seen[k] == _recipe(e):
            continue
        if recipes:
            # same unit queued with a different recipe: the new one supersedes it
            replaced += 1
            for old in PENDING.glob("*.json"):
                try:
                    data = json.loads(old.read_text())
                except (OSError, ValueError):
                    continue
                hit = [x for x in data if _rec_key(x)[0] == k[0]]
                if hit:
                    drop_from.setdefault(old, set()).update(_rec_key(x) for x in hit)
        unique.append(e)
    duplicates = len(entries) - len(unique)
    entries = unique
    # Rewrite the files that held superseded entries, then delete any that became empty.
    for old, keys in drop_from.items():
        try:
            data = json.loads(old.read_text())
        except (OSError, ValueError):
            continue
        rest = [x for x in data if _rec_key(x) not in keys]
        if rest:
            old.write_text(json.dumps(rest, indent=1) + "\n")
        else:
            old.unlink(missing_ok=True)
    if not entries:
        return {"queued": None, "units": 0, "already_queued": duplicates,
                "replaced": replaced}
    PENDING.mkdir(parents=True, exist_ok=True)
    stamp = time.strftime("%Y%m%d-%H%M%S")
    name = f"{stamp}-{wave or path.stem}.json"
    (PENDING / name).write_text(json.dumps(entries, indent=1) + "\n")
    # Commit on the same connection: `_conn().execute(...)` created a throw-away connection and
    # nothing committed it, so every submission was rolled back and --status showed only the
    # drains. A wave could not tell whether its manifest had been received.
    conn = _conn()
    conn.execute("insert into integration values (?,?,?,?,?,?,?)",
                 (time.time(), wave, str(path), len(entries), 0, "submitted", name))
    conn.commit()
    return {"queued": str(PENDING / name), "units": len(entries),
            "already_queued": duplicates, "replaced": replaced}


def pending() -> list[Path]:
    return sorted(PENDING.glob("*.json")) if PENDING.is_dir() else []


def status() -> dict:
    conn = _conn()
    rows = [dict(zip(("wave", "units", "installed", "verdict"), r)) for r in
            conn.execute("select wave, units, installed, verdict from integration "
                         "order by ts desc limit 20")]
    return {"pending_files": [p.name for p in pending()], "recent": rows}


def merge() -> tuple[list[dict], list[dict], dict[str, list[str]]]:
    """One entry per unit, plus the provenance of every unit that was claimed twice."""
    merged: dict[tuple[str, str], dict] = {}
    provenance: dict[str, list[str]] = {}
    conflicts = []
    # Newest submission wins a conflict. First-come was wrong: a later wave has usually
    # re-worked the body (and the earlier one is often a stale backup path), so keeping the
    # oldest silently installed the worse source - 39 such pairs in one batch.
    # Sort by mtime AND name. A wave that re-pins sources copies files, and every pending manifest
    # then carries the same mtime; with mtime alone the "newest wins" rule becomes arbitrary and a
    # fresh submission can lose to a stale entry measured with the wrong flags. The manifest name
    # carries a second-resolution timestamp, so it is a reliable tie-break.
    for path in sorted(pending(), key=lambda p: (p.stat().st_mtime, p.name)):
        try:
            entries = _valid(json.loads(path.read_text()))
        except (OSError, ValueError):
            # A second drain (or the operator) can file/rename a pending file between the glob
            # and the read; a vanished manifest is not a broken one. Measured: two drains
            # started seconds apart, one crashed with FileNotFoundError on the other's file.
            continue
        for e in entries:
            key = (e.get("module", "main"), e["unit"])
            tag = f"{path.name}:{e.get('src')}"
            provenance.setdefault(e["unit"], []).append(tag)
            if key in merged and Path(merged[key]["src"]).resolve() != Path(e["src"]).resolve():
                conflicts.append({"unit": e["unit"], "kept": e["src"],
                                  "dropped": merged[key]["src"], "from": path.name})
            merged[key] = e
    return list(merged.values()), conflicts, provenance


def _unit_symbols(module: str, unit: str) -> set[str]:
    conn = _conn()
    rows = conn.execute("SELECT name FROM function WHERE module=? AND unit=?", (module, unit))
    names = {r[0] for r in rows}
    names.add(unit.split(":")[-1])
    return names


def _defines(obj: str, wanted: set[str]) -> bool:
    """Does this object define any symbol the split assigns to the unit?

    Text equality is not enough: an SDK-derived source can reproduce retail's bytes while
    defining `GXSetTevSwapModeTable` where the split expects `fn_8015B0F4`, and the link
    then fails with `undefined: 'fn_8015B0F4'` after the unit was accepted. Three units
    inside one batch were exactly that.
    """
    nm = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
    if not nm.is_file() or not Path(obj).is_file():
        return True
    import subprocess  # noqa: PLC0415
    out = subprocess.run([str(nm), "--defined-only", obj], capture_output=True, text=True).stdout
    have = {line.split()[-1] for line in out.splitlines() if line.split()}
    return bool(have & wanted)


def preflight(entries: list[dict], jobs: int = 4) -> tuple[list[dict], list[dict]]:
    """Re-verify every entry against the retail object before it can reach the gate.

    A wave submits what it believes is clean, but a stale entry (a source that has since
    changed, a unit that is already matched, a manifest whose path is a backup from an
    earlier attempt) turns the install into a bisect over a 226-entry batch, and each
    bisect step is a whole-image link. On a host where a link takes 25 minutes that is
    hours of nothing. Scoring is cheap, so the integrator checks first and installs only
    what it has just measured to be exact.
    """
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from concurrent.futures import ThreadPoolExecutor  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    # A unit can be refused by name, with a reason, so a known-bad source does not come back on
    # every drain and cost a bisect. config/GF7E01/unit_deny.json is operator-owned.
    try:
        import json as _json  # noqa: PLC0415
        deny = _json.loads((ROOT / "config" / "GF7E01" / "unit_deny.json").read_text())
    except (OSError, ValueError):
        deny = {}

    # What is already installed, so a queue that still lists it is skipped instead of compiled and
    # gated. 415 of 1,935 pending entries after one drain were re-submissions of matched units;
    # each cost a compile, a link and a gate to change nothing, and the drain looked busy while
    # its unit count stood still.
    import sqlite3 as _sq  # noqa: PLC0415
    _installed: dict[str, str] = {}
    try:
        _db = ROOT / "scratch" / "data" / "project.db"
        _c = _sq.connect(f"file:{_db}?mode=ro", uri=True)
        for m, n, cp in _c.execute(
                "SELECT module, name, c_path FROM unit WHERE status='matched' AND c_path IS NOT NULL"):
            _installed[f"{m}:{n}"] = cp
        _c.close()
    except Exception:  # noqa: BLE001
        _installed = {}

    def one(entry: dict) -> tuple[dict, bool, str]:
        # A manifest may name the unit bare ("fn_8015B0F4") or qualified ("main:fn_...");
        # both forms appear in this project's waves, and prefixing a qualified name produced
        # "main:main:..." which every preflight then rejected.
        unit = entry["unit"] if ":" in entry["unit"] else \
            f"{entry.get('module', 'main')}:{entry['unit']}"
        # A joined-TU entry names its TU with `cluster`/`units` and, after the join, the unit
        # takes the FIRST MEMBER's name - normally a member that is already installed. The
        # "already matched" shortcuts below then dropped the whole join in preflight, so a
        # proven joined TU never reached the installer (measured: tuBatch1 reported installed
        # while the split was untouched). A join is still needed while ANY member is open.
        is_join = bool(entry.get("cluster") or entry.get("units"))
        join_open = False
        if is_join:
            mem = list(entry.get("units") or [])
            if not mem and entry.get("cluster"):
                try:
                    import tu_join as _tj  # noqa: PLC0415
                    mem = _tj.cluster_members(entry["cluster"])
                except Exception:  # noqa: BLE001
                    mem = []
            join_open = any((m if ":" in m else f"{entry.get('module', 'main')}:{m}")
                            not in _installed for m in mem)
        if unit in deny or unit.rpartition(":")[2] in deny:
            return entry, False, f"denied: {deny.get(unit) or deny.get(unit.rpartition(':')[2])}"
        if unit in _installed and not join_open:
            # A matched unit is installed work. Re-staging it can only be a no-op or a
            # regression, and the queue accumulates these: 415 of 1,935 entries after one drain
            # were re-submissions of matched units, each costing a compile, a link and a gate to
            # change nothing. Replacing a matched unit is a deliberate operator action (unstage
            # it first), not something a drain should discover from a stale manifest.
            return entry, False, "already matched (stale queue entry)"
        # The drain does NOT re-measure here. install_units.verify already compiles every unit and
        # refuses anything that is not 100% + reloc_equal + section-equal, before it stages a build
        # - and it does that with the registered recipe, the registered post and the whole post
        # chain. Measuring a second time with a slightly different path made this preflight
        # stricter than the installer: it called 766 of 818 entries unclean, while a direct run of
        # 25 of those same entries installed 21 of them. That disagreement is what kept the queue
        # full and the scoreboard flat. Only the cheap disqualifiers stay here.
        if not Path(entry["src"]).is_file():
            return entry, False, "source missing"
        if join_open:
            return entry, True, "queued for install verification (joined TU)"
        try:
            import sqlite3 as _sq2  # noqa: PLC0415
            _c2 = _sq2.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
            row = _c2.execute("SELECT status FROM unit WHERE module=? AND name=?",
                              (unit.split(":")[0], unit.split(":")[-1])).fetchone()
            _c2.close()
            if row and row[0] == "matched":
                return entry, False, "already matched (stale queue entry)"
        except Exception:  # noqa: BLE001
            pass
        return entry, True, "queued for install verification"
        try:
            out = prepare_candidate(unit, entry["src"], entry.get("compiler"),
                                    entry.get("flags"), entry.get("post") or "")
        except Exception as exc:  # noqa: BLE001 - a bad entry is data, not a crash
            return entry, False, f"{type(exc).__name__}: {exc}"
        if not out.get("built"):
            return entry, False, (out.get("error") or "does not compile").strip().splitlines()[-1:]
        score = out["score"]
        ok = bool(score.get("ok"))
        if ok:
            module = unit.split(":")[0]
            wanted = _unit_symbols(module, unit.split(":")[-1])
            if not _defines(out.get("obj", ""), wanted):
                return entry, False, "defines none of the unit's symbols (name mismatch)"
        return entry, ok, f"{score.get('pct'):.2f}%"

    clean, dropped = [], []
    with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        for entry, ok, note in pool.map(one, entries):
            (clean if ok else dropped).append({**entry, "preflight": note})
    return clean, dropped


STATUS = QUEUE / "status.json"


def _status(**fields) -> None:
    """A file anyone can read at any moment: what the drain is doing right now.

    The operator should not have to wait for a chunk to end, or read a log, to know
    whether the install passed, failed or hung. Every event writes the phase, the
    counters, the last line the installer printed and how long it has been silent.
    """
    try:
        prev = json.loads(STATUS.read_text())
    except (OSError, json.JSONDecodeError):
        prev = {}
    prev.update(fields)
    prev["ts"] = time.strftime("%H:%M:%S")
    QUEUE.mkdir(parents=True, exist_ok=True)
    STATUS.write_text(json.dumps(prev, indent=1) + "\n")


def _group_cpu(pgid: int) -> float | None:
    """CPU seconds burned by every process in this process group (None if unreadable)."""
    total = None
    try:
        for p in Path("/proc").iterdir():
            if not p.name.isdigit():
                continue
            try:
                fields = (p / "stat").read_text().rsplit(") ", 1)[-1].split()
                if int(fields[2]) != pgid:      # pgrp is field 5 of stat
                    continue
                total = (total or 0.0) + (int(fields[11]) + int(fields[12])) / 100.0
            except (OSError, IndexError, ValueError):
                continue
    except OSError:
        return None
    return total


def _stop_group(proc: subprocess.Popen, grace: float = 30.0) -> None:
    """SIGINT (so ninja flushes .ninja_deps), then SIGKILL the whole group."""
    import signal  # noqa: PLC0415
    for sig, wait in ((signal.SIGINT, grace), (signal.SIGKILL, 10.0)):
        try:
            os.killpg(proc.pid, sig)
        except OSError:
            pass
        try:
            proc.wait(timeout=wait)
            return
        except subprocess.TimeoutExpired:
            continue


def canonical_unit_key(unit: str, module: str | None = None) -> str:
    """`module:stem` from either spelling. A bare stem is qualified by its module (main)."""
    if ":" in unit:
        m, _, n = unit.rpartition(":")
        return f"{m or 'main'}:{n}"
    return f"{module or 'main'}:{unit}"


def matched_keys() -> set[str]:
    """`module:name` for every unit already installed.

    A manifest is rewritten after a drain to keep only the units that did not install, but the
    filter was `key not in hit` - and `hit` only holds units installed *by that drain*. An entry
    whose unit had already landed was therefore kept forever: 115 pending manifests held 469
    entries over 217 distinct units, of which 210 were already matched, so every drain dropped
    almost all of them in preflight (a compile, a link and a gate to change nothing) and the
    queue looked one hundred entries deep while only seven units were actually open.
    """
    import sqlite3 as _sq  # noqa: PLC0415

    try:
        c = _sq.connect(f"file:{ROOT / 'scratch' / 'data' / 'project.db'}?mode=ro", uri=True)
        try:
            return {f"{m}:{n}" for m, n in c.execute(
                "SELECT module, name FROM unit WHERE status='matched'")}
        finally:
            c.close()
    except Exception:  # noqa: BLE001 - no database means nothing known to be matched
        return set()


def known_keys() -> set[str]:
    """`module:name` for every unit the split currently defines.

    The counterpart to matched_keys(): a manifest can name a unit the split no longer has
    (`fn_80159928` was merged into `tu_80159928`, and six manifests still carried it). verify()
    refuses such an entry with "no such unit in the current split", so it can never install -
    but it was never dropped either, and every drain re-attempted it.
    """
    import sqlite3 as _sq  # noqa: PLC0415

    try:
        c = _sq.connect(f"file:{ROOT / 'scratch' / 'data' / 'project.db'}?mode=ro", uri=True)
        try:
            return {f"{m}:{n}" for m, n in c.execute("SELECT module, name FROM unit")}
        finally:
            c.close()
    except Exception:  # noqa: BLE001 - no database means nothing known to be defined
        return set()


def prune_pending() -> dict:
    """Drop entries whose unit is already matched or no longer exists in the split.

    Runs on its own (`--prune`) and as part of every drain, so the pending set is the set of
    units that still need work rather than an archive of every submission ever made.
    """
    matched = matched_keys()
    known = known_keys()
    files = pending()
    removed = unknown = kept = 0
    retired: list[str] = []
    rewritten: list[str] = []
    for path in files:
        try:
            entries = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        if not isinstance(entries, list):
            continue
        keep = []
        for e in entries:
            # A joined-TU entry names its TU with `cluster` (or `units`), and after the join
            # the unit takes the FIRST MEMBER's name - which is normally a member that is
            # already installed. Pruning on that key retired the whole entry as "already
            # matched" before the installer ever saw it, so `install_units --prove` said OK
            # and the drain silently did nothing (measured on main:auto_fn_800B1088_text).
            # A join is still needed while ANY member is open.
            if e.get("cluster") or e.get("units"):
                mem = list(e.get("units") or [])
                if not mem and e.get("cluster"):
                    try:
                        import tu_join as _tj  # noqa: PLC0415
                        mem = _tj.cluster_members(e["cluster"])
                    except Exception:  # noqa: BLE001 - unknown cluster: fall through
                        mem = []
                mem = [m if ":" in m else canonical_unit_key(m, e.get("module")) for m in mem]
                if mem and any(m not in matched for m in mem) and \
                        (not known or all(m in known for m in mem)):
                    keep.append(e)
                else:
                    removed += 1
                continue
            key = canonical_unit_key(e.get("unit", ""), e.get("module"))
            if key in matched:
                removed += 1
            elif known and key not in known:
                unknown += 1
            else:
                keep.append(e)
        kept += len(keep)
        if not keep:
            DONE.mkdir(parents=True, exist_ok=True)
            path.rename(DONE / path.name)
            retired.append(path.name)
        elif len(keep) != len(entries):
            path.write_text(json.dumps(keep, indent=1) + "\n")
            rewritten.append(path.name)
    return {"pending_files": len(files), "entries_removed": removed,
            "unknown_removed": unknown, "entries_kept": kept,
            "retired": len(retired), "rewritten": len(rewritten),
            "retired_examples": retired[:5]}


def file_units(provenance: dict[str, list[str]],
               ok_units: set[str] | None = None) -> dict[str, list[str]]:
    """manifest file name -> qualified unit keys.

    The installer reports `  installed m4:fn_4_1FC0`; a manifest entry is usually the bare
    stem. Comparing them directly meant `hit` was always empty, so every wave's
    `integration.installed` was 0 even when the units landed.
    """
    ok = set(ok_units or ())
    out: dict[str, list[str]] = {}
    for unit, tags in provenance.items():
        key = unit if ":" in unit else canonical_unit_key(unit)
        if ":" not in unit:
            hits = [k for k in ok if k.rpartition(":")[2] == unit]
            if len(hits) == 1:
                key = hits[0]
        for tag in tags:
            out.setdefault(tag.split(":")[0], []).append(key)
    return out


def _install_batch(entries: list[dict], gate: bool = True, stall: int = 900,
                   wave: str = "") -> dict:
    """Run the installer on one batch and return a verdict, not just a log tail.

    A batch that stages nothing has failed even when the installer exits 0: the process
    "succeeded" while every unit in it was dropped, and the only trace was a tail of
    `drop <unit>: <reason>` lines that nothing counted. Two drained chunks once installed
    0 and 1 units out of 63 and reported `rc=0`, which is exactly the quiet failure the
    project's rules forbid.
    """
    BATCH.write_text(json.dumps(entries, indent=1) + "\n")
    token = os.urandom(12).hex()
    TOKEN = QUEUE / "token"
    QUEUE.mkdir(parents=True, exist_ok=True)
    TOKEN.write_text(token)
    env = dict(os.environ)
    if not gate:
        env["SFA_SKIP_GATE"] = "1"
    # Streamed, not captured: the install must say what it is doing while it does it, and
    # a silent process for `stall` seconds is a hang we can name, not a timeout we discover
    # twenty minutes later. The previous version buffered everything until exit, which is how
    # two chunks of 63 units reported rc=0 having installed nothing.
    # Its own session: a stall kill must stop the installer *and* the ninja it started.
    # Killing only the installer leaves an orphan ninja appending to .ninja_deps while the
    # next chunk starts a second one, and two writers desynchronise the log's path ids -
    # after which every build on this tree is a full 4,209-object rebuild.
    proc = subprocess.Popen(
        [sys.executable, "tools/install_units.py", "--manifest", str(BATCH),
         "--apply", "--token", token, "--wave", wave or "drain"],
        cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
        bufsize=1, env=env, start_new_session=True)
    lines: _queue.Queue = _queue.Queue()

    def _pump() -> None:
        assert proc.stdout is not None
        for raw in proc.stdout:
            lines.put(raw.rstrip("\n"))
        lines.put(None)

    threading.Thread(target=_pump, daemon=True).start()
    # 900 s, not 300: the installer now relays the build's own progress lines, so silence really
    # does mean hung - but a single mwcc on a large unit can still be quiet for a couple of
    # minutes, and killing a build truncates .ninja_deps and forces a 4,285-edge rebuild.
    out: list[str] = []
    last = time.time()
    hung = False
    cpu_seen = _group_cpu(proc.pid)
    try:
        while True:
            try:
                line = lines.get(timeout=1.0)
            except _queue.Empty:
                # Silence is not the same as a hang: a whole-image mwldeppc link prints
                # nothing for minutes, and the old guard killed it at 900 s (and left its
                # ninja running). Only call it hung when the process group has burned no CPU
                # either.
                now_cpu = _group_cpu(proc.pid)
                if now_cpu is not None and cpu_seen is not None and now_cpu > cpu_seen + 0.5:
                    cpu_seen = now_cpu
                    last = time.time()
                elif time.time() - last > stall:
                    hung = True
                    _stop_group(proc)
                    break
                continue
            if line is None:
                break
            out.append(line)
            last = time.time()
            print("    " + line, flush=True)
            _status(phase="chunk", last_event=line, silent_s=0,
                    chunks_done=out.count("installed "))
        proc.wait()
        rc = proc.returncode
    finally:
        TOKEN.unlink(missing_ok=True)
    if hung:
        message = f"installer produced no output for {stall}s -> killed (hang, not slowness)"
        print("    " + message, flush=True)
        out.append(message)
        rc = -9
    installed = 0
    installed_units: list[str] = []
    drops: list[str] = []
    for line in out:
        stripped = line.strip()
        if line.startswith("installed "):
            try:
                installed = int(line.split()[1])
            except (IndexError, ValueError):
                pass
        elif stripped.startswith("installed "):
            # Two shapes share the prefix: the batch count ("installed 3 unit(s), 0 rejected")
            # and the per-unit line install_recursive prints ("installed m4:fn_8_X"). The unit
            # line is the only record of WHICH unit, and its second token is not a number.
            parts = stripped.split()
            if len(parts) >= 2 and parts[1].isdigit():
                # The batch count is INDENTED ("  installed 3 unit(s), 0 rejected by the gate"),
                # so the startswith check above never saw it and every chunk reported
                # installed=0 while the units were in the tree.
                try:
                    installed = int(parts[1])
                except ValueError:
                    pass
            elif len(parts) >= 2:
                installed_units.append(parts[1])
        elif stripped.startswith("drop ") or stripped.startswith("skipped "):
            drops.append(stripped)
    return {"installed": installed, "installed_units": installed_units, "rc": rc,
            "drops": drops, "hung": hung, "queued": len(entries),
            "tail": "\n".join(out[-200:])}


_STALE_LOCK_S = float(os.environ.get("SFA_STALE_DRAIN_LOCK_S") or 900)


def _children(pid: int) -> list[int]:
    out = []
    try:
        for entry in os.listdir("/proc"):
            if not entry.isdigit():
                continue
            try:
                stat = Path(f"/proc/{entry}/stat").read_text()
            except OSError:
                continue
            # comm may contain spaces/parens; ppid is the field after the last ')'.
            tail = stat.rsplit(")", 1)[-1].split()
            if len(tail) > 1 and tail[1] == str(pid):
                out.append(int(entry))
    except OSError:
        pass
    return out


def _has_build_child(pid: int) -> bool:
    """True when any descendant is a link/build process (the lock is doing work)."""
    stack, seen = [pid], set()
    while stack:
        cur = stack.pop()
        if cur in seen:
            continue
        seen.add(cur)
        stack.extend(_children(cur))
    for p_ in seen:
        if p_ == pid:
            continue
        try:
            cmd = Path(f"/proc/{p_}/cmdline").read_bytes().replace(b"\0", b" ").decode(
                errors="replace")
        except OSError:
            continue
        if any(t in cmd for t in ("link_screen", "ninja", "build_tree", "mwcc",
                                  "powerpc-eabi-ld")):
            return True
    return False


def _drain_lock():
    """Refuse a second concurrent drain.

    Two drains share one build tree, one pending queue and one gate image. They were started
    together by the orchestrator once and the second one's build raced the first one's: the
    gate reported four failed images and one run installed 4 units while the other rolled back,
    so the record and the tree disagreed for the length of both runs. The lock is an O_EXCL
    file holding the owner pid; a stale owner (dead process) is reclaimed rather than blocking
    forever.
    """
    QUEUE.mkdir(parents=True, exist_ok=True)
    path = QUEUE / "drain.lock"
    deadline = time.time() + 1800
    while True:
        try:
            fd = os.open(path, os.O_CREAT | os.O_EXCL | os.O_WRONLY, 0o644)
        except FileExistsError:
            try:
                owner = int(path.read_text().strip() or 0)
            except (OSError, ValueError):
                owner = 0
            alive = owner > 0 and Path(f"/proc/{owner}").exists()
            if alive and owner != os.getpid():
                # A `link_screen` holds this lock while it rebuilds the image; that is a
                # short, read-mostly operation and a drain should WAIT for it rather than
                # refuse and leave submitted work stranded. A second drain still refuses.
                try:
                    cmd = (Path(f"/proc/{owner}/cmdline").read_bytes()
                           .replace(b"\0", b" ").decode(errors="replace"))
                except OSError:
                    cmd = ""
                if "link_screen" in cmd and time.time() < deadline:
                    print(f"  drain waiting for link_screen (pid {owner}) to finish",
                          flush=True)
                    time.sleep(5)
                    continue
                # A lock whose owner is alive but is neither a drain nor a link_screen is
                # reclaimed ONLY when the cmdline names the MCP server: a tool call took the
                # lock and its worker thread died/was cancelled, so the server process (which
                # lives for hours) inherits the pid. Measured: a server.py pid held drain.lock
                # for 14 minutes. Any other live owner - a shell, an unrelated python, pid 1 -
                # is treated as a real drain and refused: the old rule reclaimed every live
                # owner it did not recognise, so the "single writer" lock let a second drain
                # in behind an unknown process.
                if "server.py" in cmd and "mcp" in cmd:
                    path.unlink(missing_ok=True)
                    continue
                # A wedged MCP JOB (jobmain) holds this lock for as long as its job lives, with
                # no build child at all; one such job blocked every lane's image proof for
                # 12-25 minutes (defects #233/#244). Reclaim a jobmain-owned lock once it is
                # old and has NO link_screen/ninja/build_tree descendant - the work that would
                # need the lock is not running. A real drain (integrate/land_manifest) is never
                # covered by this rule.
                if "jobmain" in cmd:
                    age = time.time() - path.stat().st_mtime
                    if age > _STALE_LOCK_S and not _has_build_child(owner):
                        print(f"  reclaiming drain.lock: job pid {owner} held it {age:.0f}s "
                              f"with no build child (stalled image proof)", flush=True)
                        path.unlink(missing_ok=True)
                        continue
                raise SystemExit(
                    f"refused: a drain is already running (pid {owner}); "
                    f"the queue is single-writer. Wait for it to finish."
                    + (f" (owner cmdline: {cmd.strip()[:120]})" if cmd.strip() else ""))
            path.unlink(missing_ok=True)  # stale lock from a dead process
            continue
        os.write(fd, str(os.getpid()).encode())
        os.close(fd)
        return path


def drain(keep: bool = False, chunk: int = 15, gate: bool = True,
          gate_each: bool = False, no_screen: bool = False,
          keep_going: bool = False) -> dict:
    """Install everything pending as one batch, then file each submission."""
    # The installer child holds build/scratch/install.lock for the whole batch, and this
    # process may measure a candidate while that child is running. handlers.lanes makes every
    # OTHER process wait for that lock; the drain must not wait on its own child.
    os.environ.setdefault("SFA_DRAIN", "1")
    lock = _drain_lock()
    try:
        return _drain_locked(keep=keep, chunk=chunk, gate=gate, gate_each=gate_each,
                             no_screen=no_screen, keep_going=keep_going)
    finally:
        lock.unlink(missing_ok=True)


def _drain_locked(keep: bool = False, chunk: int = 15, gate: bool = True,
                  gate_each: bool = False, no_screen: bool = False,
                  keep_going: bool = False) -> dict:
    """Install everything pending as one batch, then file each submission."""
    # A stopped process keeps its sqlite connection open and its write lock with it, and sqlite
    # answers "database is locked" without naming the owner. That is how a SIGSTOPped sweep2.py
    # blocked every measurement for 53 minutes while /proc/locks showed nothing on the file.
    # A stopped process writes nothing and will never release the lock: clear it here, by name.
    guard = subprocess.run([sys.executable, "tools/db_guard.py", "--kill-stopped"],
                           cwd=ROOT, capture_output=True, text=True)
    for line in (guard.stdout or "").splitlines():
        print("  " + line, flush=True)
    # Fail fast if a MATCHED unit's source no longer reproduces its object. The gate hashes the
    # objects on disk, so a stale-but-correct object keeps it green while the next module build
    # (every .rel is a makerel off main.elf) re-links a wrong image and rejects every unit in
    # the chunk. Measured 2026-11-08: one such unit blocked all installs for an hour.
    # A dead lane must not keep a unit for its whole lease: free expired leases before the
    # drain does anything, and say so. The holder is told by lane_notice on its next call.
    try:
        sys.path.insert(0, str(ROOT / "tools" / "mcp"))
        import handlers.protofast as _PF  # noqa: PLC0415
        reaped = _PF.lane_reap()
        if reaped["count"]:
            print(f"  lane_reap: released {reaped['count']} expired lease(s): "
                  f"{', '.join(reaped['released'][:6])}", flush=True)
    except Exception as exc:  # noqa: BLE001 - reaping must never block a drain
        print(f"  lane_reap skipped: {type(exc).__name__}: {exc}", flush=True)
    # A dirty MATCHED unit blocks the drain - except when the pending queue is about to
    # replace that very unit: its source is the broken one the batch fixes. Without this,
    # a unit whose source was corrupted by an earlier experiment cannot be repaired by
    # installing the correct body, because the check that exists to protect it refuses first.
    pending_units: set[str] = set()
    for entry in pending():
        try:
            data = json.loads(entry.read_text())
        except (OSError, ValueError):
            continue
        rows = data if isinstance(data, list) else (data.get("units") or [])
        for row in rows:
            if isinstance(row, dict) and row.get("unit"):
                pending_units.add(row["unit"])
    bc = subprocess.run([sys.executable, "tools/build_check.py", "--quiet",
                         "--ignore", ",".join(sorted(u for u in pending_units if u))],
                        cwd=ROOT, capture_output=True, text=True)
    if bc.returncode != 0:
        detail = subprocess.run([sys.executable, "tools/build_check.py",
                                 "--ignore", ",".join(sorted(u for u in pending_units if u))],
                                cwd=ROOT, capture_output=True, text=True)
        for line in (detail.stdout or "").splitlines():
            print("  " + line, flush=True)
        return {"refused": "a matched unit is dirty (build_check); fix it before draining",
                "units": 0}
    # The staged-symbol ledger spans drains, not just chunks: the tree carries installed sources
    # from earlier drains and the next gate links all of them together. Prune entries whose source
    # was removed (a rolled-back batch) instead of clearing it.
    try:
        import install_units as _iu
        pruned = _iu.prune_staged()
        if pruned:
            print(f"  staged ledger: {pruned} entry(ies) dropped (source gone)", flush=True)
    except Exception as exc:  # noqa: BLE001
        print(f"  staged ledger prune skipped: {exc}", flush=True)
    # Repair the duplicates already in the tree before adding more. Two chunks of different
    # drains can each install a source that defines the same SDK global (__SIVersion, __cpReg,
    # __PADFixBits) and no per-batch preflight can see the other chunk; the link then dies with
    # 'multiply-defined' after a full rebuild. link_dup_fix decides ownership from the split and
    # rewrites the losing definitions (extern when a retail object owns the symbol, static when it
    # is TU-local in the shipped build).
    dup = subprocess.run([sys.executable, "tools/link_dup_fix.py", "--apply"],
                         cwd=ROOT, capture_output=True, text=True)
    for line in (dup.stdout or "").splitlines():
        print("  " + line, flush=True)
    # NOT here: reverting a source at drain start changes the tree, so the next build is a full
    # rebuild - the exact cost this drain is trying to avoid. The same defect is refused per
    # candidate in install_units' undefined-reference preflight (references resolved against the
    # split's retail objects, no build needed). tools/link_undef_fix.py remains an explicit
    # repair command for a tree that is already broken.
    # A killed drain leaves the recipe maps dirty: stage() writes unit_mw/unit_flags/unit_post
    # for every unit in the batch, and a drain that is killed before its rollback never restores
    # them. The next build then compiles *installed* units with another unit's compiler and flags,
    # which moves the linked image by a few bytes and fails all 23 hash targets for a reason no
    # unit can be blamed for - measured: main's .text grew 0x40 bytes and every section after it
    # shifted. They are tracked files, so the committed version is the one the tree was proven with.
    CFG = ("config/GF7E01/unit_mw.json", "config/GF7E01/unit_flags.json",
           "config/GF7E01/unit_post.json", "config/GF7E01/extab_rename.json")
    dirty = subprocess.run(["git", "diff", "--name-only", "--", *CFG], cwd=ROOT,
                           capture_output=True, text=True).stdout.split()
    for name in dirty:
        subprocess.run(["git", "checkout", "--", name], cwd=ROOT,
                       capture_output=True, check=False)
        print(f"  restored {name} (left dirty by an earlier drain)", flush=True)
    files = pending()
    if not files:
        return {"drained": False, "reason": "nothing pending", **status()}
    batch, conflicts, provenance = merge()
    clean, dropped = preflight(batch)
    # Image-hash proof for every candidate, before it can reach the installer. unit_sections
    # compares a unit's own sections and relocations; it cannot see a unit whose post rewrites
    # relocation symbol indices or introduces a global, which shifts main.elf and every REL's
    # imports (measured: fn_801E4264 alone turned the whole image red while scoring 100%).
    # This is the same screen as `tools/link_screen.py`, run under the drain's own lock.
    if clean and not no_screen:
        try:
            import link_screen as _LS  # noqa: PLC0415
            # The batch IS what this drain installs, so one build with every candidate staged
            # is the right proof and costs one configure+ninja cycle. The per-row screen is
            # only the fallback that names a culprit: it rebuilds the image once per row, and
            # paying that twice (once in the land's image_proof, once here) is most of why a
            # two-unit land took minutes.
            # A row the land already proved in a batch build carries `image_proved`; re-proving
            # it here is the same question asked twice about the same batch, for a full
            # configure+ninja cycle. Only rows that have not been proved are screened.
            proved = [e for e in clean if e.get("image_proved")]
            todo = [e for e in clean if not e.get("image_proved")]
            safe = list(proved)
            if todo:
                screened = _LS.screen_batch(todo, take_lock=False)
                if len(screened) != len(todo):
                    screened = _LS.screen_entries(todo, take_lock=False)
                safe = proved + list(screened)
            safe_keys = {e["unit"] if ":" in e["unit"] else
                         f"{e.get('module', 'main')}:{e['unit']}" for e in safe}
            link_bad = []
            for e in clean:
                key = e["unit"] if ":" in e["unit"] else f"{e.get('module', 'main')}:{e['unit']}"
                if key not in safe_keys:
                    link_bad.append({**e, "reason": "link_screen: image hash differs"})
            if link_bad:
                dropped.extend(link_bad)
                print(f"  link_screen: {len(link_bad)} candidate(s) change the image hash; "
                      f"dropped before install", flush=True)
            clean = safe
        except Exception as exc:  # noqa: BLE001 - never let the screen mask the drain
            print(f"  link_screen: skipped ({type(exc).__name__}: {exc})", flush=True)
    # The gate builds whatever configure.py finds in src/, so a source left behind by a killed
    # drain or a rejected unit would be compiled and linked even though no manifest claims it -
    # and the hash/fidelity gate would then fail on a unit nobody was installing. Sweep once,
    # before staging, against the full drain list (the staged chunks accumulate on purpose).
    try:
        import install_units as _iu
        _iu.sweep_stale_sources(clean)
    except Exception as exc:  # noqa: BLE001
        print(f"  stale-source sweep skipped: {exc}", flush=True)
    QUEUE.mkdir(parents=True, exist_ok=True)
    if dropped:
        (QUEUE / "preflight_dropped.json").write_text(json.dumps(dropped, indent=1) + "\n")
    started = time.time()
    # Chunked on purpose. install_units bisects a failed batch, and each bisect step is
    # another full rebuild: a 218-unit batch once ran 78 minutes without landing a single
    # unit because every failure split into two more build+gate cycles. A chunk bounds the
    # recovery cost, so one bad entry costs minutes instead of hours.
    logs, installed, failed = [], 0, 0
    verdict = ""
    QUEUE.mkdir(parents=True, exist_ok=True)
    total = len(clean)
    chunks = max(1, (total + chunk - 1) // chunk)
    header = (f"drain: {len(batch)} queued, {len(clean)} clean, {len(dropped)} dropped in "
              f"preflight, {len(conflicts)} conflicts, {chunks} chunk(s) of {chunk}")
    print(header, flush=True)
    logs.append(header)
    for i in range(0, total, chunk):
        # One gate for the whole drain is cheapest when it passes, and ruinous when it does not:
        # a 175-unit chunk failing at the link bisects through 20-minute rebuilds and lands
        # nothing. --gate-each builds per chunk so installed work is monotonic even while a
        # link-breaking class is still being found.
        last = gate and (gate_each or (i + chunk >= total))
        res = _install_batch(clean[i:i + chunk], gate=last,
                             wave=f"drain-{i // chunk + 1}")
        installed += res["installed"]
        if res.get("installed_units"):
            try:
                _PF.lane_release(units=res["installed_units"])
            except Exception as exc:  # noqa: BLE001
                print(f"  lane_release skipped: {exc}", flush=True)
        failed += 1 if res["rc"] != 0 else 0
        line = (f"--- chunk {i // chunk + 1}/{chunks}: queued={res['queued']} "
                f"installed={res['installed']} dropped={len(res['drops'])} rc={res['rc']}"
                f"{' (gate)' if last else ''}")
        print(line, flush=True)
        logs.append(line)
        if res["drops"]:
            # Also on stdout: the reasons were going only to drain.log, so anyone watching the
            # drain process saw counters and had to open a second file to learn why 8 of 40
            # units were refused.
            for d in res["drops"][:20]:
                print("    " + d, flush=True)
            logs.append("\n".join(res["drops"][:20]))
        logs.append(res["tail"])
        # Written per chunk: a drain that takes an hour must be observable while it runs,
        # otherwise "is it progressing" can only be answered by watching the scoreboard.
        LOG.write_text("\n".join(logs) + "\n")
        # Fail fast: a chunk that stages nothing is a systemic problem (a schedule check, a
        # flag, a duplicated symbol), not one bad unit, and continuing burns the whole queue
        # against it. Stop and say what the drops were.
        # A chunk whose units were all already installed reports installed=0 with no drops;
        # that is a no-op, not a failure. Only abort when units were actually refused.
        if res["queued"] and res["installed"] == 0 and res["drops"]:
            reasons: dict[str, int] = {}
            for d in res["drops"]:
                key = d.split(":", 1)[-1].strip()[:80]
                reasons[key] = reasons.get(key, 0) + 1
            top = sorted(reasons.items(), key=lambda kv: -kv[1])[:4]
            message = (f"chunk {i // chunk + 1} installed 0 of {res['queued']} and exited "
                       f"{res['rc']}; stopping rather than draining the rest into the same "
                       f"failure. Top drop reasons: " + "; ".join(f"{n}x {r}" for r, n in top))
            logs.append(message)
            LOG.write_text("\n".join(logs) + "\n")
            print(message, file=sys.stderr, flush=True)
            if keep_going:
                # Per-unit isolation: this chunk's rows were refused, the rest of the queue is
                # independent. Record the drops and move on instead of abandoning the wave.
                failed += len(res["drops"])
                continue
            verdict = "failed"
            break
    if not verdict:
        verdict = "installed" if failed == 0 else ("partial" if installed else "failed")
    conn = _conn()
    # Units the installer said it installed, taken from every chunk's streamed output.
    ok_units: set[str] = set()
    for line in logs:
        # "  installed <unit>" per unit; "installed 40 unit(s), 0 rejected by the gate" is the
        # summary. The old parser skipped every line starting with "installed ", which is both of
        # them, so ok_units was always empty and every wave's provenance read installed=0.
        stripped = line.strip()
        if stripped.startswith("installed ") and "unit(s)" not in stripped:
            ok_units.add(stripped.split()[-1])
    per_file = file_units(provenance, ok_units)
    matched = matched_keys()
    # `matched_keys()` reads `unit.status`, which the chunk's `db.py sync` writes - and that
    # sync can lose the write-lock race with the factory/lanes/MCP server and exit "database is
    # locked". The drain then filed installed units as open: factory_land_14's unit was
    # installed, gate-green and present on disk, but still `asm` in the database, so its
    # manifest stayed in pending/ and land_manifest reported ok:false (18:09). When the
    # installer's own record disagrees with the database, believe the installer and repair the
    # database here, before either the filing or the remainder is decided.
    if ok_units - matched:
        try:
            st = subprocess.run([sys.executable, "tools/db.py", "sync"], cwd=ROOT,
                                capture_output=True, text=True, timeout=600)
            print(f"  db sync (drain, after a stale status): rc={st.returncode}", flush=True)
        except (OSError, subprocess.SubprocessError) as exc:  # noqa: BLE001
            print(f"  db sync (drain, after a stale status) skipped: {exc}", flush=True)
        matched = matched_keys()
    # A unit the installer printed as "installed" must still be matched with its source on
    # disk once the drain ends. Two mid2 units were reported installed and then vanished from
    # the tree (recorded as a deletion by the next install commit), and the board silently
    # lost them. Catch that here instead of on the scoreboard.
    lost: list[str] = []
    for key in sorted(ok_units):
        module, _, stem = key.partition(":")
        if not stem:
            module, stem = "main", module
        row = conn.execute("SELECT status FROM unit WHERE module=? AND name=?",
                           (module, stem)).fetchone()
        base = Path("src") / VERSION / ("" if module == "main" else module)
        present = any((ROOT / base / f"{stem}{suffix}").is_file()
                      for suffix in (".c", ".cp"))
        if row is None or row[0] != "matched" or not present:
            lost.append(f"{key} (status={row[0] if row else 'missing'}, "
                        f"source={'yes' if present else 'MISSING'})")
    # A drain must never delete a COMMITTED source. Five installed units (fn_801DF7C8,
    # fn_801753A0, fn_8019EA08, fn_801A56F0, mbg2:fn_21_7E80) lost their sources to a
    # sweep/unstage path just after their install commits; the next db sync read them as
    # unmatched and the board quietly dropped them. Restore anything tracked-but-deleted and
    # say so at the drain, where it can still be explained.
    try:
        st = subprocess.run(["git", "status", "--porcelain", "--", "src"], cwd=ROOT,
                            capture_output=True, text=True, timeout=120).stdout
        gone = [line[3:].strip() for line in st.splitlines()
                if line[:2].strip() == "D" and line[3:].strip()]
        if gone:
            subprocess.run(["git", "checkout", "--", *gone], cwd=ROOT, check=False,
                           capture_output=True, text=True, timeout=120)
            message = ("SOURCES-RESTORED: the drain deleted committed source(s) - restored: "
                       + ", ".join(gone[:8]) + (f" (+{len(gone) - 8} more)"
                                                if len(gone) > 8 else ""))
            logs.append(message)
            LOG.write_text("\n".join(logs) + "\n")
            print(message, file=sys.stderr, flush=True)
            # The drain's db sync ran BEFORE this restore, so those units were marked asm while
            # their sources were gone. Without a re-sync they stay "open" and the next dispatch
            # or factory wave re-measures and re-submits work that is already installed
            # (measured: three matched units reappeared as installable in a hand-off wave).
            try:
                subprocess.run([sys.executable, "tools/db.py", "sync"], cwd=ROOT,
                               capture_output=True, text=True, timeout=300)
                print("SOURCES-RESTORED: re-synced the database after the restore", flush=True)
            except (OSError, subprocess.SubprocessError):
                pass
    except (OSError, subprocess.SubprocessError):
        pass
    if lost:
        message = ("ROLLBACK-DETECTED: the drain reported these units installed but they are "
                   "not matched in the tree afterwards: " + "; ".join(lost[:6]))
        logs.append(message)
        LOG.write_text("\n".join(logs) + "\n")
        print(message, file=sys.stderr, flush=True)
        verdict = "failed"
    known = known_keys()
    for path in files:
        units = per_file.get(path.name, [])
        if not units:
            # `file_units(provenance, ...)` maps units to a manifest by what the SUBMISSION
            # recorded. When provenance is missing it returns nothing, and every wave was
            # filed with installed=0 despite verdict "installed". Fall back to the manifest's
            # own rows.
            try:
                data = json.loads(path.read_text())
                rows_here = data if isinstance(data, list) else (data.get("units") or [])
                units = [canonical_unit_key(e.get("unit"), e.get("module"))
                         for e in rows_here if isinstance(e, dict)]
            except (OSError, ValueError):
                units = []
        # The DB is the authoritative record after the drain's sync. Log parsing depends on
        # install_units' per-unit lines reaching `res["tail"]`; when they do not, every wave
        # is filed with installed=0 despite verdict "installed". Union both signals.
        hit = [u for u in units if u in ok_units or u in matched]
        # File a submission by what actually happened to *its* units, not by the batch verdict.
        # A drain is chunked, so one bad unit in the last chunk used to send every manifest -
        # including 200 units that had installed - to `rejected`, and the queue had to be
        # hand-restored twice. Now: every unit in -> done; otherwise the manifest stays pending
        # and the next drain retries exactly the remainder.
        if units and len(hit) == len(units):
            DONE.mkdir(parents=True, exist_ok=True)
            path.rename(DONE / path.name)
        else:
            # Keep a manifest for exactly the units that did not install, so the next drain
            # retries the remainder instead of the whole submission, and keep the original in
            # `partial/` as the record of what the wave actually submitted.
            try:
                rows_here = json.loads(path.read_text())
            except (OSError, ValueError):
                continue
            remain = [e for e in rows_here
                      if canonical_unit_key(e["unit"], e.get("module")) not in hit
                      and canonical_unit_key(e["unit"], e.get("module")) not in matched
                      and (not known or canonical_unit_key(e["unit"], e.get("module")) in known)]
            (QUEUE / "partial").mkdir(parents=True, exist_ok=True)
            path.rename(QUEUE / "partial" / path.name)
            if remain:
                (PENDING / path.name).write_text(json.dumps(remain, indent=1) + "\n")
        conn.execute("insert into integration values (?,?,?,?,?,?,?)",
                     (time.time(), path.stem.split("-", 2)[-1], str(path), len(units),
                      len(hit), verdict if verdict == "installed" else "batch-failed",
                      ""))
    conn.commit()
    # Shapes learned from the bodies this drain just installed. Every other path registers a
    # shape only when a body passes through the permuter, so without this a drain leaves the
    # new bodies invisible to shape_match / must_try_shapes. Incremental: units that already
    # have a unit_shape row are skipped, so a drain with nothing new costs one query.
    if installed:
        try:
            out = subprocess.run([sys.executable, "tools/shape_backfill.py", "--incremental"],
                                 cwd=ROOT, capture_output=True, text=True, timeout=900)
            if out.returncode == 0:
                stats = json.loads(out.stdout)
                print(f"  shapes: +{stats.get('scanned', 0)} registered, "
                      f"{stats.get('unit_shapes', 0)} unit shapes / "
                      f"{stats.get('shapes', 0)} distinct", flush=True)
                logs.append(f"shapes: +{stats.get('scanned', 0)} registered")
            else:
                print("  shapes: backfill failed: "
                      + (out.stderr or out.stdout).strip()[-160:], flush=True)
        except (subprocess.SubprocessError, ValueError) as exc:  # noqa: BLE001
            print(f"  shapes: backfill skipped: {exc}", flush=True)
    return {"drained": True, "units": len(clean), "dropped_in_preflight": len(dropped),
            "installed": installed,
            "returncode": 0 if verdict == "installed" else 1, "verdict": verdict,
            "conflicts": len(conflicts), "conflict_examples": conflicts[:5],
            "seconds": round(time.time() - started, 1),
            "log": str(LOG), "status": status()}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--submit", default="")

    ap.add_argument("--lane", default=None,
                    help="submitting lane; a live lease held by another lane refuses the submit")
    ap.add_argument("--force", action="store_true",
                    help="submit even if another lane holds a live lease")
    ap.add_argument("--wave", default="")
    ap.add_argument("--drain", action="store_true")
    ap.add_argument("--prune", action="store_true",
                    help="drop pending entries whose unit is already matched and retire the "
                         "manifests that become empty")
    ap.add_argument("--watch", type=int, default=0,
                    help="drain every N seconds until the queue is empty")
    ap.add_argument("--status", action="store_true")
    ap.add_argument("--chunk", type=int, default=15,
                    help="units per install batch; a failed batch bisects, and every bisect "
                         "step is a full rebuild, so a small chunk bounds the recovery cost")
    ap.add_argument("--no-screen", action="store_true",
                    help="skip the per-unit image-hash screen (fast, unsafe: a unit can pass "
                         "unit_sections and still change main.elf / REL imports)")
    ap.add_argument("--gate-each", action="store_true",
                    help="build+gate every chunk instead of only the last: installed work is "
                         "monotonic while a link-breaking class is still being found")
    ap.add_argument("--continue", dest="keep_going", action="store_true",
                    help="do not stop the whole queue when one chunk installs nothing; drop "
                         "that chunk's units and continue. Fail-fast is right for a systemic "
                         "break, wrong when the failures are per-unit post chains")
    ap.add_argument("--no-gate", action="store_true",
                    help="stage every chunk and never link: a diagnostic mode, not a policy")
    ap.add_argument("--dry", action="store_true",
                    help="merge and preflight the queue but install nothing")
    a = ap.parse_args(argv)
    if a.submit:
        print(json.dumps(submit(Path(a.submit), a.wave, a.lane, a.force,
                                screen=not a.no_screen), indent=1))
        return 0
    if a.prune:
        print(json.dumps(prune_pending(), indent=1))
        return 0
    if a.dry:
        batch, conflicts, _prov = merge()
        clean, dropped = preflight(batch)
        print(json.dumps({"queued": len(batch), "clean": len(clean),
                          "dropped": len(dropped), "conflicts": len(conflicts),
                          "clean_bytes": sum(0 for _ in clean),
                          "dropped_examples": dropped[:8]}, indent=1, default=str))
        return 0
    if a.drain:
        out = drain(chunk=max(1, a.chunk), gate=not a.no_gate,
                    gate_each=bool(getattr(a, 'gate_each', False)),
                    no_screen=bool(getattr(a, 'no_screen', False)),
                    keep_going=bool(getattr(a, 'keep_going', False)))
        print(json.dumps(out, indent=1, default=str))
        return 0
    if a.watch:
        while True:
            out = drain(no_screen=bool(getattr(a, 'no_screen', False)))
            if out.get("drained"):
                print(json.dumps({k: out[k] for k in ("units", "installed", "verdict")}),
                      flush=True)
            if not pending():
                time.sleep(a.watch)
            else:
                time.sleep(1)
    print(json.dumps(status(), indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
