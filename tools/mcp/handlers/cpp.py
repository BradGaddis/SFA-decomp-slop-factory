#!/usr/bin/env python3
"""C++ matching tools: the mangling oracle, class/vtable/layout scan, extab diffing and
linkage advice.

Matching a C++ unit is not a C body with a different suffix. The compiler decides the symbol
names (mangled or extern "C"), the vtable layout (slot order = declaration order), the
member offsets (declaration order), the constructor/member-init order, and an exception
table whose entries point at handlers and typeinfo. These tools answer those questions from
retail evidence; they never install anything.
"""
from __future__ import annotations

import hashlib
import re
from pathlib import Path

import match as M
import paths

_SYM = re.compile(r"\b((?:lbl|fn|jtbl|@etb|@eti)_[0-9A-Za-z_]+|__[A-Za-z]\w+)\b")
_MANGLED = re.compile(r"__[A-Za-z0-9]")
_VIRT = re.compile(r"lwz\s+r12,\s*(0x[0-9a-fA-F]+|\d+)\(r(\d+)\)")
_THIS = re.compile(r"\b(?:lwz|lhz|lbz|stw|sth|stb|lfs|lfd|stfs|stfd)\s+f?r\d+,\s*"
                   r"(0x[0-9a-fA-F]+|\d+)\(r3\)")


def _asm_text(module: str, name: str) -> str:
    p = M.unit_paths(module, name)["asm"]
    return p.read_text(errors="ignore") if p.is_file() else ""


def _sections(obj: Path) -> dict[str, bytes]:
    return M.section_bytes(obj)


def _reloc_symbols(obj: Path) -> list[str]:
    out = []
    try:
        for _sec, rows in M.relocations(obj).items():
            for row in rows:
                # rows look like "0000006C R_PPC_REL24 fn_8_2B64+0"
                parts = str(row).split()
                for tok in parts:
                    m = re.match(r"^[\w@]+(?=[+-]?0x|$)", tok)
                    if tok.startswith(("fn_", "lbl_", "jtbl_", "@etb", "@eti", "__")):
                        out.append(tok.split("+")[0])
    except Exception:  # noqa: BLE001 - relocations are optional evidence
        pass
    return sorted(set(out))


def _demangle(symbols: list[str]) -> dict[str, dict]:
    try:
        from handlers.dtk import dtk_demangle  # noqa: PLC0415
        res = dtk_demangle(symbols)["results"]
        return {r.get("symbol"): r for r in res}
    except Exception as exc:  # noqa: BLE001
        return {s: {"ok": False, "error": str(exc)[:200]} for s in symbols}


def _is_mangled(sym: str) -> bool:
    if _MANGLED.search(sym):
        return True
    # Metrowerks member/ctor/dtor forms: __ct__/__dt__/__vt__/__nw__/__dl__/__eq__
    return bool(re.search(r"__(ct|dt|vt|nw|dl|eq|ne|as|pl|mi|ml|dv|md|or|an|eo)__", sym))


