#!/usr/bin/env python3
"""Mechanical repair of Ghidra's exported C so it is a scorable translation unit.

Ghidra's decompiler is the other half of the m2c attempt: it recovers types and
control flow, and it reconstructs small-data accesses as arithmetic on the
unaffected base registers r13 (`_SDA_BASE_`) and r2 (`_SDA2_BASE_`) because a
raw-binary import gives it no global at all.  Both bases are fixed for the
retail image and can be solved from any function that the split renders as
`@sda21(r0)`; with them, `unaff_r13 + -0x755e` is `lbl_80385BC2`, which is what
the relocation in the retail object actually says.  Every rule here is
address-driven, so it is exact rather than a guess.

Rules, in the order they are applied:

    sda-deref    *(T *)(unaff_r13 + K)      -> *(T *)((u8 *)&SYM + OFF)
    sda-bare     (unaff_r13 + K)            -> ((u8 *)&SYM + OFF)
    dat-ref      &DAT_xxxxxxxx              -> &SYM / (T *)((u8 *)&SYM + OFF)
    dat-bare     DAT_xxxxxxxx               -> *(T *)&SYM / *(T *)((u8 *)&SYM + OFF)
    fun-call     FUN_xxxxxxxx(              -> project symbol at that address
    type-name    undefined4/uint3/code      -> u32/u32/void (*)()
    warning      Ghidra's /* WARNING: ... */ comments are dropped

Data symbols resolve to the *enclosing* split object, so a Ghidra global that
sits 0x290 bytes into `lbl_80299748` becomes `(u8 *)&lbl_80299748 + 0x290`, not a
fabricated label: the retail relocation names the object, and an offset into it
is the only spelling that reproduces the relocation.

Nothing here installs or scores; `gh2_atlas.py` drives it.
"""
from __future__ import annotations

import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

# _SDA_BASE_ / _SDA2_BASE_ of the retail main image, solved from the split:
#   fn_80015E80  sth r0, lbl_80385BC2@sda21   Ghidra: unaff_r13 + -0x755e
#                0x80385BC2 + 0x755E = 0x8038D120
#   fn_8001D4F8  lfs f0, lbl_80386EC8@sda21   Ghidra: unaff_r2  + -0x7d58
#                0x80386EC8 + 0x7D58 = 0x8038EC20
SDA_BASE = 0x8038D120
SDA2_BASE = 0x8038EC20
SDAB = {"unaff_r13": SDA_BASE, "unaff_r2": SDA2_BASE}

SYMBOLS = ROOT / "config" / "GF7E01" / "symbols.txt"
SYM_RE = re.compile(r"^(\S+)\s*=\s*(\.\w+):(0x[0-9A-Fa-f]+);\s*//\s*(.*)$")
SIZE_RE = re.compile(r"size:(0x[0-9A-Fa-f]+)")
TYPE_RE = re.compile(r"type:(\w+)")
DATA_RE = re.compile(r"data:(\w+)")
_NAME_CACHE: dict[str, str] | None = None

# Ghidra's C spelling -> the project's spelling (include/types.h).
TYPE_MAP = {
    "undefined8": "u64",
    "undefined4": "u32",
    "undefined2": "u16",
    "undefined1": "u8",
    "undefined": "u8",
    "uint3": "u32",
    "int3": "s32",
    "code": "code_t",
    "ulonglong": "u64",
    "longlong": "s64",
    "ulong": "u32",
    "ushort": "u16",
    "uchar": "u8",
    "uint": "u32",
    "byte": "u8",
    "ushort3": "u16",
    "wword": "u32",
}

_OBJ_CACHE: list[dict] | None = None


def sanitize(name: str) -> str:
    """dtk's local labels (`@267`, `resetFuncRegistered$145`) are not C identifiers.

    mwcc rejects `$` outright, so a reference has to be spelled with a legal
    name.  The instruction stream is unaffected (the address is still a
    relocation), which is why these units still measure; only the relocation
    symbol differs, and that is recorded as a non-closeable.
    """
    return re.sub(r"[^0-9A-Za-z_]", "_", name)


