#!/usr/bin/env python3
"""Generate C++ bodies the way the project's 417 installed `.cp` units are written.

WHY THIS EXISTS
---------------
The factory generates C for every unit, but 106 open units dispatch through a real
vtable (two loads: `lwz r12,0(r3)` then `lwz r12,off(r12)`), and a C body cannot
express that.  The project already proved the answer on 417 matched `.cp` units:

    class CBase { public: virtual void v0(); ... virtual void v7(); };
    extern "C" void fn_...(u8 *arg0) {
        CBase *obj = (CBase *)(...);
        obj->v7();        // MWCC emits the two-load dispatch
    }

`cpp_skeleton` prints a scaffold; this module produces a COMPILABLE body: it finds
each `M2C_FIELD(*obj, RET (**)(ARGS), OFF)(call)` (m2c's spelling of a vtable call),
turns it into `((CUnit *)obj)->vK(call)`, declares the virtuals at the offsets the
class needs (MWCC puts v0 at vtable+8, so K = (OFF-8)/4), and leaves the function
`extern "C"` so the symbol stays plain.  Everything is measured through the install
path and ranked by the progress tuple, like every other generator.

USAGE
    python3 tools/cpp_gen.py main:auto_fn_800D3FD4_text
    python3 tools/cpp_gen.py main:auto_fn_800D3FD4_text --modes virtual
    python3 tools/cpp_gen.py --batch auto_151425 --limit 20
    python3 tools/cpp_gen.py --self-test

MEASURED (batch over every open unit)
    Of 2,065 open units, 106 contain a real two-load vtable dispatch and 1,964 do not.
    A batch over all 106 builds 53 and improves the progress tuple on 13, with the
    largest at +4.17 sequence points and one same-size gain (main:auto_fn_800F1134_text
    (1,0,59.68,79.03) -> (1,0,61.29,79.03)).  extern_c reproduces the candidate tuple
    exactly on the main-module units, which is how the gain can be attributed to the
    rewrite rather than to the language mode; on m4/GC 1.3 the mode alone changes
    codegen, and the tuple reports it instead of hiding it.

Library use: `matrix(unit)` returns ranked rows and the best body path.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", str(ROOT / "build" / "scratch" / "cand" / "tmp"))

CAND = ROOT / "scratch" / "cand"

# MWCC's GameCube vtable has a two-word header, so the first virtual is at +8.
VTABLE_HEADER = 8

MODES = [
    {"name": "extern_c"},        # baseline: base body compiled as .cp
    {"name": "virtual"},         # vtable calls as obj->vK()
    {"name": "virtual_layout"},  # + a data struct for the object's fields
]

SCHEMA = """
CREATE TABLE IF NOT EXISTS cpp_try (
    unit       TEXT NOT NULL,
    mode       TEXT NOT NULL,
    sha1       TEXT NOT NULL,
    path       TEXT NOT NULL DEFAULT '',
    compiler   TEXT NOT NULL DEFAULT '',
    flags      TEXT NOT NULL DEFAULT '[]',
    built      INTEGER NOT NULL DEFAULT 0,
    size_equal INTEGER NOT NULL DEFAULT 0,
    multiset_equal INTEGER NOT NULL DEFAULT 0,
    seq_exact  REAL,
    folded_exact REAL,
    installable INTEGER NOT NULL DEFAULT 0,
    vtables    INTEGER NOT NULL DEFAULT 0,
    verdict    TEXT NOT NULL DEFAULT '',
    cost_s     REAL NOT NULL DEFAULT 0,
    ts         REAL NOT NULL,
    PRIMARY KEY (unit, mode, sha1)
);
"""

TYPE_SIZE = [
    (re.compile(r"\bf64\b"), "f64", 8),
    (re.compile(r"\bf32\b"), "f32", 4),
    (re.compile(r"\bs64\b|\bu64\b"), "u64", 8),
    (re.compile(r"\bs32\b|\bu32\b"), "u32", 4),
    (re.compile(r"\bs16\b|\bu16\b"), "u16", 2),
    (re.compile(r"\bs8\b|\bu8\b"), "u8", 1),
    # A pointer field is four bytes; `void *` is the one declaration C accepts without
    # inventing the pointee type.
    (re.compile(r"\*"), "void *", 4),
]


RELOC_SYM = re.compile(r"R_PPC_\w+\s+(\S+?)\+")


def named_refs(unit: str) -> dict:
    """Named C++ methods this unit references, from its retail object's relocations.

    The map gives names to ADDRESSES; a unit's relocations give addresses.  Joining the
    two is how a class becomes knowable without a per-unit address match: a unit whose
    object calls `cPlayer::PostPhysicsUpdate` lives in cPlayer's world, and a data unit
    whose table points at `IChooseCaptain::NameComponent::SetSidekickName` IS that
    class's dispatch table.
    """
    from paths import resolve_unit  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    try:
        resolved = resolve_unit(unit)
        retail = M.unit_paths(resolved["module"], resolved["unit"])["retail"]
    except Exception:  # noqa: BLE001
        return {}
    con = connect()
    try:
        names = {r[0]: r[1] for r in con.execute(
            "SELECT address, name FROM map_symbol WHERE name LIKE '%::%'")}
    except Exception:  # noqa: BLE001
        names = {}
    finally:
        con.close()
    if not names:
        return {}
    out: dict[str, set[str]] = {}
    try:
        rel = M.relocations(retail) or {}
    except Exception:  # noqa: BLE001
        return {}
    for _site, targets in rel.items():
        for target in targets or []:
            m = RELOC_SYM.search(str(target))
            if not m:
                continue
            sym = m.group(1)
            if not sym.startswith("fn_"):
                continue
            try:
                addr = int(sym[3:], 16)
            except ValueError:
                continue
            name = names.get(addr)
            if name:
                cls = name.split("::", 1)[0]
                out.setdefault(cls, set()).add(name)
    return {cls: sorted(methods) for cls, methods in out.items()}


# Middleware names are real but generic: when a unit references both a game class and
# homebutton/std, the game class is the one that names the unit.
MIDDLEWARE = ("homebutton", "std", "nw4hbm", "swg", "J3D", "JAS", "NuSound", "stx", "nl")


def class_hint(unit: str, live: bool = False) -> dict:
    """The class the unit most likely belongs to, from the stored evidence.

    Reads `class_evidence` (populated by `recover_names`), not the live map: the live
    scan cannot tell a unique name from the map's fill, and a fill name produced a
    false `cPlayer` hint on units whose only reference was a duplicated map entry.
    """
    from paths import resolve_unit  # noqa: PLC0415
    try:
        resolved = resolve_unit(unit)
        full = f"{resolved['module']}:{resolved['unit']}"
    except Exception:  # noqa: BLE001
        full = unit
    con = connect()
    vtable: list[dict] = []
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT class, methods, n_refs, source FROM class_evidence WHERE unit=? "
            "ORDER BY n_refs DESC", (full,))]
    except Exception:  # noqa: BLE001 - the table may not exist yet
        rows = []
    if not rows and live:
        con.close()
        return class_hint_live(unit)
    if not rows:
        con.close()
        return {"class": None, "refs": {}, "source": "none",
                "why": "no stored class evidence for this unit (run recover_names)"}
    def middleware(name: str) -> bool:
        return any(name.startswith(m) for m in MIDDLEWARE)
    rows.sort(key=lambda r: (middleware(r["class"]), -r["n_refs"], r["class"]))
    best = rows[0]
    try:
        methods = json.loads(best["methods"])
    except (TypeError, ValueError):
        methods = []
    try:
        vtable = [dict(r) for r in con.execute(
            "SELECT slot, address, unit FROM class_vtable WHERE class=? ORDER BY slot",
            (best["class"],))]
    except Exception:  # noqa: BLE001 - the table may not exist yet
        vtable = []
    finally:
        con.close()
    return {"class": best["class"], "methods": methods, "source": best["source"],
            "vtable": vtable, "slot_count": len(vtable),
            "refs": {r["class"]: json.loads(r["methods"] or "[]") for r in rows},
            "why": f"{best['n_refs']} named C++ method(s) of {best['class']} are "
                   f"referenced by this unit's object",
            "conflict": len(rows) > 1}


def class_hint_live(unit: str) -> dict:
    """Unfiltered live scan.  Only for diagnostics: it cannot reject map fill."""
    refs = named_refs(unit)
    if not refs:
        return {"class": None, "refs": {}, "source": "live",
                "why": "no named C++ reference in the unit"}
    ranked = sorted(refs.items(), key=lambda kv: (-len(kv[1]), kv[0]))
    cls, methods = ranked[0]
    return {"class": cls, "methods": methods, "source": "live", "refs": refs,
            "why": f"{len(methods)} named C++ method(s) of {cls} are referenced",
            "conflict": len(ranked) > 1}


def connect():
    import db  # noqa: PLC0415
    con = db.connect()
    con.executescript(SCHEMA)
    con.commit()
    return con


def _sha(text: str) -> str:
    return hashlib.sha1(text.encode("utf-8", "replace")).hexdigest()[:12]


def _normalize_flags(flags) -> list[str]:
    """One normalizer, shared with cand_search (see tools/buildflags.py)."""
    import buildflags  # noqa: PLC0415
    return buildflags.normalize(flags)


def _rel(path) -> str:
    try:
        return str(Path(path).resolve().relative_to(ROOT))
    except (OSError, ValueError):
        return str(path or "")


# ------------------------------------------------------------------ balanced arg scan

def _split_args(text: str) -> list[str]:
    """Split a C argument list at top-level commas."""
    if not text.strip():
        return []
    out, depth, cur = [], 0, []
    for ch in text:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == "," and depth == 0:
            out.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    out.append("".join(cur))
    return [a.strip() for a in out if a.strip()]


def _field_calls(text: str):
    """Yield (start, end, expr, type_text, offset) for every `M2C_FIELD(...)`."""
    marker = "M2C_FIELD("
    i = 0
    while True:
        i = text.find(marker, i)
        if i < 0:
            return
        j = i + len(marker)
        depth = 1
        args, cur = [], []
        while j < len(text) and depth:
            ch = text[j]
            if ch == "(":
                depth += 1
                cur.append(ch)
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    break
                cur.append(ch)
            elif ch == "," and depth == 1:
                args.append("".join(cur).strip())
                cur = []
            else:
                cur.append(ch)
            j += 1
        if depth:
            return
        args.append("".join(cur).strip())
        yield (i, j + 1, args)
        i = j + 1


VIRT_CALL = re.compile(r"^\s*\*\s*(.+)$", re.S)


def _params(text: str) -> set[str]:
    """Parameter names of the function definitions in this body."""
    out = set()
    for m in re.finditer(r"^[A-Za-z_][\w \t\*]*\b[A-Za-z_]\w*\s*\(([^)]*)\)\s*\{",
                         text, re.M):
        for part in m.group(1).split(","):
            names = re.findall(r"[A-Za-z_]\w*", part)
            if names:
                out.add(names[-1])
    return out


def _vtable_object(expr: str, params: set[str] | None = None) -> str | None:
    """The object behind a vtable call expression, or None if it is not a vtable.

    m2c writes the two-load dispatch two ways:
      * `M2C_FIELD(*obj, fnptr, OFF)`        - the dereference is the vtable load
      * `M2C_FIELD(M2C_FIELD(obj, void **, 0), fnptr, OFF)` - the nested call is it
    Both mean "call obj's vtable slot OFF".  A non-dereferenced plain field
    (`M2C_FIELD(obj, fnptr, OFF)`) is a function-pointer MEMBER and must be left alone,
    because rewriting it would add a load retail does not perform.
    """
    m = VIRT_CALL.match(expr)
    if m:
        # `*X` is the vtable only when X is the OBJECT.  m2c also writes `M2C_FIELD(*t,
        # fnptr, off)` where `t` is a local holding the vtable pointer - there `*t` is
        # the RTTI word, and rewriting it as a virtual call produces the wrong bytes.
        # A parameter is unambiguously the object; anything else needs the nested form.
        inner = m.group(1).strip()
        if params and inner in params:
            return inner
        return None
    if not expr.startswith("M2C_FIELD("):
        return None
    calls = [c for c in _field_calls(expr) if c[0] == 0 and c[1] == len(expr)]
    if len(calls) != 1:
        return None
    _s, _e, args = calls[0]
    if len(args) != 3:
        return None
    try:
        off = int(args[2], 0)
    except ValueError:
        return None
    if off != 0:
        return None
    if "*" not in args[1]:
        return None
    return args[0].strip()


def rewrite_virtual_calls(text: str, class_name: str = "CUnit") -> tuple[str, dict]:
    """`M2C_FIELD(*obj, RET (**)(ARGS), OFF)(call)` -> `((CUnit *)obj)->vK(call)`.

    Only the DEREFERENCED form is a vtable call: `*obj` is the vtable pointer, which is
    what MWCC's two-load dispatch reads.  The non-dereferenced form is a plain
    function-pointer member and must be left alone - rewriting it would add an
    indirection retail does not have.
    """
    edits, decls = [], {}
    params = _params(text)
    for start, end, args in _field_calls(text):
        if len(args) != 3:
            continue
        obj = _vtable_object(args[0], params)
        if not obj:
            continue
        fn_type = args[1]
        if "(**)" not in re.sub(r"\s+", "", fn_type):
            continue
        try:
            off = int(args[2], 0)
        except ValueError:
            continue
        if off < VTABLE_HEADER or (off - VTABLE_HEADER) % 4:
            continue
        slot = (off - VTABLE_HEADER) // 4
        # The call arguments follow the closing paren.
        if end >= len(text) or text[end] != "(":
            continue
        k = end + 1
        depth, call = 1, []
        while k < len(text) and depth:
            ch = text[k]
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if not depth:
                    break
            call.append(ch)
            k += 1
        if depth:
            continue
        ret = re.sub(r"\(\s*\*\s*\*\s*\).*", "", fn_type).strip()
        inner = re.search(r"\(\s*\*\s*\*\s*\)\s*\((.*)\)", fn_type, re.S)
        params = (inner.group(1).strip() if inner else "")
        if not ret:
            ret = "void"
        # m2c passes the object as an EXPLICIT first argument because it does not know
        # about `this`.  A C++ member call passes it in r3 implicitly, so keeping it
        # emits an extra `mr r4, r3` before the dispatch (measured: it was the +1 word
        # on fn_8017DD58).  Drop the argument that is the object, and the matching
        # parameter from the declaration.
        args = _split_args("".join(call))
        if args and args[0].strip() == obj:
            args = args[1:]
            if params:
                plist = _split_args(params)
                params = ", ".join(plist[1:]) if len(plist) > 1 else ""
        decls.setdefault(slot, {"ret": ret, "params": params})
        replacement = f"(({class_name} *)({obj}))->v{slot}({','.join(args)})"
        edits.append((start, k + 1, replacement))
    for start, end, replacement in sorted(edits, reverse=True):
        text = text[:start] + replacement + text[end:]
    return text, decls


def class_text(decls: dict, name: str = "CUnit", slot_count: int = 0) -> str:
    """A class whose virtual order puts each call at the offset retail uses.

    `slot_count` comes from the recovered vtable: declaring the class's real number of
    slots keeps every later offset right even when this unit only calls one of them.
    """
    top = max([max(decls) if decls else -1, int(slot_count) - 1])
    lines = [f"class {name} {{", "public:"]
    for slot in range(top + 1):
        d = decls.get(slot)
        if d:
            lines.append(f"    virtual {d['ret']} v{slot}({d['params']});")
        else:
            # The slot exists in the layout but this unit never calls it: a placeholder
            # keeps every later offset correct.
            lines.append(f"    virtual void v{slot}();")
    lines.append("};")
    return "\n".join(lines)


def _type_of(type_text: str) -> tuple[str, int]:
    for rx, ctype, size in TYPE_SIZE:
        if rx.search(type_text):
            return ctype, size
    return "u32", 4


def layout_text(text: str, obj: str) -> tuple[str, dict]:
    """Build a data struct from `M2C_FIELD(obj, T, OFF)` and rewrite the accesses."""
    fields: dict[int, tuple[str, int]] = {}
    for start, end, args in _field_calls(text):
        if len(args) != 3 or args[0].strip() != obj:
            continue
        try:
            off = int(args[2], 0)
        except ValueError:
            continue
        if off < 0 or off > 0x10000:
            continue
        ctype, size = _type_of(args[1])
        fields.setdefault(off, (ctype, size))
    if not fields:
        return text, {}
    lines = ["typedef struct {"]
    prev = 0
    for off in sorted(fields):
        ctype, size = fields[off]
        if off > prev:
            lines.append(f"    u8 pad_{prev:02X}[0x{off - prev:X}];")
        lines.append(f"    {ctype} f{off:02X};")
        prev = off + size
    lines.append("} CObj;")
    struct = "\n".join(lines)
    out, i = [], 0
    for start, end, args in _field_calls(text):
        if len(args) != 3 or args[0].strip() != obj:
            continue
        try:
            off = int(args[2], 0)
        except ValueError:
            continue
        out.append(text[i:start])
        out.append(f"((CObj *)({obj}))->f{off:02X}")
        i = end
    out.append(text[i:])
    return "".join(out), {"struct": struct, "fields": len(fields)}


def _source_object(text: str) -> str | None:
    """The parameter that owns most of the field accesses."""
    counts: dict[str, int] = {}
    for _s, _e, args in _field_calls(text):
        if len(args) == 3:
            name = args[0].strip()
            if re.fullmatch(r"[A-Za-z_]\w*", name):
                counts[name] = counts.get(name, 0) + 1
    return max(counts, key=counts.get) if counts else None


def _insert_decls(text: str, decls: list[str]) -> str:
    lines = text.splitlines()
    i = 0
    while i < len(lines):
        s = lines[i].strip()
        if not s or s.startswith("#include") or s.startswith("//"):
            i += 1
            continue
        break
    head, body = lines[:i], lines[i:]
    return "\n".join(head + [""] + decls + [""] + body) + "\n"


CPP_PROLOGUE = [
    # A C++ compile rejects the two C idioms m2c emits: casting a void* through the
    # macro (fine in C, an error in C++) and calling an undeclared function (implicit
    # declaration is C only).  Both are mechanical, so they are fixed here rather than
    # left for a lane.
    "#undef M2C_FIELD",
    "#define M2C_FIELD(expr, type_ptr, offset) "
    "(*(type_ptr)((u8 *)(void *)(expr) + (offset)))",
]


def _definitions(text: str) -> set[str]:
    return set(re.findall(r"^[A-Za-z_][\w \t\*]*\b([A-Za-z_]\w*)\s*\([^;]*\)\s*\{",
                          text, re.M))


def _declared_param_types(text: str) -> dict[str, list[str]]:
    """Raw parameter types of the declarations m2c already emitted."""
    out: dict[str, list[str]] = {}
    for m in re.finditer(r"\b(?:extern|static)\b[^;]*?\b([A-Za-z_]\w*)\s*\(([^;]*?)\)\s*;",
                         text):
        name, raw = m.group(1), m.group(2).strip()
        if not raw or raw == "void":
            out[name] = []
            continue
        out[name] = [p.strip() for p in _split_args(raw)]
    return out


def _coerce_void_to_pointer(text: str, name: str, params: list[str]) -> str:
    """Cast a `void *` value passed to a declared pointer parameter to that type.

    C++ forbids the implicit void* -> int** that C allows, and m2c writes
    `f(M2C_FIELD(x, void **, 4))` against `f(int **)`.  Only an argument that is a
    pointer VALUE (a field read or a void* local) is cast, and to the exact declared
    type; numeric arguments are left alone because casting them changed codegen on the
    REL units, which extern_c exists to catch.
    """
    if not any("*" in p for p in params):
        return text
    pvars = _pointer_vars(text)
    spans = []
    for m in re.finditer(r"\b" + re.escape(name) + r"\s*\(", text):
        i, depth, start = m.end(), 1, m.end()
        while i < len(text) and depth:
            ch = text[i]
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        if depth:
            continue
        spans.append((start, i))
    for start, end in reversed(spans):
        args = _split_args(text[start:end])
        if len(args) != len(params):
            continue
        fixed = list(args)
        for idx, (arg, want) in enumerate(zip(args, params)):
            if "*" in want and _arg_type(arg, pvars) == "void *":
                fixed[idx] = "(%s)(%s)" % (want, arg.strip())
        if fixed != args:
            text = text[:start] + ",".join(fixed) + text[end:]
    return text


def _declared(text: str) -> set[str]:
    return set(re.findall(r"\b(?:extern|static)\b[^;]*?\b([A-Za-z_]\w*)\s*\(", text))


def _called(text: str) -> set[str]:
    return set(re.findall(r"\b(fn_[0-9A-Fa-f]+|lbl_[0-9A-Fa-f]+)\s*\(", text))


def _call_args(text: str, name: str) -> list[list[str]]:
    """Top-level argument lists for every call of `name`."""
    out = []
    for m in re.finditer(r"\b" + re.escape(name) + r"\s*\(", text):
        i, depth, cur, args = m.end(), 1, [], []
        while i < len(text) and depth:
            ch = text[i]
            if ch == "(":
                depth += 1
                cur.append(ch)
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    break
                cur.append(ch)
            elif ch == "," and depth == 1:
                args.append("".join(cur).strip())
                cur = []
            else:
                cur.append(ch)
            i += 1
        args.append("".join(cur).strip())
        if args == [""]:
            args = []
        out.append(args)
    return out


def _arg_type(expr: str, pvars: dict[str, str] | None = None) -> str:
    """The C type a call argument should be declared with.

    A `*` anywhere is not a pointer: `M2C_FIELD(x, s32 *, 0xC) + 0x70` is an INT
    whose type text happens to contain a star, and declaring it `void *` made the C++
    call mismatch.  A field access takes its type from the field's own type argument.
    """
    expr = expr.strip()
    if not expr:
        return "M2C_UNK"
    if pvars and re.fullmatch(r"[A-Za-z_]\w*", expr):
        decl = pvars.get(expr) or ""
        if "*" in decl:
            return "void *"
    if expr.startswith("&") or expr.startswith('"') or re.match(r"lbl_", expr):
        return "void *"
    if "M2C_FIELD(" in expr:
        # The whole expression, or any sub-expression, may be a field access:
        # `M2C_FIELD(x, u8 **, 0xC) + 0x70` is pointer arithmetic and stays a pointer.
        sub = [c for c in _field_calls(expr) if len(c[2]) == 3]
        if len(sub) == 1 and sub[0][0] == 0 and sub[0][1] == len(expr):
            # `M2C_FIELD(x, u32 *, off)` is `*(u32 **)(x + off)`: the macro DEREFERENCES
            # the type it is given, so the value's type is the type text minus one star.
            # Reading a `u32 *` field yields a u32, and a `void **` field yields void*.
            ftype = sub[0][2][1].strip()
            if ftype.endswith("*"):
                ftype = ftype[:-1].strip()
            if "*" in ftype:
                return "void *"
            if re.search(r"\bf(?:32|64)\b", ftype):
                return "f32"
            return "M2C_UNK"
        for c in sub:
            ftype = c[2][1].strip()
            if ftype.endswith("*"):
                ftype = ftype[:-1].strip()
            if "*" in ftype:
                return "void *"
    if re.search(r"\(\s*(?:void|u8|u16|u32|s8|s16|s32|f32|f64|lbl_\w+)\s*\*\)", expr):
        return "void *"
    if re.search(r"(?:->|\.)f[0-9A-Fa-f]{2,}\b", expr):
        # A layout field: its width is known but its pointer-ness is not tracked here,
        # so treat it as a 4-byte pointer and let the call coercion cast the odd int
        # argument.  Both are the same word in the ABI.
        return "void *"
    if re.search(r"\bf32\b|\bfarg\d|\d+\.\d+|f$", expr):
        return "f32"
    return "M2C_UNK"


def _coerce_calls(text: str, name: str, params: list[str]) -> str:
    """Cast call arguments so one declaration covers every call of a symbol.

    m2c calls the same symbol with an int in one place and a pointer in another (it
    compiled as C, where the prototype was implicit).  C++ rejects that, so the
    declaration takes the widest type per position and the odd call sites are cast to
    it - an explicit 4-byte cast, so the instruction stream is unchanged.
    """
    if not params:
        return text
    spans = []
    for m in re.finditer(r"\b" + re.escape(name) + r"\s*\(", text):
        line_start = text.rfind("\n", 0, m.start()) + 1
        prefix = text[line_start:m.start()]
        if re.search(r"\bextern\b", prefix):
            continue  # a declaration, not a call: casting its parameters is a syntax error
        i, depth, start = m.end(), 1, m.end()
        while i < len(text) and depth:
            ch = text[i]
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        if depth:
            continue
        spans.append((start, i))
    for start, end in reversed(spans):
        inner = text[start:end]
        if not inner.strip():
            continue
        args, depth, cur = [], 0, []
        for ch in inner:
            if ch in "([{":
                depth += 1
            elif ch in ")]}":
                depth -= 1
            if ch == "," and depth == 0:
                args.append("".join(cur))
                cur = []
            else:
                cur.append(ch)
        args.append("".join(cur))
        if len(args) != len(params):
            continue
        fixed = []
        for arg, want in zip(args, params):
            got = _arg_type(arg)
            if got == want:
                fixed.append(arg)
            elif want == "void *":
                fixed.append(" (void *)(M2C_UNK)(%s) " % arg.strip())
            elif want == "f32":
                fixed.append(" (f32)(%s) " % arg.strip())
            else:
                fixed.append(" (M2C_UNK)(%s) " % arg.strip())
        text = text[:start] + ",".join(fixed) + text[end:]
    return text


# m2c's LOCALS, not callees.  Declaring one as a function is not a harmless extra
# declaration: it changes what the identifier IS, so every later use of the slot becomes
# an implicit call and the body stops compiling for a reason that has nothing to do with
# the original diagnostic.  m4:fn_8_16BE0's stored body carried
# `extern "C" M2C_UNK sp10(void);` - an m2c stack slot promoted to a function by a repair
# that answered `undefined identifier 'sp10'` with a CALLEE declaration.  13 of the 22
# units with no compiling body were in that state.
_LOCAL_SHAPED = re.compile(r"^(?:unk)?(?:sp|var|temp|saved_reg|arg)\w*$")


def _callee_decl(text: str, name: str) -> str:
    """Exact-arity, type-inferred declaration for an undeclared callee.

    `name(...)` compiles, but a varargs call is not inlinable and MWCC emits a larger
    sequence: it cost 3 instructions on fn_8017DD58 and turned a size-equal body into a
    mismatch.  The parameters are inferred from the call sites - a pointer argument is
    `void *` (implicitly convertible from any pointer in C++), a float-looking one is
    `f32` - and the widest type seen at each position wins, so one declaration covers
    every call of that symbol in the unit.
    """
    if _LOCAL_SHAPED.match(name):
        return ""            # a stack slot / temp: a prototype would make it a function
    calls = _call_args(text, name)
    if not calls:
        return 'extern "C" M2C_UNK %s(void);' % name
    width = max(len(c) for c in calls)
    types = []
    for i in range(width):
        seen = {_arg_type(c[i]) for c in calls if i < len(c)}
        # A pointer wins: `_coerce_calls` casts an int argument to `(void *)(M2C_UNK)`,
        # which is an explicit same-width cast, so everywhere compiles.  A float goes in
        # an FPR and must stay f32; a mixed float/int position is left as f32 and the
        # int call is cast (the compiler then decides, and the tuple judges).
        types.append("void *" if "void *" in seen else
                     "f32" if "f32" in seen else "M2C_UNK")
    return 'extern "C" M2C_UNK %s(%s);' % (name, ", ".join(types))


def _extern_c_declarations(text: str) -> str:
    """Prefix every top-level `extern` declaration with "C".

    In a `.cp` file a plain `extern void f(int);` declares a C++-linkage function, so
    the call site references a MANGLED name and the install predicate refuses the
    object on relocations.  The project's own .cp units wrap declarations in
    `extern "C"` for exactly this reason.
    """
    return re.sub(r"(?m)^extern\s+(?!\")(?=[A-Za-z_])", 'extern "C" ', text)


def _extern_c_definition(text: str) -> str:
    """`void fn_...(args) {` -> `extern "C" void fn_...(args) {`.

    A definition in a `.cp` file mangles (`fn_1__F...`) and the install predicate
    rejects it; `extern "C"` on the definition is what keeps the symbol plain.  Classes
    stay outside, which is why this is per-definition rather than a block wrap.
    """
    for name in _definitions(text):
        text = re.sub(
            r"(?m)^(?!extern\b)([A-Za-z_][^\n;{]*\b" + re.escape(name) + r"\s*\([^;]*\)\s*\{)",
            r'extern "C" \1', text, count=1)
    return text


def _insert_after_includes(text: str, lines: list[str]) -> str:
    parts = text.splitlines()
    i = 0
    while i < len(parts) and (not parts[i].strip() or parts[i].strip().startswith("#include")
                             or parts[i].strip().startswith("//")):
        i += 1
    return "\n".join(parts[:i] + [""] + lines + [""] + parts[i:]) + "\n"


def _rename_c_bool(text: str) -> str:
    """C++ has a built-in `bool`; a C body's `typedef int bool;` is a syntax error.

    Renaming the typedef AND its uses keeps the C width (4 bytes) instead of switching
    to C++'s 1-byte bool, which would change every struct that uses it.
    """
    if not re.search(r"\btypedef\b[^;]*\bbool\s*;", text):
        return text
    text = re.sub(r"\btypedef\b([^;]*?)\bbool\s*;", r"typedef\1m2c_bool;", text)
    return re.sub(r"\bbool\b", "m2c_bool", text)


def _cpp_guard(text: str) -> str:
    """Make a C body legal C++ with the retail symbol: prologue + extern "C" definition."""
    text = _rename_c_bool(text)
    text = _extern_c_definition(text)
    text = _extern_c_declarations(text)
    missing = sorted(_called(text) - _definitions(text) - _declared(text))
    lines = list(CPP_PROLOGUE)
    for n, plist in _declared_param_types(text).items():
        if n in _definitions(text):
            continue
        text = _coerce_void_to_pointer(text, n, plist)
    for n in missing:
        decl = _callee_decl(text, n)
        if not decl:
            continue
        lines.append(decl)
        params = re.search(r"\(([^)]*)\)", decl)
        if params:
            plist = [p.strip() for p in params.group(1).split(",") if p.strip()]
            if plist != ["void"]:
                text = _coerce_calls(text, n, plist)
    return _insert_after_includes(text, lines)


def _map_c_type(text: str) -> str:
    t = (text or "").strip()
    if not t or t == "void":
        return "void"
    if "*" in t or t.endswith("]"):
        return "void *"
    if re.search(r"\bfloat\b|\bdouble\b", t):
        return "f32"
    return "M2C_UNK"


def _patch_call_mismatch(text: str, log: str) -> str | None:
    """Rewrite the declaration of a call-mismatched symbol to the call's own types.

    The compiler reports both signatures: the call it saw and the declaration it
    compared against.  Taking the call's types as the declaration and coercing the
    other call sites is mechanical and keeps the 4-byte ABI.
    """
    m = re.search(r"function call '([^']+)' does not match\s*\n?#?\s*'([^']+)'", log)
    if not m:
        return None
    call_sig = m.group(1)
    name = call_sig.split("(", 1)[0].strip()
    if not re.fullmatch(r"[A-Za-z_]\w*", name):
        return None
    inner = re.search(r"\((.*)\)", call_sig)
    if not inner:
        return None
    call_types = [_map_c_type(p) for p in _split_args(inner.group(1))]
    if not call_types:
        return None
    pat = re.compile(r'(extern\s+"C"[^;]*?\b' + re.escape(name) + r"\s*\()([^)]*)(\)\s*;)")
    dm = pat.search(text)
    if not dm:
        return None
    new_params = ", ".join(call_types)
    text = text[:dm.start()] + dm.group(1) + new_params + dm.group(3) + text[dm.end():]
    return _coerce_calls(text, name, call_types)


def _patch_diagnostic(text: str, log: str) -> str | None:
    """One mechanical C++ repair from one compiler diagnostic, or None."""
    line_no = re.search(r"#\s*(\d+):", log)
    conv = re.search(r"conversion from '([^']+)' to\s*\n?#?\s*'([^']+)'", log)
    ident = re.search(r"undefined identifier '([^']+)'", log)
    mismatch = re.search(r"function call '([^']+)' does not match", log)
    if mismatch and not ident and not conv:
        patched = _patch_call_mismatch(text, log)
        if patched:
            return patched
    if ident and not conv:
        name = ident.group(1)
        if re.fullmatch(r"[A-Za-z_]\w*", name) and not _LOCAL_SHAPED.match(name):
            decl = _callee_decl(text, name)
            if decl:
                return _insert_after_includes(text, [decl])
        return None
    if not (line_no and conv):
        return None
    n = int(line_no.group(1))
    target = conv.group(2).strip()
    if not re.fullmatch(r"[\w \*\[\]]+", target):
        return None
    parts = text.splitlines()
    if not (0 < n <= len(parts)):
        return None
    cur = parts[n - 1]
    if "=" not in cur:
        return None
    left, right = cur.split("=", 1)
    right = right.strip()
    semi = right.endswith(";")
    core = right[:-1].rstrip() if semi else right
    parts[n - 1] = f"{left}= ({target}) ({core})" + (";" if semi else "")
    return "\n".join(parts) + "\n"



DECL_LIST = re.compile(r"(?m)^\s*([A-Za-z_]\w*(?:\s*\*)+)\s*([^;]+);")


def _pointer_vars(text: str) -> dict[str, str]:
    """Every pointer local and its declared type, including `int *a, *b;` lists."""
    out: dict[str, str] = {}
    for m in DECL_LIST.finditer(text):
        base = m.group(1).strip()
        for part in m.group(2).split(","):
            stars = part.count("*")
            names = re.findall(r"[A-Za-z_]\w*", part)
            if not names:
                continue
            ctype = base if stars == 0 else base.rstrip("*").strip() + " " + "*" * stars
            out[names[-1]] = ctype.strip()
    return out


def _prepatch_nulls(text: str) -> str:
    """C++ has no implicit void* -> T* assignment, and m2c writes `p = NULL` for typed
    locals.  Casting every such assignment once removes the single most common repair
    (29 of the 91 failed batch cells were this one diagnostic, one round each)."""
    for var, ctype in _pointer_vars(text).items():
        text = re.sub(r"(?m)(\b" + re.escape(var) + r"\s*=\s*)NULL(\s*;)",
                      lambda mm, t=ctype: mm.group(1) + "(" + t + ") 0" + mm.group(2), text)
    return text


def repair_cpp(text: str, unit: str, compiler: str, flags: list[str],
               work: Path, max_rounds: int = 24) -> tuple[str, int, str]:
    """Compile-and-patch until the generated C++ builds, like lift_scaffold does for C."""
    import match as M  # noqa: PLC0415
    path = work.with_suffix(".cp")
    obj = work.with_suffix(".o")
    path.parent.mkdir(parents=True, exist_ok=True)
    log = ""
    prev_log = None
    text = _prepatch_nulls(text)
    for round_no in range(1, max_rounds + 1):
        path.write_text(text)
        ok, log = M.build(path, obj, compiler, list(flags))
        if ok:
            return text, round_no - 1, ""
        # The SAME diagnostic twice in a row means the patch did not address it; a
        # different one means progress.  (Comparing against this round's own log made
        # every unit stop after one repair.)
        if log == prev_log:
            return text, round_no - 1, log
        prev_log = log
        patched = _patch_diagnostic(text, log)
        if not patched or patched == text:
            return text, round_no - 1, log
        text = patched
    return text, max_rounds, log or "repair did not converge"


def body(unit: str, base_text: str, mode: str, class_name: str | None = None,
         slot_count: int = 0) -> dict:
    """One generated body for `mode`.  Returns the text and what was rewritten."""
    name = class_name or "CUnit"
    info = {"unit": unit, "mode": mode, "vtables": 0, "fields": 0,
            "class_name": name}
    if mode == "extern_c":
        text = _cpp_guard(base_text)
        info["text"] = text
        return info
    text, decls = rewrite_virtual_calls(base_text, class_name=name)
    info["vtables"] = len(decls)
    parts = []
    if decls:
        parts.append(class_text(decls, name, slot_count=slot_count))
    if mode == "virtual_layout":
        obj = _source_object(text)
        if obj:
            text, layout = layout_text(text, obj)
            if layout:
                parts.append(layout["struct"])
                info["fields"] = layout["fields"]
    if parts:
        text = _insert_decls(text, parts)
    info["text"] = _cpp_guard(text)
    return info


# ----------------------------------------------------------------------- measurement

def _measure(unit: str, path: Path, compiler: str, flags: list[str]) -> dict:
    import body_sweep  # noqa: PLC0415
    try:
        return body_sweep.one((unit, str(path), compiler, list(flags or []), "", True))
    except Exception as exc:  # noqa: BLE001
        return {"built": False, "error": f"{type(exc).__name__}: {exc}"[:400]}


def profile(unit: str) -> dict:
    """The C++ profile of one unit, plus whether a vtable call is really two-load."""
    from handlers.cpp import cpp_unit_scan  # noqa: PLC0415
    from paths import resolve_unit  # noqa: PLC0415
    resolved = resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    unit = f"{module}:{name}"
    scan = cpp_unit_scan(unit)
    slots, two_load = set(), False
    try:
        import match as M  # noqa: PLC0415
        asm = M.unit_paths(module, name)["asm"].read_text(errors="replace")
        lines = [l.split("*/")[-1].strip() for l in asm.splitlines() if "*/" in l]
        for i, line in enumerate(lines):
            if not re.search(r"lwz\s+r12,\s*(?:0x0|0)\(r\d+\)", line):
                continue
            window = lines[i + 1:i + 4]
            if any("mtctr" in w for w in window):
                for w in window:
                    m = re.search(r"lwz\s+r12,\s*(0x[0-9A-Fa-f]+|\d+)\(r12\)", w)
                    if m:
                        off = int(m.group(1), 0)
                        if off >= VTABLE_HEADER and (off - VTABLE_HEADER) % 4 == 0:
                            slots.add((off - VTABLE_HEADER) // 4)
                            two_load = True
                        break
    except Exception:  # noqa: BLE001 - a missing asm is "no profile"
        pass
    hint = class_hint(unit)
    return {"unit": scan["unit"], "extab": scan["extab"],
            "class_hint": hint,
            "mangled": scan["symbols"]["mangled"],
            "mangled_refs": scan["mangled_refs"][:8],
            "this_fields": scan["this_field_offsets"][:16],
            "vtable_slots_scan": scan["vtable_slots"],
            "vtable_calls": sorted(slots), "two_load": two_load,
            "markers": scan["markers"],
            "needs_cpp": bool(slots or scan["this_field_offsets"])}


# ---------------------------------------------------------------------------- matrix

def matrix(unit: str, modes: list[str] | None = None, wave: str = "cpp",
           compiler: str | None = None, flags: list[str] | None = None,
           repair: bool = True, record: bool = True,
           repair_rounds: int = 24) -> dict:
    """Generate, repair, measure and rank the C++ bodies for one unit."""
    import match as M  # noqa: PLC0415
    from paths import resolve_unit  # noqa: PLC0415

    resolved = resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    full = f"{module}:{name}"
    wanted = [m for m in MODES if not modes or m["name"] in modes]
    if modes:
        unknown = [m for m in modes if m not in {x["name"] for x in MODES}]
        if unknown:
            return {"unit": full, "error": f"unknown mode(s): {', '.join(unknown)}"}
    base_text, base_path, base_compiler, base_flags = _base_body(full)
    if not compiler:
        if base_compiler:
            # The body being rewritten was built with this recipe; measuring the C++
            # version under a different one compares two cells, not two languages.
            compiler, flags = base_compiler, base_flags
        else:
            try:
                from handlers.lanes import resolve_recipe  # noqa: PLC0415
                compiler, flags = resolve_recipe(module, name)
            except Exception:  # noqa: BLE001
                compiler, flags = "GC/2.6", ["-O4,p"]
    flags = _normalize_flags(flags)
    if not base_text:
        try:
            lifted = ROOT / "scratch" / "cand" / f"{wave}-lift" / module / f"{name}.c"
            lifted.parent.mkdir(parents=True, exist_ok=True)
            M.lift(module, name, lifted)
            base_text = lifted.read_text(errors="replace")
            base_path = _rel(lifted)
        except Exception as exc:  # noqa: BLE001
            return {"unit": full, "error": f"no base body and lift failed: {exc}"[:200]}

    hint = class_hint(full)
    out_dir = CAND / wave / module
    out_dir.mkdir(parents=True, exist_ok=True)
    rows = []
    started = time.time()
    for mode in wanted:
        info = body(full, base_text, mode["name"], class_name=hint.get("class"),
                    slot_count=hint.get("slot_count") or 0)
        text = info.pop("text", "")
        path = out_dir / f"{name}.{mode['name']}.cp"
        path.write_text(text)
        if repair and text.strip():
            work = CAND / wave / ".repair" / f"{module}__{name}.{mode['name']}"
            text, rounds, why = repair_cpp(text, full, compiler, flags, work,
                                           max_rounds=max(1, int(repair_rounds)))
            info["repaired"] = rounds
            if why:
                info["repair_error"] = why[-400:]
            path.write_text(text)
        if not text.strip():
            continue
        t0 = time.time()
        row = _measure(full, path, compiler, flags)
        row.update(info)
        row.update({"path": _rel(path), "sha1": _sha(text), "compiler": compiler,
                    "flags": flags, "cost_s": round(time.time() - t0, 2)})
        row["verdict"] = _verdict(row)
        rows.append(row)
        if row.get("built") and row.get("path"):
            # The factory forgets a variant that loses by one tuple dimension unless it
            # is stored: `acquire` reads cand_store, not cpp_try.  Saving here is what
            # lets the next wave start from the best C++ body instead of the lift.
            try:
                import cand_store  # noqa: PLC0415
                cand_store.save(full, ROOT / row["path"], row.get("compiler") or "",
                                _normalize_flags(row.get("flags")),
                                pct=float(row.get("seq_exact") or 0.0),
                                suffix=Path(row["path"]).suffix or ".cp")
            except Exception:  # noqa: BLE001 - persistence must not stop a search
                pass
    rows.sort(key=_rank, reverse=True)
    best = rows[0] if rows else None
    if best and best.get("built"):
        target = out_dir / f"{name}.best.cp"
        target.write_text((ROOT / best["path"]).read_text(errors="replace"))
        best["best_path"] = _rel(target)
    if record and rows:
        con = connect()
        try:
            now = time.time()
            for row in rows:
                con.execute(
                    "INSERT OR REPLACE INTO cpp_try(unit, mode, sha1, path, compiler, flags, "
                    "built, size_equal, multiset_equal, seq_exact, folded_exact, installable, "
                    "vtables, verdict, cost_s, ts) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                    (full, row["mode"], row.get("sha1") or "", row.get("path") or "",
                     compiler, json.dumps(flags), 1 if row.get("built") else 0,
                     1 if row.get("size_equal") else 0, 1 if row.get("multiset_equal") else 0,
                     row.get("seq_exact"), row.get("folded_exact"),
                     1 if row.get("installable") else 0, row.get("vtables") or 0,
                     (row.get("verdict") or "")[:400], row.get("cost_s") or 0.0, now))
            con.commit()
        finally:
            con.close()
    return {"unit": full, "compiler": compiler, "flags": flags,
            "class_hint": hint, "base": base_path, "rows": rows,
            "best": {k: best.get(k) for k in
                     ("mode", "path", "best_path", "built", "size_equal", "multiset_equal",
                      "seq_exact", "folded_exact", "installable", "vtables", "verdict")}
            if best else None,
            "installable": bool(best and best.get("installable")),
            "cost_s": round(time.time() - started, 2),
            "next": _next(best)}


def _base_body(unit: str) -> tuple[str, str, str | None, list[str]]:
    con = connect()
    try:
        # The BEST body, not the newest: a later wave can regress a unit, and generating
        # C++ from a worse C body measures the regression rather than the rewrite.
        row = con.execute(
            "SELECT path, compiler, flags FROM candidate WHERE unit=? AND path IS NOT NULL "
            "ORDER BY size_equal DESC, multiset_equal DESC, seq_exact DESC, ts DESC "
            "LIMIT 1", (unit,)).fetchone()
        if row and row[0] and (ROOT / row[0]).is_file():
            try:
                row_flags = json.loads(row[2] or "[]")
            except (TypeError, ValueError):
                row_flags = []
            row_flags = _normalize_flags(row_flags)
            return ((ROOT / row[0]).read_text(errors="replace"), row[0],
                    row[1] or None, list(row_flags or []))
    finally:
        con.close()
    try:
        import cand_store  # noqa: PLC0415
        rows = cand_store.get(unit, min_pct=0, limit=1)
        if rows:
            return (rows[0]["src"], f"w_cand_src:{rows[0].get('sha1', '')}",
                    rows[0].get("compiler"), list(rows[0].get("flags") or []))
    except Exception:  # noqa: BLE001
        pass
    return "", "", None, []


def _rank(row: dict) -> tuple:
    return (1 if row.get("size_equal") else 0,
            1 if row.get("multiset_equal") else 0,
            row.get("seq_exact") if row.get("seq_exact") is not None else -1.0,
            row.get("folded_exact") if row.get("folded_exact") is not None else -1.0)


ERROR_HINTS = ("does not match", "undefined identifier", "illegal", "cannot convert",
               "not a member", "syntax error", "is not a", "redefinition", "no match")


def _error_summary(log: str) -> str:
    """The compiler's real diagnostic, not its "User break, cancelled..." epilogue."""
    lines = [l.strip() for l in (log or "").splitlines() if l.strip()]
    for i, line in enumerate(lines):
        if re.match(r"#?\s*Error:", line):
            msg = " ".join(l.lstrip("# ") for l in lines[i + 1:i + 4]
                           if not l.startswith("# ") or True)
            if msg.strip():
                return msg.lstrip("# ").replace("# ", "")[:300]
    for line in lines:
        if any(h in line for h in ERROR_HINTS) and len(line) > 20:
            return line.lstrip("# ")[:300]
    for line in reversed(lines):
        if "User break" in line or line.startswith("#") or set(line) <= set("-"):
            continue
        return line.lstrip("# ")[:300]
    return (log or "does not compile").strip()[-300:]


