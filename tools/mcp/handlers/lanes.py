#!/usr/bin/env python3
"""The recovery lanes: what the waves actually run, exposed as one tool surface.

Everything here exists because it closed units this project could not close by hand:
whole-TU context, prior-body recall, the SDK ladder, the extab class, and the
measurements that ruled lanes out. The shell CLIs are the source of truth; these
handlers wrap the same code so a wave can ask a question without shelling out and
without inventing a second command vocabulary.

Two rules are load-bearing and are applied here, not left to the caller:

* a candidate object is scored through the build's own post chain (link_alias,
  reloc_offset_alias, autopost) and through `match.build_like_install`, so a unit
  that legitimately retargets a private pool symbol, or that needs
  `-Cpp_exceptions on` to emit its exception tables, is not reported as broken;
* a lane runs as a job, because a 22-compiler x 8-flag pass takes minutes and an
  MCP call must not.
"""
from __future__ import annotations

import json
import os
import re
import signal
import subprocess
import sys
import time
import tempfile
from pathlib import Path

import db
import knowledge
import match as M
import paths


# A post step is a Python start (0.1-1 s); a whole chain is dozens of them. Neither had a
# ceiling, so one wedged post_step/objcopy/wibo child hung the caller forever - and on the
# compute lane `abandon=False` means the MCP call could not even time out. The chain is run
# in its own session so the deadline kills the STEPS too, not just the shell that started
# them (subprocess.run(timeout=...) leaves grandchildren running).
CHAIN_TIMEOUT = float(os.environ.get("SFA_POST_CHAIN_TIMEOUT", "600"))
STEP_TIMEOUT = float(os.environ.get("SFA_POST_STEP_TIMEOUT", "120"))


def run_bounded(cmd, timeout_s: float, shell: bool = False) -> subprocess.CompletedProcess:
    """Run a command with a real deadline and kill its whole process group on expiry.

    Returns exit code 124 and a reason (the same convention as `match._run_tool`) so the
    caller reports WHICH step wedged instead of hanging until the server is restarted.
    """
    started = time.time()
    proc = subprocess.Popen(
        cmd, shell=shell, cwd=paths.ROOT,
        stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
        stdin=subprocess.DEVNULL, start_new_session=True,
    )
    try:
        out, err = proc.communicate(timeout=timeout_s)
    except subprocess.TimeoutExpired:
        out, err = "", ""
        for sig in (signal.SIGTERM, signal.SIGKILL):
            try:
                os.killpg(proc.pid, sig)
            except ProcessLookupError:
                break
            try:
                out, err = proc.communicate(timeout=3)
                break
            except subprocess.TimeoutExpired:
                continue
        label = cmd if isinstance(cmd, str) else " ".join(str(c) for c in cmd)
        reason = (f"timed out after {timeout_s:g}s ({time.time() - started:.1f}s "
                  f"wall): {label[:200]}")
        return subprocess.CompletedProcess(cmd, 124, out or "", ((err or "") + "\n" + reason))
    return subprocess.CompletedProcess(cmd, proc.returncode, out or "", err or "")


def _flatten_flags(flags) -> list[str]:
    """One token per element: `["-Cpp_exceptions on"]` is one argv string, not one option.

    lane_brief prints the stored recipe's flags as a single string, and passing that tuple back
    verbatim made mwcc fail with "Unknown option 'Cpp_exceptions on'" (mid17).
    """
    import shlex as _shlex  # noqa: PLC0415
    out: list[str] = []
    for f in (flags or []):
        text = str(f)
        if any(c.isspace() for c in text.strip()):
            out.extend(_shlex.split(text))
        elif text.strip():
            out.append(text.strip())
    return out


_MODULE_DEFAULT: dict[str, tuple] = {}


def _module_default(module: str) -> tuple[str | None, list[str] | None]:
    """The (compiler, flags) the module's MATCHED units actually use.

    A unit with nothing registered fell back to a hardcoded `GC/1.3.2` plus `-O4,p` for every
    REL module, but m4 has 645 matched units and every one of them builds with GC/1.3 - so a
    lane seeded on the brief's recipe was 16 folded points off and never closed the unit
    (lane167 #485). The module's own matched population is the honest default; the hardcoded
    value stays as the last resort for a module with nothing matched.
    """
    if module in _MODULE_DEFAULT:
        return _MODULE_DEFAULT[module]
    comp, flags = None, None
    try:
        import sqlite3 as _sql  # noqa: PLC0415
        import json as _json  # noqa: PLC0415
        import collections as _col  # noqa: PLC0415
        con = _sql.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=30)
        try:
            rows = list(con.execute(
                "SELECT name FROM unit WHERE module=? AND status='matched'", (module,)))
        finally:
            con.close()
        _mw, _fl, _ = _conf()
        c = _col.Counter((_mw.get(f"{module}:{n[0]}") or _mw.get(n[0])) for n in rows)
        c.pop(None, None)
        if c:
            comp = c.most_common(1)[0][0]
        f = _col.Counter(tuple(_fl.get(f"{module}:{n[0]}") or _fl.get(n[0]) or ())
                         for n in rows)
        f.pop((), None)
        if f:
            flags = list(f.most_common(1)[0][0])
    except Exception:  # noqa: BLE001 - a default must never fail a measurement
        comp, flags = None, None
    _MODULE_DEFAULT[module] = (comp, flags)
    return comp, flags


def _module_flags(module: str, flags: list[str] | None) -> list[str]:
    """`match.with_module_flags`, tolerating a server that loaded match before it existed.

    The MCP server holds its modules for the life of the process; editing match.py adds a
    function that the long-lived handle does not see, and the failure is an AttributeError
    deep inside a scoring call - one wave reported match_score and unit_diff as "broken"
    for exactly this reason. Reload once, then fall back to the rule itself.
    """
    fn = getattr(M, "with_module_flags", None)
    if fn is None:
        import importlib  # noqa: PLC0415
        try:
            importlib.reload(M)
        except Exception:  # noqa: BLE001 - a reload failure must not kill the tool
            pass
        fn = getattr(M, "with_module_flags", None)
    if fn is not None:
        return fn(module, flags)
    out = list(flags or [])
    if any(f.startswith("-sdata") for f in out):
        return out
    if module and module != "main":
        out += ["-sdata", "0", "-sdata2", "0"]
    if module in ("mbg0", "mbg1", "mbg2"):
        out += ["-use_lmw_stmw", "off"]
    return out


CONF = paths.ROOT / "config" / "GF7E01"
CACHE = paths.ROOT / "build" / "scratch" / "mcp"

# Lane name -> script. Only tools that (a) exist, (b) take a plain argv and
# (c) are safe to run unattended belong here; a lane that stages into src/ is
# excluded on purpose and must go through install_units instead.
LANES = {
    "prior_harvest": "prior_harvest.py",
    "sdk_sweep": "sdk_sweep.py",
    "sdk_statics": "sdk_statics.py",
    "sdk_tu": "sdk_tu.py",
    "sdk_run_sweep": "sdk_run_sweep.py",
    "extab_recall": "extab_recall.py",
    "extab_sweep": "extab_sweep.py",
    "extab_index": "extab_index.py",
    "shortpath_sweep": "shortpath_sweep.py",
    "reloclass": "reloclass.py",
    "recall_prior": "recall_prior.py",
    "prevsrc_sweep": "prevsrc_sweep.py",
    "band_recover": "band_recover.py",
    "temp_last": "temp_last.py",
    "pattern_match": "pattern_match.py",
    "dup_harvest": "dup_harvest.py",
    "twin_harvest": "twin_harvest.py",
    "lift_batch": "lift_batch.py",
    "interp_cases": "interp_cases.py",
    "magic_double": "magic_double.py",
    "variant_lab": "variant_lab.py",
    "claim": "claim.py",
    "ghidra_lift": "ghidra_lift.py",
    "ghidra_run": "ghidra_run.py",
    "tu_join": "tu_join.py",
    "data_solve": "data_solve.py",
    # The measurement and reconstruction engines built since the lane list was written.
    # They are exposed here so an agent can call them through the MCP instead of shelling
    # out and re-deriving the flags, the post chain, or the module's addressing mode.
    "wall_atlas": "wall_atlas.py",
    # The atlas's own calibration: re-measures every row with a body through the install
    # chain and stores the delta. Without it a wave cannot tell a real near-miss from an
    # alignment score, and the queue's P inherits the error.
    "atlas_truth": "atlas_truth.py",
    "clone_index": "clone_index.py",
    "clone_convert": "clone_convert.py",
    "phantom_args": "phantom_args.py",
    "lift_scaffold": "lift_scaffold.py",
    "lift_score": "lift_score.py",
    "relm_rescore": "relm_rescore.py",
    "savereg_census": "savereg_census.py",
    "sib_census": "sib_census.py",
    "split_census": "split_census.py",
    "needstu_census": "needstu_census.py",
    "lever_sweep": "lever_sweep.py",
    "reg_homes": "reg_homes.py",
    "convnode": "convnode.py",
    "opt_lattice": "opt_lattice.py",
    "atlas_grind": "atlas_grind.py",
    "extab_hand_scout": "extab_hand_scout.py",   # entry screen for the largest blocker
    "extab_hand_draft": "extab_hand_draft.py",
    "extab_hand_resweep": "extab_hand_resweep.py",
    "extab_hand_cluster": "extab_hand_cluster.py",
    "extab_hand_residuals": "extab_hand_residuals.py",
    "m4sd_survey": "m4sd_survey_w_m4sda.py",
    "comment_fix": "comment_fix.py",
    "status_reconcile": "status_reconcile.py",
    "payload_reg": "payload_reg.py",
    # Lanes the waves were already calling from a shell: each one owns a queue blocker or a
    # whole measurement stage, and leaving it out is how an agent ends up re-deriving the
    # flags and the post chain that these handlers exist to centralise.
    "sdk_match": "sdk_match.py",            # SDK fingerprint index; cited by the bodies of every SDK unit
    "score_unit": "score_unit.py",          # per-unit/per-directory scorer the waves invoke directly
    "jt_lane": "jt_lane.py",                # the jumptable blocker (81 units, 278 KB)
    "poolfam_wave": "poolfam_wave.py",      # the pool blocker (710 units, 791 KB)
    "w_ataddr": "w_ataddr.py",              # address-matched rewrite/score engine added after the lane list
    "interp_wall": "interp_wall.py",        # interpreter residual table, owned in the database
    "gh2_bagsim": "gh2_bagsim.py",          # bag overlap: body right, scheduling wrong
    "gh2_sweep": "gh2_sweep.py",            # current Ghidra generation: recipe sweep over repaired bodies
    "gh2_remedy": "gh2_remedy.py",          # current Ghidra generation: mechanical repair
    "gh2_atlas": "gh2_atlas.py",            # current Ghidra generation: population census against m2c
    # The queue's own gate: every work source is checked against the current split before
    # a wave trusts it. A drain once installed nothing for 60 already-matched units and
    # 5 units that no longer existed; this lane is the check that stops that recurring.
    "queue_audit": "queue_audit.py",
}

# A lane that writes build objects or the database is not unattended-safe. lane_run takes any
# argv, so `comment_fix --apply` or `status_reconcile --apply` was reachable from an agent; the
# whitelist comment claimed otherwise. These need SFA_OPERATOR=1.
OPERATOR_ONLY = {"comment_fix", "status_reconcile", "split_census", "mbfix"}

POST_CHAIN = ("link_alias.py", "reloc_offset_alias.py", "autopost.py")


def _json(path: Path) -> dict:
    try:
        return json.loads(path.read_text())
    except (OSError, json.JSONDecodeError):
        return {}