def _load_objects() -> list[dict]:
    """Every labelled, non-function object, sorted by address."""
    global _OBJ_CACHE
    if _OBJ_CACHE is not None:
        return _OBJ_CACHE
    objs = []
    for line in SYMBOLS.read_text(errors="replace").splitlines():
        m = SYM_RE.match(line)
        if not m:
            continue
        name, section, addr, rest = m.groups()
        kind = (TYPE_RE.search(rest) or [None, ""])[1]
        if kind == "function":
            continue
        size = int((SIZE_RE.search(rest) or [None, "0x0"])[1], 16)
        objs.append({"addr": int(addr, 16), "name": sanitize(name), "size": size,
                     "section": section, "data": (DATA_RE.search(rest) or [None, ""])[1]})
    objs.sort(key=lambda o: o["addr"])
    _OBJ_CACHE = objs
    return objs


DATA_TYPE = {"float": "f32", "double": "f64", "byte": "u8",
             "2byte": "u16", "4byte": "u32", "string": "u8[]"}


def hint_type(name: str) -> str | None:
    """The width the split's own comment states for an object, if it says."""
    global _NAME_CACHE
    if _NAME_CACHE is None:
        _NAME_CACHE = {o["name"]: DATA_TYPE.get(o["data"], "u32")
                       for o in _load_objects()}
    return _NAME_CACHE.get(name)


def resolve(addr: int) -> tuple[str, int] | None:
    """address -> (enclosing split object, byte offset into it)."""
    objs = _load_objects()
    lo, hi = 0, len(objs) - 1
    best = None
    while lo <= hi:
        mid = (lo + hi) // 2
        o = objs[mid]
        if o["addr"] <= addr:
            best = o
            lo = mid + 1
        else:
            hi = mid - 1
    if best is None:
        return None
    if best["addr"] == addr:
        return best["name"], 0
    if best["size"] and addr < best["addr"] + best["size"]:
        return best["name"], addr - best["addr"]
    return None


def sda_resolve(base: int, off: int) -> tuple[str, int] | None:
    return resolve(base + off)


CONST = r"(?:-?0x[0-9a-fA-F]+|-?\d+)"

SDA_DEREF = re.compile(r"\*\s*\(\s*([A-Za-z_][\w ]*\*)\s*\)\s*\(\s*(unaff_r(?:13|2))\s*\+\s*(" + CONST + r")\s*\)")
SDA_BARE = re.compile(r"\(\s*(unaff_r(?:13|2))\s*\+\s*(" + CONST + r")\s*\)")
DAT_ADDR = re.compile(r"\b(_?DAT_([0-9a-fA-F]{8}))\b")
FUN_ADDR = re.compile(r"\b(FUN_([0-9a-fA-F]{8}))\b")
NAMED_ADDR = re.compile(r"\b([A-Za-z_]\w*_([0-9a-fA-F]{8}))\b")
FOLD_T = (r"(u8|u16|u32|u64|s8|s16|s32|s64|int|uint|short|ushort|char|uchar"
          r"|long|ulong|float|double)")
FOLD = re.compile(r"\*\s*\(\s*" + FOLD_T + r"\s*\*\s*\)\s*\(\s*\(u8 \*\)\s*&\s*(\w+)\s*\)")
FOLD_BARE = re.compile(r"\*\s*\(\s*" + FOLD_T + r"\s*\*\s*\)\s*\(u8 \*\)\s*&\s*(\w+)\b")

WIDTH = {"u8": 1, "s8": 1, "char": 1, "uchar": 1,
         "u16": 2, "s16": 2, "short": 2, "ushort": 2,
         "u32": 4, "s32": 4, "int": 4, "uint": 4, "long": 4, "ulong": 4,
         "float": 4, "f32": 4,
         "u64": 8, "s64": 8, "double": 8, "f64": 8}