def _verdict(row: dict) -> str:
    if row.get("installable"):
        return "installable"
    if not row.get("built"):
        return _error_summary(row.get("error") or "does not compile")
    if not row.get("size_equal"):
        size = row.get("size") or {}
        if isinstance(size, dict) and size.get("delta") is not None:
            return (f".text {size.get('cand')} insns vs retail {size.get('retail')} "
                    f"({size.get('delta'):+d})")
    return "; ".join((row.get("not_installable") or [])[:2]) or "size-equal, not exact"


def _next(best: dict | None) -> str:
    if not best:
        return "no C++ body"
    if best.get("installable"):
        return "installable: submit through land_manifest"
    if not best.get("built"):
        return "the generated C++ did not compile: inspect the class/layout it emitted"
    if best.get("vtables") and not best.get("size_equal"):
        return ("vtable calls were rewritten; if the size is still off, the class needs "
                "the real slot signatures (cpp_mangling / vtable_peek)")
    return "size-equal: repair the instruction bag (diff_report / word_repair_propose)"


def batch(wave: str, limit: int = 40, modes: list[str] | None = None,
          pool: int = 0) -> dict:
    """Run the C++ matrix over the open units that dispatch through a real vtable.

    Profiling is cheap (~15 ms), so the pool is every open unit with a candidate row;
    only the two-load (true virtual) units are tried, closest-first, and each cell is
    compared with the tuple the candidate wave recorded.
    """
    con = connect()
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT c.unit, c.size_equal, c.multiset_equal, c.seq_exact, c.folded_exact "
            "FROM candidate c JOIN unit u ON u.module||':'||u.name = c.unit "
            "WHERE c.ts=(SELECT MAX(ts) FROM candidate g WHERE g.unit=c.unit) "
            "AND u.status<>'matched' "
            "ORDER BY (COALESCE(c.seq_exact,0) + COALESCE(c.folded_exact,0)) DESC"
            + (" LIMIT %d" % int(pool) if pool else ""))]
    finally:
        con.close()
    eligible, skipped = [], 0
    for row in rows:
        try:
            prof = profile(row["unit"])
        except Exception as exc:  # noqa: BLE001
            skipped += 1
            continue
        if prof["two_load"] and prof["vtable_calls"]:
            row["slots"] = prof["vtable_calls"]
            eligible.append(row)
        else:
            skipped += 1
    moved, errors = [], []
    for row in eligible:
        if len(moved) >= int(limit):
            break
        unit = row["unit"]
        print(json.dumps({"i": len(moved) + 1, "unit": unit, "slots": row["slots"]}),
              flush=True)
        try:
            out = matrix(unit, modes=modes, wave=f"cpp-{wave}")
        except Exception as exc:  # noqa: BLE001
            errors.append({"unit": unit, "error": f"{type(exc).__name__}: {exc}"[:200]})
            continue
        best = out.get("best") or {}
        if not best.get("built"):
            errors.append({"unit": unit, "error": (best.get("verdict") or "no body")[:200]})
            continue
        old = (row["size_equal"] or 0, row["multiset_equal"] or 0,
               row["seq_exact"] if row["seq_exact"] is not None else -1.0,
               row["folded_exact"] if row["folded_exact"] is not None else -1.0)
        new = (1 if best.get("size_equal") else 0,
               1 if best.get("multiset_equal") else 0,
               best.get("seq_exact") if best.get("seq_exact") is not None else -1.0,
               best.get("folded_exact") if best.get("folded_exact") is not None else -1.0)
        moved.append({"unit": unit, "mode": best.get("mode"), "improved": new > old,
                      "old": list(old), "new": list(new),
                      "delta_seq": round((new[2] or 0) - (old[2] or 0), 2),
                      "vtables": best.get("vtables"),
                      "path": best.get("best_path") or best.get("path")})
    improved = [r for r in moved if r["improved"]]
    improved.sort(key=lambda r: -r["delta_seq"])
    return {"wave": wave, "pool": len(rows), "eligible": len(eligible),
            "skipped_no_vtable": skipped, "tried": len(moved),
            "improved": len(improved), "errors": errors,
            "rows": improved + [r for r in moved if not r["improved"]],
            "note": "improved compares the best C++ cell with the candidate wave's tuple"}