def _conf() -> tuple[dict, dict, dict]:
    return (_json(CONF / "unit_mw.json"), _json(CONF / "unit_flags.json"),
            _json(CONF / "unit_post.json"))


# build.ninja is the only file that says what the link will actually compile a unit with:
# unit_mw.json holds the registered overrides, and a unit with no entry inherits its
# library's default (GC/2.6 for the game lib, GC/1.3.2 for a REL, GC/1.2.5n for the SDK).
# Scoring from the registration alone therefore used a different compiler than the build
# for 1,740 installed units. Parsed once per build.ninja mtime, not once per score.
_NINJA_MW: dict = {"stamp": None, "map": {}}


def _ninja_mw(module: str, name: str) -> str | None:
    """The mw_version build.ninja carries for this unit, or None when it has no rule."""
    path = paths.ROOT / "build.ninja"
    try:
        st = path.stat()
    except OSError:
        return None
    stamp = (st.st_mtime_ns, st.st_size)
    if _NINJA_MW["stamp"] != stamp:
        import re  # noqa: PLC0415 - only needed when the graph is re-read

        mapping: dict[tuple[str, str], str | None] = {}
        current: tuple[str, str] | None = None
        for line in path.read_text(errors="replace").splitlines():
            if not line.strip():
                current = None
                continue
            m = re.match(r"^build build/GF7E01/((?:[^/\s]+/)?src)/(\S+)\.o: mwcc\b", line)
            if m:
                current = (m.group(1), m.group(2))
                mapping[current] = None
                continue
            if current is not None:
                mm = re.match(r"^  mw_version = (\S+)", line)
                if mm:
                    mapping[current] = mm.group(1)
        _NINJA_MW["stamp"] = stamp
        _NINJA_MW["map"] = mapping
    sub = "src" if module == "main" else f"{module}/src"
    return _NINJA_MW["map"].get((sub, name))


# Post tools whose only object argument is the candidate and that derive the retail object
# from it. A lane stages the candidate in a temp directory, so the derivation finds nothing
# and the retarget silently no-ops; they take the retail object as an optional second argv.
RETARGET_DERIVES_RETAIL = ("pool_sym.py", "autopost.py")


def _ninja_shell(command: str) -> str:
    """Turn a unit_post.json value into the shell line the build actually runs.

    configure._escape_ninja_dollars wraps every token that carries a literal `$` in
    single quotes and doubles the `$`; ninja then unescapes `$$` back to `$` before
    handing the command to /bin/sh. Running the raw config instead leaked `$$79` (or let
    the shell expand `$79` to nothing) straight to the tool, so the same post succeeded in
    the ninja build and failed on every measurement path - `main:fn_80139450` then aborted
    its chain at data_extern and kept one extra .rela.sdata relocation that the build never
    produced. This reproduces configure's two layers without importing configure (which
    loads every config map at import time).
    """
    out = []
    for token in command.split(" "):
        if "$" in token and not token.startswith("$python") and "'" not in token:
            token = "'" + token.replace("$", "$$") + "'"
        out.append(token)
    return " ".join(out).replace("$$", "$")


def _retarget_post(command: str, module: str, name: str, obj: Path,
                   retail: Path) -> str:
    """Point a registered post command at the staged object, never at the build tree.

    unit_post.json is keyed `module:unit` for a REL module and by the bare stem for main,
    and its commands name the object as `build/GF7E01/[<module>/]src/<unit>.o`. Rewriting
    only the main-module path left every REL command operating on the installed object:
    the measurement then scored an unmodified candidate (and rewrote the build's own
    object). All four spellings are rewritten here.
    """
    # ONE pass, longest pattern first. Sequential str.replace over these patterns re-matched
    # inside the absolute path it had just inserted (the retail path ends with the REL retail
    # pattern), producing `ROOT/ROOT/build/...` - the FileNotFoundError a lane reported.
    pairs = {
        f"build/GF7E01/src/{name}.o": str(obj),
        f"build/GF7E01/{name}.o": str(obj),
        f"build/GF7E01/{module}/src/{name}.o": str(obj),
        f"build/GF7E01/{module}/{name}.o": str(obj),
        # The RETAIL argument is rewritten too. A lane that copied a main-module post onto a
        # REL unit left `build/GF7E01/obj/<name>.o` in the command; only the candidate path
        # was retargeted, so the fixer opened a file that does not exist for this module.
        f"build/GF7E01/obj/{name}.o": str(retail),
        f"build/GF7E01/{module}/obj/{name}.o": str(retail),
    }
    import re as _re  # noqa: PLC0415
    keys = sorted(pairs, key=len, reverse=True)
    pattern = _re.compile("|".join(_re.escape(k) for k in keys))
    cmd = pattern.sub(lambda m: pairs[m.group(0)], command)
    # Idempotency: re-retargeting a command that already contains absolute ROOT paths
    # would match the build-relative pattern inside the absolute path and double it.
    _root = str(paths.ROOT)
    while _root + _root in cmd:
        cmd = cmd.replace(_root + _root, _root)
    # Per segment, not per command. A chained post that merely *mentions* autopost.py used to get
    # the retail path appended to the whole string, so it became `relign.o <obj> <retail> <retail>`
    # and died: a wave's chained repair could never be measured even though it would have installed.
    # Split top-level only: naive " && " splits inside (...)xN groups and corrupts them.
    _parts: list[str] = []
    _cur: list[str] = []
    _depth = 0
    _i = 0
    while _i < len(cmd):
        if cmd.startswith("&&", _i) and _depth == 0:
            _parts.append("".join(_cur).strip())
            _cur = []
            _i += 2
            continue
        _ch = cmd[_i]
        if _ch == "(":
            _depth += 1
        elif _ch == ")":
            _depth = max(0, _depth - 1)
        _cur.append(_ch)
        _i += 1
    _parts.append("".join(_cur).strip())
    _segs = [p for p in _parts if p]
    _out = []
    for segment in _segs:
        if (any(tool in segment for tool in RETARGET_DERIVES_RETAIL)
                and str(retail) not in segment):
            segment = f"{segment} {retail}"
        _out.append(segment)
    cmd = " && ".join(_out)
    # A lane-supplied gated fixer is often written with placeholders. Only registered fixer
    # names got expanded, so a documented `<obj> <retail.o>` command died with
    # `python3:failed(2)` (defect #1800). Substitute both spellings for any command.
    cmd = (cmd.replace("<retail.o>", str(retail))
              .replace("<retail>", str(retail))
              .replace("<obj>", str(obj)))
    return cmd.replace("$python", sys.executable)


def _apply_post(obj: Path, retail: Path, name: str,
                module: str = "main",
                skip_registered: bool = False) -> tuple[list[str], str]:
    """Run the same chain the build runs, so a relocation delta is a real target delta.

    DEFECT #1832: install_units.verify applies a manifest row's `post` INSTEAD OF the
    registered unit_post (it guards the registered run with `if post_cmd and not
    u.get("post")`), then always runs the link_alias/reloc_offset_alias/autopost trio.
    A measuring path that ran BOTH applied a non-idempotent registered chain twice: on
    m8:fn_11_3B74C the second avalanche pass found no pairs and returned 1, so a row that
    reached 100% was reported `registered_chain: refused` and land-time images were
    rejected. Pass skip_registered=True when a manifest post already supplied that chain.
    """
    _, _, post = _conf()
    # Both spellings can appear (a main unit is keyed by bare stem for configure.py and by
    # `main:stem` for manifests); prefer the module-qualified one, fall back to the stem.
    registered = post.get(f"{module}:{name}") or post.get(name)
    ran: list[str] = []
    if registered and not skip_registered:
        cmd = _ninja_shell(_retarget_post(registered, module, name, obj, retail))
        proc = run_bounded(cmd, CHAIN_TIMEOUT, shell=True)
        # The installer does NOT stop the chain when a registered post fails: it runs it with
        # check=False and then always runs link_alias/reloc_offset_alias/autopost. Returning
        # here made the measurement abort where the install carries on, so `m2:fn_6_17F1C`
        # (a registered jumptable_sym that fails before pool_sym has retargeted its pool)
        # measured `unit_post_failed(1)` and "not installable" while the install accepts the
        # same body. Mirror the installer: name the failure, keep going, and let the score say
        # whether the object is right.
        ran.append("unit_post" if proc.returncode == 0
                   else f"unit_post_failed({proc.returncode})")
        # and then the build's own chain, which install_units runs after a registered post for
        # every unit. Returning here made 13 units measure as failures that install at 100%
        # (found by the w_repair wave): link_alias/reloc_offset_alias/autopost are not optional.
    else:
        cmd = ""
    for tool in POST_CHAIN:
        script = paths.TOOLS / tool
        if not script.is_file():
            continue
        # Every post tool takes the retail object as its second argument, autopost
        # included: autopost derives the retail path from the candidate's location,
        # and a lane stages its object in a private temp directory, so the derived
        # path never exists and the three retargets it wraps (pool_sym, jumptable_sym,
        # local_sym_alias) silently no-op. That made every unit that legitimately
        # needs a pool retarget measure as "relocations differ" on this path while
        # the build fixed it - a measurement defect, not a body defect.
        argv = [sys.executable, str(script), str(obj), str(retail)]
        proc = run_bounded(argv, STEP_TIMEOUT)
        if proc.returncode == 124:
            ran.append(f"{tool}_timeout")
        elif proc.returncode == 0:
            ran.append(tool)
    return ran, ""


def _persist_object(obj: Path, module: str, name: str) -> str:
    """Copy a measured object to a per-unit path that survives the scratch prune."""
    import shutil  # noqa: PLC0415

    try:
        dest = paths.ROOT / "scratch" / "tmp" / "posted"
        dest.mkdir(parents=True, exist_ok=True)
        target = dest / f"{module}__{name}.o"
        if not target.is_file() or target.stat().st_size != obj.stat().st_size:
            shutil.copy(obj, target)
        else:
            shutil.copy(obj, target)
        return str(target)
    except OSError:
        return ""


def _prune_stale_lane_dirs(max_age_s: int = 600) -> int:
    """Remove lane-* scratch directories left by measurements older than `max_age_s`."""
    import shutil
    import time
    removed = 0
    try:
        # prune both the in-tree probe dirs and any older /tmp ones
        roots = [paths.ROOT / "scratch" / "tmp", Path(tempfile.gettempdir())]
        for tmp in roots:
            for d in tmp.glob("lane-*"):
                try:
                    if not d.is_dir() or time.time() - d.stat().st_mtime < max_age_s:
                        continue
                    shutil.rmtree(d, ignore_errors=True)
                    removed += 1
                except OSError:
                    continue
    except OSError:
        pass
    return removed


def _flag_delta(requested: list[str] | None, effective: list[str]) -> list[str]:
    """Tokens the recipe added that the caller did not state (multiset difference)."""
    if requested is None:
        return []
    import collections as _col  # noqa: PLC0415
    left = _col.Counter(requested)
    added: list[str] = []
    for tok in effective:
        if left[tok] > 0:
            left[tok] -= 1
        else:
            added.append(tok)
    return added


def _flag_provenance(requested: list[str] | None, effective: list[str],
                     added: list[str] | None = None) -> dict:
    """Report the requested flags, the effective ones, and what the recipe added.

    `flags` stays the EFFECTIVE list (it is what built the object), so every score keeps
    meaning the same thing; `flags_requested` and `flags_augmented` make the difference
    visible instead of leaving a caller to believe its own list was used verbatim.
    """
    if requested is None:
        return {}
    add = _flag_delta(requested, effective) if added is None else list(added)
    return {
        "flags_requested": list(requested),
        "flags_augmented": add,
        "flags_note": ("`flags` is the EFFECTIVE list the compiler received; the entries in "
                       "`flags_augmented` are the module/recipe facts it added to your "
                       "`flags_requested`"),
    }


