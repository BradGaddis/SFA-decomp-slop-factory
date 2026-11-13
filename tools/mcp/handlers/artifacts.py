#!/usr/bin/env python3
"""Raw evidence for one unit: disassembly, relocations, sections, symbols."""
from __future__ import annotations

import re
from pathlib import Path

import match as M
import paths

MAX_CHARS = 400_000


def _symbols(module: str) -> dict[str, dict]:
    """name -> {section, address, size, kind} from the module's symbols.txt.

    `match.symbol_table` drops the address and keeps the size, so the old handler
    formatted every symbol's *size* as its address. The split config is the authority here.
    """
    path = (paths.ROOT / "config" / "GF7E01" /
            ("symbols.txt" if module == "main" else f"{module}/symbols.txt"))
    out: dict[str, dict] = {}
    if not path.is_file():
        return out
    for line in path.read_text(errors="replace").splitlines():
        m = re.match(r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);\s*//(.*)$", line.strip())
        if not m:
            continue
        attrs = m.group(4)
        size = re.search(r"size:0x([0-9A-Fa-f]+)", attrs)
        out[m.group(1)] = {
            "section": m.group(2),
            "address": int(m.group(3), 16),
            "size": int(size.group(1), 16) if size else 0,
            "kind": "function" if "type:function" in attrs else "object",
        }
    return out


def _unit_ranges(module: str, name: str) -> list[tuple[str, int, int]]:
    """Section ranges the split assigns to one unit, from the split config itself."""
    path = (paths.ROOT / "config" / "GF7E01" /
            ("splits.txt" if module == "main" else f"{module}/splits.txt"))
    if not path.is_file():
        return []
    out: list[tuple[str, int, int]] = []
    current = None
    for line in path.read_text(errors="replace").splitlines():
        stripped = line.strip()
        if not stripped:
            continue
        if not line[:1].isspace() and stripped.endswith(":"):
            current = stripped[:-1]
            continue
        if current != name:
            continue
        m = re.match(r"^\.(\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", stripped)
        if m:
            out.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
    return out


def _clip(text: str, limit: int, unit: str) -> dict:
    lines = text.splitlines()
    picked = lines[:limit]
    out = "\n".join(picked)
    truncated = len(lines) > limit or len(out) > MAX_CHARS
    if len(out) > MAX_CHARS:
        out = out[:MAX_CHARS]
    return {"unit": unit, "lines": len(picked), "total_lines": len(lines),
            "truncated": truncated, "text": out}


def _disasm_object(obj: Path) -> str:
    """Disassemble an ARBITRARY object with the project's dtk.

    `artifact` resolved only a UNIT NAME to its retail object, so a lane holding a candidate
    object (its own build, or a fixer's output) had to shell out and read the file (lane67,
    lane63). One scratch file keeps this read-only with respect to the tree.
    """
    out = paths.ROOT / "scratch" / "tmp" / f"artifact_{obj.stem}.s"
    out.parent.mkdir(parents=True, exist_ok=True)
    M.run([str(paths.ROOT / "build" / "tools" / "bin" / "dtk"),
           "elf", "disasm", str(obj), str(out)])
    return out.read_text(errors="replace") if out.is_file() else ""


