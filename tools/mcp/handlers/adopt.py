#!/usr/bin/env python3
"""Adoption plans for compiler-private switch tables and literal pools.

Two residual classes have no adoption path in the current tool set:

  jump table  MWCC synthesises a private dispatch table; retail names an external table.
              `jumptable_sym` only works once `.text` is already equal, which is the
              deadlock the lane reports.
  literal pool  MWCC labels pool entries `@N`; every structural post step pairs relocations
              by symbol name, so the chain refuses before the rename that would fix it.

Both tools are PLANNERS. They read the freshest candidate object (through the object cache,
never a fresh compile), pair its private symbols with the retail object's symbols by text
relocation site (when `.text` already agrees) or by pool bytes, and return the rename map
plus the gate that is still open. They never rewrite an object and never write source.
"""
from __future__ import annotations

import struct
import time

import paths

ROOT = paths.ROOT
_DATA_SECTIONS = (".data", ".rodata", ".sdata", ".sdata2")
_POOL = ("@", "jumptable", "$")


class _Elf:
    def __init__(self, raw: bytes):
        self.raw = raw
        if raw[:4] != b"\x7fELF":
            raise ValueError("not ELF")
        self.shoff = struct.unpack(">I", raw[0x20:0x24])[0]
        ent, num, strndx = struct.unpack(">HHH", raw[0x2E:0x34])
        self.sections = []
        for i in range(num):
            base = self.shoff + i * ent
            f = struct.unpack(">IIIIIIIIII", raw[base:base + 40])
            self.sections.append({"name_off": f[0], "type": f[1], "flags": f[2],
                                  "addr": f[3], "offset": f[4], "size": f[5],
                                  "link": f[6], "info": f[7], "align": f[8],
                                  "entsize": f[9]})
        shstr = self.sections[strndx]
        blob = raw[shstr["offset"]:shstr["offset"] + shstr["size"]]
        for s in self.sections:
            end = blob.find(b"\0", s["name_off"])
            s["name"] = blob[s["name_off"]:end].decode(errors="replace") if s["name_off"] else ""

    def section(self, name):
        for i, s in enumerate(self.sections):
            if s["name"] == name:
                return i, s
        return None, None

    def data(self, section: dict) -> bytes:
        return self.raw[section["offset"]:section["offset"] + section["size"]]

    def symbols(self) -> list[dict]:
        idx, tab = self.section(".symtab")
        if tab is None:
            return []
        st = self.sections[tab["link"]]
        blob = self.raw[st["offset"]:st["offset"] + st["size"]]
        out = []
        for off in range(0, tab["size"], 16):
            name, value, size, info, other, shndx = struct.unpack(
                ">IIIBBH", self.raw[tab["offset"] + off:tab["offset"] + off + 16])
            end = blob.find(b"\0", name)
            out.append({"name": blob[name:end].decode(errors="replace") if name else "",
                        "value": value, "size": size, "info": info, "shndx": shndx})
        for sym in out:
            sym["section"] = (self.sections[sym["shndx"]]["name"]
                              if 0 < sym["shndx"] < len(self.sections) else "")
        return out

    def relocs(self, section_name: str = ".text") -> list[dict]:
        idx, _ = self.section(section_name)
        syms = self.symbols()
        out = []
        for s in self.sections:
            if s["type"] != 4 or s["info"] != idx:  # SHT_RELA
                continue
            for off in range(0, s["size"], 12):
                here = s["offset"] + off
                r_off, r_info, r_add = struct.unpack(">IIi", self.raw[here:here + 12])
                sym = r_info >> 8
                out.append({"offset": r_off, "type": r_info & 0xFF, "addend": r_add,
                            "symbol": syms[sym]["name"] if sym < len(syms) else ""})
        out.sort(key=lambda r: r["offset"])
        return out


def _has_text(path: str) -> bool:
    try:
        elf = _Elf((ROOT / path).read_bytes())
        _, sec = elf.section(".text")
        return bool(sec and sec["size"])
    except Exception:  # noqa: BLE001
        return False


def _object_path(unit: str, con) -> tuple[str | None, str | None, str]:
    """(candidate object, retail object, how) using the object cache first - no compile.

    A post step can leave an object with no `.text` at all (it is the unit's data/comment
    object), and taking the newest row blindly made the schedule/adoption tools report a
    missing section on a unit that has a perfectly good compiled object one row older.
    """
    module, _, name = unit.partition(":")
    try:
        import match as M  # noqa: PLC0415
        retail = str(M.unit_paths(module, name)["retail"])
    except Exception:  # noqa: BLE001
        retail = None
    for row in con.execute("SELECT path FROM object_cache WHERE unit=? AND path IS NOT NULL "
                           "ORDER BY ts DESC LIMIT 40", (unit,)):
        if (ROOT / row["path"]).is_file() and _has_text(row["path"]):
            return row["path"], retail, "object_cache(latest-with-.text)"
    try:
        import match as M  # noqa: PLC0415
        cand = M.unit_paths(module, name)["obj"]
        if cand.is_file() and _has_text(str(cand)):
            return str(cand), retail, "scratch/match"
    except Exception:  # noqa: BLE001
        pass
    return None, retail, "none"


