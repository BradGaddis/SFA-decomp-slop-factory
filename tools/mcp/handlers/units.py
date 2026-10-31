#!/usr/bin/env python3
"""Unit-level work: what a unit is, whether it can be attempted, how it scores."""
from __future__ import annotations

import sys

import db
import knowledge
import match as M
import paths
import unit as U


def _extab(retail) -> bool | None:
    if not retail.is_file():
        return None
    out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(retail)]).stdout
    return " extab " in out


def unit_brief(unit: str) -> dict:
    """Screen one unit, with the measured hint and any blocker that rules it out."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    screened = knowledge.screen(name, module)
    return {
        "unit": name,
        "module": module,
        "blocked": [{"kind": k, "why": w} for k, w in screened["blocked"]],
        "notes": [{"kind": k, "why": w} for k, w in screened["notes"]],
        "candidate": not screened["blocked"],
        "hint": knowledge.hint_get(name),
        "row": resolved["row"],
    }


def unit_info(unit: str) -> dict:
    """Artifact paths, extab ownership and the data symbols the unit references."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    p = M.unit_paths(module, name)
    retail = p["retail"]
    info = {
        "unit": name,
        "module": module,
        "row": resolved["row"],
        "asm": paths.relative(p["asm"]),
        "asm_exists": p["asm"].is_file(),
        "retail": paths.relative(retail),
        "retail_bytes": retail.stat().st_size if retail.is_file() else 0,
        "extab": _extab(retail),
        "data_refs": {},
        "data_refs_note": "",
    }
    if module != "main":
        info["data_refs_note"] = (
            "symbol table is config/GF7E01; REL data references are not resolved here"
        )
        return info
    import split_data as SD  # noqa: PLC0415 - heavy module, only needed for data refs

    refs = SD.referenced_data(retail, SD.load_symbols()) if retail.is_file() else {}
    info["data_refs"] = {
        f"{sym}": {"section": sec, "address": f"0x{addr:08X}", "size": size}
        for sym, (sec, addr, size) in refs.items()
    }
    return info


def match_score(unit: str, source: str | None = None, compiler: str | None = None) -> dict:
    """Byte-score a unit: the existing object, or a source compiled with known flags."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    if source is None:
        score = M.score(module, name)
        return {"unit": name, "module": module, "compiled": False, "score": score}
    # A wave's source lives in its own working directory (/var/tmp/w_*), which is an approved
    # exchange path: reading one is fine, writing stays inside the project.
    src = paths.input_path(source)
    if not src.is_file():
        raise ValueError(f"source does not exist: {paths.relative(src)}")
    # An explicit compiler wins over the cached hint: a wave testing GC/1.0 on an SDK unit was
    # scored with the hint's -O2,p and saw 15% for a byte-exact source.
    if compiler:
        chosen = compiler
        flags = ["-O4,p"]
    else:
        hint = knowledge.hint_get(name)
        flags = list((hint or {}).get("flags") or ["-O4,p"])
        chosen = (hint or {}).get("compiler") or "GC/2.6"
    obj = M.WORK / f"mcp__{module}__{name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    built, log = M.build(src, obj, chosen, flags)
    if not built:
        return {
            "unit": name,
            "module": module,
            "compiled": False,
            "ok": False,
            "compiler": chosen,
            "flags": flags,
            "log": log[-2000:],
        }
    score = M.score(module, name, obj)
    M.record(score, "mcp score", "mcp")
    return {
        "unit": name,
        "module": module,
        "compiled": True,
        "ok": score["ok"],
        "compiler": chosen,
        "flags": flags,
        "score": score,
    }


def match_sweep(
    unit: str,
    source: str,
    fast: bool = False,
    jobs: int = 6,
    limit: int = 30,
) -> dict:
    """Compiler x optimisation matrix for one source; the winner is cached as a hint."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    # A wave's source lives in its own working directory (/var/tmp/w_*), which is an approved
    # exchange path: reading one is fine, writing stays inside the project.
    src = paths.input_path(source)
    if not src.is_file():
        raise ValueError(f"source does not exist: {paths.relative(src)}")
    if jobs < 1 or jobs > 32:
        raise ValueError("jobs must be between 1 and 32")
    out = M.WORK / "mcp-sweep" / name
    previous, U.MODULE = U.MODULE, module
    try:
        results = U.sweep(name, src, out, jobs=jobs, fast=fast)
    finally:
        U.MODULE = previous
    best = results[0] if results else None
    return {
        "unit": name,
        "module": module,
        "source": paths.relative(src),
        "combinations": len(results),
        "best": best,
        "results": results[:limit],
        "truncated": len(results) > limit,
    }