IDX = r"(?:\*\([^()]*\)\s*\([^()]*\)|\w+)"
DISP_INDEX = re.compile(
    r"\*\s*\(\s*(?P<t>u8|u16|u32|u64|s8|s16|s32|s64|int|uint|short|ushort|char|uchar|long|ulong|float|double|f32|f64)"
    r"\s*\*\s*\)\s*\(\s*(?P<base>[^()]*(?:\([^()]*\)[^()]*)*?)\s*\+\s*(?P<idx>" + IDX +
    r")\s*\*\s*(?P<scale>\d+)\s*\)")
DISP_INDEX2 = re.compile(
    r"\*\s*\(\s*(?P<t>u8|u16|u32|u64|s8|s16|s32|s64|int|uint|short|ushort|char|uchar|long|ulong|float|double|f32|f64)"
    r"\s*\*\s*\)\s*\(\s*(?P<base>[^()]*(?:\([^()]*\)[^()]*)*?)\s*\+\s*(?P<idx>" + IDX +
    r")\s*\*\s*(?P<scale>\d+)\s*\+\s*(?P<k>[0-9a-fA-Fx]+)\s*\)")
NEG_CMP = re.compile(r"-1\s*<\s*(\(?[\w\[\]. \t+*()-]{1,60}?\)?)\s*(?=[&|;)]|$)")
WARN = re.compile(r"/\* WARNING:.*?\*/\s*", re.S)


def _cast_pointee(t: str) -> str:
    """`undefined2 *` -> `u16`; `void (*)() *` stays as a pointer size."""
    t = t.strip()
    inner = t[:-1].strip()
    for g, p in TYPE_MAP.items():
        inner = re.sub(rf"\b{g}\b", p, inner)
    return inner