def _bytes_at(elf: _Elf, sym: dict) -> bytes:
    if not sym.get("size") or not sym.get("section"):
        return b""
    _, sec = elf.section(sym["section"])
    if sec is None:
        return b""
    start = sec["offset"] + sym["value"]
    return elf.raw[start:start + sym["size"]]


def _is_private(name: str) -> bool:
    return bool(name) and (name[0] in _POOL or name.startswith("lbl_") is False and
                           name.startswith("@"))


def _pair_by_site(cand: _Elf, retail: _Elf) -> tuple[dict, list[str], bool]:
    """Pair private->retail names at identical .text relocation sites."""
    ci, ctext = cand.section(".text")
    ri, rtext = retail.section(".text")
    text_equal = bool(ctext and rtext and cand.data(ctext) == retail.data(rtext))
    if not text_equal:
        return {}, ["candidate .text differs from retail; site pairing is unavailable"], False
    cmap: dict[int, list[str]] = {}
    for rel in cand.relocs():
        cmap.setdefault(rel["offset"], []).append(rel["symbol"])
    rmap: dict[int, list[str]] = {}
    for rel in retail.relocs():
        rmap.setdefault(rel["offset"], []).append(rel["symbol"])
    pairs: dict[str, set] = {}
    for off, names in cmap.items():
        others = rmap.get(off) or []
        for name in names:
            if not name.startswith("@") and "jumptable" not in name:
                continue
            for other in others:
                if other and other != name:
                    pairs.setdefault(name, set()).add(other)
    out, bad = {}, []
    for name, targets in pairs.items():
        if len(targets) == 1:
            out[name] = next(iter(targets))
        else:
            bad.append(f"{name} pairs with {sorted(targets)[:4]}")
    return out, bad, True


def _pair_by_bytes(cand: _Elf, retail: _Elf,
                   candidate_names: set[str]) -> tuple[dict, list[str]]:
    """Pair private symbols with retail symbols that carry identical bytes and size."""
    retail_by_bytes: dict[tuple, list[str]] = {}
    for sym in retail.symbols():
        if sym["section"] not in _DATA_SECTIONS or not sym["size"]:
            continue
        if not (sym["name"].startswith("lbl_") or "jumptable" in sym["name"]):
            continue
        blob = _bytes_at(retail, sym)
        if blob:
            retail_by_bytes.setdefault((sym["size"], blob), []).append(sym["name"])
    out, bad = {}, []
    for sym in cand.symbols():
        if sym["name"] not in candidate_names or sym["section"] not in _DATA_SECTIONS:
            continue
        if not sym["size"]:
            continue
        blob = _bytes_at(cand, sym)
        hits = retail_by_bytes.get((sym["size"], blob)) or []
        if len(hits) == 1:
            out[sym["name"]] = hits[0]
        elif len(hits) > 1:
            bad.append(f"{sym['name']} has {len(hits)} byte-identical retail symbols")
    return out, bad


def _context(con, unit: str) -> dict:
    out = {}
    for table, order in (("jt_lane", "ts DESC"), ("jt_class", "ts DESC"),
                         ("w_flow_jt", "ts DESC"), ("w_near43_case_map", "ts DESC")):
        try:
            rows = [dict(r) for r in con.execute(
                f"SELECT * FROM {table} WHERE unit=? ORDER BY {order} LIMIT 8", (unit,))]
            if rows:
                out[table] = rows
        except Exception:  # noqa: BLE001
            pass
    try:
        out["findings"] = [dict(r) for r in con.execute(
            "SELECT klass, claim, evidence, confidence, ts FROM finding_unit "
            "WHERE (module||':'||unit)=? AND (klass IN ('semantic','cascade','general') "
            "OR claim LIKE '%jumptable%' OR claim LIKE '%pool%') ORDER BY ts DESC LIMIT 8",
            (unit,))]
    except Exception:  # noqa: BLE001
        pass
    return out


