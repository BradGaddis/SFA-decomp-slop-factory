#!/usr/bin/env python3
"""w_sdkfin: generate an installable single-function source from an SDK translation unit.

The retail SDK unit is one function sliced out of a whole-TU compile, so the only source
shape that reproduces its bytes is the one the whole TU saw.  Three facts from that build
drive the generator:

  * which `static` helpers were *inlined* into the body (no relocation to them) - their
    definitions must travel with it; a helper retail *calls* stays an `extern` prototype;
  * which file-scope data the body reads through a *section base* symbol (`...bss.0`,
    `...data.0`).  mwcc folds a static object's section offset into the field offsets and
    keeps the section base in one register, which no `extern Obj` can reproduce.  The fix
    is a shim struct: pad to the object's measured section offset, then the object's own
    type - so `B->Obj.field` compiles to base+offset exactly as retail did;
  * the file's own macro and typedef blocks, which the body may need to compile.

    python3 tools/wfin_gen.py --census /var/tmp/w_sdkfin/remainder.json \
        --analyze /var/tmp/w_sdkfin/analyze.json --out /var/tmp/w_sdkfin/src --jobs 3
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_sdkcarve as W  # noqa: E402
from w2b_typedef_fix import macro_snippets, typedef_snippets  # noqa: E402

RECIPES = [["-O4,p"], ["-O4,p", "-opt", "nopeephole"],
           ["-O4,p", "-schedule", "off"],
           ["-O4,p", "-opt", "nopeephole", "-schedule", "off"]]


def seclist(obj: Path) -> dict[int, str]:
    out = {}
    for line in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            out[int(m.group(1))] = m.group(2)
    return out


def symtab(obj: Path) -> tuple[dict[str, dict], dict[int, str]]:
    """name -> {sec(idx), secname, value, size, type} for OBJECT/NOTYPE symbols.

    Values and sizes come from `nm -S` (hex): readelf prints symbol sizes in *decimal*
    on this binutils, so parsing that column as hex silently doubled every size and made
    two .bss objects look like they overlapped.
    """
    secs = seclist(obj)
    secidx: dict[str, int] = {}
    txt = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout
    for line in txt.splitlines():
        p = line.split()
        if len(p) < 8 or not p[0].endswith(":"):
            continue
        try:
            secidx[p[7]] = int(p[6])
        except ValueError:
            pass
    out: dict[str, dict] = {}
    nm = M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only", str(obj)]).stdout
    for line in nm.splitlines():
        p = line.split()
        # `nm -S` prints a size column only when the size is nonzero, so a zero-sized
        # section marker (`...bss.0`) arrives as three fields, not four.
        if len(p) == 3:
            p = [p[0], "0", p[1], p[2]]
        if len(p) != 4 or p[2] in "U-":
            continue
        name = p[3]
        if name not in secidx:
            continue
        idx = secidx[name]
        out[name] = {"sec": idx, "secname": secs.get(idx, "?"),
                     "value": int(p[0], 16), "size": int(p[1], 16), "type": p[2]}
    return out, secs


def data_types(sdk: Path) -> dict[str, tuple[str, str]]:
    out: dict[str, tuple[str, str]] = {}
    text = sdk.read_text(errors="replace")
    for m in re.finditer(r"(?m)^(?:static\s+|extern\s+)?((?:const\s+|volatile\s+)*"
                         r"[A-Za-z_]\w*\s*\**)\s+([A-Za-z_]\w*)\s*"
                         r"((?:\[[^\]]*\])*)\s*(?:=|;)", text):
        typ = " ".join(m.group(1).split())
        name, arr = m.group(2), m.group(3)
        if typ.startswith("typedef"):
            continue
        out[name] = (typ, arr)
    return out


_HDR_CACHE: dict[str, tuple[str, str]] = {}


def header_types() -> dict[str, tuple[str, str]]:
    """name -> (type, array) for `extern` object declarations found in headers.

    The SDK files declare some of the objects they use in their private headers
    (`DummyCommandBlock` in `__dvd.h`), so the .c file alone does not say how to spell a
    shim member for them.
    """
    if _HDR_CACHE:
        return _HDR_CACHE
    roots = [ROOT / "src" / "sdk", ROOT / "include"]
    pat = re.compile(r"(?m)^\s*(?:extern\s+)?((?:const\s+|volatile\s+)*[A-Za-z_]\w*"
                     r"\s*\**)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*;")
    n = 0
    for root in roots:
        if not root.is_dir():
            continue
        for f in root.rglob("*.h"):
            if n > 4000:
                break
            n += 1
            try:
                txt = f.read_text(errors="replace")
            except OSError:
                continue
            for m in pat.finditer(txt):
                typ, name, arr = m.group(1).strip(), m.group(2), m.group(3)
                if typ.startswith("typedef") or typ in ("return", "extern"):
                    continue
                _HDR_CACHE.setdefault(name, (typ, arr))
    return _HDR_CACHE


def static_defs(sdk: Path) -> set[str]:
    out = set()
    for line in sdk.read_text(errors="replace").splitlines():
        m = re.match(r"^static\s+[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;]*\)\s*\{?",
                     line)
        if m and ("{" in line or line.rstrip().endswith("{")):
            out.add(m.group(1))
    return out


def retail_text_symbol(unit: str) -> str:
    stem = unit.split(":")[-1]
    retail = M.unit_paths("main", stem)["retail"]
    for line in M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only",
                       str(retail)]).stdout.splitlines():
        p = line.split()
        if len(p) >= 3 and p[-2] in ("T", "t", "W", "w"):
            return p[-1]
    return ""


def build_text(unit: str, tu: dict, sdk: Path, syms: dict, mode: str) -> tuple[str, str]:
    func = tu["func"]
    stem = unit.split(":")[-1]
    want = retail_text_symbol(unit) or stem
    body = W.extract(sdk, func)
    if body is None:
        return "", "body not found"
    if func != want:
        # the split's symbol for this unit is not always the unit name: dtk keeps the SDK
        # name with the address appended (`cbForStateMotorStopped_8013D9A4`), and the link
        # needs that spelling.
        body = re.sub(rf"\b{re.escape(func)}\b", want, body)
    macros = macro_snippets(sdk)
    inc = "".join(l + "\n" for l in W.includes(sdk))
    statics = static_defs(sdk)
    refs = {r["sym"].split("+")[0] for r in tu.get("refs", [])}

    # -- helpers the whole TU inlined: their bodies travel with the function -----
    helpers: list[str] = []
    helper_names: set[str] = set()
    pending = [n for n in statics if n not in refs and n != func and n != stem
               and re.search(rf"\b{re.escape(n)}\b", body)]
    while pending:
        n = pending.pop()
        if n in helper_names or n in refs or n == func or n == stem:
            continue
        txt = W.extract(sdk, n)
        if txt is None:
            continue
        helper_names.add(n)
        helpers.append(txt)
        for m in statics:
            if m not in helper_names and m not in refs and m != func and m != stem and \
                    re.search(rf"\b{re.escape(m)}\b", txt):
                pending.append(m)
    alltxt = body + "\n" + "\n".join(helpers)
    used_macros: list[str] = []
    seen_macro: dict[str, int] = {}
    for name, snippet in macros:
        if not re.search(rf"\b{re.escape(name[0])}\b", alltxt):
            continue
        if name[0] in seen_macro:
            used_macros[seen_macro[name[0]]] = "#undef " + name[0] + "\n" + snippet
        else:
            seen_macro[name[0]] = len(used_macros)
            used_macros.append(snippet)
    mactxt = "\n".join(used_macros)
    alltxt = alltxt + "\n" + mactxt

    # -- file-scope data / sibling prototypes -----------------------------------
    externs: dict[str, str] = {}
    for _ in range(6):
        W.autodeclare(alltxt, sdk, externs, None)
    dtypes = data_types(sdk)
    for name, (typ, arr) in dtypes.items():
        if name in externs or name in helper_names:
            continue
        if not re.search(rf"\b{re.escape(name)}\b", alltxt):
            continue
        if typ.startswith("typedef"):
            continue
        externs[name] = f"extern {typ} {name}{arr};"
    for line in sdk.read_text(errors="replace").splitlines():
        if not line.startswith("__declspec") or "extern" not in line or ";" not in line:
            continue
        KW = {"__declspec", "section", "extern", "void", "int", "char", "unsigned",
              "const", "volatile", "static", "struct", "union", "enum", "long", "short"}
        ids = [n for n in re.findall(r"\b([A-Za-z_]\w*)\b", line)
               if n not in KW and re.search(rf"\b{re.escape(n)}\b", alltxt)]
        if not ids or ids[-1] in externs:
            continue
        externs[ids[-1]] = line
    for n in helper_names:
        externs.pop(n, None)
    for names, snippet in W.aggregate_blocks(sdk):
        if snippet.lstrip().startswith("typedef"):
            continue
        key = "block:" + names[0]
        if key in externs:
            continue
        if any(n in body for n in names):
            externs[key] = snippet

    dt = data_types(sdk)
    for n, v in header_types().items():
        dt.setdefault(n, v)
    # -- section-base shims -----------------------------------------------------
    shim_head: list[str] = []
    if mode in ("shim", "shimptr"):
        synth = [r for r in tu.get("refs", []) if r["sym"].startswith("...")]
        by_sec: dict[int, list[tuple[int, str]]] = {}
        for rs in synth:
            nm = rs["sym"].split("+")[0]
            sy = syms.get(nm)
            if sy is not None:
                by_sec.setdefault(sy["sec"], [])
        for name, (typ, arr) in sorted(dt.items()):
            if name in helper_names or name in statics:
                continue
            if not re.search(rf"(?<![.\w]){re.escape(name)}\b", alltxt):
                continue
            sy = syms.get(name)
            if not sy or sy["value"] == 0 or sy["sec"] not in by_sec:
                continue
            by_sec[sy["sec"]].append((sy["value"], name))
        gi = 0
        for _sec, items in sorted(by_sec.items()):
            if not items:
                continue
            items.sort()
            members, cur, ok = [], 0, True
            for off, name in items:
                if off < cur:
                    ok = False
                    break
                if off > cur:
                    members.append(f"    u8 _pad_{name}[{off - cur}];")
                typ, arr = dt[name]
                size = syms[name]["size"]
                if arr and arr != "[]":
                    members.append(f"    {typ} {name}{arr};")
                elif arr:
                    base = {"u8": 1, "s8": 1, "char": 1, "u16": 2, "s16": 2,
                            "u32": 4, "s32": 4, "u64": 8, "s64": 8}.get(
                                typ.replace("volatile ", "").replace("const ", "").strip(), 4)
                    members.append(f"    {typ} {name}[{max(1, size // base)}];")
                else:
                    members.append(f"    {typ} {name};")
                cur = off + syms[name]["size"]
            if not ok:
                continue
            ty = f"__wf_shim_{gi}"
            shim_head.append("struct %s {\n%s\n};" % (ty, "\n".join(members)))
            shim_head.append(f"extern struct {ty} __wf_base_{gi};")
            for off, name in items:
                externs.pop(name, None)
                pat = rf"(?<![.\w]){re.escape(name)}\b"
                body = re.sub(pat, f"__wf_p{gi}->{name}", body)
                helpers = [re.sub(pat, f"__wf_base_{gi}.{name}", h) for h in helpers]
            gi += 1
        if shim_head:
            decls = "\n".join(f"    struct __wf_shim_{i}* __wf_p{i} = &__wf_base_{i};"
                              for i in range(gi))
            m = re.search(r"(?m)^[^\n]*\b" + re.escape(want) + r"\s*\([^;]*\)\s*\{",
                          body)
            if m:
                k = body.index("{", m.start())
                body = body[:k + 1] + "\n" + decls + body[k + 1:]
            else:
                shim_head = []

    if shim_head and helpers:
        # A helper body that touches a section shim is not in the caller's scope, so it
        # cannot use the caller's base pointer by name. Give each helper the base
        # pointers it needs as leading parameters and rewrite the access through them:
        # the helper is `static inline`, so in the caller the parameter *is* the pointer
        # and the address stays hoisted exactly as retail has it. Groups a helper needs
        # transitively (through another helper) are propagated first, and a helper that
        # touches no shim keeps its own signature - giving it a parameter costs a live
        # register and changes the frame (measured on vi.c:VIFlush, 0x28 vs retail 0x20).
        ngrp = len(shim_head) // 2
        names_h = [m.group(1) for m in re.finditer(
            r"(?m)^static\s+(?:inline\s+)?[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\(",
            "\n".join(helpers))]
        need: list[set[int]] = [set() for _ in helpers]
        for i, h in enumerate(helpers):
            for g in range(ngrp):
                if f"__wf_base_{g}." in h:
                    need[i].add(g)
        for _ in range(6):
            grew = False
            for i, h in enumerate(helpers):
                for j, nm in enumerate(names_h):
                    if i != j and re.search(rf"\b{re.escape(nm)}\s*\(", h):
                        if not need[j] <= need[i]:
                            need[i] |= need[j]
                            grew = True
            if not grew:
                break
        for i, h in enumerate(helpers):
            if not need[i]:
                continue
            order = sorted(need[i])
            plist = ", ".join(f"struct __wf_shim_{g}* __wf_p{g}" for g in order)
            args = ", ".join(f"__wf_p{g}" for g in order)
            for g in range(ngrp):
                h = h.replace(f"__wf_base_{g}.", f"__wf_p{g}->")
            m = re.search(r"\(", h)
            if m:
                close = h.find(")", m.end())
                inner = h[m.end():close].strip()
                if inner in ("", "void"):
                    h = h[:m.end()] + plist + h[close:]
                else:
                    h = h[:m.end()] + plist + ", " + h[m.end():]
            helpers[i] = h
            pat = rf"\b{re.escape(names_h[i])}\s*\("
            body = re.sub(rf",\s*\)", ")", re.sub(pat, f"{names_h[i]}({args}, ", body))
            helpers = [re.sub(rf",\s*\)", ")", re.sub(pat, f"{names_h[i]}({args}, ", hh))
                       if j != i else hh for j, hh in enumerate(helpers)]

    if mode == "ptr":
        plines = []
        used: set[str] = set()
        for name, (typ, arr) in sorted(dt.items()):
            if name in helper_names or name in statics or name in used:
                continue
            if not re.search(rf"(?<![.\w]){re.escape(name)}\b", body):
                continue
            if name not in syms or name in shim_head:
                continue
            used.add(name)
            if arr:
                plines.append(f"    {typ}* __wf_{name} = {name};")
                body = re.sub(rf"(?<![.\w]){re.escape(name)}\b", f"__wf_{name}", body)
            else:
                plines.append(f"    {typ}* __wf_{name} = &{name};")
                body = re.sub(rf"(?<![.\w]){re.escape(name)}\b",
                              f"(*__wf_{name})", body)
        if plines:
            m = re.search(r"(?m)^[^\n]*\b" + re.escape(want) + r"\s*\([^;]*\)\s*\{",
                          body)
            if m:
                k = body.index("{", m.start())
                body = body[:k + 1] + "\n" + "\n".join(plines) + body[k + 1:]

    # -- macros -----------------------------------------------------------------
    head = [inc]
    if used_macros:
        head.append("\n".join(used_macros))

    # -- typedefs: dependency fixpoint, emitted in file order -------------------
    allsnips = typedef_snippets(sdk)
    chosen_idx: set[int] = set()
    blob = alltxt + "\n" + "\n".join(externs.values()) + "\n" + "\n".join(shim_head)
    for _ in range(8):
        grew = False
        for i, (names, snippet) in enumerate(allsnips):
            if i in chosen_idx:
                continue
            if any(re.search(rf"\b{re.escape(n)}\b", blob) for n in names):
                chosen_idx.add(i)
                blob += "\n" + snippet
                grew = True
        if not grew:
            break
    chosen = [snip for i, (_n, snip) in enumerate(allsnips) if i in chosen_idx]
    if chosen:
        head.append("\n".join(chosen))
    if shim_head:
        head.append("\n".join(shim_head))
    if externs:
        head.append("\n".join(externs[n] for n in sorted(externs)))
    if helpers:
        # `static inline` is not decoration: a helper the whole TU inlined must inline
        # here too, or the object carries a second function body and .text is longer than
        # the retail unit by exactly that body (measured on dvd.c:cbForStateMotorStopped,
        # 456 B against retail 236 B until the helper was forced inline).
        helpers = [re.sub(r"^static\s+(?!inline)", "static inline ", h) for h in helpers]
        protos = []
        for h in helpers:
            close = h.find(")")
            proto = h[:close + 1]
            if not proto.lstrip().startswith("static"):
                proto = "static inline " + proto
            protos.append(proto + ";")
        head.append("\n".join(protos))
        head.append("\n\n".join(helpers))
    return "\n\n".join(head) + "\n\n" + body + "\n", ""


SEC_DECL = {".sdata": 'section ".sdata"', ".sbss": 'section ".sdata"',
            ".data": 'section ".data"', ".sdata2": 'section ".sdata2"',
            ".rodata": 'section ".rodata"'}


def retail_data(retail: Path) -> list[dict]:
    """(name, section, offset, size) for every defined non-.text symbol of retail."""
    secs = seclist(retail)
    txt = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(retail)]).stdout
    idxname = {}
    body = M.section_bytes(retail)
    out = []
    for line in txt.splitlines():
        p = line.split()
        if len(p) < 8 or not p[0].endswith(":"):
            continue
        try:
            idx = int(p[6])
        except ValueError:
            continue
        name, sec = p[7], secs.get(idx, "")
        if sec in ("", ".text") or p[3] not in ("OBJECT", "NOTYPE", "SECTION"):
            continue
        out.append({"name": name, "sec": sec})
    # nm gives value/size in hex, readelf's size column is decimal here
    nm = M.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only", str(retail)]).stdout
    info = {}
    for line in nm.splitlines():
        q = line.split()
        if len(q) == 3:
            q = [q[0], "0", q[1], q[2]]
        if len(q) == 4:
            info[q[3]] = (int(q[0], 16), int(q[1], 16))
    res = []
    for d in out:
        v = info.get(d["name"])
        if not v:
            continue
        off, size = v
        if size == 0:
            continue
        data = body.get(d["sec"], b"")
        res.append({**d, "off": off, "size": size,
                    "bytes": data[off:off + size] if data else b""})
    return sorted(res, key=lambda d: (d["sec"], d["off"]))


def own_data(text: str, retail: Path) -> tuple[str, bool]:
    """Append the retail unit's own non-.text objects so its sections exist.

    mwcc lays a NOBITS section out in *reverse* declaration order (measured: declaring
    lbl_802DE930, lbl_802DE900, lbl_802DE8F0 yields offsets 0, 0x10, 0x40), and
    `match.score` compares a .bss by its symbol layout, so a NOBITS section is emitted
    last-to-first.  A hole is filled with a `pad_` object, which the scorer already knows
    to ignore.
    """
    syms = retail_data(retail)
    if not syms:
        return text, False
    by_sec: dict[str, list[dict]] = {}
    for d in syms:
        by_sec.setdefault(d["sec"], []).append(d)
    lines = []
    for sec, items in sorted(by_sec.items()):
        items.sort(key=lambda d: d["off"])
        out: list[str] = []
        cur = 0
        for d in items:
            gap = d["off"] - cur
            if gap > 0:
                nm = f"pad_{sec.strip('.')}_{d['off']}"
                if sec in (".bss", ".sbss"):
                    out.append(f"u8 {nm}[{gap}];")
                else:
                    decl = SEC_DECL.get(sec, f'section "{sec}"')
                    out.append(f"__declspec({decl}) u8 {nm}[{gap}] = "
                               f"{{ {', '.join(['0x00'] * gap)} }};")
            cur = d["off"] + d["size"]
            if sec in (".bss", ".sbss"):
                out.append(f"u8 {d['name']}[{d['size']}];")
            else:
                decl = SEC_DECL.get(sec, f'section "{sec}"')
                body = ", ".join(f"0x{b:02X}" for b in
                                 (d["bytes"] or b"\x00" * d["size"]))
                out.append(f"__declspec({decl}) u8 {d['name']}[{d['size']}] = "
                           f"{{ {body} }};")
        if sec in (".bss", ".sbss"):
            out.reverse()
        lines.extend(out)
    add = "\n".join(lines)
    for d in syms:
        text = re.sub(rf"(?m)^\s*extern\b[^\n;]*\b{re.escape(d['name'])}\b[^\n;]*;\n",
                      "", text)
    return text.rstrip() + "\n\n" + add + "\n", True


def gen(unit: str, tu: dict, out: Path) -> dict:
    stem = unit.split(":")[-1]
    sdk = ROOT / tu["sdk_src"]
    retail = M.unit_paths("main", stem)["retail"]
    rtext = M.section_bytes(retail).get(".text", b"")
    obj = Path("/var/tmp/w_sdkfin/tu") / f"{sdk.stem}.tu.o"
    if not obj.is_file():
        return {"unit": unit, "error": "no whole-TU object"}
    syms, _secs = symtab(obj)
    extra = ["-i", f"src/sdk/{sdk.parent.name}"]
    best = None
    attempts = []
    for mode in ("plain", "shim", "ptr"):
        text, err = build_text(unit, tu, sdk, syms, mode)
        if not text:
            best = best or {"unit": unit, "error": err}
            continue
        dest = out / f"{stem}.c"
        dest.write_text(text)
        built = out / f"{stem}.o"
        for rflags in RECIPES:
            ok, log = M.build(dest, built, tu["compiler"], extra + list(rflags))
            if not ok:
                if best is None or best.get("mode") == "build failed":
                    best = {"unit": unit, "mode": "build failed", "error": "build failed",
                            "log": log[-600:]}
                continue
            got = M.section_bytes(built).get(".text", b"")
            attempts.append({"mode": mode, "flags": list(rflags),
                             "len": [len(rtext), len(got)], "eq": got == rtext})
            if got == rtext:
                # The retail unit may *own* data the body only references: dtk gives a
                # function unit the objects whose symbols start inside its own object.
                # A source that only declares them `extern` has no such sections, so the
                # install preflight refuses it.  Add the definitions and keep them only
                # if the text stays byte-identical.
                text2, changed = own_data(text, retail)
                if changed:
                    dest.write_text(text2)
                    okb, _lb = M.build(dest, built, tu["compiler"], extra + list(rflags))
                    if okb and M.section_bytes(built).get(".text", b"") == rtext:
                        text = text2
                    else:
                        dest.write_text(text)
                        M.build(dest, built, tu["compiler"], extra + list(rflags))
                return {"unit": unit, "mode": mode, "flags": rflags, "src": str(dest),
                        "compiler": tu["compiler"], "bytes": len(rtext),
                        "text_exact": True, "attempts": attempts,
                        "sections": M.score("main", stem, built).get("sections")}
            if best is None or best.get("error") != "text differs" or \
                    abs(len(got) - len(rtext)) < best.get("delta", 1 << 30):
                best = {"unit": unit, "mode": mode, "flags": rflags, "src": str(dest),
                        "error": "text differs", "len": [len(rtext), len(got)],
                        "delta": abs(len(got) - len(rtext)), "compiler": tu["compiler"]}
                best["attempts"] = attempts
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--census", default="/var/tmp/w_sdkfin/remainder.json")
    ap.add_argument("--analyze", default="/var/tmp/w_sdkfin/analyze.json")
    ap.add_argument("--out", default="/var/tmp/w_sdkfin/src")
    ap.add_argument("--json", default="/var/tmp/w_sdkfin/gen.json")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--unit", action="append", default=[])
    a = ap.parse_args(argv)
    census = json.loads(Path(a.census).read_text())
    tui = {r["unit"]: r for r in json.loads(Path(a.analyze).read_text())}
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    rows = [h for h in census if not a.unit or h["unit"] in a.unit]
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        res = list(pool.map(lambda h: gen(h["unit"], tui[h["unit"]], out), rows))
    Path(a.json).write_text(json.dumps(res, indent=1) + "\n")
    ok = [r for r in res if r.get("text_exact")]
    print(f"{len(ok)}/{len(res)} text exact, {sum(r['bytes'] for r in ok)} B")
    for r in res:
        print(("OK   " if r.get("text_exact") else "no   "),
              f"{r['unit']:16} {r.get('mode', ''):6} {r.get('bytes', 0):5} "
              f"{r.get('len') or r.get('error')}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
