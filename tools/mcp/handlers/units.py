#!/usr/bin/env python3
"""Unit-level work: what a unit is, whether it can be attempted, how it scores."""
from __future__ import annotations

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
    hint = knowledge.hint_get(name)
    flags = ["-O4,p"]
    if hint and hint.get("flags"):
        flags = list(hint["flags"])
    chosen = (hint or {}).get("compiler") or compiler or "GC/2.6"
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
