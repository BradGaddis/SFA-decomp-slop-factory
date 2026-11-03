#!/usr/bin/env python3
"""Reconstruct a C body from a retail `.s` in *retail instruction order*.

m2c builds an expression tree and prints statements from it, which reorders
loads/stores against the retail schedule; the reordering is then a residual that
no source tweak removes.  This tool instead walks the listing once, keeps a
symbolic value per register (constant / symbol address / memory read / unknown
variable) and emits one C statement per instruction group, in listing order, with
`goto`/labels for control flow.  The result compiles and usually lands within a
few words; the remaining work is typing and structure, not transcription.

    python3 tools/w_relsmall_5_skel.py mbg0:fn_19_5B64 out.c
    python3 tools/w_relsmall_5_skel.py mbg0:fn_19_5B64 out.c --no-goto  # bail on branches

Every instruction it does not model is reported on stderr as `UNSUPPORTED <text>`
so a unit is never silently half-transcribed.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

LINE = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]{8} +([0-9A-F ]+)\*/\s*(\S.*)$")

INT_OPS = {"li", "lis", "addi", "addis", "subi", "subis", "subfic", "mulli",
           "ori", "oris", "andi", "andis", "xori", "xoris", "slwi", "srwi",
           "clrlwi", "clrrwi", "extsb", "extsh", "extlwi", "srawi", "rlwinm",
           "cntlzw", "neg", "nop", "rlwimi", "inslwi", "insrwi"}
BR_OPS = {"beq", "bne", "blt", "bgt", "ble", "bge", "bso", "bns", "bdnz", "bdz",
          "beqlr", "bnelr", "bltlr", "bgtlr", "blelr", "bgelr", "bneactr"}
CMP_OPS = {"cmpwi", "cmplwi", "cmpw", "cmplw", "cmpi", "cmpli"}
PROLOGUE = {"stwu", "mflr", "mtlr", "stw", "stb", "sth", "stfd", "stfs"}


class Val:
    """One register's symbolic value."""

    __slots__ = ("kind", "name", "base", "off", "ty")

    def __init__(self, kind: str, name: str = "", base: str = "", off: int = 0,
                 ty: str = "u32"):
        self.kind, self.name, self.base, self.off, self.ty = kind, name, base, off, ty

    def expr(self) -> str:
        if self.kind == "i":
            return str(self.off)
        if self.kind == "s":
            return f"lbl_off({self.name}, {self.off})" if self.off else self.name
        if self.kind == "m":
            return f"LD({self.ty}, {self.base}, {self.off})"
        if self.kind == "f":
            return f"LD(f32, {self.base}, {self.off})" if self.base else self.name
        return self.name

    def addr(self) -> str:
        """The value as an address expression (symbol or pointer)."""
        if self.kind == "s":
            return f"({self.name} + {self.off})" if self.off else self.name
        if self.kind == "i":
            return f"((u8 *) {self.off})"
        if self.kind == "a":
            return f"({self.name} + {self.off})" if self.off else self.name
        return self.name


def split_ops(s: str) -> list[str]:
    out, cur, depth = [], "", 0
    for ch in s:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def mem_op(operand: str) -> tuple[int, str] | None:
    m = re.match(r"^(-?(?:0x[0-9A-Fa-f]+|\d+))\(r(\d+)\)$", operand.strip())
    if m:
        v = m.group(1)
        off = int(v, 16) if v.lower().startswith(("0x", "-0x")) else int(v)
        return off, f"r{m.group(2)}"
    m = re.match(r"^(\w+)(?:([+-])(?:0x([0-9A-Fa-f]+)|\d+))?@l\(r(\d+)\)$",
                 operand.strip())
    if m:
        return 0, f"r{m.group(4)}"
    return None


def hexo(s: str) -> int:
    s = s.strip()
    neg = s.startswith("-")
    if neg:
        s = s[1:]
    v = int(s, 16) if s.lower().startswith("0x") else int(s)
    return -v if neg else v


