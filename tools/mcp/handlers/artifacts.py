#!/usr/bin/env python3
"""Raw evidence for one unit: disassembly, relocations, sections, symbols."""
from __future__ import annotations

import match as M
import paths

MAX_CHARS = 400_000


def _clip(text: str, limit: int, unit: str) -> dict:
    lines = text.splitlines()
    picked = lines[:limit]
    out = "\n".join(picked)
    truncated = len(lines) > limit or len(out) > MAX_CHARS
    if len(out) > MAX_CHARS:
        out = out[:MAX_CHARS]
    return {"unit": unit, "lines": len(picked), "total_lines": len(lines),
            "truncated": truncated, "text": out}


def artifact(unit: str, kind: str = "asm", limit: int = 400) -> dict:
    """Read-only view of a retail artifact; the source of every matching claim."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    p = M.unit_paths(module, name)
    retail = p["retail"]
    if kind == "relocations":
        if not retail.is_file():
            raise ValueError(f"no retail object: {paths.relative(retail)}")
        return {
            "unit": name,
            "module": module,
            "kind": kind,
            "relocations": M.relocations(retail),
            "reloc_types": M.reloc_types(retail),
        }
    if kind == "symbols":
        table = M.symbol_table(module)
        return {
            "unit": name,
            "module": module,
            "kind": kind,
            "symbols": {
                sym: {"section": sec, "address": f"0x{addr:08X}", "kind": typ}
                for sym, (sec, addr, typ) in sorted(table.items())
            },
        }
    if kind == "asm":
        if not p["asm"].is_file():
            raise ValueError(f"no split assembly: {paths.relative(p['asm'])}")
        clip = _clip(p["asm"].read_text(errors="replace"), limit, name)
        clip.update({"module": module, "kind": kind, "path": paths.relative(p["asm"])})
        return clip
    if kind == "disasm":
        if not retail.is_file():
            raise ValueError(f"no retail object: {paths.relative(retail)}")
        text = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                      str(retail)]).stdout
        clip = _clip(text, limit, name)
        clip.update({"module": module, "kind": kind, "path": paths.relative(retail)})
        return clip
    if kind == "sections":
        if not retail.is_file():
            raise ValueError(f"no retail object: {paths.relative(retail)}")
        text = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(retail)]).stdout
        clip = _clip(text, limit, name)
        clip.update({"module": module, "kind": kind, "path": paths.relative(retail)})
        return clip
    raise ValueError(f"unknown artifact kind {kind!r}")