# --------------------------------------------------------------------------- selftest

def self_test() -> int:
    """The rewrite is the whole tool; prove it on m2c's exact spellings."""
    failures = []
    base = (
        '#include "types.h"\n\n'
        "void fn_1(u32 arg0) {\n"
        "    u32 *o = M2C_FIELD(arg0, u32 **, 0x6C);\n"
        "    M2C_FIELD(*o, M2C_UNK (**)(void **), 0x2C)(o);\n"
        "    M2C_FIELD(*arg0, M2C_UNK (**)(void **), 0x2C)(arg0);\n"
        "    M2C_FIELD(M2C_FIELD(o, void **, 0), M2C_UNK (**)(u32), 0x18)(1);\n"
        "    M2C_FIELD(lbl_1, M2C_UNK (**)(void *, s32), 0x18)(arg0, 1);\n"
        "    M2C_FIELD(arg0, s32 *, 0x34) = 1;\n"
        "}\n"
    )
    text, decls = rewrite_virtual_calls(base)
    # The slot-9 call passes the object as its first argument, which a member call
    # supplies as `this`: the parameter must be dropped, not declared.
    if decls != {4: {"ret": "M2C_UNK", "params": "u32"},
                 9: {"ret": "M2C_UNK", "params": ""}}:
        failures.append(f"slot/declaration detection: {decls}")
    if "((CUnit *)(arg0))->v9(" not in text:
        failures.append("the parameter dereference was not rewritten")
    if "lbl_1" in text and "->v" in text.split("lbl_1")[1][:80]:
        failures.append("a plain function-pointer member was rewritten as virtual")
    if "M2C_FIELD(*o," not in text:
        failures.append("a local holding the vtable was rewritten as a virtual call")
    cls = class_text({4: {"ret": "M2C_UNK", "params": "u32"},
                      9: {"ret": "M2C_UNK", "params": ""}})
    for slot in range(10):
        if f"v{slot}(" not in cls:
            failures.append(f"placeholder slot v{slot} missing; offsets would shift")
    if "virtual M2C_UNK v9();" not in cls:
        failures.append("the called slot did not get its signature")
    _, layout = layout_text(text, "arg0")
    # Both 0x6C and 0x34 are arg0 fields; the struct must contain both or the offsets
    # after the first one shift.
    if layout.get("fields") != 2:
        failures.append(f"layout fields: {layout}")
    if "f34" not in layout.get("struct", ""):
        failures.append("the field offset was not materialised")
    # Type inference: the macro dereferences its type, so `u32 *` is a u32 value.
    cases = {"M2C_FIELD(x, u32 *, 4)": "M2C_UNK",
             "M2C_FIELD(x, void **, 4)": "void *",
             "M2C_FIELD(x, f32 *, 4)": "f32",
             "(u8 *) p": "void *",
             "((CObj *)(x))->f04": "void *",
             "0x10": "M2C_UNK"}
    for expr, want in cases.items():
        got = _arg_type(expr)
        if got != want:
            failures.append(f"_arg_type({expr!r}) = {got}, want {want}")
    wrapped = _cpp_guard(base)
    if 'extern "C"' not in wrapped:
        failures.append("extern \"C\" wrapper missing (the symbol would mangle)")
    print(json.dumps({"self_test": "fail" if failures else "ok", "failures": failures},
                     indent=1))
    return 1 if failures else 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("unit", nargs="?")
    ap.add_argument("--modes")
    ap.add_argument("--wave", default="cpp")
    ap.add_argument("--batch", metavar="WAVE")
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--profile", action="store_true")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        return self_test()
    modes = [m for m in (a.modes or "").split(",") if m] or None
    if a.batch:
        print(json.dumps(batch(a.batch, limit=a.limit, modes=modes), indent=1, default=str))
        return 0
    if not a.unit:
        ap.error("a unit, --batch WAVE or --self-test is required")
    if a.profile:
        print(json.dumps(profile(a.unit), indent=1, default=str))
        return 0
    out = matrix(a.unit, modes=modes, wave=a.wave)
    print(json.dumps(out, indent=1, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
