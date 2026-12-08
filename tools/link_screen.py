#!/usr/bin/env python3
"""Screen a manifest for units that pass unit_sections but break the image hash.

`unit_sections` compares allocatable sections and relocations against the unit's own split
object. It cannot see a unit that changes the *image*: a post that rewrites a relocation
symbol index, introduces a global, or reorders the symbol table shifts `main.elf`, and every
REL imports from it. Measured: main:fn_801E4264, auto_fn_80093594_text, auto_fn_800F24CC_text
all passed the per-unit bar and each alone turned the DOL and all RELs red.

This tool answers the only question the gate asks: with the unit's source present and every
other candidate absent, does the image hash still match retail?

    python3 tools/link_screen.py <manifest.json>           # report + leave safe units in tree
    python3 tools/link_screen.py <manifest.json> --apply    # same, but write manifest.clean.json
    python3 tools/link_screen.py <manifest.json> --all      # screen the units together as well

It compiles the unit fresh (object deleted, source touched so the post runs exactly once -
`artifact_cache` no longer stores post-processed objects for the same reason), rebuilds the
image, and compares against config/GF7E01/build.sha1. Units are removed from `src/` when
they fail; passing units stay, so the tree ends in the safe state.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
SHA = ROOT / "config" / VERSION / "build.sha1"


def _expected() -> dict[str, str]:
    out = {}
    for line in SHA.read_text().splitlines():
        parts = line.split()
        if len(parts) == 2:
            out[parts[1]] = parts[0]
    return out


LAST_ERRORS: dict[str, str] = {}


def _module_target(module: str) -> str:
    return "build/GF7E01/main.dol" if module == "main" else f"build/GF7E01/{module}/{module}.rel"


def _hash(path: Path) -> str:
    import hashlib
    return hashlib.sha1(path.read_bytes()).hexdigest()


def _explain_image_mismatch(module: str, name: str, built: Path) -> str:
    """Keep the bad image and say WHAT moved, not just that the hash differs.

    The screen rebuilds and then restores the tree, so the offending image used to be discarded
    and the operator only ever saw "image hash differs". The image is copied aside (it is a
    diagnosis artifact under build/scratch/link_screen, exactly like the config backup), diffed
    against retail, and the first runs are printed with their section and owning unit. The
    one-line summary is what LAST_ERRORS carries, so the MCP tools surface a cause too.
    """
    if not built.is_file():
        return ""
    sys.path.insert(0, str(ROOT / "tools"))
    try:
        import link_image_diff as LID  # noqa: PLC0415
        keep = ROOT / "build" / "scratch" / "link_screen" / f"{module}__{name}{built.suffix}"
        keep.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(built, keep)
        diff = LID.diff_images(keep, LID.retail_path(module), module, 8,
                               candidate_unit=f"{module}:{name}")
        report = keep.with_name(keep.name + ".diff.json")
        report.write_text(json.dumps(diff, indent=1))
        print(LID.format_report(diff), flush=True)
        print(f"  kept {keep.relative_to(ROOT)}; report {report.relative_to(ROOT)}", flush=True)
    except Exception as exc:  # noqa: BLE001 - a failed diagnosis must not hide the refusal
        return f"image hash differs (diff report failed: {type(exc).__name__}: {exc})"
    first = diff["runs"][0] if diff["runs"] else None
    if not first:
        return "image hash differs: no differing byte found (header/size only)"
    addr = f" @0x{first['address']:08X}" if first["address"] is not None else ""
    owner = f" owner={','.join(first['units'])}" if first["units"] else ""
    blame = ""
    # DEFECT #1834: with a section-table-only growth every byte run lands in the
    # header/unmapped region, so the old line called a real candidate defect
    # NOT-ATTRIBUTABLE. Name the grown section instead.
    deltas = diff.get("section_size_deltas") or []
    header = diff.get("header_field_deltas") or []
    names = diff.get("symbol_name_deltas") or []
    if diff.get("candidate_owns_diff") is False and deltas:
        blame = " SECTION-GROWTH: " + ", ".join(
            f"{d['name']}{d['delta']:+d}B" for d in deltas[:3])
    elif diff.get("candidate_owns_diff") is False and header:
        blame = " HEADER-FIELD: " + ", ".join(
            f"{d['field']}{d['delta']:+d}" for d in header[:3])
    elif diff.get("candidate_owns_diff") is False and names:
        blame = " SYMBOL-NAME: " + ", ".join(
            f"{d['candidate'] or '<none>'}->{d['retail'] or '<none>'}" for d in names[:2])
    elif diff.get("candidate_owns_diff") is False:
        blame = " NOT-ATTRIBUTABLE: no differing byte is inside this unit"
    run_bytes = diff.get("total_run_bytes", diff["total_diff_bytes"])
    return (f"image hash differs: {run_bytes} B in {diff['total_runs']} run(s); "
            f"first +0x{first['offset']:X} {first['section']}"
            f"+0x{first['section_offset']:X}{addr}{owner}{blame}")


def _in_splits(module: str, name: str) -> bool:
    """Does the CURRENT split still define this unit?

    A stale unit row (main:auto_03_801ED3EC_text, text_size 4, not in splits.txt) has no
    build configuration: adding its source cannot change the image, so the hash matches and
    a pure link screen calls it SAFE. The drain then skips it as "no build configuration".
    Require the unit to be a split entry before screening it.
    """
    base = ROOT / "config" / VERSION
    candidates = [base / "splits.txt"] if module == "main" else [base / module / "splits.txt"]
    pat = re.compile(r"^" + re.escape(name) + r"\s*:", re.MULTILINE)
    if any(p.is_file() and pat.search(p.read_text(errors="replace")) for p in candidates):
        return True
    # Autogenerated build units (auto_fn_*_text, tu_*, gap_*) are not literal splits.txt
    # lines; dtk lists them in build/<ver>/config.json with a code_size and configure gives
    # them a ninja rule. Rejecting them made link_screen incapable of screening the units the
    # lanes actually produce (cpp12: all 15 "not in splits"), so accept config.json membership.
    try:
        cfg = ROOT / "build" / VERSION / "config.json"
        if cfg.is_file():
            data = json.loads(cfg.read_text())
            for u in data.get("units", []):
                if u.get("name") == name:
                    mods = u.get("module") or u.get("module_id")
                    if module == "main" and not mods:
                        return True
                    if isinstance(mods, str) and mods == module:
                        return True
                    if isinstance(mods, int) and data.get("module_id") == mods:
                        return True
            for m in data.get("modules", []):
                if m.get("name") == module:
                    for u in m.get("units", []):
                        if u.get("name") == name:
                            return True
    except Exception:  # noqa: BLE001
        pass
    return False


def _unit_from(entry: dict) -> tuple[str, str]:
    unit = entry["unit"]
    if ":" in unit:
        module, name = unit.split(":", 1)
    else:
        module, name = entry.get("module") or "main", unit
    return module or "main", name


def screen_batch(rows: list[dict], take_lock: bool = True) -> list[dict]:
    """Prove a WHOLE batch in ONE build, and return it only if the image still hashes to retail.

    `screen_entries` proves one row at a time because its contract is "with THIS unit present
    and every other candidate absent". That is the right question for a single unit and the
    wrong one for a land: a drain installs the batch together, so the batch's own image is the
    proof that matters - and proving it costs ONE configure+ninja cycle instead of one per
    row (a ten-row manifest was ten relinks plus a baseline rebuild, several minutes of work
    that could not change the verdict).

    Returns the rows (they are all safe) or [] meaning "not proven - fall back to the
    per-row screen", which is what names the culprit.
    """
    lock = _take_build_lock() if take_lock else None
    try:
        return _screen_batch(rows)
    finally:
        if lock is not None:
            _release_build_lock(lock)


def _screen_batch(rows: list[dict]) -> list[dict]:
    if not rows:
        return []
    import install_units as IU  # noqa: PLC0415

    try:
        rows = IU.expand_clusters(rows)
    except Exception:  # noqa: BLE001 - a broken join falls back to the per-row screen
        return []
    expected = _expected()
    conf = ROOT / "config" / VERSION
    conf_files = ["unit_mw.json", "unit_flags.json", "unit_post.json", "unit_post_after.json"]
    backups = ROOT / "build" / "scratch" / "link_screen" / "batch"
    backups.mkdir(parents=True, exist_ok=True)
    snapshots: dict[str, bytes] = {}
    for name in conf_files:
        src = conf / name
        if src.is_file():
            snapshots[name] = src.read_bytes()
    staged: list[Path] = []
    targets: set[str] = set()
    try:
        for e in rows:
            module, name = _unit_from(e)
            src = Path(e.get("src") or "")
            if not src.is_absolute():
                src = ROOT / src
            if not src.is_file():
                return []
            base = ROOT / "src" / VERSION / ("" if module == "main" else module)
            dest = base / f"{name}{IU.unit_ext(src)}"
            # NEVER touch a source the tree already owns: that file IS the installed unit, and
            # this function's cleanup unlinks what it staged. A row whose destination already
            # exists is either already installed or a conflicting body, and both belong to the
            # per-row screen (which knows `matched` and which reports the conflict).
            if dest.exists():
                return []
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(src, dest)
            staged.append(dest)
            problems = IU.stage([{**e, "unit": f"{module}:{name}"}], False)
            if problems:
                return []
            targets.add(_module_target(module))
        subprocess.run([sys.executable, "configure.py"], cwd=ROOT,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        for target in sorted(targets):
            proc = subprocess.run(["ninja", "-j3", target], cwd=ROOT,
                                  capture_output=True, text=True)
            if proc.returncode != 0:
                return []
            path = ROOT / target
            if not path.is_file() or _hash(path) != expected.get(target):
                return []
        return rows
    finally:
        for dest in staged:
            dest.unlink(missing_ok=True)
        for name, blob in snapshots.items():
            try:
                (conf / name).write_bytes(blob)
            except OSError:
                pass
        # Leave the tree at the green baseline the next land will start from.
        subprocess.run([sys.executable, "configure.py"], cwd=ROOT,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        for target in sorted(targets):
            subprocess.run(["ninja", "-j3", target], cwd=ROOT,
                           capture_output=True, text=True)


def screen_entries(rows: list[dict], clean_path: Path | None = None,
                   together: bool = False, take_lock: bool = True) -> list[dict]:
    """Screen entries and return the link-safe rows.

    This is the same body the CLI uses; integrate.py calls it directly (with take_lock=False,
    because a drain already holds the build lock) so no submission can reach the installer
    without an image-hash proof.
    """
    lock = _take_build_lock() if take_lock else None
    # A killed screen used to leave staged sources and registered recipes behind: db sync then
    # saw a green build that included them and marked units matched that never went through a
    # drain. Convert the fatal signals into exceptions so the cleanup in _screen_entries runs.
    import signal

    def _stop(signum, frame):  # noqa: ARG001
        raise SystemExit(128 + signum)

    previous = {}
    for sig in (signal.SIGTERM, signal.SIGINT, signal.SIGHUP):
        try:
            previous[sig] = signal.signal(sig, _stop)
        except (ValueError, OSError):
            pass
    try:
        return _screen_entries(rows, clean_path, together)
    finally:
        for sig, handler in previous.items():
            try:
                signal.signal(sig, handler)
            except (ValueError, OSError):
                pass
        if lock is not None:
            _release_build_lock(lock)


class ScreenError(RuntimeError):
    """A screen cannot run: the tree is not in its green baseline."""


def _screen_entries(rows: list[dict], clean_path: Path | None = None,
                    together: bool = False) -> list[dict]:
    expected = _expected()
    backups = ROOT / "build" / "scratch" / "link_screen"
    backups.mkdir(parents=True, exist_ok=True)

    # A joined manifest row names a whole translation unit and lists the member units it
    # replaces. Expand it before anything reads a unit name: the row that gets screened is the
    # JOINED unit, whose retail object does not exist until the join is written below.
    sys.path.insert(0, str(ROOT / "tools"))
    import install_units as _IU  # noqa: PLC0415 - link_screen also runs inside a drain
    try:
        rows = _IU.expand_clusters(rows)
    except Exception as exc:  # noqa: BLE001 - a broken expansion must not look like a red unit
        raise ScreenError(f"cannot expand joined rows: {type(exc).__name__}: {exc}") from exc
    env = dict(os.environ, TMPDIR=str(ROOT / "build" / "scratch" / "tmp_link_screen"))

    def in_tree(module: str, name: str, suffix: str = ".c") -> Path:
        base = ROOT / "src" / VERSION / ("" if module == "main" else module)
        return base / f"{name}{suffix}"

    def src_path(module: str, name: str) -> Path:
        base = ROOT / "src" / VERSION / ("" if module == "main" else module)
        for suffix in (".c", ".cp"):
            p = base / f"{name}{suffix}"
            if p.is_file():
                return p
        return base / f"{name}.c"

    def present(module: str, name: str) -> bool:
        p = src_path(module, name)
        return p.is_file()

    def force_fresh(module: str, name: str) -> None:
        p = src_path(module, name)
        if p.is_file():
            os.utime(p, None)
        # Delete ONLY the compiler output. `obj/<name>.o` is the RETAIL split object - the
        # reference every post tool compares against and the link's declared input - so
        # removing it deletes ground truth: the next configure then emits a link rule for a
        # file that does not exist and the screen/drain fails with "missing and no known rule
        # to make it". Measured: main:auto_fn_800F675C_text and main:auto_fn_8010FD04_text
        # lost their retail objects this way, and their 100% bodies then verified at 0.0%.
        base = ROOT / "build" / VERSION / ("" if module == "main" else module)
        (base / "src" / f"{name}.o").unlink(missing_ok=True)

    build_error: dict[str, str] = {"msg": ""}

    def pending_edges(module: str) -> int:
        """How many build edges a image proof would have to run for this module."""
        proc = subprocess.run(["ninja", "-n", "-j1", _module_target(module)], cwd=ROOT,
                              env=env, capture_output=True, text=True, timeout=120)
        return sum(1 for line in proc.stdout.splitlines() if line.startswith("["))

    def build(module: str) -> str:
        target = _module_target(module)
        proc = None
        for attempt in range(2):
            build_error["msg"] = ""
            subprocess.run([sys.executable, "configure.py"], cwd=ROOT,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            proc = subprocess.run(["ninja", "-j3", target], cwd=ROOT, env=env,
                                  capture_output=True, text=True)
            if proc.returncode == 0:
                break
            # A generator writing build.ninja while ninja reads it used to be reported as
            # LINK-BAD with a different lexing line on each attempt (m8:fn_11_9AB8).
            # Atomic writes fix the cause; one retry protects a screen that started during
            # an overlapping configure. Anything else is a real build failure.
            if attempt == 0 and "lexing error" in (proc.stdout + proc.stderr):
                # Keep the exact manifest that ninja rejected; the epilogue regenerates a
                # clean build.ninja, so without this copy the failing bytes are unrecoverable.
                shutil.copy2(ROOT / "build.ninja",
                             ROOT / "build" / "scratch" / "link_screen" / "lexing_build.ninja")
                continue
            break
        assert proc is not None
        rc = proc.returncode
        # A failed build must never be read as a match: the target file may still be the
        # previous (retail-green) image. Fail loudly at the screen, not at the gate - and
        # say WHY: a suppressed ninja error leaves the operator with an image-hash mismatch
        # and no cause (measured: main:auto_fn_8012706C_text).
        if rc != 0:
            # The tail alone is not a diagnosis: mwldeppc prints FORCEACTIVE warnings first and
            # the real error above them, so 14 lines showed "Link failed" with no cause
            # (main:fn_8017A708). Keep the tail inline AND write the whole output, naming it.
            full = (proc.stdout + proc.stderr)
            log = ROOT / "build" / "scratch" / "link_screen" / "last_build_failure.log"
            log.parent.mkdir(parents=True, exist_ok=True)
            log.write_text(f"# ninja -j3 {target}  rc={rc}\n" + full)
            tail = full.strip().splitlines()[-14:]
            build_error["msg"] = (f"build failed (ninja rc={rc}) for {target}: "
                                  + " | ".join(line.strip() for line in tail if line.strip())
                                  + f" | full log: {log.relative_to(ROOT)}")
            print("  " + build_error["msg"], flush=True)
            return ""
        p = ROOT / target
        return _hash(p) if p.is_file() else ""

    # Remember and remove every candidate first, so a screen of one unit cannot be helped
    # or hurt by another candidate.
    # The screen mutates the registered recipe maps through stage(); put them back exactly
    # as found when it ends, whether it passed or not.
    conf = ROOT / "config" / VERSION
    conf_backup = backups / "config"
    conf_backup.mkdir(parents=True, exist_ok=True)
    conf_files = ["unit_mw.json", "unit_flags.json", "unit_post.json", "unit_post_after.json"]
    conf_stamps: dict[str, int] = {}
    for name in conf_files:
        src = conf / name
        if src.is_file():
            shutil.copy2(src, conf_backup / name)
            conf_stamps[name] = src.stat().st_mtime_ns

    # A killed screen must not leave staged sources and registered recipes behind: db sync
    # then sees a green build that includes them and marks units matched that never went
    # through a drain. atexit runs on SystemExit/SIGTERM-as-SystemExit as well as normal exit.
    import atexit
    _state = {"cleaned": False}
    # splits.txt as it stood before any join this screen writes. Filled in below, restored both
    # by the normal epilogue and by the atexit hook, so a killed screen cannot leave the tree
    # describing a joined TU whose source was never installed.
    split_snap: dict[Path, str] = {}

    def _restore_split() -> bool:
        """Put the split back to its pre-join text and re-split. True when it changed anything."""
        changed = False
        for path, text in split_snap.items():
            try:
                if path.is_file() and path.read_text() == text:
                    continue
                path.write_text(text)
                changed = True
            except OSError:
                pass
        if changed:
            subprocess.run([str(ROOT / "build" / "tools" / "bin" / "dtk"), "dol", "split",
                            f"config/{VERSION}/config.yml", f"build/{VERSION}"],
                           cwd=ROOT, capture_output=True)
        return changed

    def _emergency_cleanup() -> None:
        if _state["cleaned"]:
            return
        for e in rows:
            module, name = _unit_from(e)
            if f"{module}:{name}" in matched:
                continue  # installed units were never staged; their sources are the tree
            try:
                for stale in (in_tree(module, name, ".c"), in_tree(module, name, ".cp")):
                    stale.unlink(missing_ok=True)
            except OSError:
                pass
        for name in conf_files:
            bak = conf_backup / name
            if bak.is_file():
                try:
                    shutil.copy2(bak, conf / name)
                except OSError:
                    pass
        _restore_split()

    atexit.register(_emergency_cleanup)

    # An installed unit is already in the tree and already link-proven; removing its source
    # to "screen" it deletes committed work (12 matched units lost their sources this way).
    import sqlite3
    matched: set[str] = set()
    try:
        con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=60)
        matched = {f"{m}:{n}" for m, n in con.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        con.close()
    except Exception:  # noqa: BLE001
        matched = set()

    if rows and all(f"{m}:{n}" in matched for m, n in map(_unit_from, rows)):
        print(f"link_screen: all {len(rows)} unit(s) already installed; nothing to build",
              flush=True)
        return list(rows)

    saved: dict[str, str] = {}
    for e in rows:
        module, name = _unit_from(e)
        if f"{module}:{name}" in matched:
            continue
        # The manifest's own `src` is the candidate; a unit already in the tree may have no
        # separate scratch copy. Prefer the manifest path, fall back to the tree spelling.
        cand = Path(e.get("src") or "")
        if not cand.is_absolute():
            cand = ROOT / cand
        if not cand.is_file():
            cand = src_path(module, name)
        if cand.is_file():
            # Back up BEFORE removing the tree copy: the manifest often points at the tree
            # file itself (an installed unit), and unlinking first destroyed the candidate.
            keep = backups / f"{module}__{name}{cand.suffix.lower()}"
            shutil.copy2(cand, keep)
            saved[f"{module}:{name}"] = str(keep)
        for stale in (in_tree(module, name, ".c"), in_tree(module, name, ".cp")):
            stale.unlink(missing_ok=True)

    # Baseline: with every candidate absent, the image must already match retail. If it does
    # not, every unit would be blamed for a tree that is red before the screen starts (a
    # stale artifact left by the last candidate build is enough).
    base_module = _unit_from(rows[0])[0] if rows else "main"
    base_target = _module_target(base_module)
    want = expected.get(base_target, "")
    # An image proof of ONE unit should never absorb somebody else's rebuild. Measured
    # 2026-11-10: a single `unit_sections(image=true)` spent 15+ minutes inside ninja
    # recompiling ~1,834 objects because the tree was dirty before it started, with no
    # output and no ceiling. Refuse at the first step, with the number, instead.
    pending = pending_edges(base_module)
    limit = int(os.environ.get("SFA_SCREEN_MAX_PENDING", "400"))
    if pending > limit:
        # A KILLED build truncates `.ninja_deps`: ninja then prints "premature end of file;
        # recovering" and reports EVERY edge dirty, so this refusal fired on a tree that was
        # green seconds earlier (measured: 3,527 then 3,741 pending for main.dol and m9.rel,
        # every install blocked). Repair the deps log first - it is deterministic and takes a
        # second - and only then judge the tree.
        try:
            import subprocess as _sp  # noqa: PLC0415
            _sp.run([sys.executable, "tools/deps_repair.py", "--apply"], cwd=str(ROOT),
                    capture_output=True, text=True, timeout=120)
        except Exception:  # noqa: BLE001 - a failed repair just leaves the refusal
            pass
        pending = pending_edges(base_module)
    if pending > limit:
        raise ScreenError(
            f"the build tree is dirty: {pending} edges pending for {base_target}. An "
            f"image proof would run that rebuild inside this call, so it is refusing "
            f"instead. Run `ninja -j3 {base_target}` (or the gate) once, then retry; "
            f"SFA_SCREEN_MAX_PENDING raises this limit.")
    here = ROOT / base_target
    got = _hash(here) if here.is_file() else ""
    if not (want and got == want):
        got = build(base_module)
    if want and got != want:
        # Raising beats returning a sentinel: the drain and the MCP image_proof both iterate
        # the return value, and a bare `return 2` surfaced as
        # "TypeError: 'int' object is not iterable" instead of naming the real problem.
        raise ScreenError(
            f"baseline image is red ({got[:12]} != {want[:12]}); "
            f"rebuild the tree before screening")

    # A joined TU has no retail object until its members' blocks are merged: dtk emits one
    # object per split block, so a joined source screened against the unjoined split is
    # compiled into a member's own slot and the link dies with
    #   multiply-defined: 'fn_8005E318' in auto_03_8005E318_text.o
    # (measured: main:auto_fn_8005E0F0_text, 4 members, merged .text 0x8005E0F0..0x8005E478 =
    # 904 B vs the 552 B single-unit dispatch). Write the same join the installer will, and put
    # splits.txt back in the epilogue below, so the screen measures the joined TU and the tree
    # is left exactly as found.
    # A join is a real edit even when the joined unit's NAME is already installed: the same name
    # can absorb a sibling that is open (m10:fn_13_6A1C + fn_13_6AC4), and the installed member's
    # object then changes size. Filtering on the name alone made the screen answer "all 1 unit(s)
    # already installed; nothing to build" for that row - so the join was installed WITHOUT its
    # image being screened. Only skip a join when EVERY member is already matched (a true no-op).
    def _all_members_matched(e: dict) -> bool:
        mem = list(e.get("join") or [])
        if not mem:
            return True
        return all((m if ":" in m else f"{_unit_from(e)[0]}:{m}") in matched for m in mem)

    joined = [e for e in rows if e.get("join") and not _all_members_matched(e)]
    if joined:
        for path in [conf / "splits.txt", *sorted(conf.glob("*/splits.txt"))]:
            if path.is_file():
                split_snap[path] = path.read_text()
        problems = _IU.apply_joins(joined)
        if problems:
            for p in problems:
                print("  " + p, flush=True)
            _restore_split()
            _state["cleaned"] = True
            raise ScreenError("the join could not be written: " + problems[0])
        print(f"link_screen: joined {', '.join(e['unit'] for e in joined)}", flush=True)

    results = []
    safe = []
    staged_any = False
    LAST_ERRORS.clear()
    for e in rows:
        module, name = _unit_from(e)
        key = f"{module}:{name}"
        if key in matched:
            results.append({"unit": key, "safe": True, "verdict": "already installed"})
            safe.append(e)
            print(f"  SAFE {key} (already installed)", flush=True)
            continue
        if key not in saved:
            results.append({"unit": key, "verdict": "unverified: no source"})
            continue
        kept = Path(saved[key])
        if not _in_splits(module, name):
            results.append({"unit": key, "safe": False,
                            "verdict": "not in the current splits (no build configuration)"})
            print(f"  BAD {key}: not in the current splits", flush=True)
            continue
        # Copy to the extension the BUILD will use, not the one the body happens to carry: a
        # C++ body stored as `.c` was copied to `src/<name>.c` here while stage() then wrote
        # `src/<name>.cp`. configure.py globs BOTH, the `.c` copy was compiled with -lang=c and
        # died on `extern "C" {`, and three 100% units reported LINK-BAD (lane135).
        import install_units as _IU  # noqa: PLC0415
        shutil.copy2(kept, in_tree(module, name, _IU.unit_ext(kept)))
        force_fresh(module, name)
        staged_any = True
        # The build applies the REGISTERED recipe and post (unit_mw/unit_flags/unit_post),
        # not the manifest's fields. Screening without staging measured the raw body, so a
        # unit whose exactness lives in its post looked link-bad (all six m4 results were
        # this artefact). stage() is what a drain does before building.
        try:
            sys.path.insert(0, str(ROOT / "tools"))
            import install_units as IU  # noqa: PLC0415
            entry = dict(e)
            entry["unit"] = f"{module}:{name}"
            problems = IU.stage([entry], False)
            # stage() rewrites the registered recipe maps; refresh the stamp so the restore
            # below recognises OUR write. Comparing the current mtime with the snapshot taken
            # before the screen skipped every restore (stage always bumps it), so an MCP
            # image_proof left unit_mw/flags/post drift behind for the life of the server.
            for cname in conf_files:
                cpath = conf / cname
                if cpath.is_file():
                    conf_stamps[cname] = cpath.stat().st_mtime_ns
            if problems:
                print(f"  stage: {problems[:1]}", flush=True)
        except Exception as exc:  # noqa: BLE001
            print(f"  stage failed for {key}: {exc}", flush=True)
        got = build(module)
        target = _module_target(module)
        want = expected.get(target, "")
        ok = bool(got) and got == want
        results.append({"unit": key, "safe": ok, "hash": got[:12], "target": target,
                        **({"error": build_error["msg"]} if not ok and build_error["msg"]
                           else {})})
        # The caller (unit_sections) reported only "the object changes the built image" when
        # the real cause was a build failure - "addr_form_pre: command not found" (lane104
        # #197). Keep the reason addressable, not just printed. Only a FAILED row pays for the
        # image diff: keeping and hashing a passing image on every row was wasted work.
        LAST_ERRORS.pop(key, None)
        if not ok:
            LAST_ERRORS[key] = (build_error["msg"] or
                                _explain_image_mismatch(module, name, ROOT / target) or
                                ("image hash differs: the built image is not the retail one"))
        if ok:
            safe.append(e)
        else:
            src_path(module, name).unlink(missing_ok=True)
        print(f"  {'SAFE' if ok else 'LINK-BAD'} {key}", flush=True)

    if together and len(safe) > 1:
        for e in safe:
            module, name = _unit_from(e)
            kept = Path(saved[f"{module}:{name}"])
            shutil.copy2(kept, in_tree(module, name, kept.suffix))
            force_fresh(module, name)
        got = build("main")
        want = expected.get("build/GF7E01/main.dol", "")
        print(f"  combined: {'SAFE' if got == want else 'LINK-BAD'} ({got[:12]})", flush=True)

    # Put the tree back to the green baseline: drop every candidate and rebuild the image
    # one last time, so a failed screen does not leave a red artifact behind. When nothing
    # was staged there is nothing to undo, and a rebuild here was a third full ninja run
    # per proof for no change.
    baseline_after: dict[str, str] = {}
    if staged_any or split_snap:
        # Restore the split BEFORE the baseline rebuild: the image has to be proven again from
        # the tree a drain would actually leave behind (the members' own units), not from a
        # join this screen wrote for its own measurement.
        if _restore_split():
            staged_any = True
        for e in rows:
            module, name = _unit_from(e)
            if f"{module}:{name}" in matched:
                continue
            for stale in (in_tree(module, name, ".c"), in_tree(module, name, ".cp")):
                stale.unlink(missing_ok=True)
        for module in {_unit_from(e)[0] for e in rows}:
            baseline_after[module] = build(module)

    # ATTRIBUTION. The baseline at the start was judged from the ARTIFACT's hash, so a stale
    # object that still hashed to retail hid a tree whose sources no longer reproduce it; the
    # first candidate then forced the rebuild, the image moved for reasons the candidate does
    # not own, and every real row was refused. Measured: land of 5 rows at 2026-11-12 05:19
    # refused all 5 while the only two "safe" rows were units link_screen short-circuits as
    # already installed (it never built them). The rebuild just above is the honest baseline:
    # with every candidate removed, this tree must still reproduce retail, or no refusal in
    # this screen can be attributed to a unit.
    red = {m: h for m, h in baseline_after.items()
           if expected.get(_module_target(m)) and h != expected[_module_target(m)]}
    if red and any(not r.get("safe") for r in results):
        m, h = next(iter(red.items()))
        want_m = expected[_module_target(m)]
        msg = (f"the tree does not reproduce the retail image: with every candidate removed "
               f"{_module_target(m)} rebuilds to {h[:12]} instead of {want_m[:12]}. The "
               f"refusal(s) in this screen are NOT attributable to their units - a stale "
               f"object elsewhere moved the image. Rebuild the tree and re-screen.")
        for r in results:
            if not r.get("safe"):
                r["verdict"] = "unattributable: the tree itself no longer reproduces retail"
                LAST_ERRORS[r["unit"]] = msg
        print(f"link_screen: {msg}", flush=True)
        raise ScreenError(msg)

    for name in conf_files:
        bak = conf_backup / name
        dst = conf / name
        # Do not clobber a recipe written by a drain while this screen ran: restoring the
        # snapshot unconditionally deleted mbg1:fn_20_9560's registered recipe and turned
        # mbg1.rel red. Only restore a file nobody else has rewritten.
        if not bak.is_file():
            continue
        if dst.is_file() and conf_stamps.get(name) != dst.stat().st_mtime_ns:
            continue
        shutil.copy2(bak, dst)

    _state["cleaned"] = True
    print(f"link_screen: {len(safe)}/{len(rows)} link-safe")
    for r in results:
        if not r.get("safe"):
            print(f"  BAD {r['unit']}: {r.get('verdict') or 'image hash differs'}")
    if clean_path is not None:
        clean_path.write_text(json.dumps(safe, indent=1))
        # A manifest may live outside the repo (a lane's scratch dir, /tmp/opencode). This
        # raised ValueError AFTER the batch had been proved, which read as "submit failed;
        # nothing drained" and cost every /tmp manifest its land.
        try:
            shown = clean_path.relative_to(ROOT)
        except ValueError:
            shown = clean_path
        print(f"link_screen: wrote {shown}")
    return safe


def _honor_lock_holder(owner: int, path: Path) -> bool:
    """Is the live process holding the build lock a real screen/drain we must wait for?

    The lock is a pid file, so a screen run INSIDE the long-lived MCP server records the
    server's pid. Recognising only `integrate.py`/`link_screen` in the cmdline made that lock
    look abandoned and a second screen stole it - two builds of main.dol at once, and the
    loser failed with "Could not read file magic" (a LINK-BAD verdict on a good unit). Honor
    any live holder: a drain, a CLI screen, a land_manifest, or a server-hosted screen that
    started recently. Only a lock older than `_SERVER_LOCK_STALE_S` is reclaimed, so a
    cancelled tool call cannot wedge the tree forever.
    """
    import time as _time
    try:
        own_cmd = (Path(f"/proc/{owner}/cmdline").read_bytes()
                   .replace(b"\0", b" ").decode(errors="replace"))
    except OSError:
        return False
    if any(k in own_cmd for k in ("integrate.py", "link_screen", "land_manifest.py",
                                  "mcp/server.py", "unit_sections.py")):
        # A live holder is honoured, but a holder that is ALIVE AND IDLE is not a build: a
        # `jobmain.py unit_sections` job sat asleep with this lock for 25 minutes and no
        # link_screen/ninja child, refusing every lane's proof (lane107 #243). If it has no
        # children and the lock is older than five minutes, treat it as abandoned.
        try:
            age = _time.time() - path.stat().st_mtime
        except OSError:
            age = 0.0
        if age > 300.0:
            try:
                kids = Path(f"/proc/{owner}/task/{owner}/children").read_text().split()
            except OSError:
                kids = []
            if not kids:
                print(f"link_screen: reclaiming {path.name} from idle pid {owner} "
                      f"(held {age:.0f}s, no build children)", flush=True)
                return False
        return True
    try:
        age = _time.time() - path.stat().st_mtime
    except OSError:
        return False
    return age < _SERVER_LOCK_STALE_S


# A server-hosted screen that died mid-run leaves the lock behind; past this age it is
# reclaimed. The longest legitimate screen is a few minutes, so an hour is generous.
_SERVER_LOCK_STALE_S = 3600.0


# The lock FILE serialises processes; this lock serialises THREADS. Two tool calls in one MCP
# server each saw the lock file held by their own pid (`owner != os.getpid()` is false) and
# reclaimed it, so two screens built the same module concurrently - measured as a corrupt
# build/GF7E01/src/*.o ("Unknown file magic") and a red main.elf.
_PROCESS_LOCK = threading.Lock()


def _take_build_lock(timeout_s: int = 3600) -> Path:
    """Serialise the screen with a drain.

    Both rewrite config/GF7E01/unit_*.json and stage sources into src/; running them together
    makes the image hash depend on interleaving (a screen restoring a config snapshot next to
    a drain's staging turned mbg1.rel red). The drain already takes this exact lock file, so a
    screen that holds it also blocks a new drain, and a drain holding it blocks the screen.
    """
    import time as _time
    if not _PROCESS_LOCK.acquire(timeout=timeout_s):
        raise SystemExit("link_screen: another screen in this process is still running")
    queue = ROOT / "build" / "scratch" / "queue"
    queue.mkdir(parents=True, exist_ok=True)
    path = queue / "drain.lock"
    deadline = _time.time() + timeout_s
    try:
        return _acquire_lock_file(path, deadline)
    except BaseException:
        _PROCESS_LOCK.release()
        raise


def _release_build_lock(path: Path) -> None:
    """Drop the file lock and the in-process lock together."""
    try:
        path.unlink(missing_ok=True)
    finally:
        _PROCESS_LOCK.release()


def _acquire_lock_file(path: Path, deadline: float) -> Path:
    import time as _time
    while True:
        try:
            fd = os.open(path, os.O_CREAT | os.O_EXCL | os.O_WRONLY, 0o644)
        except FileExistsError:
            try:
                owner = int(path.read_text().strip() or 0)
            except (OSError, ValueError):
                owner = 0
            alive = owner > 0 and Path(f"/proc/{owner}").exists()
            if alive and owner != os.getpid() and _honor_lock_holder(owner, path):
                if _time.time() > deadline:
                    raise SystemExit("link_screen: a drain is running; wait for it to finish")
                _time.sleep(5)
                continue
            path.unlink(missing_ok=True)
            continue
        os.write(fd, str(os.getpid()).encode())
        os.close(fd)
        return path


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--all", action="store_true")
    a = ap.parse_args(argv)
    manifest = Path(a.manifest)
    if not manifest.is_absolute():
        manifest = ROOT / manifest
    rows = json.loads(manifest.read_text())
    out = manifest.with_name(manifest.stem + ".clean.json") if a.apply else None
    try:
        safe = screen_entries(rows, out, a.all, take_lock=True)
    except ScreenError as exc:
        print(f"link_screen: {exc}", flush=True)
        return 2
    return 0 if len(safe) == len(rows) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