def _has_opt_off(opts: list) -> bool:
    toks = [str(x) for x in (opts or [])]
    return any(a == "-opt" and b == "off" for a, b in zip(toks, toks[1:]))


def _drop_opt_off(opts: list) -> list:
    """Remove the `-opt off` pair, keeping every other flag (memory model, exceptions)."""
    out: list = []
    toks = list(opts or [])
    i = 0
    while i < len(toks):
        if (i + 1 < len(toks) and str(toks[i]) == "-opt" and str(toks[i + 1]) == "off"):
            i += 2
            continue
        out.append(toks[i])
        i += 1
    return out


#: R_PPC_EMB_SDA21: the relocation mwcc emits for an `@sda21` load. A unit whose RETAIL object
#: carries one was built with small data ENABLED, so `-sdata 0` cannot reproduce it.
SDA21_RELOC = 109


def _has_sda21(module: str, name: str) -> bool:
    try:
        import match as _M  # noqa: PLC0415
        retail = _M.unit_paths(module, name)["retail"]
        if not retail.is_file():
            return False
        import struct as _struct  # noqa: PLC0415
        from w_jt5_reg_alias import Elf  # noqa: PLC0415
        e = Elf(retail)
        return any(r.get("type") == SDA21_RELOC for r in e.relocs())
    except Exception:  # noqa: BLE001 - a probe must never block a measurement
        return False


def _drop_small_data(opts: list) -> list:
    """Remove `-sdata K` / `-sdata2 K` pairs, keeping every other flag."""
    out, skip = [], False
    for tok in opts:
        t = str(tok)
        if skip:
            skip = False
            continue
        if t in ("-sdata", "-sdata2"):
            skip = True
            continue
        out.append(tok)
    return out


def _is_built(module: str, name: str) -> bool:
    """Does the tree have a source for this unit? If so the registry is the build's recipe."""
    root = Path(__file__).resolve().parents[3]
    dirs = [root / "src" / "GF7E01"] if module == "main" else [
        root / "src" / "GF7E01" / module, root / "src" / "GF7E01"]
    for d in dirs:
        for ext in (".c", ".cp", ".s"):
            if (d / f"{name}{ext}").is_file():
                return True
    return False


def resolve_recipe(module: str, name: str, compiler: str | None = None,
                   flags: list[str] | None = None) -> tuple[str, list[str]]:
    """The exact (compiler, flags) a scoring call will use, without compiling.

    Exposed so the selftest can compare it with build.ninja for every installed unit:
    the two agreed by accident while the resolution preferred a cached hint over the
    graph, and 1,740 units were scored at GC/1.3 while the link uses GC/2.6.
    """
    mw, fl, _ = _conf()
    # The recipe is registered under two spellings, and the reader must accept both:
    # `install_units.stage()`/`configure.py` write a REL unit's compiler and flags as
    # `m4:fn_8_44770` (that is the key the build reads), while a main unit uses the bare stem.
    # Reading only the bare stem left every REL unit at this path without its memory model AND
    # without `-Cpp_exceptions off`: `m4:fn_8_44770` compiled with exceptions on (an extra
    # extab/extabindex the retail object does not own) and measured "not installable" for a
    # unit that is installed and green. `verify()` already reads both keys; this did not.
    # `knowledge.hint_get` is deliberately NOT in this chain. A hint is written from a unit's
    # own past attempt, so using it as the compiler turns a failed measurement into evidence
    # about the toolchain: `m0:fn_4_34C8` was measured at the hint's GC/3.0a3 and scored 39.39%
    # where the module's real compiler (GC/1.3) scores the same body 75.76% - eight register
    # words from matching, abandoned because of the default. Registry first, then the build
    # graph, then the module default; never the unit's own history.
    registered_comp = (compiler or mw.get(f"{module}:{name}") or mw.get(name)
                       or _ninja_mw(module, name))
    # `main` keeps its documented default: its recipe comes from build.ninja (`_ninja_mw`) and
    # the selftest pins the resolution against the link. The sibling default is for a REL
    # module, whose units share one compiler and memory model across the whole module.
    _default = (None, None) if module == "main" else _module_default(module)
    comp = registered_comp or _default[0] or (
        "GC/2.6" if module == "main" else "GC/1.3.2")
    opts = _flatten_flags(flags) if flags else list(
        fl.get(f"{module}:{name}") or fl.get(name)
        or (registered_comp and ["-O4,p"]) or (_default[1] if not registered_comp else None)
        or ["-O4,p"])
    # A registered recipe can be a PLACEHOLDER (`-Cpp_exceptions on` with no optimisation
    # level). Scoring under it measures an unoptimised mwcc line, so every score is
    # non-comparable to the rest of the project and `recipe_get().effective` advertised the
    # hole as the recipe to use (lane131 #318). Complete it with the build's own level.
    if not any(str(tok).startswith(("-O1", "-O2", "-O3", "-O4")) for tok in opts):
        opts = ["-O4,p", *opts]
    # A PLACEHOLDER recipe for a unit that is NOT BUILT: `-opt off` turns every optimisation
    # pass off, so the score is not the body's best case and is not comparable with the rest of
    # the project. 74 registry entries carry it, and it made m9:fn_12_26A14 look like 3.59 %
    # when the same body scores 55.99 % under a real recipe (defect #875). Only for an open
    # unit: for an installed one the registry IS the build's recipe, and changing it here would
    # make the measurement disagree with the link - the exact class this function exists to stop.
    # `-sdata 0` DISABLES small data, so a unit whose retail object carries an `@sda21` relocation
    # cannot match under it: main:fn_80195A6C is 420 B under `-sdata 0` and exactly 408 B with the
    # default model. The registered recipe said `-sdata 0`, so the measurement was wrong before any
    # body was written (lane317). Drop the pair for a unit that is not built, and say so.
    if not flags and not _is_built(module, name) and _has_sda21(module, name) and any(
            str(t).startswith("-sdata") for t in opts):
        print(f"resolve_recipe: {module}:{name}'s retail object carries @sda21, so `-sdata 0` "
              f"cannot reproduce it; measuring with small data enabled", file=sys.stderr)
        opts = _drop_small_data(opts)
    if not flags and _has_opt_off(opts) and not _is_built(module, name):
        # DEFECT #1809: the old wording ("this score is not comparable otherwise") read as
        # "the score you are about to see is untrustworthy". The opposite is true: `-opt off`
        # is only a registry placeholder for a unit that has no installed recipe; dropping it
        # and measuring with the optimiser ON is what MAKES the score comparable. The warning
        # must say which flags were actually used, not cast doubt on a valid measurement.
        print(f"resolve_recipe: {module}:{name} is registered with `-opt off` (a placeholder "
              f"for an unreconstructed unit); measuring with the optimiser ON - this score "
              f"IS comparable; register a real recipe when the body lands", file=sys.stderr)
        opts = _drop_opt_off(opts)
    # A REL module was built with small data off (measured from its own relocations:
    # zero SDA21 across every module), so scoring it under main's default memory model
    # makes relocation equality unreachable whatever the body says.
    return comp, _module_flags(module, opts)


_CPP_SUFFIXES = (".cp", ".cpp", ".cc", ".cxx", ".c++")
_CPP_SYNTAX = re.compile(r'extern\s*"C"|\bclass\s+\w+\s*[:{]|\btemplate\s*<|'
                         r'\b(?:public|private|protected)\s*:|\bnew\s+\w+|::', re.MULTILINE)


def _looks_cpp(text: str) -> bool:
    """C++-only syntax a C compiler rejects. Conservative on purpose: a `struct` alone is C."""
    return bool(_CPP_SYNTAX.search(text))


def defined_globals(obj: Path) -> list[str]:
    """Global symbols an object defines (nm type in T/D/B/R/W/V), excluding locals/pools."""
    try:
        out = M.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", "--format=posix",
                     str(obj)]).stdout
    except Exception:  # noqa: BLE001 - no symbol table is "no evidence", not a crash
        return []
    names = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 2 and parts[1] in "TDBRWV" and not parts[0].startswith("@"):
            names.append(parts[0])
    return sorted(set(names))


def symbol_table(obj: Path) -> list[tuple[str, str, int, int]]:
    """Every defined symbol: (name, type, value, size), sorted.

    `defined_globals` answers "is every retail global defined", which cannot see a unit that
    changes LOCAL symbols. The REL hash covers the whole symbol table, so a body whose locals
    differ from the split object passes unit_sections and still moves the image (measured:
    801E4264-class). This is the cheap pre-link view of that difference.
    """
    try:
        out = M.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", "--format=posix",
                     str(obj)]).stdout
    except Exception:  # noqa: BLE001
        return []
    rows = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3:
            try:
                rows.append((parts[0], parts[1], int(parts[2], 16),
                             int(parts[3], 16) if len(parts) > 3 else 0))
            except ValueError:
                continue
    return sorted(rows)


def comparable_symbols(rows: list[tuple[str, str, int, int]]) -> list[tuple[str, str, int, int]]:
    """Symbol rows in the form two objects may be compared in.

    `nm` classifies a symbol by the WRITE flag of the section it lives in, not by its name or
    offset: a literal in `.sdata2` reads `R` in retail's split object and `D` in MWCC's own
    object, because MWCC emits `.sdata2` as a writable section. Comparing the raw letters
    therefore reports a byte-exact unit as a symbol-table mismatch (lane266: `tu_gxframebuf`
    and `tu_80159928` are installed and green, and `unit_sections` still said
    `symtab_equal=false` on `lbl_8038AA70` `D` vs `R`). The read-only/writable distinction is
    a property of the SECTION, which `unit_sections` already compares byte for byte, so fold
    the data letters together and keep everything else (T vs D still catches a symbol that
    moved from code to data).
    """
    fold = {"R": "D", "r": "d", "G": "D", "g": "d", "V": "D", "v": "d"}
    return [(n, fold.get(t, t), v, s) for n, t, v, s in rows]


def symtab_diff(candidate: Path, retail: Path, limit: int = 12) -> dict:
    """Name-level diff of two symbol tables (values/sizes compared for common names)."""
    raw_a, raw_b = symbol_table(candidate), symbol_table(retail)
    a, b = comparable_symbols(raw_a), comparable_symbols(raw_b)
    da = {n: (t, v, s) for n, t, v, s in a}
    db = {n: (t, v, s) for n, t, v, s in b}
    extra = sorted(set(da) - set(db))[:limit]
    missing = sorted(set(db) - set(da))[:limit]
    changed = [n for n in sorted(set(da) & set(db)) if da[n] != db[n]][:limit]
    return {"equal": a == b, "extra": extra, "missing": missing, "changed": changed,
            "candidate_count": len(a), "retail_count": len(b)}


def cpp_required(module: str, name: str, src: Path) -> tuple[bool, str]:
    """Would a C compile of this source fail on C++-only syntax? (shared with manifest_check).

    Retail owning `.extab` is NOT a reason to convert: `build_like_install` retries with
    `-Cpp_exceptions on`, and a `.c` compile with that flag emits extab/extabindex (measured:
    main:auto_fn_8000DDA0_text builds byte-identical as C). Only a body a C parser cannot read
    needs the `.cp` spelling.
    """
    if src.suffix.lower() in _CPP_SUFFIXES:
        return False, ""
    try:
        text = src.read_text(errors="replace")
    except OSError:
        return False, ""
    if _looks_cpp(text):
        return True, "body contains C++-only syntax; a C compile cannot parse it"
    return False, ""


