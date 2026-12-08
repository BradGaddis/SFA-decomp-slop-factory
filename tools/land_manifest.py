#!/usr/bin/env python3
"""Land a lane manifest end to end: verify, prove, register, submit, drain.

WHY THIS EXISTS
---------------
Only the orchestrator installs, and the sequence was manual: verify every row with
`body_sweep`, register each recipe, `image_proof`, `integrate --submit`, `integrate --drain`,
then check the gate. Each lane return cost that whole cycle before its replacement could be
dispatched, and the manual steps produced real mistakes: a bare `m8:` key, a `pgrep` pattern
that matched its own shell, a `needs-tu` row that verified and then was dropped.

This runs the same checks in the same order and refuses anything not installable. `confirm`
is false by default: without it the pipeline stops after verification and reports what WOULD
be landed, which is safe to call from a test.

    python3 tools/land_manifest.py scratch/work/w_x/manifest.json            # dry run
    python3 tools/land_manifest.py scratch/work/w_x/manifest.json --confirm  # land it
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def _load(path: Path) -> list[dict]:
    data = json.loads(path.read_text())
    if isinstance(data, dict):
        # `rows` is the key the lane brief and several lanes use; a manifest written that way
        # landed with "rows: 0 / nothing to land" and the unit was silently not installed
        # (lane176's m4:fn_8_4C4E4).
        data = data.get("units") or data.get("closed") or data.get("rows") or []
    if not isinstance(data, list):
        raise ValueError("manifest must be a list or an object with units/closed/rows")
    rows = []
    for entry in data:
        if not isinstance(entry, dict) or not entry.get("unit"):
            continue
        row = dict(entry)
        if ":" not in row["unit"]:
            row["unit"] = f"{row.get('module') or 'main'}:{row['unit']}"
        rows.append(row)
    return rows


#: The build's compile descriptions. Anything with one of these prefixes would RECOMPILE a
#: source, which is the only way a land can cost more than a relink.
_COMPILE_DESC = ("MWCC ", "AS ")


def _build_scope(timeout: int = 180) -> dict:
    """What ninja would do right now, split into compiles and links.

    A land must never trigger a full rebuild. Two mechanisms can: a build.ninja/config churn
    that changes every edge's command, and a `.ninja_deps` truncated by killing a ninja
    mid-edge. Both show up before the land as COMPILE edges that have nothing to do with the
    manifest, so this is the preflight that refuses them instead of paying for them.

    Measured on a healthy tree: 25 edges, all LINK/REL/DOL/CHECK/PROGRESS, 12 s. A compile
    edge here means the tree is carrying someone else's staged work (a lane's leftover, a
    factory pass), and a land that sweeps it can install a unit no manifest asked for.
    """
    try:
        proc = subprocess.run(["ninja", "-n"], cwd=str(ROOT), capture_output=True,
                              text=True, timeout=timeout)
    except (OSError, subprocess.TimeoutExpired) as exc:
        return {"ok": False, "why": f"cannot read the build plan: {exc}", "compiles": []}
    compiles, total = [], 0
    for line in (proc.stdout or "").splitlines():
        m = re.match(r"\[\d+/(\d+)\] (.+)", line.strip())
        if not m:
            continue
        total = max(total, int(m.group(1)))
        desc = m.group(2).strip()
        if desc.startswith(_COMPILE_DESC):
            compiles.append(desc)
    return {"ok": proc.returncode == 0, "total_edges": total, "compiles": compiles,
            "deps_bytes": (ROOT / ".ninja_deps").stat().st_size
                          if (ROOT / ".ninja_deps").is_file() else 0}


def _run(command: list[str], timeout: int = 2400) -> dict:
    proc = subprocess.run(command, cwd=str(ROOT), capture_output=True, text=True,
                          timeout=timeout)
    return {"rc": proc.returncode,
            "out": ((proc.stdout or "") + (proc.stderr or ""))[-4000:]}


def _campaign_path() -> Path:
    return ROOT / "build" / "scratch" / "queue" / "CAMPAIGN"


def _busy_builds() -> str:
    """Real build processes, found by argv[0] rather than by grepping a command line.

    Every lane waits with a shell whose command line contains the words `ninja` and
    `CAMPAIGN`, so `pgrep -f` matches the waiters forever and never goes quiet - the same trap
    that made five lands sit blocked on each other.
    """
    names = {"ninja", "ninja_run.py", "mwcceppc", "mwldeppc"}
    found = []
    for pid in __import__("os").listdir("/proc"):
        if not pid.isdigit():
            continue
        try:
            with open(f"/proc/{pid}/cmdline", "rb") as fh:
                argv = fh.read().split(b"\0")
        except OSError:
            continue
        if not argv or not argv[0]:
            continue
        base = __import__("os").path.basename(argv[0].decode("utf-8", "replace"))
        if base in names or (base.startswith("python") and any(
                __import__("os").path.basename(a.decode("utf-8", "replace")) in names
                for a in argv[1:3])):
            found.append(f"{pid}:{base}")
    return ",".join(found)


def _campaign_acquire(wave: str, timeout: float = 600.0) -> dict:
    """Announce an exclusive land and wait for the compilers to stop.

    The drain compares the image before and after its work, so a compile that starts (or is
    already running) while it runs makes it report "the build or a gate failed" and skip the
    row. `main:auto_fn_800AA8A4_text` was verified, proved SAFE and then dropped twice that way
    while forty lane children were compiling.
    """
    import time as _t  # noqa: PLC0415
    path = _campaign_path()
    path.parent.mkdir(parents=True, exist_ok=True)
    t0 = _t.monotonic()
    path.write_text(f"campaign: land {wave}\npid {__import__('os').getpid()}\n"
                    f"created {_t.time():.0f}\n")
    while _t.monotonic() - t0 < timeout and _busy_builds():
        _t.sleep(3)
    return {"waited_s": round(_t.monotonic() - t0, 1), "still_busy": _busy_builds()}


def _campaign_release() -> None:
    try:
        _campaign_path().unlink()
    except OSError:
        pass


def land(manifest: str, wave: str | None = None, chunk: int = 10, confirm: bool = False,
         limit: int | None = None, lane: str = "orchestrator",
         force: bool = False) -> dict:
    path = Path(manifest)
    if not path.is_absolute():
        path = ROOT / path
    rows = _load(path)
    if limit:
        rows = rows[:limit]
    # Drop rows whose unit is ALREADY matched before doing any work. A lane re-merges into
    # `manifest.all.json`, so a batch keeps carrying rows that landed in an earlier cycle:
    # verifying them is wasted, and `link_screen` then answers "all N already installed;
    # nothing to build", the drain reports "N dropped in preflight", and the land looks like a
    # refusal while the scoreboard never moves. One near-band manifest of 24 spent its whole
    # run proving 15 rows that were already in the tree.
    already = []
    try:
        import sqlite3 as _sq0  # noqa: PLC0415
        _c0 = _sq0.connect(ROOT / "scratch" / "data" / "project.db", timeout=30)
        keep = []
        for row in rows:
            mod, _, name = row["unit"].partition(":")
            got = _c0.execute("SELECT status FROM unit WHERE module=? AND name=?",
                              (mod or "main", name)).fetchone()
            (already if got and got[0] == "matched" else keep).append(row)
        _c0.close()
        rows = keep
    except Exception:  # noqa: BLE001 - no ledger means no filtering, same as before
        already = []
    if not rows:
        return {"manifest": str(path), "rows": 0, "landed": [], "refused": [],
                "already_matched": [r["unit"] for r in already],
                "note": ("every row is already matched; nothing to land"
                         if already else "nothing to land")}
    wave = wave or f"land_{path.parent.name}"
    import time as _time  # noqa: PLC0415
    timings: dict[str, float] = {}
    _t0 = _time.perf_counter()

    def _lap(name: str) -> None:
        nonlocal _t0
        now = _time.perf_counter()
        timings[name] = round(now - _t0, 2)
        _t0 = now

    # Preflight: a land may not pay for a rebuild. Every COMPILE edge that is not this
    # manifest's own work means the tree is carrying someone else's staged source, and
    # sweeping it can install a unit no manifest asked for (or, on a churned build.ninja,
    # recompile all 4,209 objects). Refuse by name instead.
    scope = _build_scope()
    _lap("preflight")
    _stems = {r["unit"].partition(":")[2] for r in rows}
    _foreign = [c for c in scope.get("compiles") or []
                if not any(stem and stem in c for stem in _stems)]
    if _foreign:
        return {"manifest": str(path), "rows": len(rows), "landed": [], "refused": [],
                "build_scope": scope, "timings": timings,
                "note": (f"refused before any build: ninja wants to COMPILE {len(_foreign)} "
                         f"source(s) this manifest does not name - the tree is carrying "
                         f"staged work, and a land that sweeps it is not a land: "
                         f"{_foreign[:3]}")}
    import body_sweep as BS  # noqa: PLC0415
    import handlers.protofast as PF  # noqa: PLC0415

    # Expand a bare fixer name ONCE, before verify/proof/register/submit. The verify path
    # (body_sweep -> prepare_candidate) expands it, but the queue entry kept the bare name and
    # install_units.verify ran it as a shell command: "reg_split: not found", ignored, and the
    # unit was dropped at 65% after the lane had measured it at 100%.
    import register_recipe as _RR  # noqa: PLC0415
    for row in rows:
        row["post"] = _RR.expand_chain(row.get("post"), row["unit"]) or ""
    # An ASSEMBLY row has no mwcc recipe: the build assembles it by extension (rule `as`).
    # fill the fields the submit gate requires so a proven-asm unit is not refused for
    # "carries no compiler/flags - the measurement cannot be reproduced" (the fn_*_1DEC triple,
    # 17,316 B, was proven and then refused by that gate).
    # A row that names neither a compiler nor flags is not unmeasurable: the unit's own best
    # measurement already records the recipe that produced the body (body_measure), and the
    # registered recipe is the fallback. Refusing such a row threw away main:fn_801FBCBC after
    # it verified ok:true - its body was word-exact and only the chain was missing.
    try:
        import sqlite3 as _sq  # noqa: PLC0415
        _con = _sq.connect(ROOT / "scratch" / "data" / "project.db", timeout=30)
        for row in rows:
            if row.get("compiler") and row.get("flags"):
                continue
            _r = _con.execute(
                "SELECT compiler, flags, post FROM body_measure WHERE unit=? "
                "ORDER BY size_equal DESC, folded_exact DESC LIMIT 1", (row["unit"],)).fetchone()
            if _r:
                row.setdefault("compiler", _r[0])
                if not row.get("flags"):
                    import shlex as _shlex  # noqa: PLC0415
                    row["flags"] = (_shlex.split(_r[1]) if isinstance(_r[1], str) else
                                    list(_r[1] or []))
                if not row.get("post"):
                    row["post"] = _r[2] or row.get("post") or ""
        _con.close()
    except Exception:  # noqa: BLE001 - a missing ledger leaves the row as it was
        pass
    for row in rows:
        if str(row.get("src") or "").lower().endswith((".s", ".asm")):
            # setdefault is not enough: a lane writes `"compiler": null` explicitly, and
            # setdefault only fills a MISSING key - the row then reached submit as
            # compiler=None with flags=[] and was refused as having no recipe.
            if not row.get("compiler"):
                row["compiler"] = "as"
            if not row.get("flags"):
                row["flags"] = []
    verified, refused = [], []
    for row in rows:
        print(f"[land] verify {len(verified) + len(refused) + 1}/{len(rows)} {row['unit']}",
              file=sys.stderr, flush=True)
        # One transient refusal must not silently drop a unit: retry once before refusing.
        summary = None
        for attempt in (1, 2):
            result = BS.one((row["unit"], row["src"], row.get("compiler"), row.get("flags"),
                             row.get("post") or ""))
            summary = {"unit": row["unit"], "ok": bool(result.get("installable")),
                       "size": result.get("size"), "seq_exact": result.get("seq_exact"),
                       "not_installable": (result.get("not_installable") or [])[:3],
                       "attempts": attempt}
            if summary["ok"]:
                break
        (verified if summary["ok"] else refused).append(summary)
    _lap("verify")
    print(f"[land] verify: {len(verified)} ok, {len(refused)} refused in {timings['verify']}s",
          file=sys.stderr, flush=True)
    out = {"manifest": str(path.relative_to(ROOT)) if ROOT in path.parents else str(path),
           "wave": wave, "rows": len(rows), "verified": verified, "refused": refused,
           "confirm": bool(confirm), "build_scope": scope, "timings": timings}
    if not verified:
        out["note"] = "no row passed the install predicate; nothing submitted"
        return out
    clean = [row for row in rows
             if any(v["unit"] == row["unit"] and v["ok"] for v in verified)]
    # Derive the proven manifest from the INPUT stem. A fixed `manifest.land.json` let two
    # overlapping waves clobber each other (defect #2622: a 68-row proved wave was reduced to
    # 1 row by a queued single-row unblock land, silently losing 67 units from the submit).
    clean_path = path.with_name(f"{path.stem}.land.json")
    clean_path.write_text(json.dumps(clean, indent=1))
    # A manifest may live outside the repo (`/tmp/opencode/five.json`, a lane's scratch dir,
    # any wave artefact). relative_to(ROOT) raised ValueError and the whole land aborted AFTER
    # verifying five rows, losing the verified work. Report the absolute path when the file is
    # not under ROOT.
    try:
        out["clean_manifest"] = str(clean_path.relative_to(ROOT))
    except ValueError:
        out["clean_manifest"] = str(clean_path)
    # Internal caller: this IS the orchestrator's install path, so it owns the build.
    #
    # Prove the BATCH first, in one build. A drain installs the batch together, so the batch's
    # own image is the proof that matters, and per-row screening costs one configure+ninja
    # cycle per row (ten rows = ten relinks plus a baseline rebuild) for a verdict the batch
    # build gives once. Only a batch that fails to hash falls back to the per-row screen,
    # which is what names the culprit.
    print(f"[land] image proof: {len(clean)} row(s), batch build", file=sys.stderr, flush=True)
    import link_screen as LS  # noqa: PLC0415
    if clean and all(r.get("image_proved") for r in clean):
        # A RETRY (a submit refused for a live lease, a drain that lost its lock) re-verifies
        # the rows but need not re-prove them: they carry the flag the batch proof wrote, and
        # the image cannot have moved since - a land holds the build lock for its whole run.
        out["proof"] = {"total": len(clean), "safe": [r["unit"] for r in clean],
                        "bad": [], "batch": True, "reused": True}
    else:
        batch: list = []
        try:
            batch = LS.screen_batch(clean)
        except Exception as exc:  # noqa: BLE001 - a failed batch proof must not block the land
            out["batch_proof_error"] = f"{type(exc).__name__}: {exc}"
        if batch and len(batch) == len(clean):
            out["proof"] = {"total": len(clean), "safe": [r["unit"] for r in clean],
                            "bad": [], "batch": True}
            # Mark the rows image-proved so the drain does not pay for the same proof again:
            # the drain's screen and this proof ask the same question of the same batch, and
            # paying a full configure+ninja cycle twice is pure latency.
            for row in clean:
                row["image_proved"] = True
            clean_path.write_text(json.dumps(clean, indent=1))
        else:
            # SECOND SITE of the same defect: 35 rows verified, then the whole land aborted
            # here with ValueError because the manifest lived outside ROOT. Every path handed to
            # a sub-tool must tolerate an absolute input, not just the one I fixed at line 219.
            try:
                _clean_rel = str(clean_path.relative_to(ROOT))
            except ValueError:
                _clean_rel = str(clean_path)
            out["proof"] = PF.image_proof(_clean_rel,
                                          apply_clean=True, owner="orchestrator")
            out["proof"]["batch"] = False
    safe = set(out["proof"].get("safe") or [])
    if not safe:
        out["note"] = "image_proof rejected every row; nothing submitted"
        return out
    clean = [row for row in clean if row["unit"] in safe]
    # Mark every row the proof kept, not only the batch-SAFE fast path. When the batch proof
    # falls back to per-row, the surviving rows were never stamped, so `integrate --submit`
    # screened all of them AGAIN (wave w2_wave2c: 68 rows, ~4 min each) even though the
    # stronger per-row link screen had just passed them.
    for row in clean:
        row["image_proved"] = True
    clean_path.write_text(json.dumps(clean, indent=1))
    _lap("image_proof")
    out["safe"] = sorted(safe)
    if not confirm:
        out["note"] = ("dry run: passed verification and image proof; re-run with "
                       "confirm=true to register, submit and drain")
        return out
    import os  # noqa: PLC0415
    os.environ["SFA_LAND"] = "1"      # this process IS the orchestrator
    import register_recipe as RR  # noqa: PLC0415
    for row in clean:
        RR.register(row["unit"], compiler=row.get("compiler"), flags=row.get("flags"),
                    post=row.get("post"), commit=True)
    out["registered"] = [row["unit"] for row in clean]
    # The submit lane must be the CALLER's, not a hardcoded "orchestrator": a lane that still
    # holds its own live lease had its own rows refused ("held by lane48 (live, fence 1)") and
    # the close silently left the unit unlanded while its other rows installed.
    print(f"[land] image proof: {'batch SAFE' if out['proof'].get('batch') else 'per-row'} "
          f"in {timings.get('image_proof')}s; registering + submitting",
          file=sys.stderr, flush=True)
    # Take the tree EXCLUSIVELY for the whole submit+drain. The drain's own gate compares the
    # image before and after, so any compile that starts (or is already running) while it works
    # makes it report "the build or a gate failed" and skip the row - which is how
    # main:auto_fn_800AA8A4_text got verified, proved SAFE and then dropped, twice, while forty
    # lane children were compiling. Announce the campaign first, then wait until no compiler or
    # build process actually exists, and drop the file in a finally so a crash cannot park the
    # whole tree.
    out["campaign"] = _campaign_acquire(wave)
    submit_cmd = [sys.executable, "tools/integrate.py", "--submit", str(clean_path),
                  "--wave", wave, "--lane", lane]
    if force:
        submit_cmd.append("--force")
    _lap("register")
    # 600 s was too short for a 77-row batch: integrate --submit screens each row
    # (unit_sections + image hash) and legitimately ran past ten minutes, killing the land
    # after both verify and image proof had already passed (wave w2_available). Allow the
    # same hour the drain is given; the lock still serialises installs.
    submit = _run(submit_cmd, timeout=3600)
    _lap("submit")
    out["submit"] = {"rc": submit["rc"], "out": submit["out"][-1500:]}
    if submit["rc"] != 0:
        out["note"] = "submit failed; nothing drained"
        return out
    # The queue is single-writer. A lane landing while another drain runs got
    # "refused: a drain is already running (pid ...)" and the whole batch stayed uninstalled
    # (lane93's four units, submitted but never drained). Wait for the writer instead of
    # failing: the batch is already queued, so the next drain installs it.
    import time as _t  # noqa: PLC0415
    for _attempt in range(30):
        drained = _run([sys.executable, "tools/integrate.py", "--drain", "--chunk", str(chunk),
                        "--gate-each"], timeout=3600)
        if drained["rc"] == 0 or "a drain is already running" not in (drained["out"] or ""):
            break
        _t.sleep(10)
    _lap("drain")
    print(f"[land] drain finished in {timings.get('drain')}s; reconciling the wall atlas",
          file=sys.stderr, flush=True)
    out["drain"] = {"rc": drained["rc"], "out": drained["out"][-2500:],
                    "waited_for_other_drain": _attempt > 0}
    # `landed` must be what the tree now holds, not what passed verification: a refused row
    # used to be listed as landed, and a rollback showed nothing.
    import sqlite3  # noqa: PLC0415
    landed, missing = [], []
    import time as _time  # noqa: PLC0415
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=120)
    try:
        # The drain's DB sync can lag the build by a moment; one slow re-check avoids a
        # false "submitted_not_matched" on a batch that did install (mid23 reported ok:false
        # with both units matched).
        for attempt in (1, 2, 3):
            landed, missing = [], []
            for unit in sorted(safe):
                module, _, name = unit.partition(":")
                row = con.execute("SELECT status FROM unit WHERE module=? AND name=?",
                                  (module or "main", name or unit)).fetchone()
                (landed if row and row[0] == "matched" else missing).append(unit)
            if not missing:
                break
            _time.sleep(2.0)
        if missing:
            # `unit.status` is written by `db.py sync`, and that sync can lose the race with
            # the other writers (factory workers, lanes, the MCP server) and exit "database is
            # locked". The drain warns and carries on, so a unit whose source and gate are
            # installed stays `asm` and this function reported ok:false for a successful land
            # (measured: factory_land_14, 18:09). Sync once, then re-read - the state is the
            # database's to fix, not this check's to guess.
            try:
                subprocess.run([sys.executable, "tools/db.py", "sync"], cwd=ROOT,
                               capture_output=True, text=True, timeout=600, check=False)
            except (OSError, subprocess.SubprocessError):
                pass
            landed, missing = [], []
            for unit in sorted(safe):
                module, _, name = unit.partition(":")
                row = con.execute("SELECT status FROM unit WHERE module=? AND name=?",
                                  (module or "main", name or unit)).fetchone()
                (landed if row and row[0] == "matched" else missing).append(unit)
    finally:
        con.close()
    out["landed"] = landed
    if missing:
        out["submitted_not_matched"] = missing
    # Every installed unit leaves the FACTORY's work list in the same step. The directive's rule
    # is "if you installed any units, ensure the factory won't pick them up on its passes": the
    # factory prunes the frontier at pass start, but a long pass keeps reading it, and a row that
    # names a just-installed unit is a promise to nobody. Exact candidate rows are staled by
    # installable_sweep's prune; this is the frontier half, done at the only moment the fact is
    # known for certain (the unit's status is now 'matched').
    pruned_frontier = 0
    try:
        con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=120)
        try:
            for unit in landed:
                pruned_frontier += con.execute(
                    "DELETE FROM candidate_frontier WHERE unit=?", (unit,)).rowcount
            con.commit()
        finally:
            con.close()
    except sqlite3.Error:
        pass
    out["frontier_pruned"] = pruned_frontier
    # The wall atlas says what is BLOCKING each open unit, and lanes plan from it. Installing a
    # unit leaves its wall row claiming a wall that no longer exists (`d36-a-wall-atlas-row-is-
    # never-already-closed` measured 42 stale rows after one wave: every one of them a unit we
    # had just landed). Reconcile here, at the only moment the fact is known for certain.
    atlas = _run([sys.executable, "tools/wall_atlas_reconcile.py", "--apply"], timeout=300)
    _lap("wall_atlas")
    out["wall_atlas"] = {"rc": atlas["rc"], "out": atlas["out"][-400:]}
    # The land's own accounting: what it actually cost, and whether the tree it left behind
    # still has nothing to compile. A shrinking `.ninja_deps` is the full-rebuild signal (a
    # killed ninja truncates it and every edge then needs its dependencies recomputed).
    after = _build_scope()
    out["build_scope_after"] = {k: after.get(k) for k in ("ok", "total_edges", "deps_bytes")}
    out["timings"] = timings
    out["ok"] = drained["rc"] == 0 and not missing
    # Keep the record of what the land cost. The next question about landing speed should be
    # answered by numbers from the last ten lands, not by re-deriving them.
    try:
        rec = ROOT / "build" / "scratch" / "land"
        rec.mkdir(parents=True, exist_ok=True)
        (rec / f"{wave}.json").write_text(json.dumps(
            {"wave": wave, "rows": len(rows), "landed": len(landed),
             "refused": len(refused), "timings": timings,
             "edges_before": scope.get("total_edges"),
             "edges_after": after.get("total_edges"),
             "deps_bytes": after.get("deps_bytes")}, indent=1) + "\n")
    except OSError:
        pass
    if after.get("deps_bytes") and scope.get("deps_bytes"):
        if after["deps_bytes"] * 2 < scope["deps_bytes"]:
            out["ok"] = False
            out["note"] = (f"the drain shrank .ninja_deps from {scope['deps_bytes']} to "
                           f"{after['deps_bytes']} bytes - that is a truncated dependency "
                           f"log, and the next build would recompile the whole tree")
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    ap.add_argument("--wave")
    ap.add_argument("--chunk", type=int, default=10)
    ap.add_argument("--limit", type=int)
    ap.add_argument("--confirm", action="store_true")
    ap.add_argument("--lane", default="orchestrator",
                    help="submitting lane; its own leases do not block its rows")
    ap.add_argument("--force", action="store_true",
                    help="take a verified row even though another lane holds a live lease on it "
                         "(the orchestrator installs a body the moment it verifies; a lane's lease "
                         "is coordination, not ownership)")
    a = ap.parse_args(argv)
    # Serialise the whole land (verify -> register -> submit -> drain) in the KERNEL, not in an
    # external waiter. Callers used `while pgrep -f "land_manifest.py"; do sleep; done`, but the
    # waiting shell's own command line contains that text, so every waiter matched every other
    # waiter and five lands sat blocked for hours while the tree stayed uninstalled. flock queues
    # them instead: each one runs as soon as the previous exits.
    import fcntl  # noqa: PLC0415
    import os  # noqa: PLC0415
    lock_path = ROOT / "build" / "scratch" / "queue" / "land.lock"
    lock_path.parent.mkdir(parents=True, exist_ok=True)
    with open(lock_path, "w") as _lk:
        fcntl.flock(_lk, fcntl.LOCK_EX)
        # Name the owner so a waiting lane can tell a live land from a leftover file. The flock
        # is what actually serialises lands, but every lane's gate test is "does the file
        # exist", and a crashed land used to leave an empty file that parked them all until a
        # human deleted it. With the pid recorded, a waiter can test /proc/<pid> instead.
        try:
            _lk.write(f"{os.getpid()}\n")
            _lk.flush()
        except OSError:
            pass
        try:
            out = land(a.manifest, a.wave, a.chunk, a.confirm, a.limit, a.lane, a.force)
        finally:
            # A crash between acquiring the campaign and finishing the drain must not park the
            # whole tree behind a CAMPAIGN file nobody owns.
            _campaign_release()
    print(json.dumps(out, indent=1, default=str))
    return 0 if out.get("ok", True) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