def unit_functions(unit: str) -> dict:
    """Function rows for one unit, in address order."""
    resolved = paths.resolve_unit(unit)
    conn = db.connect()
    db.init(conn)
    rows = [
        dict(r)
        for r in conn.execute(
            "SELECT name, address, size, kind, status, match_pct FROM function "
            "WHERE module=? AND unit=? ORDER BY address",
            (resolved["module"], resolved["unit"]),
        )
    ]
    return {"unit": resolved["unit"], "module": resolved["module"],
            "count": len(rows), "functions": rows}


def unit_build_flags(unit: str) -> dict:
    """The compiler and flags the build actually uses for a unit.

    build.ninja already records the per-unit mwcc line. Reading it here removes a step every
    wave was repeating by hand (and getting wrong when the unit's registered flags differ from
    the project defaults).
    """
    import re as _re

    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    ninja = paths.ROOT / "build.ninja"
    if not ninja.is_file():
        raise ValueError("build.ninja is missing; run configure.py first")
    text = ninja.read_text(errors="replace")
    sub = "src" if module == "main" else f"{module}/src"
    marker = f"build build/GF7E01/{sub}/{name}.o: mwcc "
    start = text.find(marker)
    if start < 0:
        return {"unit": name, "module": module, "found": False,
                "reason": "no compile rule: the unit has no source"}
    # A rule block ends at the first blank line; its variables are "  name = value" with Ninja's
    # trailing-$ line continuation.
    block = text[start:text.find("\n\n", start)].splitlines()
    variables: dict[str, list[str]] = {}
    current = None
    for line in block[1:]:
        m = _re.match(r"^  (\w+) = (.*)$", line)
        if m:
            current = m.group(1)
            variables[current] = [m.group(2).rstrip("$").strip()]
        elif current and line.startswith("    "):
            variables[current].append(line.strip().rstrip("$").strip())
        else:
            current = None
    cflags = " ".join(x for x in variables.get("cflags", []) if x)
    return {
        "unit": name,
        "module": module,
        "found": True,
        "compiler": " ".join(variables.get("mw_version", [])),
        "cflags": cflags,
        "extra_flags_from_config": [f for f in cflags.split()
                                    if f.startswith(("-O", "-sdata", "-opt", "-schedule",
                                                     "-fp_contract", "-inline"))],
        "postprocess": " ".join(variables.get("postprocess", [])),
    }


def joined_score(units: list[str], source: str, compiler: str = "",
                 flags: list[str] | None = None, limit: int = 20) -> dict:
    """Score one source against the concatenation of a contiguous run of retail units.

    A TU join replaces several per-function split units with ONE object that owns all of their
    ranges, so no single unit's object is the reference: the reference is the run's `.text` laid
    end to end, with each member's relocations shifted by the bytes before it. Without this check
    a joined source looks "almost right" against the first unit and wrong against the rest.
    """
    import tempfile
    from pathlib import Path as _Path

    names = [n for n in units if n]
    if not names:
        raise ValueError("units must list at least one unit")
    resolved = [paths.resolve_unit(n) for n in names]
    module = resolved[0]["module"]
    if any(r["module"] != module for r in resolved):
        raise ValueError("all units of a joined run must be in the same module")
    src = paths.input_path(source)
    if not src.is_file():
        raise ValueError(f"source does not exist: {paths.relative(src)}")
    comp = compiler
    fl = list(flags or [])
    if not comp or not fl:
        conf = paths.ROOT / "config" / "GF7E01"
        try:
            import json as _json
            wj = _json.loads((conf / "unit_mw.json").read_text())
            fj = _json.loads((conf / "unit_flags.json").read_text())
            comp = comp or wj.get(resolved[0]["unit"]) or "GC/1.3"
            fl = fl or list(fj.get(resolved[0]["unit"]) or ["-O4,p"])
        except Exception:
            comp = comp or "GC/1.3"
            fl = fl or ["-O4,p"]
    obj = _Path(tempfile.mkdtemp(prefix="joined-")) / "joined.o"
    ok, log = M.build(src, obj, comp, fl)
    if not ok:
        return {"ok": False, "compiler": comp, "flags": fl, "error": log[-800:]}
    # reference: the run's retail .text concatenated in order, relocations shifted per member
    ref_text = b""
    ref_rels: list[str] = []
    per_unit: list[dict] = []
    for r in resolved:
        retail = M.unit_paths(module, r["unit"])["retail"]
        if not retail.is_file():
            raise ValueError(f"missing retail object for {r['unit']}")
        blob = M.section_bytes(retail).get(".text", b"")
        shift = len(ref_text)
        for line in M.relocations(retail).get(".text", []):
            off, rest = line.split(" ", 1)
            ref_rels.append(f"{int(off, 16) + shift:08X} {rest}")
        ref_text += blob
        per_unit.append({"unit": r["unit"], "bytes": len(blob)})
    cand_text = M.section_bytes(obj).get(".text", b"")
    words = min(len(ref_text), len(cand_text)) // 4
    same = sum(1 for i in range(words)
               if ref_text[i * 4:i * 4 + 4] == cand_text[i * 4:i * 4 + 4])
    cand_rels = M.relocations(obj).get(".text", [])
    bad_rels = [f"want {a} got {b}" for a, b in zip(sorted(ref_rels), sorted(cand_rels)) if a != b]
    return {
        "ok": True,
        "module": module,
        "run": per_unit,
        "reference_bytes": len(ref_text),
        "candidate_bytes": len(cand_text),
        "size_match": len(ref_text) == len(cand_text),
        "words_equal": same,
        "words": words,
        "text_pct": round(100.0 * same / words, 2) if words else 0.0,
        "relocations_equal": not bad_rels and len(ref_rels) == len(cand_rels),
        "relocation_deltas": bad_rels[:limit],
        "candidate": paths.relative(obj) if str(obj).startswith(str(paths.ROOT)) else str(obj),
    }