def _cpp_mode(src: Path, retail: Path, obj: Path, name: str) -> tuple[Path, dict]:
    """Pick the compile language the retail object demands, and measure linkage.

    The suffix is the only thing that selects `-lang=c` vs `-lang=c++` (match.build), so a C
    body written for a unit whose retail object owns `.extab` can never produce that section:
    the compile either fails (`extern "C"` is a C syntax error) or succeeds with the tables
    missing. And a `.cp` body without `extern "C"` compiles the right sections but defines
    `fn_8_10AC__FP5Outer` where retail defines `fn_8_10AC` - sections can match while the
    link is wrong.

    Returns the source actually compiled and the evidence: `retail_extab`, `suffix`,
    `converted`/`wrapped`, and after the build `missing_exports` (retail globals the candidate
    does not define) with a linkage hint. A body that is already C++ is never wrapped: class
    member names are supposed to mangle.
    """
    info: dict = {"source": str(src), "suffix": src.suffix.lower(), "retail_extab": False,
                  "converted": False, "wrapped": False}
    try:
        rb = M.section_bytes(retail) if retail.is_file() else {}
    except Exception:  # noqa: BLE001
        rb = {}
    info["retail_extab"] = bool(rb.get("extab") or rb.get("extabindex"))
    info["staged_ext"] = (src.suffix.lower() if src.suffix.lower() in _CPP_SUFFIXES
                          else (".cp" if src.suffix.lower() == ".c" and _looks_cpp(
                              src.read_text(errors="replace")) else src.suffix.lower()))
    effective = src
    if src.suffix.lower() in _CPP_SUFFIXES:
        info["language"] = "c++"
        return effective, info
    info["language"] = "c"
    text = src.read_text(errors="replace")
    if not _looks_cpp(text):
        # Plain C body. `-Cpp_exceptions on` (the retry for a retail object that owns extab)
        # still emits extab/extabindex from C mode, so the C spelling is measured as-is.
        return effective, info
    # The body contains syntax only C++ accepts. Compile it as C++ under a .cp name instead of
    # letting the C compiler fail with a message that says nothing about the real problem.
    # Not wrapped: a body that defines a class must keep C++ linkage. A missing extern "C" on
    # the exported function is then reported as missing_exports below.
    cpp = obj.parent / f"{name}.cp"
    cpp.write_text(text)
    info.update({"converted": True, "compiled": str(cpp),
                 "reason": "body contains C++-only syntax; a C compile cannot parse it"})
    return cpp, info


def _linkage_gap(retail: Path, obj: Path) -> list[str]:
    """Retail globals missing from the candidate: the symbol names the link will not find."""
    try:
        rb = M.section_bytes(retail) if retail.is_file() else {}
    except Exception:  # noqa: BLE001
        rb = {}
    if not rb:
        return []
    # Symbol-table linkage is a CODE check. A data unit's split object carries dtk's
    # synthesized gap_* labels for sub-ranges; a source cannot define them and the REL link
    # does not need them. Applying this to data units rejected every data body.
    if not rb.get(".text"):
        return []
    try:
        missing = sorted(set(defined_globals(retail)) - set(defined_globals(obj)))
    except Exception:  # noqa: BLE001
        return []
    if not missing:
        return []
    # A candidate can define the same data under the compiler's LOCAL name (`@42` for a
    # switch table retail calls jumptable_...). nm's value column settles it: if some
    # candidate symbol sits at retail's address, the object does define it.
    rv, cv = _symbol_values(retail), _symbol_values(obj)
    return [name for name in missing if rv.get(name) not in cv.values()]


def _symbol_values(obj: Path) -> dict[str, int]:
    """name -> value for every defined symbol, locals included (an @NNN table counts)."""
    try:
        out = M.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", "--format=posix",
                     str(obj)]).stdout
    except Exception:  # noqa: BLE001
        return {}
    values: dict[str, int] = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3:
            try:
                values[parts[0]] = int(parts[2], 16)
            except ValueError:
                continue
    return values


def _tool() -> str:
    """The MCP tool that is measuring, or "mcp" for a CLI/factory caller."""
    try:
        import attrib  # noqa: PLC0415
        return attrib.tool_name()
    except Exception:  # noqa: BLE001 - attribution must never fail a measurement
        return "mcp"


def _memo_measure(out: dict, text: str, full: str, post: str) -> None:
    """One row per (body, recipe) in the tuple memo, tagged with the measuring tool.

    body_sweep and protofast already wrote here; every other compile tool went through
    prepare_candidate and left no tuple behind, so ranking and "which tool paid" could not
    see them.
    """
    try:
        import hashlib  # noqa: PLC0415
        import handlers.memo as MEMO  # noqa: PLC0415
        import body_report as BR  # noqa: PLC0415
        m = BR.metrics(Path(out["obj"]), Path(out["retail"]))
        MEMO.record(full, hashlib.sha1(text.encode()).hexdigest(), out.get("compiler"),
                    out.get("flags"), post or "", m, tool=_tool())
    except Exception:  # noqa: BLE001 - a memo write must never fail a measurement
        pass


def _auto_outcome(out: dict, obj, previous) -> None:
    """Let the ORACLE close the unit's newest open suggestion if this measurement improved.

    Any suggesting tool (search_plan, the diff tools, insn_glob, shape_fanout) benefits: the
    measurement path decides, never the suggester. No previous tuple or no open suggestion
    means no row - an outcome that cannot be attributed is worse than none.
    """
    try:
        from handlers.efficacy import auto_outcome  # noqa: PLC0415
        auto_outcome(
            f"{out['module']}:{out['unit']}",
            [1 if out.get("size_equal") else 0,
             1 if out.get("multiset_equal") else 0,
             out.get("seq_exact") or 0.0, out.get("folded_exact") or 0.0],
            _tool(), previous=previous,
            closed=bool((out.get("score") or {}).get("ok")), path=str(obj))
    except Exception:  # noqa: BLE001 - efficacy must never fail a measurement
        pass


def _attach_metrics(out: dict, obj, retail) -> None:
    """size/seq/folded on the returned dict: a caller reading `score` used to see pct only."""
    try:
        import body_report as _BR  # noqa: PLC0415
        m = _BR.metrics(Path(obj), Path(retail))
        out["size"] = m.get("size")
        out["seq_exact"] = m.get("seq_exact")
        out["folded_exact"] = m.get("folded_exact")
        out["size_equal"] = m.get("size_equal")
    except Exception:  # noqa: BLE001 - a missing metric must not hide a compiled object
        pass


def install_exceptions_flags(opts, retail) -> list:
    """The `-Cpp_exceptions` setting the INSTALL path compiles with, for every measurer.

    One rule, shared: `prepare_candidate` (the install-identical measurement) applied it, but
    post_chain's raw baseline compiled with the bare recipe, so "before" and "after" were
    different builds - main:fn_80169B54 measured 54 % before and 100 % after a chain in which
    every fixer refused (2026-11-18), and close_kit printed `-O4,p` while measuring
    `-O4,p -Cpp_exceptions off`.
    """
    opts = list(opts or [])
    try:
        # The exceptions setting is a RECIPE fact, not a language one: a C body compiled with
        # `-Cpp_exceptions on` emits the same extab/extabindex as a .cp one (verified on
        # auto_fn_80044E8C_text). Keep the rule for every suffix - it used to apply only to
        # `.cp`, which made a C body's exception tables depend on the file extension.
        _have = M.section_bytes(retail) if retail.is_file() else {}
        _owns = "extab" in _have or "extabindex" in _have
        if not any("Cpp_exceptions" in str(f) for f in (opts or [])):
            opts = [*(opts or []), "-Cpp_exceptions", "on" if _owns else "off"]
        elif _owns and any(str(f).strip() == "off" for f in opts):
            # DEFECT #1029 (same class as #1023 at the installer): a caller who passes an
            # explicit `off` - which is what a lane copies from a sibling row - compiles the
            # object WITHOUT the 8 B .extab + 12 B .extabindex retail owns, and every
            # measurement then reports "extab not in candidate" and blames the body's
            # spelling. The recipe may not delete sections retail has, so the flag is
            # corrected here, at the one path every measurement shares.
            # Drop the flag WITH its argument: leaving "-Cpp_exceptions" behind while
            # removing its "off" made mwcc die with "#   Argument(s) expected / while parsing
            # option '-Cpp_exceptions'", which reads like a body defect. Positional removal
            # only - a blanket strip of "on"/"off" would also break `-fp_contract off`.
            _clean: list[str] = []
            _skip = 0
            for _i, _f in enumerate(opts):
                if _skip:
                    _skip -= 1
                    continue
                if str(_f).strip() == "-Cpp_exceptions":
                    if (_i + 1 < len(opts)
                            and str(opts[_i + 1]).strip() in ("on", "off")):
                        _skip = 1
                    continue
                _clean.append(_f)
            opts = [*_clean, "-Cpp_exceptions", "on"]
    except Exception:  # noqa: BLE001 - inference must never block a measurement
        pass
    return opts


def _post_mode_note(post_arg: str) -> dict:
    """Say whether a measurement ran the REGISTERED chain or a caller's explicit post.

    DEFECT #1824: `post=''` runs the registered unit_post (404 B/100% for m0:fn_4_4198),
    while `post='true'` is an EXPLICIT no-op post that REPLACES the registered chain
    (400 B raw, 54 % - the #1832 contract). They are different cache keys and different
    objects. prepare_candidate never said which mode it used, so a caller compared a
    100 % registered-chain cache hit against a fresh compile with `post='true'` and
    reported a broken cache. `unit_score` already exposes this as `post_mode`; carry the
    same provenance on every prepare_candidate result.
    """
    explicit = bool(post_arg)
    return {
        "post_mode": "explicit" if explicit else "registered",
        "post_mode_note": (
            "an explicit post REPLACES the registered unit_post; only link_alias/"
            "reloc_offset_alias/autopost run after it. Pass post='' to run the registered "
            "chain (and to compare against a registered-chain cache hit)."
            if explicit else
            "the registered unit_post ran; only link_alias/reloc_offset_alias/autopost "
            "run after it. An explicit post='true' would SKIP the registered chain and "
            "measure a different object."
        ),
    }