def _gate(con, unit: str, context: dict) -> dict:
    rows = (context.get("jt_lane") or []) + (context.get("w_flow_jt") or [])
    text_ok = any(int(r.get("text_ok") or 0) for r in rows) if rows else None
    data_ok = any(int(r.get("data_ok") or 0) for r in rows) if rows else None
    reloc_ok = any(int(r.get("reloc_ok") or 0) for r in rows) if rows else None
    return {"text_ok_recorded": text_ok, "data_ok_recorded": data_ok,
            "reloc_ok_recorded": reloc_ok}


def _plan(unit: str, kind: str) -> dict:
    started = time.time()
    resolved = paths.resolve_unit(unit)
    full = f"{resolved['module']}:{resolved['unit']}"
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        cand_path, retail_path, how = _object_path(full, con)
        context = _context(con, full)
        gate = _gate(con, full, context)
    finally:
        con.close()
    diag = {"object_source": how, "errors": {},
            "elapsed_ms": round((time.time() - started) * 1000.0, 1)}
    if not cand_path or not (ROOT / cand_path).is_file():
        return {"tool": kind, "unit": full, "summary": {"adoptable": False},
                "candidates": [], "diagnostics": diag,
                "next": ("no candidate object is cached for this unit; measure a body "
                         "first (the plan needs an object, not a fresh compile)")}
    try:
        cand = _Elf((ROOT / cand_path).read_bytes())
        retail = _Elf((ROOT / retail_path).read_bytes()) if retail_path else None
    except Exception as exc:  # noqa: BLE001
        return {"tool": kind, "unit": full, "summary": {"adoptable": False},
                "diagnostics": {**diag, "errors": {"elf": f"{type(exc).__name__}: {exc}"}},
                "next": "the cached object is not a readable ELF; re-run the measurement"}
    if retail is None:
        return {"tool": kind, "unit": full, "summary": {"adoptable": False},
                "diagnostics": {**diag, "errors": {"retail": "no retail object"}},
                "next": "the split retail object for this unit is missing"}
    by_site, site_bad, text_equal = _pair_by_site(cand, retail)
    candidate_names = set(by_site)
    if kind == "jumptable_adopt":
        candidate_names |= {s["name"] for s in cand.symbols()
                            if "jumptable" in s["name"]
                            or (s["name"].startswith("@") and s["size"] >= 8)}
    else:
        candidate_names |= {s["name"] for s in cand.symbols()
                            if s["name"].startswith("@")}
    by_bytes, byte_bad = _pair_by_bytes(cand, retail, candidate_names)
    # Site pairing is exact; byte pairing fills the entries whose sites are not reached.
    mapping = {**by_bytes, **by_site}
    pairs = []
    csym = {s["name"]: s for s in cand.symbols()}
    rsym = {s["name"]: s for s in retail.symbols()}
    for old, new in sorted(mapping.items()):
        old_sym = csym.get(old) or {}
        new_sym = rsym.get(new) or {}
        if kind == "pool_adopt" and not old.startswith("@"):
            continue
        pairs.append({
            "old": old, "new": new,
            "section": old_sym.get("section") or new_sym.get("section"),
            "size": old_sym.get("size") or new_sym.get("size"),
            "confidence": "high" if old in by_site else "medium",
            "evidence": ("same .text relocation site" if old in by_site
                         else "identical pool bytes and size"),
        })
    adoptable = bool(pairs) and not (site_bad or byte_bad) and (
        text_equal or kind == "pool_adopt")
    return {
        "tool": kind, "unit": full,
        "summary": {"candidate_object": cand_path, "object_source": how,
                    "retail_object": retail_path, "text_equal": text_equal,
                    "candidate_private": len(candidate_names), "pairs": len(pairs),
                    "high_confidence": sum(1 for p in pairs if p["confidence"] == "high"),
                    "adoptable": adoptable, "gate": gate,
                    "ambiguous": len(site_bad) + len(byte_bad)},
        "pairs": pairs[:60],
        "renames": {p["old"]: p["new"] for p in pairs[:60]},
        "conflicts": (site_bad + byte_bad)[:10],
        "context": context,
        "diagnostics": diag,
        "next": (("text already equals retail; adopt the rename map before the structural "
                  "post steps" if text_equal else
                  "text differs, so a jump-table adoption is gated; fix the text first "
                  "(post_plan) or use the pool path, which is name-only")
                 if adoptable else
                 "no unique pairing; do not rename. Inspect conflicts and measure a body "
                 "with the same section layout first"),
    }


def jumptable_adopt(unit: str) -> dict:
    """Plan adoption of a compiler-synthesised switch table by the retail table's name."""
    return _plan(unit, "jumptable_adopt")


def pool_adopt(unit: str) -> dict:
    """Plan adoption of compiler-private literal-pool symbols (`@N`) by their retail names."""
    return _plan(unit, "pool_adopt")