def cpp_unit_scan(unit: str) -> dict:
    """The C++ profile of a retail unit: extab, mangled references, vtables, this-fields,
    ctor/dtor/PMF markers, virtual-call slots and the class names involved."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    retail = M.unit_paths(module, name)["retail"]
    text = _asm_text(module, name)
    secs = _sections(retail) if retail.is_file() else {}
    refs = sorted(set(_SYM.findall(text)) | set(_reloc_symbols(retail)))
    mangled = [s for s in refs if _is_mangled(s)]
    dem = _demangle(mangled) if mangled else {}

    virt = [{"slot": m.group(1), "self_reg": f"r{m.group(2)}"}
            for m in _VIRT.finditer(text)
            if "mtctr r12" in text[m.end():m.end() + 120]
            and "bctrl" in text[m.end():m.end() + 200]]
    slots = sorted({int(v["slot"], 16) if v["slot"].startswith("0x") else int(v["slot"])
                    for v in virt}) if virt else []
    this_offs = sorted({int(m.group(1), 16) if m.group(1).startswith("0x") else int(m.group(1))
                        for m in _THIS.finditer(text)})
    classes = sorted({d.get("demangled", "").split("::")[0]
                      for d in dem.values()
                      if d.get("ok") and "::" in (d.get("demangled") or "")})
    markers = [k for k in ("__ptmf_scall", "__ct__", "__dt__", "__vt__", "__nw__", "__dl__",
                           "bctrl", "mtctr")
               if k in text or any(k in s for s in refs)]
    return {
        "unit": f"{module}:{name}", "module": module,
        "extab": {"present": "extab" in secs, "bytes": len(secs.get("extab", b"")),
                  "extabindex_bytes": len(secs.get("extabindex", b""))},
        "symbols": {"total": len(refs), "mangled": len(mangled), "plain": len(refs) - len(mangled)},
        "mangled_refs": [{"symbol": s,
                          "demangled": (dem.get(s) or {}).get("demangled"),
                          "ok": (dem.get(s) or {}).get("ok")} for s in mangled],
        "virtual_calls": virt[:12], "vtable_slots": [f"0x{s:02X}" for s in slots],
        "this_field_offsets": [f"0x{o:02X}" for o in this_offs],
        "classes": classes, "markers": markers,
        "note": ("slots are virtual-call displacements (slot byte offset); this-fields are "
                 "accesses off r3. A unit with slots > 0 almost certainly owns or calls a "
                 "vtable: use cpp_skeleton and vtable_peek. Retail symbol names in this "
                 "project are dtk-sanitised (fn_/lbl_), so mangled refs are rare by "
                 "construction: 'plain' references are the norm and extern \"C\" is the "
                 "usual linkage answer (linkage_advice decides per symbol)."),
    }


def cpp_mangling(unit: str | None = None, decl: str | None = None,
                 symbol: str | None = None) -> dict:
    """The mangling oracle: what symbol does a declaration emit, and what does retail expect?

    With `decl`, compiles a probe translation unit containing the declaration and reports the
    symbol(s) mwcc emits (demangled). With `symbol`/`unit`, demangles retail's references.
    This is the decision-maker between `extern "C"` and a real class member/ctor/dtor: a
    declaration that emits retail's symbol means real C++; one that cannot means extern "C"
    plus a post rename.
    """
    out: dict = {"emitted": [], "expected": []}
    if symbol:
        dem = _demangle([symbol])
        out["expected"] = [{"symbol": symbol, **(dem.get(symbol) or {})}]
    if unit:
        resolved = paths.resolve_unit(unit)
        module, name = resolved["module"], resolved["unit"]
        text = _asm_text(module, name)
        refs = sorted({s for s in _SYM.findall(text) if _is_mangled(s)})
        if refs:
            dem = _demangle(refs)
            out["expected"] = [{"symbol": s, **(dem.get(s) or {})} for s in refs]
    if decl:
        probe_dir = M.WORK / "cpp-probe"
        probe_dir.mkdir(parents=True, exist_ok=True)
        tag = hashlib.sha1(decl.encode()).hexdigest()[:10]
        src = probe_dir / f"probe_{tag}.cp"
        src.write_text('#include "types.h"\n\n' + decl + "\n")
        obj = probe_dir / f"probe_{tag}.o"
        ok, log = M.build(src, obj, "GC/1.3", ["-O4,p", "-Cpp_exceptions", "on"])
        if not ok:
            out["decl_error"] = log[-800:]
        else:
            nm = M.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", "--format=posix",
                        str(obj)]).stdout
            names = [ln.split()[0] for ln in nm.splitlines() if ln.split()]
            dem = _demangle(names) if names else {}
            out["emitted"] = [{"symbol": n, "demangled": (dem.get(n) or {}).get("demangled"),
                               "mangled": _is_mangled(n)} for n in names]
    if symbol and out.get("emitted"):
        target = symbol
        out["decl_emits_expected"] = any(e["symbol"] == target for e in out["emitted"])
    return out


def extab_diff(unit: str, source: str, compiler: str | None = None,
               flags: list[str] | None = None, post: str = "", limit: int = 12) -> dict:
    """Word-level extab/extabindex diff: what the candidate's exception table is missing or
    names differently, instead of the section check's bare 'contents differ'."""
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = prepare_candidate(unit, source, compiler, flags, post)
    if not out.get("built"):
        return {"built": False, "error": (out.get("error") or "")[-800:]}
    a, b = _sections(Path(out["obj"])), _sections(Path(out["retail"]))
    res = {"unit": out["unit"], "built": True}
    for sec, width in (("extab", 8), ("extabindex", 12)):
        ca, cb = a.get(sec, b""), b.get(sec, b"")
        rows = []
        n = max(len(ca), len(cb)) // width
        for i in range(n):
            wa = ca[i * width:(i + 1) * width]
            wb = cb[i * width:(i + 1) * width]
            if wa == wb:
                continue
            rows.append({"entry": i,
                         "retail": wb.hex() if wb else "",
                         "candidate": wa.hex() if wa else "",
                         "verdict": ("missing in candidate" if not wa else
                                     "extra in candidate" if not wb else "differs")})
        res[sec] = {"retail_bytes": len(cb), "candidate_bytes": len(ca),
                    "entries": n, "differences": len(rows), "first": rows[:limit]}
    return res