def prepare_candidate(unit: str, source: str, compiler: str | None,
                      flags: list[str] | None, post: str = "") -> dict:
    """Compile one candidate the way an install would, then score it."""
    # WAIT OUT AN INSTALL (tools/install_lock.py). An install holds the exclusive lock and
    # rewrites build/GF7E01/src/*.o and relinks main.elf; a measurement compiling into the same
    # paths makes mwcc die ("User break, cancelled") and makes the drain's image proof read a
    # stale main.elf, which the drain reports as "the build or a gate failed - something else
    # was building at the same time" and SKIPS a perfectly good unit. Measured 2026-12-06: two
    # consecutive waves installed 0 of 11 that way. Waiting costs seconds; a false skip costs a
    # whole rebuild, and the unit is retried forever. The drain sets SFA_DRAIN because its own
    # installer child holds the lock and waiting there would deadlock.
    if not os.environ.get("SFA_DRAIN"):
        try:
            _sys_path = str(Path(__file__).resolve().parents[2])
            if _sys_path not in sys.path:
                sys.path.insert(0, _sys_path)
            import install_lock as _IL  # noqa: PLC0415
            if _IL.installing():
                with _IL.wait_for_install(timeout=1800.0):
                    pass
        except Exception:  # noqa: BLE001 - a lock probe must never block a measurement
            pass
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    # The incumbent BEFORE this compile; a buffered memo row written by this compile must
    # not become its own comparison.
    previous = None
    try:
        from handlers.efficacy import best_tuple  # noqa: PLC0415
        previous = best_tuple(f"{module}:{name}")
    except Exception:  # noqa: BLE001
        previous = None
    src = paths.input_path(source)
    if not src.is_file():
        raise ValueError(f"source does not exist: {paths.relative(src)}")
    # The LANGUAGE is chosen by the extension, not by the content. A C++ body saved at a .c
    # path died with `extern "C" {` declaration syntax error even though the same text built
    # through experiment (lane109 #78). Stage a .cp copy when the body uses C++-only syntax.
    try:
        if src.suffix.lower() == ".c":
            _text = src.read_text(errors="replace")
            if _looks_cpp(_text):
                _staged = (paths.ROOT / "scratch" / "tmp" /
                           f"stage-{module}-{name}.cp")
                _staged.parent.mkdir(parents=True, exist_ok=True)
                if not _staged.is_file() or _staged.read_text(errors="replace") != _text:
                    _staged.write_text(_text)
                src = _staged
    except Exception:  # noqa: BLE001 - staging must never block a measurement
        pass
    # What the caller ASKED for, kept apart from what the compiler really received. The two
    # were echoed as one list, so passing a module's real cflags produced a `flags` array
    # ending in `-sdata 0 -sdata2 0` the caller never passed and a "measured with the build's
    # exact flags" claim was silently false (lane167 #486).
    _requested = _flatten_flags(flags) if flags else None
    comp, opts = resolve_recipe(module, name, compiler, flags)
    _augmented = _flag_delta(_requested, opts)
    retail = M.unit_paths(module, name)["retail"]
    # The INSTALL path must make the same `-Cpp_exceptions` inference as unit_sections: a .cp
    # body with no exceptions flag and a retail object that owns no .extab was compiled with the
    # default retry (`-Cpp_exceptions on`), which CREATES 8 B .extab + 12 B .extabindex retail
    # does not have, and the unit was refused although unit_sections called it 100 % (lane73's
    # fn_8_3258C, and lane56's four units before it).
    opts = install_exceptions_flags(opts, retail)
    # A manifest row may name ONE fixer ("addr_form_pre") instead of a full command.
    # unit_sections expanded that, but prepare_candidate - which the installer and body_sweep
    # use - ran it as a shell command, so the same row measured two different objects
    # (mid21's mb01a:fn_14_1434 verified at 100% and was refused at land). Expand it here,
    # the single path every tool shares.
    if post:
        # A chain of bare names ("dead_branch_insert && reg_split") is the registry spelling
        # a lane naturally writes; each segment needs the full command.
        # `link_alias.py,reloc_offset_alias.py,autopost.py` is the SCRIPT-FILENAME spelling
        # `unit_diff`/`body_sweep` accept; run as a shell command it died with
        # "link_alias.py: command not found" and the caller then measured a body with NO post
        # chain (lane124 #301). Strip the suffixes so the registry expansion handles it.
        try:
            import re as _re  # noqa: PLC0415
            parts = [x.strip() for x in _re.split(r"\s*(?:[,+]|&&)\s*", post) if x.strip()]
            if parts and all(x.endswith(".py") and " " not in x for x in parts):
                post = ",".join(x[:-3] for x in parts)
            elif "+" in post and "&&" not in post:
                # `link_alias+reloc_offset_alias+autopost` reached the shell verbatim and died
                # with "command not found", while the same spelling worked in probe_body/
                # unit_sections - a lane concluded the chain ran (lane176 #522).
                post = " && ".join(parts)
        except Exception:  # noqa: BLE001 - leave the caller's string alone
            pass
        try:
            import register_recipe as _RR  # noqa: PLC0415
            post = _RR.expand_chain(post, f"{module}:{name}") or post
        except Exception:  # noqa: BLE001 - leave the caller's string alone
            pass
    # Content-addressed cache: the same source against the same retail object with the same
    # recipe and fixer code already produced this object. 8,411 stored measurements covered
    # only 2,989 distinct bodies, so this is the difference between recompiling and copying.
    cache_key = None
    cache_hit = None
    effective_post = post
    try:
        import object_cache as _OC  # noqa: PLC0415
        if not effective_post:
            _mw, _fl, _posts = _conf()
            effective_post = _posts.get(f"{module}:{name}") or _posts.get(name) or ""
        cache_key = _OC.key(src.read_text(errors="replace"), retail.read_bytes(), comp, opts,
                            effective_post)
        cache_hit = _OC.get(cache_key)
    except Exception:  # noqa: BLE001 - a cache miss must never fail a measurement
        cache_key, cache_hit = None, None
    # Every measurement made a fresh lane-* directory and never removed it: one wave filled
    # the 16 GB /tmp tmpfs with 262,000 of them and every compile after that failed ENOSPC.
    # The object is returned to the caller (`blame` re-reads it), so it cannot be deleted
    # here - but the directories from earlier runs can, and pruning them at entry keeps the
    # tree from growing without bound.
    _prune_stale_lane_dirs()
    # Under scratch/tmp, not /tmp: the object is the artefact a lane disassembles next, and
    # dtk_run (like every project reader) only accepts paths inside the tree or an exchange
    # directory. A /tmp/lane-* path was unreadable, so probe_body's own output was unreachable.
    _scratch_tmp = paths.ROOT / "scratch" / "tmp"
    _scratch_tmp.mkdir(parents=True, exist_ok=True)
    obj = Path(tempfile.mkdtemp(prefix="lane-", dir=_scratch_tmp)) / f"{name}.o"
    if cache_hit is not None:
        try:
            import object_cache as _OC2  # noqa: PLC0415
            if _OC2.fetch(cache_key, obj):
                meta = cache_hit.get("meta") or {}
                cpp = dict(meta.get("cpp_mode") or {})
                # The cached metadata carries the path the body was FIRST measured from;
                # report the path the caller passed now (same bytes, different file).
                cpp["source"] = str(src)
                score = M.score(module, name, obj)
                M.record(score, "mcp lane cache", _tool())
                missing = _linkage_gap(retail, obj)
                cpp["missing_exports"] = missing
                if missing and cpp.get("language") == "c++" and not cpp.get("converted"):
                    cpp["linkage_hint"] = (
                        "the candidate does not define retail's global symbol(s) "
                        f"{missing[:4]}; wrap the exported definition(s) in extern \"C\" "
                        "(MWCC mangles every .cp definition)")
                try:
                    import cand_store  # noqa: PLC0415
                    cand_store.save(name, src, meta.get("compiler") or comp,
                                    meta.get("flags") or opts, score.get("pct") or 0.0,
                                    module=module)
                except Exception:  # noqa: BLE001
                    pass
                cached_out = {**_flag_provenance(_requested, meta.get("flags") or opts),
                              **_post_mode_note(post),  # DEFECT #1824
                              "built": True, "cached": True, "unit": name, "module": module,
                              "compiler": meta.get("compiler") or comp,
                              "flags": meta.get("flags") or opts,
                              "post": meta.get("ran") or [],
                              "post_steps": meta.get("post_steps") or [],
                              "post_ok": meta.get("post_ok", True),
                              "post_log": (meta.get("post_log") or "")[-1500:],
                              "post_command": meta.get("post_command", effective_post),
                              "effective_flags": meta.get("effective_flags") or opts,
                              "obj": str(obj), "retail": str(retail), "score": score,
                              **({"obj_persisted": _persist_object(obj, module, name)}
                                 if obj.is_file() else {}),
                              "cpp_mode": cpp}
                _attach_metrics(cached_out, obj, retail)
                _memo_measure(cached_out, src.read_text(errors="replace"), f"{module}:{name}",
                              effective_post)
                _auto_outcome(cached_out, obj, previous)
                return cached_out
        except Exception:  # noqa: BLE001 - fall through to a real compile
            pass
    effective, cpp = _cpp_mode(src, retail, obj, name)
    # DEFECT #1045: a PROVEN-ASSEMBLY unit has a `.s` source, and every measurement path handed
    # it to mwcceppc, which refuses it ("not a compilable source") - so an asm unit that the
    # gate permits had no verification path at all, and the biggest land of the session
    # (the fn_*_1DEC triple, 17,316 B) could not be measured. The build already assembles `.s`
    # with `powerpc-eabi-as ... && dtk elf fixup` (build.ninja rule `as`); mirror it here, and
    # gate on provenance FIRST so no unproven transcription can ever be measured into a pass.
    _asm = Path(effective).suffix.lower() in (".s", ".asm")
    if _asm:
        import subprocess as _sp  # noqa: PLC0415
        from asm_provenance import provenance as _prov  # noqa: PLC0415 - one gate
        _proof = _prov(f"{module}:{name}")
        if not _proof["proven"]:
            return {"built": False, "unit": name, "module": module, "compiler": "as",
                    "error": ("an assembly source is only measurable when provenance says the "
                              f"original was assembly; {module}:{name} is not proven: "
                              + _proof["why"]),
                    "asm_provenance": False}
        _as = paths.ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-as"
        _fix = paths.ROOT / "build" / "tools" / "bin" / "dtk"
        # Mirror build.ninja's `$asflags`: `-mgekko` is required (its absence is what makes
        # the assembler report "unsupported relocation against rN" on ordinary Gekko
        # instructions) and the include paths are what retail's .s files expect.
        _asflags = ["-mgekko", "--strip-local-absolute", "-I", "include", "-I", "src"]
        _proc = _sp.run([str(_as), *_asflags, "-o", str(obj), str(effective)],
                        capture_output=True, text=True, cwd=str(paths.ROOT))
        if _proc.returncode == 0:
            _sp.run([str(_fix), "elf", "fixup", str(obj), str(obj)], capture_output=True,
                    text=True)
        ok = _proc.returncode == 0 and Path(obj).is_file()
        log = (_proc.stdout or "") + (_proc.stderr or "")
        used = ["as"]
        cpp = {**cpp, "language": "asm", "asm_provenance": True}
    else:
        ok, log, used = M.build_like_install(effective, obj, comp, opts, retail)
    if not ok and Path(effective).suffix.lower() in _CPP_SUFFIXES:
        # A `.cp` path holding C-shaped text fails only because C++ rejects an implicit
        # declaration ("undefined identifier 'fn_X'") while C accepts it; the same body builds
        # as .c with the same recipe (verified: identical .text/extab/extabindex/.data). Retry
        # once as C and say so, instead of reporting "does not compile" for a body another tool
        # (body_sweep, which stages by text) measures fine (lane164 #460).
        try:
            _txt = Path(effective).read_text(errors="replace")
            if not _looks_cpp(_txt):
                _staged = (paths.ROOT / "scratch" / "tmp" /
                           f"as-c-{module}-{name}.c")
                _staged.parent.mkdir(parents=True, exist_ok=True)
                _staged.write_text(_txt)
                _ok2, _log2, _used2 = M.build_like_install(_staged, obj, comp, opts, retail)
                if _ok2:
                    ok, log, used = _ok2, _log2, _used2
                    effective = _staged
                    cpp = {**cpp, "reversed_suffix": True,
                           "staged_as": str(_staged)}
        except Exception:  # noqa: BLE001 - the retry must never mask the real error
            pass
    # Report what the compiler really received (CFLAGS + -lang + the exceptions retry), not
    # only the caller's list: probe_body's "effective_flags" used to echo the request.
    eff_flags = M.effective_flags(Path(effective), used) if hasattr(M, "effective_flags") else used
    if not ok:
        # A body that does not compile is still the next wave's starting point, and a lane's
        # temp directory is deleted with /tmp. Persist it before returning.
        try:
            import cand_store  # noqa: PLC0415
            cand_store.save(name, src, comp, used, 0.0, module=module)
        except Exception:  # noqa: BLE001 - persistence must not mask the build failure
            pass
        # A failed compile must always carry text: three tools reported "undefined
        # size/seq/pct" with no diagnostic because `log` can come back empty (lane32, and
        # probe_body before it).
        out = {"built": False, "unit": name, "module": module, "compiler": comp,
               "flags": used,
               "error": (log or "").strip()[-1500:]
                        or "compile failed with no captured diagnostics",
               "cpp_mode": cpp}
        if cpp.get("converted"):
            out["hint"] = ("the body uses C++-only syntax, so it was compiled as a .cp copy "
                           f"({cpp.get('compiled')}); if it still fails, write the unit as .cp "
                           "and put extern \"C\" on the exported definition")
        elif ("illegal type qualifier" in (out.get("error") or "").lower()
              and "__declspec(align" in Path(effective).read_text(errors="replace")):
            # DEFECT #1760: `__declspec(align(N))` on a LOCAL is a GC/3.0a3 feature. GC/2.6
            # and GC/1.3 reject it with "illegal type qualifier(s)" and emit no aligned
            # prologue; `#pragma align` compiles but does not emit clrlwi/stwux either. A
            # retail object whose .text starts `clrlwi rX,r1,28; subfic; stwux` was built
            # with 3.0a3, so a body reconstructing that prologue MUST be measured with
            # GC/3.0a3 even when unit_mw.json names 2.6. Do not silently fall back: the
            # install still uses the registered compiler, so the recipe itself has to be
            # corrected by whoever owns config, and the lane must say so in its findings.
            out["hint"] = (
                "`__declspec(align(N))` on a local is accepted only by GC/3.0a3 (GC/2.6/1.3 "
                "reject it with 'illegal type qualifier(s)'). The retail object's "
                "`clrlwi rX,r1,28 / subfic / stwux` prologue is a 3.0a3 aligned stack; measure "
                "this body with compiler='GC/3.0a3'. The registered recipe is GC/"
                f"{comp.split('/')[-1] if '/' in comp else comp} - it must be corrected before "
                "install; record that in findings, do not edit config from a lane.")
        elif "bool" in (out.get("error") or ""):
            # `include/types.h` has no `bool` (installed C units declare their own, e.g.
            # `typedef int bool;`), and now that staging keeps a C body as .c this is a live
            # trap rather than a C++-only concern (lane176 #525).
            out["hint"] = ("`bool` is not defined for C in include/types.h; installed C units "
                           "declare it themselves at the top of the file (`typedef int bool;` "
                           "or `typedef u8 bool;`) - do not edit the shared header")
        return out
    # A manifest may carry its own post command (a unit that needs `data_extern` or an
    # objcopy rename to express retail's sections). Ignoring it here is why 29 seam units
    # measured 100 % in a wave and were then dropped by this preflight: the chain that
    # makes them exact lived in the manifest, not in unit_post.json.
    post_ok, post_log = True, ""
    post_command = ""
    post_steps: list[dict] = []
    # DEFECT #1159/#1160: a chain can DEGRADE a body - post='all' applied reg_copy and took
    # main's positional pct from 87.34 to 15.58 on a body the individual fixers both refused.
    # Every step checks its own edit, but no step checks the RESULT against the object it
    # received. Snapshot the tuple before the chain so a regression is visible in the answer
    # (the object is not reverted here: a chain that lowers seq can still be the one that fixes
    # the sections, and this path must not silently change what the installer will see).
    _pre_post: dict = {}
    try:
        import body_report as _BRpre  # noqa: PLC0415
        _pm = _BRpre.metrics(obj, retail)
        _pre_post = {"size_equal": bool(_pm.get("size_equal")),
                     "seq_exact": _pm.get("seq_exact"),
                     "folded_exact": _pm.get("folded_exact")}
    except Exception:  # noqa: BLE001 - the guard is advisory
        _pre_post = {}
    if post:
        # A manifest's own post is the chain that makes some units exact (data_extern, an
        # objcopy rename). A failure here must be visible: silently scoring without it is
        # what reported 100 % in a wave and then dropped the unit in the install preflight.
        post_command = _retarget_post(post, module, name, obj, retail)
        # Run the chain step by step. A single `&&` string recorded only "manifest_post", so a
        # fixer that ran and refused was indistinguishable from one never invoked, and a fixer
        # that DID apply was invisible (lane115 #271). Each step now reports its name and
        # whether the object changed, which is the same answer post_chain's applied_fixers give.
        import hashlib as _hl  # noqa: PLC0415
        import re as _re  # noqa: PLC0415
        post_ok = True
        logs: list[str] = []
        ran = []
        def _split_top(s: str) -> list[str]:
            parts: list[str] = []
            cur: list[str] = []
            depth = 0
            i = 0
            while i < len(s):
                if s.startswith("&&", i) and depth == 0:
                    parts.append("".join(cur).strip())
                    cur = []
                    i += 2
                    continue
                ch = s[i]
                if ch == "(":
                    depth += 1
                elif ch == ")":
                    depth = max(0, depth - 1)
                cur.append(ch)
                i += 1
            parts.append("".join(cur).strip())
            return [p for p in parts if p]

        def _unroll(seg: str) -> list[str]:
            m = _re.match(r"^\((.*)\)\s*[x*]\s*(\d+)$", seg.strip(), _re.DOTALL)
            if m:
                inner, n = m.group(1).strip(), max(1, int(m.group(2)))
                return _split_top(inner) * n
            return [seg]

        segments: list[str] = []
        for seg in _split_top(post_command):
            segments.extend(_unroll(seg))
        # Group syntax like (insdel_to_fixpoint && ...)x2 leaves bare fixer names
        # inside the group; expand them so they run as commands, not shell tokens.
        # Expansion returns commands with $python/build paths; re-retarget so they
        # get the staged object, retail path, and sys.executable like the rest.
        try:
            import register_recipe as _RRseg  # noqa: PLC0415
            _unit_key = f"{module}:{name}"
            _new_segs = []
            for s in segments:
                _exp = _RRseg.expand_fixer(s, _unit_key)
                if _exp and _exp != s:
                    _new_segs.append(_retarget_post(_exp, module, name, obj, retail))
                else:
                    _new_segs.append(s)
            segments = _new_segs
        except Exception:  # noqa: BLE001
            pass
        try:
            Path("/tmp/opencode/strike2_unroll_dbg.txt").write_text(repr(segments[:3]))
        except Exception:
            pass
        for segment in segments:
            before = _hl.sha1(obj.read_bytes()).hexdigest() if obj.is_file() else ""
            proc = run_bounded(segment, CHAIN_TIMEOUT, shell=True)
            after = _hl.sha1(obj.read_bytes()).hexdigest() if obj.is_file() else ""
            logs.append((proc.stdout or "") + (proc.stderr or ""))
            # Every registered fixer runs through `post_step.py --name <fixer> -- <command>`;
            # name the FIXER, not the wrapper.
            m = _re.search(r"--name\s+(\S+)", segment) or \
                _re.search(r"tools[/\\]([\w.]+?)\.py", segment)
            step_name = (m.group(1) if m else segment.split()[0].rsplit("/", 1)[-1])
            step_name = step_name.replace("tools/", "").removesuffix(".py")
            status = ("ok" if proc.returncode == 0 else f"failed({proc.returncode})")
            if proc.returncode != 0:
                # A repeating group converges when an iteration finds nothing left to do;
                # reg_copy exits 2 for "already equals retail". That is convergence, not a
                # failure: a byte-exact object was reported ok=false purely because the
                # (group)xN second pass refused (defect #1799). Only a step that changed the
                # object AND failed is fatal.
                _low = ((proc.stdout or "") + (proc.stderr or "")).lower()
                _quiet = before == after and any(
                    k in _low for k in ("nothing to do", "already equals retail",
                                        "already match", "already canonical",
                                        "no register-only word differs", "no change"))
                if _quiet:
                    status = "ok(converged)"
            post_steps.append({"step": step_name, "status": status,
                               "applied": before != after})
            ran.append(f"manifest_post:{step_name}"
                       + ("" if before != after else ":no-change"))
            if proc.returncode != 0 and status == f"failed({proc.returncode})":
                # The installer does not stop the registered chain on one refusing fixer:
                # it records the refusal and keeps running the remaining fixers. A measuring
                # path that `break`s here skipped reg_split/order_adopt after a harmless
                # surplus_section refusal, so a body that installs byte-exact was scored
                # as a 25% wall (defect #1798). Keep the failure visible in post_ok and
                # post_steps, but let the rest of the chain see the object.
                post_ok = False
        post_log = "".join(logs)[-1500:]
        # install_units runs the build's own chain after a manifest post, always: a unit that
        # fixes a runtime-helper name still needs the build's rename and structural retargets.
        # Not doing it here made a post-carrying unit measure differently from how it installs.
        # DEFECT #1832: a manifest row's post stands in for the registered unit_post in
        # install_units.verify. Re-running the registered chain here applies it twice and
        # makes non-idempotent steps refuse; only the build's trio still has to run.
        extra, _ = _apply_post(obj, retail, name, module, skip_registered=True)
        ran += [f"after:{x}" for x in extra]
    else:
        ran, post_command = _apply_post(obj, retail, name, module)
    post_regressed = None
    if _pre_post:
        try:
            import body_report as _BRpost  # noqa: PLC0415
            _qm = _BRpost.metrics(obj, retail)
            _post = {"size_equal": bool(_qm.get("size_equal")),
                     "seq_exact": _qm.get("seq_exact"),
                     "folded_exact": _qm.get("folded_exact")}
            _worse = ((_pre_post["size_equal"] and not _post["size_equal"])
                      or (float(_post.get("seq_exact") or 0)
                          < float(_pre_post.get("seq_exact") or 0) - 0.5)
                      or (float(_post.get("folded_exact") or 0)
                          < float(_pre_post.get("folded_exact") or 0) - 0.5))
            if _worse:
                post_regressed = {"before": _pre_post, "after": _post,
                                  "means": ("the post chain made this body's progress tuple "
                                            "WORSE; the object was kept as produced, so do not "
                                            "trust an installable verdict from this call until "
                                            "the step that degraded it is identified - try the "
                                            "individual fixers, or post='' to see the raw body")}
        except Exception:  # noqa: BLE001 - advisory
            post_regressed = None
    # The build chain's outcome was only visible as a marker inside `ran`, so a unit whose
    # REGISTERED chain refused reported `post_ok: true` with empty `post_steps`/`post_log` and a
    # lane could not tell "refused" from "ran, no change" - it burned ten fixer calls on one
    # unit (lane214 #651). Keep post_ok as the installer's semantics (the installer continues
    # after a failing registered post), but SAY which steps refused.
    post_failures = [x for x in ran
                     if ("_failed(" in x or x.endswith("_timeout"))]
    _step_failures = [st for st in post_steps if str(st.get("status", "")).startswith("failed")]
    if _step_failures:
        post_failures += [f"{st['step']}:{st['status']}" for st in _step_failures]
    if post_failures:
        post_steps = [*post_steps,
                      {"step": "registered_chain", "status": "refused",
                       "applied": False, "detail": ", ".join(post_failures[:5])}]
    score = M.score(module, name, obj)
    M.record(score, "mcp lane", _tool())
    # Symbol linkage is not part of the section score: a `.cp` body that forgot extern "C"
    # defines a mangled name and leaves retail's plain symbol undefined, which no section
    # comparison can see and the link discovers only after a full gate build. Measure it here.
    missing = _linkage_gap(retail, obj)
    cpp["missing_exports"] = missing
    if missing and cpp.get("language") == "c++" and not cpp.get("converted"):
        cpp["linkage_hint"] = ("the candidate does not define retail's global symbol(s) "
                               f"{missing[:4]}; wrap the exported definition(s) in extern \"C\" "
                               "(MWCC mangles every .cp definition)")
    if cache_key:
        try:
            import object_cache as _OC3  # noqa: PLC0415
            _OC3.put(cache_key, obj, unit, comp, used, effective_post,
                     {"compiler": comp, "flags": used, "ran": ran,
                      "post_steps": post_steps,
                      "post_command": post_command, "post_ok": post_ok,
                      "post_log": (post_log or "")[-1500:], "cpp_mode": cpp})
        except Exception:  # noqa: BLE001 - the cache is not the product
            pass
    # The score tables keep the residual; this keeps the body that produced it. A lane
    # object lives in a `lane-*` temp directory that is pruned on the next call.
    try:
        import cand_store  # noqa: PLC0415
        cand_store.save(name, src, comp, used, score.get("pct") or 0.0, module=module)
    except Exception as exc:  # noqa: BLE001 - a measurement is not lost because storage failed
        print(f"prepare_candidate: {name}: candidate not stored ({exc})", file=sys.stderr)
    # The size fields and the aligned metrics belong in the returned score: a caller reading
    # `score` got only pct, so a hand-written build step saw size [null, null] and seq null
    # (big7). body_report computes them from the same two objects.
    out = {"built": True, "unit": name, "module": module, "compiler": comp,
           **_post_mode_note(post),  # DEFECT #1824
           **_flag_provenance(_requested, used, _augmented),
           "flags": used, "effective_flags": eff_flags,
           "post": ran, "post_ok": post_ok, "post_log": post_log,
           **({"post_steps": post_steps} if post_steps else {}),
           # DEFECT #1169: post_ok:true plus per-step status 'ok' cannot say whether a fixer
           # MATCHED this body or simply had nothing to do - both leave the object unchanged.
           # Name the steps that actually wrote, and the count that did not.
           **({"post_changed": [st["step"] for st in post_steps if st.get("applied")],
               "post_changed_count": sum(1 for st in post_steps if st.get("applied")),
               "post_no_change_count": sum(1 for st in post_steps if not st.get("applied")),
               "post_changed_means": ("steps that CHANGED the object; a step absent from this "
                                      "list either had no site or refused - see post_failures "
                                      "for refusals")} if post_steps else {}),
           **({"post_failures": post_failures,
               "post_failures_means": ("a post/registered-chain step REFUSED (non-zero). "
                                      "post_ok follows the installer, which continues after a "
                                      "failing registered post - read this to see what refused")}
              if post_failures else {}),
           "post_command": post_command, "obj": str(obj), "retail": str(retail),
           # DEFECT #1138: `obj` lives in scratch/tmp/lane-* and _prune_stale_lane_dirs removes
           # it after 10 minutes, so a lane that comes back to bisect a refusal has to re-run
           # the whole chain. Keep a copy beside its inputs, named per unit, and say where.
           **({"obj_persisted": _persist_object(obj, module, name)}
              if obj.is_file() else {}),
           **({"post_regressed": post_regressed} if post_regressed else {}),
           "score": score, "cpp_mode": cpp}
    _attach_metrics(out, obj, retail)
    _memo_measure(out, src.read_text(errors="replace"), f"{module}:{name}", effective_post)
    _auto_outcome(out, obj, previous)
    return out