def unit_diff(unit: str, source: str, compiler: str | None = None,
              flags: list[str] | None = None, limit: int = 25) -> dict:
    """Where the candidate and retail instructions diverge, with both sides side by side.

    A percentage says how much is wrong; this says which instruction. The unit's registered
    post steps are applied first, so a relocation delta is a real target difference and not the
    private pool symbol the build would have retargeted.
    """
    import json as _json
    import subprocess as _sp
    import tempfile
    from pathlib import Path as _Path

    import insn_diff

    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    src = paths.input_path(source)
    if not src.is_file():
        raise ValueError(f"source does not exist: {paths.relative(src)}")
    conf = paths.ROOT / "config" / "GF7E01"
    try:
        mw = _json.loads((conf / "unit_mw.json").read_text())
        fl = _json.loads((conf / "unit_flags.json").read_text())
    except Exception:
        mw, fl = {}, {}
    comp = compiler or mw.get(name) or "GC/1.3"
    opts = list(flags or fl.get(name) or ["-O4,p"])
    obj = _Path(tempfile.mkdtemp(prefix="diff-")) / f"{name}.o"
    ok, log = M.build(src, obj, comp, opts)
    if not ok:
        return {"built": False, "compiler": comp, "flags": opts, "error": log[-1200:]}
    retail = M.unit_paths(module, name)["retail"]
    # Mirror the build: without this a unit that legitimately retargets a private pool constant
    # or a compiler runtime helper reports relocations that the build would have fixed.
    sub = "src" if module == "main" else f"{module}/src"
    build_path = f"build/GF7E01/{sub}/{name}.o"
    try:
        post = _json.loads((conf / "unit_post.json").read_text()).get(name)
    except Exception:
        post = None
    ran_post = False
    if post:
        cmd = post.replace(build_path, str(obj)).replace("$python", sys.executable)
        _sp.run(cmd, shell=True, capture_output=True, check=False, cwd=paths.ROOT)
        ran_post = True
    else:
        auto = paths.ROOT / "tools" / "autopost.py"
        if auto.is_file():
            _sp.run([sys.executable, str(auto), str(obj)], capture_output=True, check=False,
                    cwd=paths.ROOT)
    result = insn_diff.diff(obj, retail, limit)
    result["built"] = True
    result["compiler"] = comp
    result["flags"] = opts
    result["post_step_applied"] = ran_post
    return result


def dead_code(unit: str) -> dict:
    """Instruction ranges in the retail object that no branch reaches.

    A unit with a large unreachable range carries an inlined helper whose argument was constant
    folded; every reconstruction loses it to dead-code elimination, so the unit cannot reach 100%
    until that body is reproduced deliberately. Knowing the size decides whether to try.
    """
    import reachability

    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    retail = M.unit_paths(module, name)["retail"]
    if not retail.is_file():
        raise ValueError(f"missing retail object for {name}")
    result = reachability.analyse(retail)
    result["unit"] = name
    result["module"] = module
    return result
