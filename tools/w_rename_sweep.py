#!/usr/bin/env python3
"""Close every text-exact unit by writing the split's *names* into its source.

A unit can reproduce every `.text` byte and still not install, because its relocations
name a symbol differently from the retail object. Two shapes account for the whole class
measured so far:

  * an SDK spelling the split does not use (`__AXNumVoices` vs `lbl_80386840`);
  * a dtk local suffix (`cbForStateError` vs `cbForStateError_8013CCC0`).

Both are the same address under two spellings. `tools/link_alias.py` cannot help: it
rewrites the *object*, and an install recompiles the *source*. The repair has to land in
the source, as a `#define` (body untouched) or an identifier rename.

This tool owns the class end to end:

  1. gather  - every `pct >= min` row from every scoring table (introspected, not a fixed
               list) for a unit still `status != 'matched'`, plus a basename scan of
               `/var/tmp` and the build tree, deduplicated by content hash;
  2. diagnose- compile through `handlers.lanes.prepare_candidate` (the installer's own
               preflight) and diff the two objects' relocation symbol names;
  3. repair  - `#define` first, identifier rename second, re-measure after each;
  4. verify  - every section equal to retail, not just `.text`;
  5. manifest- emit the entries to submit, carrying ONLY the recipe flags.

The manifest trap is load-bearing: `prepare_candidate` returns `flags` as the fully
resolved baseline (`-nodefaults -proc gekko ...`) because it replaced the recipe. The
installer appends its own baseline, so submitting that list dies with `Errors caused tool
to abort` while the body is exact. Only the registered recipe goes into the manifest; the
module's own addressing flags are re-added by `install_units.stage`.

    python3 tools/w_rename_sweep.py --jobs 4 --min-pct 99
    python3 tools/w_rename_sweep.py --census --jobs 4      # every unmatched unit with a body
    python3 tools/w_rename_sweep.py --report
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
DB = ROOT / "scratch" / "data" / "project.db"
OUT = Path("/var/tmp/w_rename")
FIXED = OUT / "fixed"
WORK_DB = OUT / "rename.db"

IDENT = re.compile(r"^[A-Za-z_]\w*$")
INCLUDE = re.compile(r"^\s*#\s*include\b")

# Flag ladder tried before a source is declared unrepairable. Every set is complete:
# `prepare_candidate(flags=...)` REPLACES the recipe, so a bare `-Cpp_exceptions off`
# compiles at no optimisation level at all.
LADDER = [
    None,
    ["-O4,p", "-Cpp_exceptions", "off"],
    ["-O4,p", "-opt", "noloop"],
    ["-O4,s"],
    ["-O4,s", "-Cpp_exceptions", "off"],
    ["-O4,p", "-func_align", "8"],
]

# Below this the body is not a rename away from exact; the ladder is not worth its compiles.
LADDER_FLOOR = 85.0
# A body within this distance of exact is worth trying on every compiler version: the
# registration may be wrong rather than the body.
COMPILER_FLOOR = 97.0


# ----------------------------------------------------------------------------- gather

def unmatched() -> dict[tuple[str, str], int]:
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    try:
        return {(m, n): int(s or 0) for m, n, s in conn.execute(
            "select module, name, text_size from unit where status!='matched'")}
    finally:
        conn.close()


def scoring_tables() -> list[tuple[str, str, str, str, str]]:
    """Every table that records (module, unit, source, percent), discovered not assumed.

    A hard-coded list is a census that silently misses whatever wave wrote last week; this
    project adds a scoring table per wave, and the 100 % row for a unit is often in the one
    table nobody listed.
    """
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    out = []
    try:
        for (table,) in conn.execute("select name from sqlite_master where type='table'"):
            cols = {r[1] for r in conn.execute(f"pragma table_info({table})")}
            pct = next((c for c in ("pct", "best_pct", "match_pct", "score", "percent")
                        if c in cols), None)
            unit = next((c for c in ("unit", "name") if c in cols), None)
            if not (pct and unit and "src" in cols):
                continue
            module = "module" if "module" in cols else None
            out.append((table, module or "'main'", unit, "src", pct))
    finally:
        conn.close()
    return out


def table_rows(min_pct: float, wanted: set[tuple[str, str]] | None = None
               ) -> dict[tuple[str, str], set[str]]:
    unmatched_units = unmatched()
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    rows: dict[tuple[str, str], set[str]] = {}
    try:
        for table, mc, uc, sc, pc in scoring_tables():
            try:
                got = conn.execute(
                    f"select {mc}, {uc}, {sc}, {pc} from {table} where {pc}>=?",
                    (min_pct,)).fetchall()
            except sqlite3.Error:
                continue
            for module, unit, src, pct in got:
                unit = str(unit)
                # Several tables write the module into the unit column (`m4:fn_8_217DC`)
                # with no `module` column at all; keying those as main silently dropped
                # every row of savereg_pop (12,515) and reloclass (4,986).
                if ":" in unit:
                    module = unit.rsplit(":", 1)[0]
                    unit = unit.rsplit(":", 1)[1]
                key = (str(module or "main"), unit)
                if key not in unmatched_units:
                    continue
                if wanted is not None and key not in wanted:
                    continue
                srcs = rows.setdefault(key, set())
                if src and Path(src).is_file():
                    srcs.add(str(src))
    finally:
        conn.close()
    return rows


def unit_aliases(name: str) -> set[str]:
    """Other spellings a wave may have used for the file holding this unit's body.

    A unit the split calls `auto_fn_8000E72C_text` is the function at 0x8000E72C; the wave
    that carved it usually wrote `fn_8000E72C.c`. Without the alias the whole `auto_`
    population (1,123 units, 985 KB) is invisible to a basename scan.
    """
    out: set[str] = set()
    for pat in (r"^auto_fn_([0-9A-Fa-f]{8})(?:_.*)?$", r"^auto_([0-9A-Fa-f]{8})(?:_.*)?$",
                r"^auto_\d+_([0-9A-Fa-f]{8})(?:_.*)?$"):
        m = re.match(pat, name)
        if m:
            out.add(f"fn_{m.group(1).upper()}")
            out.add(f"fn_{m.group(1)}")
    return out


def basename_scan(names: set[str]) -> dict[str, set[str]]:
    """Every candidate `.c`/`.cp` on disk whose stem is one of the unit names.

    A wave's measurement table can be the only surviving record of a body, but the file
    that produced the 100 % is usually still on disk under the wave's scratch directory
    even when the table row was pruned or the source was later replaced.
    """
    known: dict[str, set[str]] = {n: set() for n in names}
    alias_of: dict[str, set[str]] = {}
    for name in names:
        for alias in unit_aliases(name):
            alias_of.setdefault(alias, set()).add(name)
    for root in ("/var/tmp", str(ROOT / "build" / "scratch"), str(ROOT / "scratch")):
        if not os.path.isdir(root):
            continue
        for dirpath, _dirnames, filenames in os.walk(root):
            for fn in filenames:
                if not fn.endswith((".c", ".cp")):
                    continue
                stem = fn.rsplit(".", 1)[0]
                # a wave may prefix its own tag: `<something>-fn_801551DC.c`
                tail = stem.rsplit("-", 1)[-1]
                path = os.path.join(dirpath, fn)
                for cand in (stem, tail):
                    if cand in known:
                        known[cand].add(path)
                        break
                    if cand in alias_of:
                        for unit in alias_of[cand]:
                            known[unit].add(path)
                        break
    return known


def _mtime(path: str) -> float:
    try:
        return os.path.getmtime(path)
    except OSError:
        return 0.0


def _sha(path: str) -> str:
    try:
        return hashlib.sha1(Path(path).read_bytes()).hexdigest()[:12]
    except OSError:
        return ""


def dedupe(pairs: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """One row per (unit, distinct file content)."""
    seen: set[tuple[str, str]] = set()
    out = []
    for unit, src in pairs:
        sha = _sha(src)
        if not sha or (unit, sha) in seen:
            continue
        seen.add((unit, sha))
        out.append((unit, src))
    return out


def pick(paths: set[str], limit: int) -> list[str]:
    """At most `limit` distinct bodies per unit, newest first.

    A wave directory holds dozens of copies of one body; the recent ones are the ones
    later waves refined, and compiling 40 identical copies buys nothing.
    """
    seen: set[str] = set()
    out = []
    for path in sorted(paths, key=lambda p: -_mtime(p)):
        sha = _sha(path)
        if not sha or sha in seen:
            continue
        seen.add(sha)
        out.append(path)
        if len(out) >= limit:
            break
    return out


# ----------------------------------------------------------------------------- diagnose

def _reloc_names(path: Path) -> list[tuple[str, str, str]]:
    import match as M  # noqa: PLC0415
    out = []
    for sec, lines in M.relocations(path).items():
        for line in lines:
            parts = line.split()
            if len(parts) < 3:
                out.append((sec, "", line))
                continue
            out.append((sec, parts[1], parts[2].split("+")[0]))
    return out


def _recipe(used: list[str], module: str) -> list[str]:
    """Strip the module addressing flags back off: the installer re-adds them."""
    import match as M  # noqa: PLC0415
    tail = M.default_flags(module)
    if tail and used[len(used) - len(tail):] == tail:
        return used[:len(used) - len(tail)]
    return list(used)


def diagnose(job: tuple[str, str, tuple[str, ...]]) -> dict:
    unit, src = job[0], job[1]
    compilers, floor = job[2] if len(job) > 2 else ((), COMPILER_FLOOR)
    for attempt in range(3):
        try:
            return _diagnose(unit, src, compilers, floor)
        except Exception as exc:  # noqa: BLE001 - the drain rebuilds retail objects under us
            if attempt == 2:
                return {"unit": unit, "src": src, "built": False,
                        "why": f"error {type(exc).__name__}: {exc}"[:200]}
            time.sleep(0.5 + attempt)
    return {"unit": unit, "src": src, "built": False, "why": "unreachable"}


def _better(new: dict, old: dict) -> bool:
    """Is `new` a better measurement than `old`? installability beats percentage."""
    if not new.get("built"):
        return False
    if not old.get("built"):
        return True
    if bool(new["score"].get("ok")) != bool(old["score"].get("ok")):
        return bool(new["score"].get("ok"))
    return (new["score"].get("pct") or 0) > (old["score"].get("pct") or 0)


def _compiler_candidates() -> list[str]:
    root = ROOT / "build" / "tools" / "compilers" / "GC"
    try:
        return [f"GC/{p.name}" for p in sorted(root.iterdir()) if p.is_dir()]
    except OSError:
        return []


def _diagnose(unit: str, src: str, compilers: tuple[str, ...] = (),
              floor: float = COMPILER_FLOOR) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    out = prepare_candidate(unit, src, None, None)
    tried = ["recipe"]
    pct = (out.get("score") or {}).get("pct") if out.get("built") else None
    # `pct` is not the bar: a unit can be 100 % text and still not install (a relocation
    # spelling, an extab the recipe suppresses). The ladder must run for those too - 19 m4
    # units sat at "100 % but extra extab" for exactly this reason and close at
    # `-Cpp_exceptions off`.
    if out.get("built") and pct is not None and not out["score"].get("ok") and \
            pct >= LADDER_FLOOR:
        for flags in LADDER[1:]:
            try:
                alt = prepare_candidate(unit, src, None, flags)
            except Exception as exc:  # noqa: BLE001 - a bad ladder rung is not a unit verdict
                tried.append(f"{' '.join(flags)}: {exc}")
                continue
            tried.append(" ".join(flags))
            if _better(alt, out):
                out = alt
            if out.get("built") and out["score"].get("ok"):
                break
    if compilers and out.get("built") and not out["score"].get("ok") \
            and (out["score"].get("pct") or 0) >= floor:
        # A body written for one mwcc version and registered against another is not a body
        # difference: the manifest carries its own compiler, and the install honours it.
        # This is the cheapest unexplored axis on a 97-99.9 % unit.
        for comp in compilers:
            if comp == out.get("compiler"):
                continue
            try:
                alt = prepare_candidate(unit, src, comp, None)
            except Exception:  # noqa: BLE001
                continue
            tried.append(comp)
            if _better(alt, out):
                out = alt
            if out.get("built") and out["score"].get("ok"):
                break
    if not out.get("built"):
        return {"unit": unit, "src": src, "why": "does not compile", "built": False}
    sc = out["score"]
    module, _, _stem = unit.rpartition(":")
    module = module or "main"
    res = {"unit": unit, "src": src, "built": True, "pct": sc.get("pct"),
           "reloc_equal": bool(sc.get("reloc_equal")), "ok": bool(sc.get("ok")),
           "extra": sc.get("extra_sections") or [], "compiler": out.get("compiler"),
           "recipe": _recipe(out.get("flags") or [], module),
           "obj": out.get("obj"), "retail": out.get("retail"), "tried": tried,
           "renames": {}, "why": ""}
    if sc.get("pct") != 100.0:
        res["why"] = f"pct {sc.get('pct')}"
        return res
    if sc.get("ok"):
        res["why"] = "clean"
        return res
    a = _reloc_names(Path(out["obj"]))
    b = _reloc_names(Path(out["retail"]))
    if len(a) != len(b):
        res["why"] = f"reloc count {len(a)}/{len(b)}"
        return res
    renames: dict[str, str] = {}
    for (sa, ta, na), (sb, tb, nb) in zip(a, b):
        if sa != sb or ta != tb:
            res["why"] = f"reloc shape {sa}:{ta}:{na} vs {sb}:{tb}:{nb}"
            return res
        if na == nb:
            continue
        if not IDENT.match(na) or not IDENT.match(nb):
            res["why"] = f"non-identifier {na} -> {nb}"
            return res
        if renames.get(na, nb) != nb:
            res["why"] = f"conflict on {na}"
            return res
        renames[na] = nb
    if not renames:
        res["why"] = f"no rename; extra={res['extra']}"
        return res
    res["renames"] = renames
    return res


# ----------------------------------------------------------------------------- repair

def _define_block(text: str, renames: dict[str, str]) -> str:
    block = "".join(f"#define {o} {n}\n" for o, n in renames.items())
    lines = text.splitlines(keepends=True)
    last = -1
    for i, line in enumerate(lines[:80]):
        if INCLUDE.match(line):
            last = i
    at = last + 1 if last >= 0 else 0
    lines.insert(at, block)
    return "".join(lines)


def _rename_body(text: str, renames: dict[str, str]) -> str:
    new = text
    for old, rep in renames.items():
        new = re.sub(rf"(?<![\w.>]){re.escape(old)}(?![\w])", rep, new)
    return new


def repair(job: dict) -> dict:
    for attempt in range(3):
        try:
            return _repair(job)
        except Exception as exc:  # noqa: BLE001 - the drain rebuilds retail objects under us
            if attempt == 2:
                return {**job, "ok": False, "fixed": None, "strategy": "",
                        "attempts": [str(exc)], "why": f"error {type(exc).__name__}: {exc}"[:200]}
            time.sleep(0.5 + attempt)
    return {**job, "ok": False, "fixed": None, "strategy": "", "attempts": [],
            "why": "unreachable"}


def _repair(job: dict) -> dict:
    unit = job["unit"]
    module, _, stem = unit.rpartition(":")
    module = module or "main"
    src = Path(job["src"])
    suffix = ".cp" if src.suffix == ".cp" else ".c"
    FIXED.mkdir(parents=True, exist_ok=True)
    # The name carries the input's digest: two sources for one unit repaired concurrently
    # must not write the same file, or the manifest would ship bytes nobody measured.
    base = FIXED / f"{module}__{stem}__{_sha(str(src))}{suffix}"
    text = src.read_text(errors="replace")
    flags = job["recipe"]
    attempts = []
    renames = job["renames"]
    for strategy, build in (("define", _define_block), ("rename", _rename_body)):
        new = build(text, renames)
        if new == text:
            attempts.append(f"{strategy}: identifier not in source")
            continue
        cand = base.with_name(f"{base.stem}__{strategy}{suffix}")
        cand.write_text(new)
        try:
            out = _score(unit, str(cand), flags)
        except Exception as exc:  # noqa: BLE001 - a rejected flag set is not a unit verdict
            attempts.append(f"{strategy}: {exc}")
            continue
        if not out.get("built"):
            attempts.append(f"{strategy}: does not compile")
            continue
        sc = out["score"]
        attempts.append(f"{strategy}: pct {sc.get('pct')} reloc {sc.get('reloc_equal')}")
        if not (sc.get("pct") == 100.0 and sc.get("reloc_equal")) and len(renames) > 1:
            # One of the renames is not a pure spelling: it names something the body also
            # uses for a different entity, so applying it moves a register or drops the
            # text below 100. Test each alone and keep the safe ones.
            pruned = _prune(unit, text, renames, flags, build, base, strategy, suffix, attempts)
            if pruned and pruned != renames:
                renames = pruned
                new = build(text, renames)
                cand = base.with_name(f"{base.stem}__{strategy}p{suffix}")
                cand.write_text(new)
                try:
                    out = _score(unit, str(cand), flags)
                except Exception as exc:  # noqa: BLE001
                    attempts.append(f"{strategy}pruned: {exc}")
                    continue
                if not out.get("built"):
                    attempts.append(f"{strategy}pruned: does not compile")
                    continue
                sc = out["score"]
                attempts.append(f"{strategy}pruned({len(renames)}): pct {sc.get('pct')}"
                                f" reloc {sc.get('reloc_equal')}")
        if not (sc.get("pct") == 100.0 and sc.get("reloc_equal")):
            continue
        if not sc.get("extra_sections"):
            # The score only compares sections that carry file contents; a NOBITS section
            # that retail does not have (a file-scope tentative definition of a symbol that
            # belongs to another unit) passes it and fails `unit_sections`.
            final = _drop_definitions(unit, str(cand), out, new, flags, base, suffix,
                                      strategy, attempts)
            if final:
                return {**job, "ok": True, "strategy": final[0], "fixed": final[1],
                        "attempts": attempts, "recipe": _recipe(final[2] or [], module),
                        "compiler": out.get("compiler"), "why": "", "renames": renames}
            continue
    return {**job, "ok": False, "fixed": None, "attempts": attempts,
            "why": "; ".join(attempts) or "no strategy applied"}


def _prune(unit: str, text: str, renames: dict[str, str], flags: list[str],
           build, base: Path, strategy: str, suffix: str,
           attempts: list[str]) -> dict[str, str]:
    """Keep only the renames that leave the body at 100 %.

    A rename is supposed to be a spelling change. When one is not - the identifier is also
    a local, a struct member, or a macro - applying it moves codegen, and the whole set must
    not be thrown away because of one bad member. Each rename is measured alone; the ones
    that preserve 100 % stay.
    """
    safe: dict[str, str] = {}
    for old, rep in renames.items():
        probe = base.with_name(f"{base.stem}__{strategy}__probe{suffix}")
        probe.write_text(build(text, {old: rep}))
        try:
            out = _score(unit, str(probe), flags)
        except Exception:  # noqa: BLE001
            continue
        if out.get("built") and out["score"].get("pct") == 100.0:
            safe[old] = rep
        else:
            attempts.append(f"{strategy}: drop {old}->{rep} (pct "
                            f"{(out.get('score') or {}).get('pct')})")
    return safe


def _drop_definitions(unit: str, cand: str, out: dict, text: str, flags: list[str],
                      base: Path, suffix: str, strategy: str,
                      attempts: list[str]) -> tuple[str, str, list[str]] | None:
    """Make the object's section set equal retail's, without touching the body.

    Returns (strategy, path, flags) when the fixed source is exact, else None.
    """
    import match as M  # noqa: PLC0415
    module, _, _stem = unit.rpartition(":")
    got = M.section_map(Path(out["obj"]))
    want = M.section_map(Path(out["retail"]))
    extra = {k for k, (_t, size, _d) in got.items()
             if k not in want or want[k][1] < size}
    if not extra:
        return (strategy, cand, out.get("flags") or [])
    # Only symbols this object defines and retail leaves undefined can be legitimately
    # owned elsewhere; anything else is a real body difference, not a name.
    mine = _defined_symbols(out["obj"])
    theirs = _defined_symbols(out["retail"])
    movable = {n for n, sec in mine.items() if sec in extra and n not in theirs}
    if not movable:
        attempts.append(f"{strategy}: extra section {sorted(extra)} but no movable symbol")
        return None
    fixed = _externise(text, movable)
    if fixed == text:
        attempts.append(f"{strategy}: extra section {sorted(extra)}, declarations not found")
        return None
    path = base.with_name(f"{base.stem}__{strategy}ex{suffix}")
    path.write_text(fixed)
    try:
        again = _score(unit, str(path), flags)
    except Exception as exc:  # noqa: BLE001
        attempts.append(f"{strategy}+extern: {exc}")
        return None
    if not again.get("built"):
        attempts.append(f"{strategy}+extern: does not compile")
        return None
    sc = again["score"]
    attempts.append(f"{strategy}+extern: pct {sc.get('pct')} reloc {sc.get('reloc_equal')}"
                    f" extra {sc.get('extra_sections')}")
    if sc.get("pct") == 100.0 and sc.get("reloc_equal") and not sc.get("extra_sections"):
        if M.section_map(Path(again["obj"])) == M.section_map(Path(again["retail"])):
            return (strategy + "+extern", str(path), again.get("flags") or [])
    return None


def _score(unit: str, src: str, flags: list[str] | None) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    return prepare_candidate(unit, src, None, flags)


def _defined_symbols(path: str) -> dict[str, str]:
    """name -> section name, for every symbol this object DEFINES."""
    import match as M  # noqa: PLC0415
    names: dict[str, str] = {}
    hdr = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(path)])
    for line in hdr.stdout.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            names[m.group(1)] = m.group(2)
    out = {}
    o = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(path)])
    for line in o.stdout.splitlines():
        parts = line.split()
        if len(parts) < 8 or not parts[0].endswith(":"):
            continue
        # Num: Value Size Type Bind Vis Ndx Name
        ndx, name, typ = parts[6], parts[7], parts[3]
        if ndx == "UND" or typ in ("SECTION", "FILE"):
            continue
        out[name] = names.get(ndx, ndx)
    return out


def _externise(text: str, names: set[str]) -> str:
    """Turn file-scope tentative definitions of `names` into declarations.

    A globals-only rename is not enough when the source also *defines* the symbol: a
    file-scope `void (*CancelCallback)(...);` is a definition, so the object carries a
    4-byte `.sbss` object that retail does not have (the symbol belongs to another unit),
    and `unit_sections` refuses the unit even at 100 % text.
    """
    lines = text.splitlines(keepends=True)
    out = []
    for line in lines:
        body = line.rstrip()
        if (not line[:1].isspace() and body.endswith(";") and "extern" not in body
                and "{" not in body and "typedef" not in body):
            words = set(re.findall(r"[A-Za-z_]\w*", body))
            if words & names:
                line = "extern " + line
        out.append(line)
    return "".join(out)



# ----------------------------------------------------------------------------- sections

def section_diff(unit: str, source: str, flags: list[str] | None) -> list[str]:
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = prepare_candidate(unit, source, None, flags)
    if not out.get("built"):
        return ["does not compile"]
    a = M.section_bytes(Path(out["obj"]))
    b = M.section_bytes(Path(out["retail"]))
    return [f"{k}: {len(a.get(k) or b'')} vs {len(b.get(k) or b'')} B"
            for k in sorted(set(a) | set(b)) if a.get(k) != b.get(k)]


# ----------------------------------------------------------------------------- driver

def resolve_pairs(units: list[str], per_unit: int) -> list[tuple[str, str]]:
    """(unit, source) rows for units that already have a measured body in the work DB.

    Re-deriving a unit's sources from the table or the disk picks the wrong file often
    enough (a `.c` guess for a C++ unit does not compile). The bodies that produced the
    100 % are already recorded here; re-measure those with the current ladder.
    """
    conn = sqlite3.connect(f"file:{WORK_DB}?mode=ro", uri=True) if WORK_DB.is_file() else None
    pairs: list[tuple[str, str]] = []
    try:
        for unit in units:
            got = []
            if conn is not None:
                got = [s for (s,) in conn.execute(
                    "select src from diag where unit=? order by pct desc, ok desc", (unit,))
                    if s and Path(s).is_file()]
            if not got:
                name = unit.rpartition(":")[2]
                got = pick(basename_scan({name}).get(name) or set(), per_unit)
            for src in dict.fromkeys(got):
                pairs.append((unit, src))
    finally:
        if conn is not None:
            conn.close()
    return dedupe(pairs)


def build_pairs(a, sizes: dict[tuple[str, str], int]) -> tuple[list[tuple[str, str]], set[str]]:
    """(unit, source) rows to diagnose, and the set of units the run intends to close."""
    if a.resolve:
        units = json.loads(Path(a.resolve).read_text())
        units = [u for u in units if u not in set(a.skip or [])]
        return resolve_pairs(units, a.per_unit), set(units)
    if a.census:
        # Every unmatched unit with a body on disk. A unit whose *recorded* best is 40 %
        # can still have an exact body that no table ever scored at 100: a wave that
        # improves a body writes a new file and not always a new row.
        skip = set(a.skip or [])
        done = set()
        if a.incremental and WORK_DB.is_file():
            conn = sqlite3.connect(WORK_DB)
            try:
                # Skip only what is genuinely installable. A unit measured at 100 % text but
                # not `ok` (a relocation spelling, an extab the recipe suppresses) needs the
                # repaired ladder, so it must be measured again.
                done = {u for (u,) in conn.execute(
                    "select distinct unit from diag where ok=1")}
                done |= {u for (u,) in conn.execute(
                    "select distinct unit from repair where ok=1")}
            finally:
                conn.close()
        names = {n for (_m, n) in sizes}
        scan = basename_scan(names)
        pairs = []
        for (module, name), srcs in sizes.items():
            found = scan.get(name) or set()
            if not found:
                continue
            unit = f"{module}:{name}"
            if unit in skip or unit in done:
                continue
            for src in pick(found, a.per_unit):
                pairs.append((unit, src))
        # table rows for the same units are usually a subset of the disk, but a table can
        # name a path outside the scanned roots (a deleted scratch tree is not this).
        for key, srcs in table_rows(a.min_pct).items():
            unit = f"{key[0]}:{key[1]}"
            if unit in skip or unit in done:
                continue
            for src in sorted(srcs):
                pairs.append((unit, src))
        wanted = {f"{m}:{n}" for (m, n) in sizes}
        return dedupe(pairs), wanted

    rows = table_rows(a.min_pct)
    wanted = {u for u in a.unit} if a.unit else {f"{m}:{n}" for m, n in rows}
    names = {u.rpartition(":")[2] for u in wanted}
    scan = basename_scan(names) if names else {}
    pairs: list[tuple[str, str]] = []
    for (module, name), srcs in rows.items():
        if f"{module}:{name}" not in wanted:
            continue
        for s in sorted(srcs):
            pairs.append((f"{module}:{name}", s))
    for name, srcs in scan.items():
        holders = sorted(f"{m}:{n}" for (m, n) in sizes if n == name and f"{m}:{n}" in wanted)
        for s in pick(srcs, a.per_unit):
            for unit in holders:
                pairs.append((unit, s))
    return dedupe(pairs), wanted


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--min-pct", type=float, default=99.0)
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--resolve", default="",
                    help="JSON list of units; re-measure the bodies already recorded for them")
    ap.add_argument("--census", action="store_true",
                    help="sweep every unmatched unit that has a body on disk, not just table rows")
    ap.add_argument("--skip", action="append", default=[],
                    help="unit to leave alone (already installed or queued)")
    ap.add_argument("--skip-file", default="", help="JSON list of units to leave alone")
    ap.add_argument("--per-unit", type=int, default=4)
    ap.add_argument("--compiler-floor", type=float, default=COMPILER_FLOOR)
    ap.add_argument("--compilers", nargs="*", default=[],
                    help="compiler versions to try on units within 97 %% of exact")
    ap.add_argument("--incremental", action="store_true",
                    help="skip units that already have a pct>=100 measurement")
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args(argv)

    if a.report:
        return report()
    if a.skip_file and Path(a.skip_file).is_file():
        a.skip = list(a.skip) + json.loads(Path(a.skip_file).read_text())

    t0 = time.time()
    sizes = unmatched()
    pairs, wanted = build_pairs(a, sizes)
    print(f"{len(wanted)} units intended, {len(pairs)} (unit, source) rows", flush=True)
    if a.compilers:
        pairs = [(u, s, (tuple(a.compilers), a.compiler_floor)) for u, s in pairs]
        print(f"compiler ladder: {' '.join(a.compilers)}", flush=True)

    diags: list[dict] = []
    OUT.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(WORK_DB)
    conn.executescript(
        "create table if not exists diag(unit text, src text, pct real, reloc_equal int, ok int,"
        " extra text, why text, renames text, recipe text, compiler text, primary key(unit, src));")
    conn.executescript("create table if not exists body(unit text primary key, sources int);")
    for unit in sorted(wanted):
        conn.execute("insert or replace into body values (?,?)",
                     (unit, sum(1 for p in pairs if p[0] == unit)))
    conn.commit()

    def _save(d: dict) -> None:
        conn.execute("insert or replace into diag values (?,?,?,?,?,?,?,?,?,?)",
                     (d["unit"], d["src"], d.get("pct"), int(bool(d.get("reloc_equal"))),
                      int(bool(d.get("ok"))), json.dumps(d.get("extra")), d.get("why", ""),
                      json.dumps(d.get("renames") or {}), json.dumps(d.get("recipe")),
                      d.get("compiler")))

    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for i, d in enumerate(pool.map(diagnose, pairs, chunksize=1)):
            diags.append(d)
            _save(d)
            # Commit as we go: a 17k-row census used to lose every row when the drain
            # rebuilt a retail object under a worker, and the rerun paid for all of it again.
            if i % 200 == 199:
                conn.commit()
                print(f"  .. {i + 1}/{len(pairs)} ({time.time() - t0:.0f}s)", flush=True)
            tag = "CLEAN" if d.get("ok") else (f"{len(d['renames'])} ren" if d.get("renames")
                                              else "-")
            if tag != "-":
                print(f"  {d['unit']:36s} {tag:10s} {d.get('why', '')[:60]}", flush=True)
    conn.commit()
    clean = [d for d in diags if d.get("ok")]
    renamable = [d for d in diags if d.get("renames") and not d.get("ok")]
    print(f"{len(clean)} already clean, {len(renamable)} rename candidates", flush=True)

    repaired: list[dict] = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for r in pool.map(repair, renamable, chunksize=1):
            repaired.append(r)
            print(f"  {'OK ' if r['ok'] else 'ERR'} {r['unit']:36s} "
                  f"{r.get('strategy', '')} {r['why']}", flush=True)
    conn.executescript(
        "create table if not exists repair(unit text, src text, strategy text, fixed text,"
        " ok int, why text, renames text, recipe text, compiler text, attempts text,"
        " primary key(unit, src));")
    for r in repaired:
        conn.execute("insert or replace into repair values (?,?,?,?,?,?,?,?,?,?)",
                     (r["unit"], r["src"], r.get("strategy", ""), r.get("fixed") or "",
                      int(bool(r["ok"])), r.get("why", ""), json.dumps(r["renames"]),
                      json.dumps(r["recipe"]), r.get("compiler") or "",
                      json.dumps(r.get("attempts"))))
    conn.commit()

    entries: dict[str, dict] = {}
    for r in repaired:
        if r["ok"]:
            entries.setdefault(r["unit"], {"unit": r["unit"], "src": r["fixed"],
                                           "compiler": r["compiler"], "flags": r["recipe"]})
    for d in clean:
        entries.setdefault(d["unit"], {"unit": d["unit"], "src": d["src"],
                                       "compiler": d["compiler"], "flags": d["recipe"]})
    uniq = [entries[u] for u in sorted(entries)]
    Path(a.manifest).write_text(json.dumps(uniq, indent=1) + "\n")
    closed = sorted(u for u in entries if any(r["ok"] and r["unit"] == u for r in repaired))
    bytes_closed = sum(sizes.get(tuple(u.split(":", 1)), 0) for u in closed)
    print(f"\n{len(closed)} units closed by rename, {bytes_closed} B; "
          f"{len(uniq)} manifest entries -> {a.manifest}; {time.time()-t0:.0f}s", flush=True)
    for unit in closed:
        d = next(r for r in repaired if r["unit"] == unit and r["ok"])
        print(f"  {unit:36s} {sizes.get(tuple(unit.split(':', 1)), 0):6d} B  {d['strategy']:6s} "
              f"{json.dumps(d['renames'])}", flush=True)
    return 0


def report() -> int:
    conn = sqlite3.connect(WORK_DB)
    units = conn.execute("select count(distinct unit) from diag").fetchone()[0]
    rows = conn.execute("select count(*) from diag").fetchone()[0]
    clean = {u for (u,) in conn.execute("select distinct unit from diag where ok=1")}
    exact = {u for (u,) in conn.execute(
        "select distinct unit from diag where pct>=99.999")}
    ren = {u for (u,) in conn.execute("select distinct unit from repair where ok=1")}
    print(f"{units} units / {rows} bodies diagnosed: {len(exact)} text-exact, "
          f"{len(clean)} installable as found, {len(ren)} closed by rename")
    for unit, strat, rn in conn.execute(
            "select unit, strategy, renames from repair where ok=1 order by unit"):
        print(f"  OK   {unit:36s} {strat:7s} {rn}")
    print("-- resisted (body means it should have closed) --")
    for unit, pct, why in conn.execute(
            "select unit, max(pct), why from diag where pct>=99.999 group by unit "
            "having unit not in (select unit from repair where ok=1) and max(ok)=0 "
            "order by unit"):
        print(f"  {unit:36s} {pct:7.2f}  {why[:100]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