def unit_score(unit: str, source: str | None = None, compiler: str | None = None,
               flags: list[str] | str | None = None, blame: bool = False,
               limit: int = 20, post: str = "", src: str | None = None) -> dict:
    """Compile one candidate with explicit mwcc flags and score it; optionally blame.

    `ok` is true only for a byte-exact unit with equal relocations and no extra
    sections, which is the bar `install_units` installs at. The exceptions retry
    and the post chain are applied, so a text-exact unit is not reported broken
    for a reason the build already fixes. `post` runs a manifest's own post command
    instead of the registered chain, which is how a unit whose exactness lives in the
    manifest is measured before it is installed.
    """
    # Tool families disagreed on the body argument: post_chain takes `src`, this took
    # `source` only, and a lane paid two round trips (lane47). Accept both, and a flags string.
    source = source or src
    if not source:
        raise ValueError("unit_score: pass source (or src)")
    if isinstance(flags, str):
        flags = flags.split() or None
    out = prepare_candidate(unit, source, compiler, flags, post)
    if not out.get("built"):
        return out
    score = out["score"]
    cpp = out.get("cpp_mode") or {}
    result = {
        "unit": out["unit"], "module": out["module"], "compiler": out["compiler"],
        "flags": out["flags"], "post": out["post"], "post_ok": out.get("post_ok"),
        # Flag provenance: `flags` is what built the object, `flags_augmented` is what the
        # recipe added to the caller's list (lane167 #486).
        **{k: out[k] for k in ("flags_requested", "flags_augmented", "flags_note")
           if k in out},
        # An empty `post` argument means "run the REGISTERED chain", not "no post". The field
        # reported the registered steps back (unit_post, link_alias, ...) beside a blank
        # post_command, which read as a contradiction.
        "post_mode": "registered" if not post else "explicit",
        "post_command": out.get("post_command", ""), "pct": score.get("pct"),
        # prepare_candidate already attached these; unit_score dropped them, so a caller
        # comparing bodies on its `pct` alone read a good form as a regression (big11).
        "size": out.get("size"), "seq_exact": out.get("seq_exact"),
        "folded_exact": out.get("folded_exact"),
        "pct_means": "positional; rank on seq_exact/folded_exact",
        "ok": bool(score.get("ok")) and bool(out.get("post_ok", True))
              and not (cpp.get("missing_exports") or []),
        "reloc_equal": score.get("reloc_equal"),
        "extra_sections": score.get("extra_sections"),
        "sections": score.get("sections"),
        "cpp_mode": cpp,
        # DEFECT #1169: post_ok:true beside per-step status 'ok' cannot say whether a fixer
        # MATCHED the body or had nothing to do. Name the steps that actually wrote.
        **({"post_changed": [st["step"] for st in (out.get("post_steps") or [])
                             if st.get("applied")],
            "post_no_change_count": sum(1 for st in (out.get("post_steps") or [])
                                        if not st.get("applied")),
            "post_changed_means": ("steps that CHANGED the object; anything absent from this "
                                   "list had no site or refused (see post_failures)")}
           if out.get("post_steps") else {}),
        **({"post_failures": out["post_failures"]} if out.get("post_failures") else {}),
        **({"post_regressed": out["post_regressed"]} if out.get("post_regressed") else {}),
    }
    if not out.get("post_ok", True):
        result["post_log"] = out.get("post_log", "")
    if blame:
        import insn_diff  # noqa: PLC0415 - only loaded when a caller asks for blame
        result["diff"] = insn_diff.diff(Path(out["obj"]), Path(out["retail"]), limit)
        result["aligned"] = insn_diff.align(Path(out["obj"]), Path(out["retail"]))
    return result