class Repair:
    """One function body -> (body text, declarations it needs)."""

    def __init__(self, body: str, func_names: dict[int, str]):
        self.body = WARN.sub("", body)
        self.func_names = func_names
        self.decls: dict[str, str] = {}
        self.rules: dict[str, int] = {}
        self.fold = os.environ.get("GH2_FOLD", "1") != "0"

    def hit(self, rule: str, n: int = 1) -> None:
        self.rules[rule] = self.rules.get(rule, 0) + n

    # -- small data -----------------------------------------------------
    def _sda(self) -> None:
        def deref(m: re.Match) -> str:
            base, off = SDAB[m.group(2)], int(m.group(3), 0)
            r = sda_resolve(base, off)
            if not r:
                return m.group(0)
            name, delta = r
            self.decls[name] = hint_type(name) or "u8"   # address-only use
            self.hit("sda-deref")
            addr = f"(u8 *)&{name}" + (f" + 0x{delta:x}" if delta else "")
            return f"*({m.group(1)}){addr}"

        self.body = SDA_DEREF.sub(deref, self.body)

        def bare(m: re.Match) -> str:
            base, off = SDAB[m.group(1)], int(m.group(2), 0)
            r = sda_resolve(base, off)
            if not r:
                return m.group(0)
            name, delta = r
            self.decls[name] = hint_type(name) or "u8"
            self.hit("sda-bare")
            return f"((u8 *)&{name}" + (f" + 0x{delta:x}" if delta else "") + ")"

        self.body = SDA_BARE.sub(bare, self.body)

    # -- data globals ----------------------------------------------------
    def _dat_type(self, tok: str, name: str) -> str:
        """Width Ghidra's global is used at: first explicit cast wins."""
        m = re.search(rf"\*\s*\(\s*([A-Za-z_][\w ]*\*)\s*\)\s*&?{tok}\b", self.body)
        if m:
            return _cast_pointee(m.group(1))
        return hint_type(name) or "u32"

    def _dat(self) -> None:
        def ref(m: re.Match) -> str:
            tok, hexs = m.group(1), m.group(2)
            addr = int(hexs, 16)
            r = resolve(addr)
            if not r:
                # No split object owns the address: a hardware register
                # (0xCC00xxxx) or an unlabelled absolute.  There is no symbol
                # in the retail relocation either, so the honest spelling is
                # the literal address, which also keeps the immediate exact.
                self.hit("dat-abs")
                return f"({self._dat_type(tok, '')} *)0x{hexs.upper()}"
            name, delta = r
            ty = self._dat_type(tok, name)
            self.decls.setdefault(name, ty)
            self.hit("dat-ref")
            if delta:
                return f"({ty} *)((u8 *)&{name} + 0x{delta:x})"
            return f"&{name}"

        # `&DAT_x` first: the address, not the value.
        self.body = re.sub(r"&\s*" + DAT_ADDR.pattern, ref, self.body)

        def bare(m: re.Match) -> str:
            tok, hexs = m.group(1), m.group(2)
            r = resolve(int(hexs, 16))
            if not r:
                self.hit("dat-abs")
                return f"*({self._dat_type(tok, '')} *)0x{hexs.upper()}"
            name, delta = r
            ty = self._dat_type(tok, name)
            self.decls.setdefault(name, ty)
            self.hit("dat-bare")
            if delta:
                return f"*({ty} *)((u8 *)&{name} + 0x{delta:x})"
            return f"*({ty} *)&{name}"

        self.body = DAT_ADDR.sub(bare, self.body)

    # -- callees ---------------------------------------------------------
    def _fun(self) -> None:
        def sub(m: re.Match) -> str:
            tok, hexs = m.group(1), m.group(2)
            name = self.func_names.get(int(hexs, 16))
            if not name:
                return tok
            self.hit("fun-call")
            return name

        self.body = FUN_ADDR.sub(sub, self.body)

    # -- Ghidra's invented data names ------------------------------------
    def _named_addr(self) -> None:
        """`s_Devkit_set_to____ld_8021c5b0` carries its own address.

        Ghidra names an anonymous datum from its contents plus the address when
        it has no symbol; the split sometimes has no label either, but the
        address still names the enclosing object, which is what the retail
        relocation uses.
        """
        def sub(m: re.Match) -> str:
            tok, hexs = m.group(1), m.group(2)
            r = resolve(int(hexs, 16))
            if not r:
                return tok
            name, delta = r
            if name == tok:
                return tok
            self.decls.setdefault(name, hint_type(name) or "u8")
            self.hit("named-addr")
            return f"((u8 *)&{name}" + (f" + 0x{delta:x}" if delta else "") + ")"

        self.body = NAMED_ADDR.sub(sub, self.body)

    # -- displacement addressing -----------------------------------------
    def _disp_index(self) -> None:
        """`*(T *)(base + K + i * sizeof(T))` -> `((T *)(base + K))[i]`.

        mwcc will not fold the constant into a store displacement while the
        whole address is one integer sum: it materialises `i*4 + K` and uses an
        indexed store (`stwx`).  Writing the constant as part of the base and
        the index as an array subscript produces retail's `add` +
        `stw rX,K(r3)` instead.  The address is identical; only the spelling of
        the same expression changes.
        """
        def sub(m: re.Match) -> str:
            ty, base, idx, scale = (m.group(g) for g in ("t", "base", "idx", "scale"))
            if WIDTH.get(ty) != int(scale):
                return m.group(0)
            self.hit("disp-index")
            return f"(({ty} *)({base}))[{idx}]"

        self.body = DISP_INDEX.sub(sub, self.body)

        def sub2(m: re.Match) -> str:
            ty, base, idx, scale, k = (m.group(g) for g in ("t", "base", "idx", "scale", "k"))
            if WIDTH.get(ty) != int(scale):
                return m.group(0)
            self.hit("disp-index2")
            return f"(({ty} *)({base} + {k}))[{idx}]"

        self.body = DISP_INDEX2.sub(sub2, self.body)

    # -- comparison spelling ---------------------------------------------
    def _cmp(self) -> None:
        """`-1 < x` -> `0 <= x`: the same test, but the compare retail emits.

        Ghidra normalises `if (x >= 0)` into `if (-1 < x)`; mwcc then compares
        against -1 (`cmpwi r3,-1`) where the retail object compares against 0
        (`cmpwi r3,0`).  Both branches are right; only one is the retail byte.
        """
        def neg(m: re.Match) -> str:
            self.hit("neg-cmp")
            return f"0 <= {m.group(1).strip()}"

        before = self.body
        self.body = NEG_CMP.sub(neg, self.body)
        if self.body == before:
            self.body = before

    # -- redundant access casts ------------------------------------------
    def _fold(self) -> None:
        """`*(int *)(u8 *)&lbl` where `lbl` is a 4-byte object -> `lbl`.

        Ghidra re-types every access from its own inference, so a signed compare
        on an unsigned global comes out as `cmpwi` where retail has `cmplwi`.
        When the access is the whole object, the split's own declaration is the
        better type: dropping the cast restores the unsigned comparison and is
        bit-identical for every other use.
        """
        width = {"u8": 8, "s8": 8, "char": 8, "uchar": 8,
                 "u16": 16, "s16": 16, "short": 16, "ushort": 16,
                 "u32": 32, "s32": 32, "int": 32, "uint": 32,
                 "long": 32, "ulong": 32,
                 "u64": 64, "s64": 64, "float": 32, "double": 64, "f32": 32, "f64": 64}

        def sub(m: re.Match) -> str:
            ty, name = m.group(1), m.group(2)
            decl = hint_type(name)
            if not decl or decl.endswith("[]"):
                return m.group(0)
            if width.get(ty) != width.get(decl):
                return m.group(0)
            self.hit("deref-fold")
            return name

        self.body = FOLD.sub(sub, self.body)
        self.body = FOLD_BARE.sub(sub, self.body)

    # -- spelling --------------------------------------------------------
    def _types(self) -> None:
        before = self.body
        for g, p in TYPE_MAP.items():
            self.body = re.sub(rf"\b{g}\b", p, self.body)
        if self.body != before:
            self.hit("type-name")

    def run(self) -> tuple[str, dict[str, str]]:
        self._sda()
        self._dat()
        self._named_addr()
        self._fun()
        if self.fold:
            self._fold()
            self._disp_index()
            self._cmp()
        self._types()
        return self.body, self.decls