def cpp_skeleton(unit: str) -> dict:
    """A C++ reconstruction scaffold: class with vtable slots in retail slot order, member
    offsets off `this`, the plain/mangled linkage split, and the body's call/arg map."""
    from handlers.prototyping import body_skeleton  # noqa: PLC0415
    base = body_skeleton(unit)
    scan = cpp_unit_scan(unit)
    slots = [int(s, 16) // 4 for s in scan["vtable_slots"]]
    members = [int(o, 16) for o in scan["this_field_offsets"] if o not in ("0x0",)]
    cls = (scan["classes"] or ["CUnknown"])[0]
    lines = [f"class {cls} {{", "public:"]
    for i in range(min(len(slots) or 0, 64)):
        lines.append(f"    virtual void v{i * 4:02X}();   // slot 0x{i * 4:02X}")
    if not slots:
        lines.append("    // no virtual-call slots measured: class may be layout-only")
    prev = 0
    for off in members[:24]:
        if off - prev >= 4:
            lines.append(f"    u8 pad_{prev:02X}[0x{off - prev:X}];")
        lines.append(f"    u32 field_{off:02X};")
        prev = off + 4
    lines += ["};", "",
              "// linkage: " + ", ".join(
                  f"{m['symbol']} -> real C++ ({m.get('demangled') or '?'})"
                  for m in scan["mangled_refs"][:5] if m["ok"]) or "// all references plain",
              "// arg homes: " + ", ".join(base.get("prologue_moves") or [])]
    return {"unit": scan["unit"], "class_name": cls, "vtable_slots": scan["vtable_slots"],
            "member_offsets": scan["this_field_offsets"], "scaffold": "\n".join(lines),
            "frame_size": base.get("frame_size"), "calls": base.get("calls"),
            "symbol_externs": base.get("symbol_externs"),
            "note": "slot numbers are virtual-call displacements; declaration order must "
                    "match them. Member offsets come from r3-relative accesses."}


def vtable_peek(symbol: str) -> dict:
    """Read a vtable/data object: each 4-byte slot's relocation target (function), decoded."""
    syms = {}
    for f in [paths.ROOT / "config" / "GF7E01" / "symbols.txt"] + sorted(
            (paths.ROOT / "config" / "GF7E01").glob("*/symbols.txt")):
        if not f.is_file():
            continue
        for line in f.read_text(errors="ignore").splitlines():
            m = re.match(r"(\S+) = (\.?\w+):0x([0-9A-Fa-f]+);\s*//[^;]*size:0x([0-9A-Fa-f]+)", line)
            if m:
                syms[m.group(1)] = (m.group(2), int(m.group(3), 16), int(m.group(4), 16))
    if symbol not in syms:
        return {"error": f"symbol {symbol} not in symbols.txt"}
    sec, addr, size = syms[symbol]
    from handlers.prototyping import _owner_index  # noqa: PLC0415
    owner = _owner_index().get(symbol)
    if not owner:
        return {"symbol": symbol, "section": sec, "address": f"0x{addr:08X}",
                "error": "no retail object defines this symbol"}
    module, unit = owner[0], owner[1]
    obj = M.unit_paths(module, unit)["retail"]
    secs = _sections(obj)
    sec_name = sec if sec in secs else "." + sec.lstrip(".")
    data = secs.get(sec_name, b"")
    # relocation targets per offset in this object's relocatable data
    rel = {}
    try:
        out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(obj)]).stdout
        for line in out.splitlines():
            parts = line.split()
            if len(parts) >= 5 and re.fullmatch(r"[0-9a-fA-F]{8}", parts[0]):
                off, typ, target = int(parts[0], 16), parts[2], parts[4]
                if typ.startswith("R_PPC_") and target not in ("*ABS*",):
                    rel[off] = target
    except Exception:  # noqa: BLE001
        pass
    # main's symbols carry absolute addresses and object sections have Addr 0; the object's
    # own symbol table holds the SECTION-RELATIVE value, which is what indexes .data.
    local_base = None
    try:
        nm = M.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", "--format=posix",
                    str(obj)]).stdout
        for line in nm.splitlines():
            parts = line.split()
            if len(parts) >= 3 and parts[0] == symbol:
                local_base = int(parts[2], 16)
                break
    except Exception:  # noqa: BLE001
        pass
    if local_base is None:
        sec_vaddr = 0
        try:
            hdr = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout
            for line in hdr.splitlines():
                m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+\S+\s+([0-9a-fA-F]+)\s+"
                             r"([0-9a-fA-F]+)\s+([0-9a-fA-F]+)", line)
                if m and m.group(1) == sec_name:
                    sec_vaddr = int(m.group(2), 16)
                    break
        except Exception:  # noqa: BLE001
            pass
        local_base = addr - sec_vaddr if sec_vaddr and addr >= sec_vaddr else addr
    slots = []
    for i in range(0, size // 4):
        o = local_base + i * 4
        target = rel.get(o, "")
        raw = data[o:o + 4].hex() if o + 4 <= len(data) else ""
        slots.append({"slot": f"0x{i * 4:02X}", "target": target, "raw": raw})
    dem = _demangle([s["target"] for s in slots if _is_mangled(s["target"])]) if slots else {}
    for s in slots:
        if s["target"] in dem:
            s["demangled"] = dem[s["target"]].get("demangled")
    return {"symbol": symbol, "owner": f"{module}:{unit}", "section": sec_name,
            "address": f"0x{addr:08X}", "size": f"0x{size:X}", "slots": slots}


def linkage_advice(unit: str) -> dict:
    """Which references must be `extern "C"` and which need real C++ declarations."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    refs = sorted(set(_SYM.findall(_asm_text(module, name))))
    mangled = [s for s in refs if _is_mangled(s)]
    dem = _demangle(mangled) if mangled else {}
    advice = []
    for s in refs:
        if s in mangled:
            d = (dem.get(s) or {}).get("demangled")
            advice.append({"symbol": s, "linkage": "c++",
                           "declaration": d or "demangle failed",
                           "why": "retail's relocation names a C++ symbol; a plain extern would "
                                  "emit a different name. Declare the member/ctor/dtor as the "
                                  "demangled form (cpp_mangling can prove the declaration)."})
        else:
            advice.append({"symbol": s, "linkage": "extern_c",
                           "why": "retail's symbol is plain; extern \"C\" keeps the emitted name "
                                  "identical (fix_cpp_linkage adds it)."})
    return {"unit": f"{module}:{name}", "counts": {"plain": len(refs) - len(mangled),
                                                   "mangled": len(mangled)},
            "advice": advice[:60]}