def reloc_class(unit: str, source: str, compiler: str | None = None,
                flags: list[str] | None = None, post: str = "") -> dict:
    """Classify why a candidate's relocations differ, after the post chain ran.

    Classes are named (`compiler-local-pool`, `name-not-in-split`, `shape`,
    `name-address-equal`, ...). The point is to separate "the bytes are right and
    a name is missing" from "the body is wrong", which are different jobs.
    """
    out = prepare_candidate(unit, source, compiler, flags, post)
    if not out.get("built"):
        return out
    import reloclass  # noqa: PLC0415
    classes, notes = reloclass.classify(Path(out["obj"]), Path(out["retail"]))
    return {"unit": out["unit"], "module": out["module"], "pct": out["score"].get("pct"),
            "reloc_equal": out["score"].get("reloc_equal"), "classes": classes,
            "notes": notes}


def unit_class(unit: str) -> dict:
    """Everything a wave needs before spending time on one unit, in one answer.

    Structural facts only: does its asm contain the int->float magic double that
    pins it to a whole-TU context, does it own extab, is it queued `needs-tu`, does
    a prior body exist and what is the best recorded score, and what compiler does
    the database currently suggest.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    paths_ = M.unit_paths(module, name)
    info: dict = {"unit": name, "module": module, "row": resolved["row"]}

    asm = Path(paths_["asm"])
    magic = None
    if asm.is_file():
        import magic_double  # noqa: PLC0415
        magic = magic_double.scan(asm.read_text())
    info["magic_double"] = magic
    info["whole_tu_only"] = bool(magic and magic.get("magic"))

    retail = Path(paths_["retail"])
    info["owns_extab"] = None
    if retail.is_file():
        readelf = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(retail)]).stdout
        info["owns_extab"] = " extab " in readelf

    conn = db.connect()
    db.init(conn)
    row = conn.execute("SELECT * FROM queue WHERE module=? AND unit=?", (module, name)).fetchone()
    info["queue"] = dict(row) if row else None
    tries = conn.execute(
        "SELECT match_pct, approach, notes FROM attempt WHERE unit=? "
        "ORDER BY match_pct DESC LIMIT 5", (name,)).fetchall()
    info["prior_bodies"] = [dict(r) for r in tries]
    info["best_prior_pct"] = max([r["match_pct"] or 0 for r in tries], default=0) or None
    hint = conn.execute(
        "SELECT compiler, flags FROM hint WHERE unit=?", (name,)).fetchone()
    # `flags` is a JSON column; returning the raw string here made hint["flags"] a str in
    # unit_class and a list in unit_brief/knowledge_screen, so the same field had two shapes.
    info["hint"] = ({"compiler": hint["compiler"], "flags": json.loads(hint["flags"])}
                    if hint else None)
    return info


def _magic_census(modules: list[str]) -> dict:
    """Reachability by module: units whose constant lives in a whole-TU rodata blob."""
    import magic_double  # noqa: PLC0415
    key = CACHE / ("magic-" + "_".join(sorted(modules)) + ".json")
    stamp = None
    conn = db.connect()
    db.init(conn)
    try:
        stamp = {"units": conn.execute(
            "SELECT COUNT(*) FROM unit WHERE status='asm'").fetchone()[0]}
    except Exception:
        pass
    cached = _json(key) if key.is_file() else {}
    if cached and cached.get("stamp") == stamp:
        return cached["result"]
    reach, blocked, missing = [], [], []
    for module, name, _status, text_size, _data in magic_double.units(modules):
        path = magic_double.asm_path(module, name)
        if not path.is_file():
            missing.append(f"{module}:{name}")
            continue
        hit = magic_double.scan(path.read_text())
        (blocked if hit["magic"] else reach).append((module, text_size))
    def by(rows):
        out: dict[str, list[int]] = {}
        for module, size in rows:
            slot = out.setdefault(module, [0, 0])
            slot[0] += 1
            slot[1] += size
        return [{"module": m, "units": v[0], "bytes": v[1]}
                for m, v in sorted(out.items(), key=lambda kv: -kv[1][1])]
    result = {
        "reachable": {"units": len(reach), "bytes": sum(s for _, s in reach), "by_module": by(reach)},
        "blocked": {"units": len(blocked), "bytes": sum(s for _, s in blocked), "by_module": by(blocked)},
        "missing_asm": missing[:20],
    }
    key.parent.mkdir(parents=True, exist_ok=True)
    key.write_text(json.dumps({"stamp": stamp, "result": result}, indent=1) + "\n")
    return result


def lane_census(modules: list[str] | None = None) -> dict:
    """What is left, by class, with the lane that owns each class.

    Answers the only question worth asking before launching work: of the queued
    units, how many are reachable as a single function, how many need a whole-TU
    context, how many already have a near-complete prior body, and what the
    recorded lane yields have been.
    """
    conn = db.connect()
    db.init(conn)
    # `modules` used to scope only the magic-double block: a caller asking for m7 got m7's
    # reachability beside the whole split's status, queue, prior-body and tu_cluster totals,
    # with nothing saying which numbers were scoped. Every block honours the filter now.
    mods_filter = [m for m in (modules or []) if m]
    scope = "split" if not mods_filter else "modules: " + ", ".join(sorted(mods_filter))

    def where(column: str = "module") -> tuple[str, list]:
        if not mods_filter:
            return "", []
        return (f" WHERE {column} IN ({','.join('?' * len(mods_filter))})",
                list(mods_filter))

    s_where, s_params = where()
    status = {r[0]: r[1] for r in conn.execute(
        f"SELECT status, COUNT(*) FROM unit{s_where} GROUP BY status", s_params)}
    blockers = [dict(r) for r in conn.execute(
        f"SELECT blocker, COUNT(*) units, SUM(bytes) bytes FROM queue{s_where} "
        "GROUP BY blocker ORDER BY SUM(bytes) DESC", s_params)]
    bands = [dict(r) for r in conn.execute(
        f"SELECT band, COUNT(*) units, SUM(bytes) bytes FROM queue{s_where} "
        "GROUP BY band ORDER BY band", s_params)]
    prior = conn.execute(
        "SELECT COUNT(*) FROM queue q WHERE "
        + ("q.module IN (" + ",".join("?" * len(mods_filter)) + ") AND " if mods_filter else "")
        + "EXISTS (SELECT 1 FROM attempt a WHERE a.unit=q.unit AND a.match_pct >= 85)",
        s_params).fetchone()[0]
    no_prior = conn.execute(
        "SELECT COUNT(*) FROM queue q WHERE "
        + ("q.module IN (" + ",".join("?" * len(mods_filter)) + ") AND " if mods_filter else "")
        + "NOT EXISTS (SELECT 1 FROM attempt a WHERE a.unit=q.unit)",
        s_params).fetchone()[0]
    reloc = [dict(r) for r in conn.execute(
        f"SELECT verdict, COUNT(*) n FROM reloclass{s_where} GROUP BY verdict ORDER BY n DESC",
        s_params)] if _has(conn, "reloclass") else []
    lanes = [dict(r) for r in conn.execute(
        "SELECT topic, claim FROM finding WHERE topic LIKE '%lane%' "
        "ORDER BY ts DESC LIMIT 15")]
    out = {
        "scope": scope,
        "status": status,
        "queue_by_blocker": blockers,
        "queue_by_band": bands,
        "queued_with_prior_body_80": prior,
        "queued_with_no_prior_body": no_prior,
        "reloc_classes": reloc,
        "recorded_lane_findings": lanes,
    }
    # The Tu-join lane's census: a dtk unit is an address range, so the recoverable
    # context is not the unit but the original translation unit. A mixed cluster (some
    # members matched, some not) hands the unmatched members the real prelude.
    if _has(conn, "tu_cluster"):
        t_where, t_params = where()
        out["tu_clusters"] = {
            "total": conn.execute(
                f"SELECT COUNT(*) FROM tu_cluster{t_where}", t_params).fetchone()[0],
            "mixed": conn.execute(
                f"SELECT COUNT(*) FROM tu_cluster{t_where + (' AND' if t_where else ' WHERE')} "
                "unmatched>0 AND units>unmatched", t_params).fetchone()[0],
            "mixed_unmatched_bytes": conn.execute(
                f"SELECT COALESCE(SUM(unmatched_bytes),0) FROM tu_cluster"
                f"{t_where + (' AND' if t_where else ' WHERE')} "
                "unmatched>0 AND units>unmatched", t_params).fetchone()[0],
            "biggest_mixed": [dict(r) for r in conn.execute(
                f"SELECT module, cluster, units, unmatched, unmatched_bytes FROM tu_cluster"
                f"{t_where + (' AND' if t_where else ' WHERE')} "
                "unmatched>0 AND units>unmatched "
                "ORDER BY unmatched_bytes DESC LIMIT 10", t_params)],
            "note": "tu_cluster is a snapshot; unmatched is not recomputed here",
        }

    mods = mods_filter or ["main", "m4", "m8", "m9", "m2", "m3", "m5", "m6", "m7", "m10",
                           "mb01b", "mb02", "mb05", "mb10a", "mbg0", "mbg1", "mbg2"]
    try:
        out["magic_double"] = _magic_census(mods)
    except Exception as exc:  # noqa: BLE001 - a census must not fail the whole answer
        out["magic_double"] = {"error": f"{type(exc).__name__}: {exc}"}
    return out


def _has(conn, table: str) -> bool:
    return bool(conn.execute(
        "SELECT 1 FROM sqlite_master WHERE type='table' AND name=?", (table,)).fetchone())


def interp_table(unit: str | None = None, op: int | None = None,
                 limit: int = 300) -> dict:
    """The 256-opcode interpreter table, as data: bits, note offsets, multipliers, signs.

    `tools/interp_cases.py` reads this out of the retail DOL, so the case bodies are
    a table rather than prose and a later pass resumes from measurements.
    """
    conn = db.connect()
    db.init(conn)
    q = "SELECT * FROM interp_case WHERE 1=1"
    params: list = []
    if unit:
        q += " AND unit LIKE ?"
        params.append(f"%{unit}%")
    if op is not None:
        q += " AND op = ?"
        params.append(op)
    q += " ORDER BY unit, op LIMIT ?"
    params.append(limit)
    rows = [dict(r) for r in conn.execute(q, params)]
    total = conn.execute("SELECT COUNT(DISTINCT unit) FROM interp_case").fetchone()[0]
    return {"count": len(rows), "units_in_table": total, "rows": rows}


def lane_run(lane: str, args: list[str] | None = None, note: str = "",
             wait: bool = False) -> dict:
    """Run one recovery lane as a job, with the lane's own argv.

    The lane is a project tool, so the arguments are that tool's arguments: no
    second command vocabulary. Output goes to the job log; the record keeps the
    outcome. `wait` is consumed by the server and by the job runner, never by the
    lane, so it is accepted here only to keep the schema and the signature honest.
    """
    script = LANES.get(lane)
    if lane in OPERATOR_ONLY and os.environ.get("SFA_OPERATOR") != "1":
        raise ValueError(
            f"lane {lane!r} writes build state and is operator-only; set SFA_OPERATOR=1 if you "
            f"really mean it")
    if not script:
        raise ValueError(f"unknown lane {lane!r}; known: {', '.join(sorted(LANES))}")
    path = paths.TOOLS / script
    if not path.is_file():
        raise ValueError(f"lane {lane!r} has no script at {paths.relative(path)}")
    argv = [str(a) for a in (args or [])]
    if any("\x00" in a for a in argv):
        raise ValueError("argument contains a NUL byte")
    print(f"[lane] {lane} {' '.join(argv)}", flush=True)
    proc = subprocess.run([sys.executable, str(path), *argv], cwd=paths.ROOT,
                          capture_output=True, text=True, check=False)
    tail = (proc.stdout or "")[-6000:]
    tail += (proc.stderr or "")[-2000:]
    if tail.strip():
        print(tail, flush=True)
    return {"lane": lane, "argv": argv, "rc": proc.returncode,
            "ok": proc.returncode == 0, "tail": tail[-4000:], "note": note}


def drain_status() -> dict:
    """What the install queue is doing right now: phase, counters, last event, silence.

    The drain writes build/scratch/queue/status.json on every event precisely so that
    "is it passing, failing or hung" is answerable without reading a log or waiting for a
    chunk to end. This is that file, plus the queue depth.
    """
    status_path = paths.ROOT / "build" / "scratch" / "queue" / "status.json"
    log_path = paths.ROOT / "build" / "scratch" / "queue" / "drain.log"
    lock_path = paths.ROOT / "build" / "scratch" / "queue" / "drain.lock"
    pending = paths.ROOT / "build" / "scratch" / "queue" / "pending"
    out: dict = {"queue_pending": len(list(pending.glob("*.json"))) if pending.is_dir() else 0}

    # Is a drain actually running? status.json is only written *during* a drain, so its contents
    # are stale the moment the drain exits - and `silent_s` inside it is the value the last
    # event wrote, which stays at 0 for ever. A tool that answers "phase: chunk, silent_s: 0"
    # forty minutes after the run ended tells an agent it is fine to start a second install,
    # which is exactly the overlap that corrupted the tree earlier. The lock file holds the
    # owner pid: that is the liveness signal, not the status file.
    running = False
    owner = 0
    if lock_path.is_file():
        try:
            owner = int(lock_path.read_text().strip() or 0)
        except (OSError, ValueError):
            owner = 0
        running = owner > 0 and Path(f"/proc/{owner}").exists()
    out["drain_running"] = running
    out["drain_pid"] = owner if running else None

    if status_path.is_file():
        try:
            out["status"] = json.loads(status_path.read_text())
        except json.JSONDecodeError:
            out["status"] = {"error": "unreadable status.json"}
    else:
        out["status"] = None
        out["note"] = "no status.json yet: either no drain has run since the streaming change, or " \
                      "the drain is between chunks"

    if out.get("status"):
        if running:
            # Real silence: seconds since the last event the drain wrote.
            age = max(0.0, time.time() - status_path.stat().st_mtime)
            out["status"]["silent_s"] = round(age, 1)
        else:
            out["status"]["phase"] = "idle"
            out["status"]["silent_s"] = None
            out["status"]["idle_s"] = round(max(0.0, time.time() - status_path.stat().st_mtime), 1)

    # Count only manifests that still carry an unmatched unit. A manifest whose units all
    # installed keeps sitting in pending/ until a drain files it, so the raw file count
    # invented a ten-unit backlog that did not exist.
    if pending.is_dir():
        try:
            import sqlite3  # noqa: PLC0415
            conn = sqlite3.connect("file:scratch/data/project.db?mode=ro", uri=True)
            matched = {(m, n) for m, n in conn.execute(
                "SELECT module, name FROM unit WHERE status='matched'")}
            conn.close()
        except Exception:  # noqa: BLE001
            matched = set()
        live = 0
        for path in pending.glob("*.json"):
            try:
                entries = json.loads(path.read_text())
            except (OSError, ValueError):
                continue
            for e in entries:
                unit = e.get("unit", "")
                if ":" in unit:
                    module, _, name = unit.partition(":")
                    module = module or (e.get("module") or "main")
                else:
                    module, name = (e.get("module") or "main"), unit
                if (module, name) not in matched:
                    live += 1
                    break
        out["queue_pending_open"] = live

    if log_path.is_file():
        lines = log_path.read_text(errors="replace").splitlines()
        out["log_tail"] = lines[-12:]
    return out


def wave_submit(units: list[dict], wave: str = "") -> dict:
    """Queue a manifest for the operator's drain instead of writing JSON in /var/tmp.

    Every agent invents its own manifest shape and path; the queue is the one place the
    installer looks, and it records provenance per wave. Each entry needs `unit` and `src`;
    `compiler`, `flags` and `post` are optional.
    """
    if not isinstance(units, list) or not units:
        raise ValueError("units must be a non-empty list of {unit, src, ...}")
    for e in units:
        if not isinstance(e, dict) or not e.get("unit") or not e.get("src"):
            raise ValueError(f"entry needs 'unit' and 'src': {e!r}")
        paths.input_path(e["src"])
    queue = paths.ROOT / "build" / "scratch" / "queue" / "pending"
    queue.mkdir(parents=True, exist_ok=True)
    stamp = time.strftime("%Y%m%d-%H%M%S")
    name = f"{stamp}-{wave or 'mcp'}.json"
    (queue / name).write_text(json.dumps(units, indent=1) + "\n")
    return {"queued": name, "units": len(units), "wave": wave or "mcp"}