def decl_lines(decls: dict[str, str]) -> list[str]:
    """Emit the extern block; `u8[]` means "array of" and moves the brackets."""
    out = []
    for name, ty in sorted(decls.items()):
        if ty.endswith("[]"):
            out.append(f"extern {ty[:-2]} {name}[];")
        elif ty == "@fn":
            out.append(f"extern u32 {name}();")
        else:
            out.append(f"extern {ty} {name};")
    return out


def try_recover_sda(probe: list[tuple[int, int, str]]) -> dict[str, int]:
    """Self-check: for (base, off, expected-symbol) triples, report mismatches.

    The two bases are constants of the retail image.  If a future re-split moves
    .sdata, this is the loud failure that says so instead of a silent wave of
    bodies that reference the wrong globals.
    """
    bad = []
    for base, off, want in probe:
        r = resolve(base + off)
        if not r or r[0] != want:
            bad.append((hex(base + off), want, r))
    return {"checked": len(probe), "bad": bad}


def main(argv: list[str]) -> int:
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--file", help="a gh2-lifted .c to rewrite in place")
    ap.add_argument("--verify", action="store_true")
    a = ap.parse_args(argv)
    if a.verify:
        print(try_recover_sda([
            (SDA_BASE, -0x755E, "lbl_80385BC2"),
            (SDA2_BASE, -0x7D58, "lbl_80386EC8"),
            (SDA2_BASE, -0x7D70, "lbl_80386EB0"),
        ]))
        return 0
    if a.file:
        p = Path(a.file)
        r = Repair(p.read_text(), {})
        body, decls = r.run()
        p.write_text(body + "\n" + decls + "\n")
        print(r.rules)
        return 0
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