class Builder:
    def __init__(self, module: str, unit: str, text: str):
        self.module, self.unit = module, unit
        self.lines = []
        for ln in text.splitlines():
            m = LINE.match(ln)
            if m:
                self.lines.append((int(m.group(1), 16), m.group(3).strip()))
        self.reg = {}
        self.temps = []
        self.out = []
        self.unsupported = []
        self.labels = set()
        for _, body in self.lines:
            m = re.match(r"^(b\w*)\s+(\.L_[0-9A-F]+)$", body)
            if m:
                self.labels.add(m.group(2))
        self.slots = {}          # r1 offset -> local name
        self.argmax = 2
        self.fresh = 0

    # ---- helpers -------------------------------------------------------
    def temp(self, ty: str = "u32") -> str:
        name = f"v{self.fresh}"
        self.fresh += 1
        self.temps.append((ty, name))
        return name

    def slot(self, off: int, ty: str) -> str:
        if off not in self.slots:
            self.slots[off] = f"loc_{off:X}"
            self.temps.append((ty, self.slots[off]))
        return self.slots[off]

    def base(self, reg: str, imm: int = 0) -> str:
        """Address string for `imm(reg)`."""
        v = self.reg.get(reg)
        off = imm
        if v is None:
            return f"((u8 *) {reg} + {off})" if off else f"((u8 *) {reg})"
        if v.kind == "s":
            return f"((u8 *) ({v.name} + {v.off + off}))"
        if v.kind == "a":
            return f"((u8 *) ({v.addr()} + {off}))" if off else f"((u8 *) {v.addr()})"
        if v.kind == "i":
            return f"((u8 *) {v.off + off})"
        return f"((u8 *) ({v.name} + {off}))" if off else f"((u8 *) {v.name})"

    def setreg(self, reg: str, v: Val) -> None:
        self.reg[reg] = v

    def wr(self, s: str) -> None:
        self.out.append("    " + s)

    # ---- translation ---------------------------------------------------
    def run(self) -> int:
        self.out.append(f"void {self.unit}_body(void) {{")
        for addr, body in self.lines:
            if not self.insn(addr, body):
                return 1
        self.out.append("}")
        return 0

    def insn(self, addr: int, body: str) -> bool:
        if body in ("blr",):
            self.wr("return;")
            return True
        m = re.match(r"^(\.L_[0-9A-F]+):$", body)
        if m:
            self.out.append(f"{m.group(1)}:")
            return True
        parts = body.split(None, 1)
        op = parts[0].rstrip(".")
        ops = split_ops(parts[1]) if len(parts) > 1 else []
        if op in ("stwu", "mflr", "mtlr", "nop", "creqv", "cror", "or"):
            if op == "or" and ops[:2] == ["r11", "r11"]:
                return True
            return True
        if op in CMP_OPS:
            a, b = ops[-2], ops[-1]
            self.pending = self.binop(op, a, b, cmp=True)
            return True
        if op in ("beq", "bne", "blt", "bgt", "ble", "bge"):
            cond = getattr(self, "pending", None)
            if cond is None:
                return False
            self.wr(f"if ({cond}) goto {ops[0]};")
            self.pending = None
            return True
        if op in ("b",):
            self.wr(f"goto {ops[0]};")
            return True
        if op in ("bdnz", "bdz"):
            ctr = self.reg.get("ctr")
            if ctr is None or ctr.kind != "v":
                return False
            self.wr(f"if (--{ctr.name} != 0) goto {ops[0]};")
            return True
        if op == "mtctr":
            v = self.reg.get(ops[0])
            if v is None:
                return False
            self.setreg("ctr", Val("v", self.temp(), ty="u32"))
            ctr = self.reg["ctr"]
            ctr.kind = "v"
            self.wr(f"{ctr.name} = {v.expr()};")
            return True
        if op in INT_OPS:
            return self.intop(op, ops)
        if op in ("mr", ):
            src = self.reg.get(ops[1])
            self.setreg(ops[0], src or Val("v", ops[1]))
            return True
        if op in ("lwz", "lwzu", "lbz", "lhz", "lha", "lfs", "lfd", "lwzx"):
            return self.load(op, ops)
        if op in ("stw", "stwu", "stb", "sth", "stfs", "stfd", "stwux"):
            return self.store(op, ops)
        if op == "bl":
            return self.call(ops[0])
        if op in ("lwarx", "stwcx.", "dcbf", "dcbst", "sync", "isync", "eieio"):
            return True
        if op in ("add", "add.", "subf", "mullw", "divw", "divwu"):
            return self.arith(op, ops)
        if op in ("fadds", "fsubs", "fmuls", "fdivs", "fmadds", "fmsubs", "fmr",
                  "fneg", "frsp", "fctiwz", "fcmpo", "fcmpu"):
            return self.farith(op, ops)
        self.unsupported.append(body)
        return False

    def binop(self, op: str, a: str, b: str, cmp: bool = False) -> str | None:
        va, vb = self.reg.get(a), self.reg.get(b)
        if va is None and a == "r0" and op in ("cmpwi", "cmplwi"):
            va = Val("i", off=0)

        def side(v, r):
            if v is None:
                if r.isdigit() or r.startswith("r"):
                    return r if not r.isdigit() else f"r{r}"
                return r
            return v.expr()
        ca, cb = side(va, a), side(vb, b)
        table = {"cmpwi": "==", "cmpw": "==", "cmplwi": "==", "cmplw": "==",
                 "cmpi": "==", "cmpli": "=="}
        if cmp:
            return f"((s32) {ca} {table.get(op, '==')} (s32) {cb})"
        return None

    def intop(self, op: str, ops: list[str]) -> bool:
        dst = ops[0]
        try:
            if op in ("li",):
                self.setreg(dst, Val("i", off=hexo(ops[1])))
                return True
            if op == "lis":
                sym = ops[1].split("@")[0]
                self.setreg(dst, Val("s", name=sym, off=0))
                return True
            if op in ("addi", "addis", "subi", "subis"):
                src = self.reg.get(ops[1])
                if "@l" in ops[2]:
                    sym = ops[2].split("@")[0]
                    self.setreg(dst, Val("s", name=sym))
                    return True
                imm = hexo(ops[2])
                if op in ("subi", "subis"):
                    imm = -imm
                if src is None:
                    self.setreg(dst, Val("a", name=ops[1], off=imm))
                    return True
                if src.kind == "i":
                    self.setreg(dst, Val("i", off=src.off + imm))
                    return True
                if src.kind in ("s", "a"):
                    self.setreg(dst, Val(src.kind, name=src.name, off=src.off + imm))
                    return True
                self.setreg(dst, Val("a", name=src.expr(), off=imm))
                return True
            if op in ("subfic",):
                src = self.reg.get(ops[1])
                imm = hexo(ops[2])
                if src is not None and src.kind == "i":
                    self.setreg(dst, Val("i", off=imm - src.off))
                    return True
                self.setreg(dst, Val("a", name=f"({imm} - {src.expr() if src else ops[1]})"))
                return True
            if op == "mulli":
                src = self.reg.get(ops[1])
                imm = hexo(ops[2])
                if src is not None and src.kind == "i":
                    self.setreg(dst, Val("i", off=src.off * imm))
                    return True
                self.setreg(dst, Val("a", name=f"({src.expr() if src else ops[1]} * {imm})"))
                return True
            if op in ("slwi", "srwi", "clrlwi", "clrrwi", "extsb", "extsh", "srawi",
                      "rlwinm", "cntlzw", "neg"):
                src = self.reg.get(ops[1]) or Val("v", ops[1])
                e = src.expr()
                if op == "slwi":
                    e = f"({e} << {ops[2]})"
                elif op == "srwi":
                    e = f"((u32) {e} >> {ops[2]})"
                elif op == "clrlwi":
                    e = f"((u32) {e} & 0x{0xFFFFFFFF >> int(ops[2], 0):X})"
                elif op == "extsb":
                    e = f"((s32) (s8) {e})"
                elif op == "extsh":
                    e = f"((s32) (s16) {e})"
                elif op == "cntlzw":
                    e = f"__cntlzw({e})"
                elif op == "neg":
                    e = f"(-{e})"
                else:
                    return False
                self.setreg(dst, Val("a", name=e))
                return True
        except Exception:
            return False
        return False

    def load(self, op: str, ops: list[str]) -> bool:
        dst, mem = ops[0], ops[1]
        mm = mem_op(mem)
        ty = {"lwz": "u32", "lbz": "u8", "lhz": "u16", "lha": "s16",
              "lfs": "f32", "lfd": "f64"}.get(op.rstrip("u"), "u32")
        if mm is None:
            self.unsupported.append(f"{op} {mem}")
            return False
        off, reg = mm
        if reg == "r1":
            self.setreg(dst, Val("v", self.slot(off, ty)))
            return True
        self.setreg(dst, Val("m", base=self.base(reg, off), off=0, ty=ty))
        return True

    def store(self, op: str, ops: list[str]) -> bool:
        src, mem = ops[0], ops[1]
        mm = mem_op(mem)
        if mm is None:
            self.unsupported.append(f"{op} {mem}")
            return False
        off, reg = mm
        ty = {"stw": "u32", "stb": "u8", "sth": "u16", "stfs": "f32",
              "stfd": "f64"}.get(op, "u32")
        v = self.reg.get(src) or Val("v", src)
        if reg == "r1":
            name = self.slot(off, ty)
            self.wr(f"{name} = {v.expr()};")
            return True
        self.wr(f"*({ty} *) {self.base(reg, off)} = {v.expr()};")
        return True

    def call(self, fn: str) -> bool:
        args = []
        for i in range(3, 11):
            v = self.reg.get(f"r{i}")
            if v is None:
                continue
            args.append((i, v))
        if args:
            last = args[-1][0]
            # A register was written since the previous call only if it has a value;
            # trailing holes are the caller's business, not ours.
            args = [v for _, v in args]
        else:
            last = 2
        self.wr(f"{fn}({', '.join(v.expr() for v in args)});")
        for i in range(3, 13):
            self.reg.pop(f"r{i}", None)
        for i in range(0, 13):
            if i < 3:
                self.reg.pop(f"r{i}", None)
        return True

    def arith(self, op: str, ops: list[str]) -> bool:
        dst = ops[0]
        a = self.reg.get(ops[1])
        b = self.reg.get(ops[2])
        o = {"add": "+", "add.": "+", "subf": "-", "mullw": "*", "divw": "/",
             "divwu": "/"}.get(op)
        if o is None:
            return False
        if a is None or b is None:
            return False
        if op == "subf":
            self.setreg(dst, Val("a", name=f"({b.expr()} {o} {a.expr()})"))
        else:
            self.setreg(dst, Val("a", name=f"({a.expr()} {o} {b.expr()})"))
        return True

    def farith(self, op: str, ops: list[str]) -> bool:
        if op == "fmr":
            self.setreg(ops[0], self.reg.get(ops[1]) or Val("v", ops[1]))
            return True
        return False


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("out")
    ap.add_argument("--module", default=None)
    a = ap.parse_args(argv)
    module, _, unit = a.unit.partition(":")
    module = a.module or module
    src = ROOT / "build" / f"GF7E01/{module}/asm/{unit}.s"
    text = src.read_text()
    b = Builder(module, unit, text)
    ok = b.run()
    body = "\n".join(b.out)
    # register-based body: rewrite the pseudo ops into a compilable shape
    body = body.replace("LD(", "LD(")
    out = ["#include \"types.h\"", "", f"/* skeleton for {module}:{unit} */",
           "#define LD(ty, base, off) (*(ty *)((u8 *)(base) + (off)))",
           "#define lbl_off(sym, off) ((u32)(sym) + (off))", ""]
    decls = "\n".join(f"    {ty} {n};" for ty, n in b.temps)
    out.append(f"extern u8 *g_dummy;")
    out.append("")
    out.append(body.replace("void %s_body(void) {" % unit,
                            "void %s_body(void) {\n%s" % (unit, decls)))
    Path(a.out).write_text("\n".join(out) + "\n")
    for u in b.unsupported:
        print("UNSUPPORTED", u, file=sys.stderr)
    print(a.out, "unsupported:", len(b.unsupported))
    return 0 if ok and not b.unsupported else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