def artifact(unit: str, kind: str = "asm", limit: int = 400) -> dict:
    """Read-only view of a retail artifact; the source of every matching claim."""
    # A candidate OBJECT PATH is a legal target for `kind="disasm"`: the caller has already
    # built something and wants to read it.
    cand = Path(unit) if unit.endswith(".o") else None
    if cand is not None:
        cand = cand if cand.is_absolute() else paths.ROOT / cand
    if cand is not None and cand.is_file():
        if kind != "disasm":
            raise ValueError(f"artifact: an object path supports only kind='disasm' (got {kind!r})")
        text = _disasm_object(cand)
        if not text:
            raise ValueError(f"artifact: dtk produced no disassembly for {paths.relative(cand)}")
        return {**_clip(text, limit, cand.stem), "kind": "disasm", "path": paths.relative(cand)}
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    p = M.unit_paths(module, name)
    retail = p["retail"]
    if kind == "relocations":
        if not retail.is_file():
            raise ValueError(f"no retail object: {paths.relative(retail)}")
        relocs = M.relocations(retail)
        return {
            "unit": name,
            "module": module,
            "kind": kind,
            "relocations": relocs,
            "reloc_types": M.reloc_types(retail),
            # Every kind returns `text` so a caller can print or grep one field uniformly;
            # `symbols` used to omit it and `r.text` threw on a valid call.
            "text": "\n".join(f".rela{sec} {line}"
                             for sec, lines in sorted(relocs.items()) for line in lines),
        }
    if kind == "symbols":
        # The module table is 15,134 names for main. Returning all of it ignored the unit
        # and ignored `limit` (one call was ~1.5 MB of JSON). A unit's own symbols are the
        # ones the split gives it a range for; the ones it references are the relocation
        # targets, which is what "is this name in the split?" is asked about.
        table = _symbols(module)
        ranges = _unit_ranges(module, name)
        range_source = "split"
        if not ranges and p["asm"].is_file():
            # A unit that a rename pass moved off its split key still has a range in its
            # own assembly header, which dtk wrote from the split.
            header = p["asm"].read_text(errors="replace").splitlines()[:8]
            for line in header:
                m = re.search(r"# 0x([0-9A-Fa-f]+)\.\.0x([0-9A-Fa-f]+)", line)
                if m:
                    ranges = [("text", int(m.group(1), 16), int(m.group(2), 16))]
                    range_source = "asm"
                    break
        referenced = set()
        if retail.is_file():
            for lines in M.relocations(retail).values():
                for line in lines:
                    # The listing prints `symbol+addend`; the symbol is before the '+'.
                    referenced.add(line.split()[-1].split("+")[0])
        picked = {}
        for sym, entry in sorted(table.items()):
            inside = any(entry["section"] == r[0] and r[1] <= entry["address"] < r[2]
                         for r in ranges)
            if inside or sym in referenced or sym == name:
                picked[sym] = {
                    "section": entry["section"],
                    "address": f"0x{entry['address']:08X}",
                    "size": entry["size"],
                    "kind": entry["kind"],
                    "defined_in_unit": inside,
                }
        # A referenced name the symbol table does not carry (an extern declared in the
        # source but never split) is still part of the answer: report it, flagged.
        for sym in sorted(referenced):
            if sym in picked or not sym or sym.startswith("."):
                continue
            picked[sym] = {"section": "?", "address": "?", "size": 0, "kind": "undefined",
                           "defined_in_unit": False, "missing_from_split": True}
        symbols = dict(sorted(picked.items())[:limit])
        text = "\n".join(
            f"{v['address']} {v['section']:10s} {v['size']:5d} {v['kind']:8s} {sym}"
            for sym, v in symbols.items())
        return {
            "unit": name,
            "module": module,
            "kind": kind,
            "text": text,
            "count": len(symbols),
            "total": len(picked),
            "truncated": len(picked) > limit,
            "ranges": [{"section": s, "start": f"0x{a:08X}", "end": f"0x{b:08X}"}
                       for s, a, b in ranges],
            "range_source": range_source if ranges else "",
            "note": "" if ranges else "no split range for this unit; only referenced and "
                                      "self symbols are reported",
            "symbols": symbols,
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
        # dtk, not objdump: objdump decodes Gekko paired-single (psq_l/psq_st) as Altivec/VSX,
        # so a psq prologue read back through it is not the retail instruction stream at all
        # (defect #889). _disasm_object already shells to dtk for candidate objects.
        text = _disasm_object(retail)
        if not text:
            raise ValueError(f"dtk produced no disassembly for {paths.relative(retail)}")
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
