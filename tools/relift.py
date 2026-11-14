#!/usr/bin/env python3
"""Re-lift a unit with the inputs m2c is missing, then measure it against the install bar.

WHY THIS EXISTS
---------------
A tools-first audit of 231 opcode-class units ran the whole chain in order (section check,
recipe sweep, shape mutation, hand authoring) and closed none.  On 174 of the 231 the stored
m2c body has a *wrong or missing statement*, and no amount of recipe or shape search can
repair a body that is not the shipped statement.  Replacing one body with a correct one moved
that unit 4.8% -> 76.2% with no shape change at all, so the lever is the body, and the body is
wrong because m2c was guessing at information the object already contains:

  1. **Prototypes.**  `m4:fn_8_2BD4` calls `fn_8_5039C` with r3, r4 and r5 set.  m2c knows the
     callee only as an untyped symbol, so it emits `fn_8_5039C(1)` -- one argument, in the
     wrong register -- which materialises a body that cannot be retail.  Given a three
     argument prototype m2c emits `fn_8_5039C(temp_r3, arg1, 1)`.  The argument registers are
     in the object: they are the ones the caller writes before the `bl`.
  2. **Struct layouts.**  `M2C_FIELD(p, u32 *, 0x1c)` names no type.  A field at a known
     offset in a known base is a struct; declaring it lets pointer arithmetic, struct copies
     and field arrays compile the way the shipped source did.
  3. **Extern sections.**  CodeWarrior picks SDA21 addressing from the *declaration*:
     `extern u32 g;` goes through r13, `extern u8 g[];` gets `lis`+`ha`.  `config/*/symbols.txt`
     already says which section each shipped symbol lives in.
  4. **Unset registers.**  m2c's `M2C_ERROR(/* Read from unset register $r7 */)` is `(0)` in
     `m2c_macros.h`: a "value" that compiles to `lbz r0, 0(0)` and can never match retail.
     A register with no reaching definition is not a value; it is a refusal, and this tool
     reports it instead of producing the body.

The result is fed through `tools/unit_sections.py:one` -- the installer's own bar -- so the
number this tool reports is the number a drain would act on.  It is not a private scorer.

    python3 tools/relift.py --unit m4:fn_8_2BD4 --seq
    python3 tools/relift.py --ledger w_tools_first_unit --jobs 8
    python3 tools/relift.py --sig-index main            # rebuild the signature index
    python3 tools/relift.py --show m4:fn_8_2BD4         # recovered inputs, no compile

TOOL DEFECTS THIS FIXES (from w_tools_first_tool)
-------------------------------------------------
* `insn_diff --flags -O4,p` could never be called from a script: argparse refuses a value that
  starts with `-`.  All flag handling now goes through `parse_flags()`/`--flags=`, and every
  scripted call in this file is in-process anyway.
* `shape_mutate.mutate()` returned `pct=0` for a variant that did not compile, which is
  indistinguishable from a real 0% and regressed six units.  Its result rows now carry
  `compiled`, and no consumer adopts a row that is not compiled.
* A helper named `dis.py` on `sys.path` shadowed the stdlib module and broke `inspect` and
  `dataclasses`.  This file imports nothing with a stdlib name, and the stale `dis` bytecode
  is removed by `--check-path`.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_relift"
CTX = ROOT / "build" / "GF7E01" / "ctx.h"

# Ablation switches.  Every recovered input is a claim that it changes the body for the
# better, and a claim that is not ablated is a belief: `RELIFT_DISABLE=proto` measures the
# pipeline without the prototypes, on the same units, with the same recipe lattice.
DISABLE = {x.strip() for x in os.environ.get("RELIFT_DISABLE", "").split(",") if x.strip()}

# ---------------------------------------------------------------- asm parsing

# dtk writes one instruction per line as `/* <addr> <file off> <bytes> */ op operands`.
INSN = re.compile(r"/\* ([0-9A-Fa-f]{8}) [0-9A-Fa-f]{8}\s+[0-9A-Fa-f ]+\*/\s*(\S+)\s*(.*)")
LABEL = re.compile(r"^([.$A-Za-z_][\w.$]*):\s*(?:#.*)?$")

# Branch opcodes as dtk spells them.  `b`/`ba`/`bc`/`bca` unconditional; `bl`/`bla` a call.
UNCOND = {"b", "ba"}
CALL = {"bl", "bla", "blrl", "bctrl"}
CONDBR = {"beq", "bne", "blt", "bge", "bgt", "ble", "bso", "bns", "bun", "bnu",
          "bdnz", "bdz", "bdnzt", "bdnzf", "bdzt", "bdzf", "bc", "bca", "bcl", "bcla",
          "bcctr", "bcctrl", "bne-", "beq-", "bdnz-"}
# `bctrl`/`blrl` are *calls* through a register: they come back.  Treating them as
# no-return made every instruction after a computed call unreachable, and the epilogue's
# `mtlr r0` then read a register "no path defines" - which refused 18 units whose only
# peculiarity is that they dispatch through `ctr`.
NORET = {"blr", "bctr", "rfi", "trap"}
# A `bl` clobbers the volatile set; modelling that keeps the unset-register analysis from
# reporting a read of r3 after a call as "undefined" (the callee defined it, we just cannot
# see the value).
VOLATILE = ({"r0", "r3", "r4", "r5", "r6", "r7", "r8", "r9", "r10", "r11", "r12"}
            | {f"f{i}" for i in range(0, 14)})
ARG_GPR = [f"r{i}" for i in range(3, 11)]
ARG_FPR = [f"f{i}" for i in range(1, 9)]
# What a function may read at its first instruction without having written it: the ABI's
# stack/TOC/small-data bases, the eight integer argument registers, and the callee-saved
# range (which holds the *caller's* values until this function overwrites them).  r0, r11
# and r12 are the only registers a function must define before reading.
ENTRY_DEFINED = ({"r1", "r2", "r13"} | set(ARG_GPR)
                 | {f"r{i}" for i in range(14, 32)})

# Which operand each mnemonic writes.  `None` means "writes nothing in the GPR file".
# This is a table, not a heuristic: a mnemonic that is missing here is *reported* by
# `check_writes_table` rather than silently treated as a no-op writer.
WRITE_FIRST = set("""
li lis addi addis subi subfic addic addic. add add. addo addo. addc addc. adde adde.
addme addme. addze addze. sub sub. subf subf. subfc subfc. subfe subfe. subfme subfme.
subfze subfze. mulhw mulhw. mulhwu mulhwu. mullw mullw. mulli divw divw. divwu divwu.
and and. andc andc. andi. andis. or or. orc orc. ori oris xor xor. xori xoris nor nor.
nand nand. eqv eqv. slw slw. srw srw. sraw sraw. srawi srawi. cntlzw cntlzw.
extsb extsb. extsh extsh. rlwinm rlwinm. rlwimi rlwimi. rlwnm rlwnm. neg neg. not
# dtk prints the assembler ALIASES of rlwinm/rlwimi, not the mnemonics: `slwi r0,r0,4` is
# `rlwinm r0,r0,4,0,27` and it WRITES its first operand.  Without these the destination was
# counted as a source, so `clrlwi r11,r1,28` (the first instruction of every MWCC dynamic-frame
# prologue) made the unit refuse as "r11 read with no definition" - m8:fn_11_13240.
slwi srwi clrlwi clrrwi rotlwi rotrwi extlwi extrwi inslwi insrwi clrlslwi rotlw
lwz lwzu lbz lbzu lhz lhzu lha lhau lmw lwarx lwzx lbzx lhzx lhax lwbrx
lfs lfsu lfsx lfd lfdu lfdx lwzux lbzux
mfspr mfsr mfsrin mfcr mfmsr mflr mfctr mfdec mfear mfcr
mr
""".split())
WRITE_LAST = {"mftb"}   # two destinations; the first is the interesting one anyway
# CR field writers - they define no GPR but do define cr.
CR_WRITE = {"cmpw", "cmpwi", "cmplw", "cmplwi", "cmp", "cmpl", "fcmpo", "fcmpu",
            "crclr", "crset", "crxor", "cror", "crand", "crnand", "crnor", "creqv",
            "crorc", "crandc", "mtcrf", "mtcr"}
# Instructions whose first operand is a *source*, not a destination.
# Floating-point instructions whose first operand is written.  `stfs`/`stfd` are stores and
# are in NO_WRITE below; `fmr f1, f2` writes f1.
FWRITE_FIRST = set("""
fadd fadds fsub fsubs fmul fmuls fdiv fdivs fsqrt fsqrts fres frsqrte fmr fneg fabs
fnabs frsp fctiw fctiwz fsel fcmpo fcmpu
lfs lfsu lfsx lfdu lfd lfdx lfsux
""".split())

NO_WRITE = {"stw", "stwu", "stb", "stbu", "sth", "sthu", "stmw", "stfs", "stfsu",
            "stfd", "stfdu", "stwux", "stbx", "sthx", "stwx", "stfsx", "stfdx",
            "cmpl", "cmp", "cmpw", "cmpwi", "cmplw", "cmplwi", "fcmpo", "fcmpu",
            "beq", "bne", "blt", "bge", "bgt", "ble", "bso", "bns", "b", "ba", "bl",
            "bla", "blr", "bctr", "bctrl", "blrl", "bc", "bca", "bcl", "bcla",
            "bcctr", "bcctrl", "bdnz", "bdz", "bdnzt", "bdnzf", "bdzt", "bdzf",
            "crclr", "crset", "crxor", "cror", "crand", "crnand", "crnor", "creqv",
            "crorc", "crandc", "mtcrf", "mtlr", "mtctr", "mtspr", "mtsr", "mtsrin",
            "sync", "isync", "nop", "dcbf", "dcbi", "dcbst", "dcbt", "dcbtst", "dcbz",
            "icbi", "dclz", "eieio", "sc", "trap", "tw", "twi", "fadd", "fadds",
            "fsub", "fsubs", "fmul", "fmuls", "fdiv", "fdivs", "fres", "frsqrte"}


class Insn:
    __slots__ = ("addr", "op", "ops", "text", "idx", "label")

    def __init__(self, addr: str, op: str, ops: list[str], text: str):
        self.addr, self.op, self.ops, self.text = addr, op, ops, text
        self.idx = -1
        self.label = None

    def __repr__(self) -> str:  # pragma: no cover - debugging aid
        return f"<{self.addr} {self.op} {' '.join(self.ops)}>"

    @property
    def target(self) -> str | None:
        """The symbol this instruction branches to, or None."""
        if self.op in UNCOND or self.op in CONDBR or self.op in CALL:
            return self.ops[-1] if self.ops else None
        return None


def split_ops(rest: str) -> list[str]:
    return [p.strip() for p in rest.split(",") if p.strip()]


FN_DIRECTIVE = re.compile(r"^\.fn\s+([^,\s]+)")


def function_name(path: Path) -> str:
    """The symbol the listing defines, from its `.fn` directive.

    An `auto_fn_*_text` unit is named after its address range, not after the function inside
    it, so a prototype keyed on the unit stem declares a symbol nothing calls and m2c keeps
    guessing the real one's parameter types.
    """
    for line in path.read_text(errors="replace").splitlines():
        m = FN_DIRECTIVE.match(line.strip())
        if m:
            return m.group(1)
    return path.stem


def parse_asm(path: Path) -> list[Insn]:
    """The instruction stream of one dtk listing, in file order, with labels attached."""
    out: list[Insn] = []
    pending: list[str] = []
    for line in path.read_text(errors="replace").splitlines():
        s = line.strip()
        if not s or s.startswith("#"):
            continue
        m = INSN.search(line)
        if m:
            addr, op, rest = m.groups()
            ins = Insn(addr, op, split_ops(rest), s)
            if pending:
                ins.label = pending[0]
                pending = pending[1:]
            ins.idx = len(out)
            out.append(ins)
            continue
        lm = LABEL.match(s)
        if lm:
            pending.append(lm.group(1))
            continue
        if s.startswith("."):
            continue
    return out


def gpr(op: str) -> str | None:
    """The register an operand names, or None (immediate / symbol / cr field)."""
    if op and op[0] == "r" and op[1:].isdigit():
        return op
    return None


def fpr(op: str) -> str | None:
    """The floating-point register an operand names, or None."""
    if op and op[0] == "f" and op[1:].isdigit():
        return op
    return None


MEM_REG = re.compile(r"\(([rf]\d+)\)")


def regs_in(op: str) -> list[str]:
    """Every register named by one operand, including the base of a memory operand.

    `lwz r3, 0xe4(r3)` reads r3 twice: once as the base, once as the destination.  An
    operand parser that only looks at whole operands sees the destination and misses the
    base, and then `body_arity` reports a function that loads through its own parameter as
    taking no parameters - which is how a wrong prototype gets built from right evidence.

    `sym@sda21(r0)` does **not** read r0: the small-data addressing mode addresses through
    r13 and the `(r0)` in the listing is the assembler's no-base spelling.  Reading it as a
    register made `li r3, 0; stw r3, g@sda21(r0)` report "r0 read with no definition" and
    refuse a unit whose body is perfectly expressible.
    """
    out = []
    g = gpr(op) or fpr(op)
    if g:
        out.append(g)
    base = MEM_REG.findall(op or "")
    if "@sda21" in (op or "") or "@sda2" in (op or ""):
        base = [b for b in base if b != "r0"]
    out.extend(base)
    return out


def _first_reg(ins: Insn) -> str | None:
    o = ins.ops[0] if ins.ops else ""
    if o and o[0] in "rf" and o[1:].isdigit():
        return o
    return None


def writes(ins: Insn) -> set[str]:
    """Registers this instruction defines, GPR and FPR.  Empty for stores and branches."""
    op = ins.op
    if op in NO_WRITE:
        return set()
    if op in WRITE_FIRST or op in WRITE_LAST or op in FWRITE_FIRST:
        d = _first_reg(ins)
        return {d} if d else set()
    return set()


def reads(ins: Insn) -> set[str]:
    """Registers this instruction reads, GPR and FPR (minus whatever it defines)."""
    op = ins.op
    if op in CALL:
        return set()
    # DEFECT #1093: the destination was discarded unconditionally, so an instruction whose
    # destination is ALSO a source lost that source - `fsubs f31, f0, f31` read back as {f0} only,
    # and `mr r3, r3` as reading nothing. Count OCCURRENCES: the write consumes exactly one, so a
    # register named twice is still read.
    import collections as _c  # noqa: PLC0415
    seen: _c.Counter = _c.Counter()
    for o in ins.ops:
        for r in regs_in(o):
            seen[r] += 1
    if op in WRITE_FIRST or op in WRITE_LAST or op in FWRITE_FIRST:
        d = _first_reg(ins)
        if d and seen.get(d):
            seen[d] -= 1
    return {r for r, n in seen.items() if n > 0}


# ---------------------------------------------------------------- CFG

def cfg(insns: list[Insn], jt: set[str] | None = None) -> list[list[int]]:
    """Successor indices for every instruction, resolved through labels.

    `jt` is the set of case-target addresses (uppercase 8-digit hex) read out of the
    shipped jump table.  `bctr` has no branch operand, so without the table every case
    entry is unreachable to the dataflow and a register defined by the case's own
    `li r0,N` reads as "unset" - which is a false refusal, not a defect in the body.
    """
    labels = {}
    for i, ins in enumerate(insns):
        if ins.label:
            labels[ins.label] = i
    by_addr = {ins.addr.upper(): i for i, ins in enumerate(insns)}
    succ: list[list[int]] = [[] for _ in insns]
    for i, ins in enumerate(insns):
        op, nxt = ins.op, i + 1
        tgt = ins.target
        ti = labels.get(tgt) if tgt else None
        if op in NORET:
            if op == "bctr":
                s = [by_addr[a] for a in (jt or ()) if a in by_addr]
                if not s and nxt < len(insns):
                    s = [nxt]
                succ[i] = s
            else:
                succ[i] = []
        elif op in UNCOND:
            succ[i] = [ti] if ti is not None else []
        elif op in CONDBR:
            s = [ti] if ti is not None else []
            if nxt < len(insns):
                s.append(nxt)
            succ[i] = s
        else:
            succ[i] = [nxt] if nxt < len(insns) else []
    return succ


def dataflow(insns: list[Insn], entry: set[str], direction: str = "may",
             clobber_calls: bool = True, call_mode: str = "define",
             jt: set[str] | None = None) -> list[set[str]]:
    """Definitely/maybe-defined GPRs before every instruction.

    `direction="may"` unions at joins (a register is recorded as defined if *some* path
    defines it) - that is the right analysis for "is this register a parameter?", because a
    parameter is a register read before any definition on at least one path.

    `direction="def"` intersects at joins (defined only if *every* path defines it) - that is
    the right analysis for "does this register have a definition on any path at all?".

    `call_mode` decides what a call does to the argument registers.  `define` models the
    "somebody else produced a value" reading, which is what the unset-register analysis needs
    (a read after a call is not a refusal).  `kill` empties them, which is what argument
    counting needs: a register that only survives *across* a call is not an argument here.
    """
    n = len(insns)
    succ = cfg(insns, jt)
    before = [None] * n
    before[0] = set(entry)
    changed = True
    while changed:
        changed = False
        for i in range(n):
            cur = before[i]
            if cur is None:
                continue
            after = set(cur)
            for w in writes(insns[i]):
                after.add(w)
            if insns[i].op in CALL:
                if call_mode == "kill":
                    after -= VOLATILE
                elif clobber_calls:
                    after |= VOLATILE
            for j in succ[i]:
                if before[j] is None:
                    before[j] = set(after)
                    changed = True
                else:
                    merged = (before[j] | after) if direction == "may" else (before[j] & after)
                    if merged != before[j]:
                        before[j] = merged
                        changed = True
    # Unreachable instructions still get a conservative environment so a caller can ask.
    for i in range(n):
        if before[i] is None:
            before[i] = set(entry)
    return before


def unset_reads(insns: list[Insn], jt: set[str] | None = None) -> list[dict]:
    """Every read of a GPR that no path defines - the one thing a lift must never invent.

    `ENTRY_DEFINED` is what the ABI guarantees at the first instruction, so the only
    registers this can report are r0, r11 and r12 - the volatile scratch registers.  A body
    that reads one without a definition cannot be expressed in C at all, and `M2C_ERROR` is
    `(0)` in `m2c_macros.h`, so m2c's body would compile to `lbz r0, 0(0)` and never match.
    """
    before = dataflow(insns, set(ENTRY_DEFINED), "def", jt=jt)
    out = []
    for i, ins in enumerate(insns):
        for r in sorted(reads(ins) - before[i]):
            if r in ENTRY_DEFINED or not r.startswith("r"):
                continue
            out.append({"reg": r, "addr": ins.addr, "insn": ins.text})
    return out


# ---------------------------------------------------------------- call sites

def _saved(reg: str) -> bool:
    """A register that survives a call: r14-r31 and f14-f31 are callee-saved in the EABI."""
    if len(reg) > 1 and reg[0] in "rf" and reg[1:].isdigit():
        return 14 <= int(reg[1:]) <= 31
    return False


def _all_reads(ins: Insn) -> set[str]:
    """Every register an instruction reads, with the destination kept when it is also a source.

    `reads()` drops the destination, which also drops it when the same register is a *source*
    (`fsubs f31, f0, f31`): the value the callee returned then looks unused, and
    `fn_80066520` was declared void although retail keeps its f1 in f31 and subtracts it 20
    instructions later (defect #1081).  A `lfs f1, off(r31)` writes f1 and reads nothing but
    r31, so the write slot is excluded rather than the whole register name.
    """
    op = ins.op
    if op in CALL:
        return set()
    regs: set[str] = set()
    for o in ins.ops:
        regs.update(regs_in(o))
    if op in WRITE_FIRST or op in WRITE_LAST or op in FWRITE_FIRST:
        d = _first_reg(ins)
        if d:
            dest = 0 if (op in WRITE_FIRST or op in FWRITE_FIRST) else len(ins.ops) - 1
            others: set[str] = set()
            for i, o in enumerate(ins.ops):
                if i != dest:
                    others.update(regs_in(o))
            if d not in others:
                regs.discard(d)
    return regs


def return_use(insns: list[Insn], i: int) -> dict:
    """What the caller does with a callee's return value, within the block after the call.

    The scan stops at the first branch.  A value in r3 across a branch is not evidence: the
    compiler only keeps a return value where it will use it, and everything else is a stale
    register that happened to still hold something.  Reading across the branch is what made
    a void function look like it returned a pointer.

    A `bl` is not a barrier for a *saved* register: `fmr f31, f1` moves the result somewhere
    the next call cannot clobber, and the precision is only visible at the later `fsubs`
    (`fn_80066520` in m8:fn_11_26A44).  A narrow use (`clrlwi r0, r3, 24`) proves the return
    is narrower than int, and `fcmpo`/`fcmpu` on the result proves single precision, so it is
    f32 evidence rather than f64.
    """
    f1_dead = r3_dead = False
    alias = {"f1"}                      # `fmr f31, f1` copies carry no precision: follow them
    for j in range(i + 1, min(i + 48, len(insns))):
        ins = insns[j]
        if ins.op in NORET or ins.op in UNCOND or ins.op in CONDBR:
            break
        if ins.op in CALL:
            # `bl` clobbers r3/f1 but not the saved registers a copy moved the result into.
            f1_dead = r3_dead = True
            alias.discard("f1")
            if not alias:
                break
            continue
        w, r = writes(ins), _all_reads(ins)
        if r & alias:
            if ins.op in SINGLE_PRECISION:
                return {"class": "float", "use": ins.text}
            if ins.op == "fmr":
                alias |= w
                continue
            return {"class": "double", "use": ins.text}
        if "r3" in r and not r3_dead:
            if ins.op in ("clrlwi", "clrlwi."):
                m = re.search(r",\s*(\d+)\s*$", ins.text)
                width = 32 - int(m.group(1)) if m else 0
                if width == 8:
                    return {"class": "u8", "use": ins.text}
                if width == 16:
                    return {"class": "u16", "use": ins.text}
                return {"class": "int", "use": ins.text}
            if ins.op in ("cmpwi", "cmpw"):
                return {"class": "int", "use": ins.text}
            if ins.op in ("cmplwi", "cmplw", "mtctr"):
                return {"class": "ptr", "use": ins.text}
            if "0(r3)" in ins.text or "r3)" in ins.text:
                return {"class": "ptr", "use": ins.text}
            return {"class": "int", "use": ins.text}
        # Clobbering one return register says nothing about the other: `lis r3` between a
        # float-returning call and its `fmadds f0,f0,f1,f0` killed the scan, so
        # `fn_8015EFD0` looked void and `m2:fn_6_6918` carried `M2C_ERROR(unset $f1)`.
        if "f1" in w:
            f1_dead = True
            alias.discard("f1")
        if w & alias:
            alias -= w
        if "r3" in w:
            r3_dead = True
        if f1_dead and r3_dead and not alias:
            break
    return {"class": "void", "use": ""}


def varargs_before(insns: list[Insn], i: int) -> bool:
    """Evidence a call is varargs: the caller clears cr1[eq] before the `bl`.

    The PowerPC EABI varargs convention passes the number of argument registers that carry
    arguments in cr1[eq].  A caller that writes it is calling a variadic function, which no
    fixed-arity prototype can describe; the prototype must end in `...`.  The scan stops at
    the previous call or branch: a `crclr` that belongs to an *earlier* call is not evidence
    about this one (that false positive made every callee in a printf sequence variadic).
    """
    for j in range(i - 1, max(-1, i - 5), -1):
        ins = insns[j]
        if ins.op in CALL or ins.op in UNCOND or ins.op in CONDBR or ins.op in NORET:
            return False
        if ins.op in ("crclr", "crset", "crxor") and "cr1" in ins.text:
            return True
    return False


def call_sites(insns: list[Insn]) -> list[dict]:
    """Every call in the listing with the argument registers the caller actually writes.

    `written` counts only registers this function *assigned*; entry parameters are excluded,
    because a parameter is defined by the ABI whether or not the call passes it.  A call that
    forwards an untouched parameter is therefore counted low here, which is why the callee's
    own body (`body_arity`) outranks this estimate whenever the callee is a split unit.
    """
    # A call clobbers the argument registers, so a register that only survives *across* a
    # call is not an argument at this site.  Counting without the clobber reported three
    # arguments for `fn(fmt)` because r4/r5 still held values from the previous call.
    seeded = set(ENTRY_DEFINED) - set(ARG_GPR)
    before = dataflow(insns, seeded, "may", call_mode="kill")
    out = []
    for i, ins in enumerate(insns):
        if ins.op not in CALL:
            continue
        have = before[i]
        flow_g = 0
        for k in range(3, 11):
            if f"r{k}" in have:
                flow_g = k - 2
        flow_f = 0
        for k in range(1, 9):
            if f"f{k}" in have:
                flow_f = k
        g, f = local_args(insns, i)
        out.append({
            "callee": ins.ops[0] if ins.ops else "",
            "addr": ins.addr,
            "idx": i,
            # `gpr` is what this call materialised; `flow` is what survived from earlier
            # blocks.  A pass-through parameter shows up only in `flow`, an argument left
            # over from a previous call shows up only there too - so a block-local count
            # wins when it exists.
            "gpr": g or flow_g,
            "fpr": f or flow_f,
            "flow": (flow_g, flow_f),
            "varargs": varargs_before(insns, i),
            "ret": return_use(insns, i),
        })
    return out


def local_args(insns: list[Insn], i: int) -> tuple[int, int]:
    """Argument registers this call materialises in its own basic block.

    The shipped compiler loads an argument immediately before the `bl` it belongs to, so the
    registers written since the previous call, branch or branch target are exactly the
    arguments - the previous call clobbered the rest.  Reading the register state across a
    branch instead counts arguments that belong to a different call: `fn_801E0538(fmt)` came
    out with three arguments because r4 and r5 still held values written for a call two
    blocks earlier.
    """
    targets = {ins.label for ins in insns if ins.label}
    here, fhere = set(), set()
    for j in range(i - 1, -1, -1):
        ins = insns[j]
        if ins.op in CALL or ins.op in NORET or ins.op in UNCOND or ins.op in CONDBR:
            break
        if ins.label in targets:
            break
        for w in writes(ins):
            if w.startswith("r") and w[1:].isdigit() and 3 <= int(w[1:]) <= 10:
                here.add(int(w[1:]))
            elif w.startswith("f") and f"f{w[1:]}" == w and 1 <= int(w[1:]) <= 8:
                fhere.add(int(w[1:]))
    # A parameter that the whole function never assigns is set by the caller and still lives
    # in its register, so it counts as an argument.  A register that *is* assigned somewhere
    # else but not in this block is stale (the previous call clobbered it or another path
    # wrote it) and is not an argument here - counting it invents an argument, which is what
    # m2c turns into `M2C_ERROR(unset register)`.
    assigned_anywhere = set()
    for ins in insns:
        for w in writes(ins):
            if w.startswith("r") and w[1:].isdigit():
                assigned_anywhere.add(int(w[1:]))
    g = 0
    if here:
        top = max(here)
        g = top - 2
        for k in range(3, top + 1):
            if k not in here and k in assigned_anywhere:
                # A hole that the function does assign somewhere else: the value here is
                # stale, so nothing above it is an argument either.
                g = k - 3
                break
    f = max(fhere) if fhere else 0
    return g, f


def body_arity(insns: list[Insn]) -> dict:
    """Parameter count from the callee's own body: registers it reads before defining them."""
    before = dataflow(insns, {"r1", "r2", "r13"}, "may")
    gprs, fprs = set(), set()
    for i, ins in enumerate(insns):
        for r in reads(ins):
            if r in ARG_GPR and r not in before[i]:
                gprs.add(int(r[1:]))
        if ins.op in ("lfs", "lfd", "stfs", "stfd", "fmr", "fadd", "fadds", "fsub",
                      "fsubs", "fmul", "fmuls", "fdiv", "fdivs", "fcmpo", "fcmpu",
                      "fneg", "frsp", "fabs", "fctiwz", "fctiw", "fsel"):
            for o in ins.ops:
                if o and o[0] == "f" and o[1:].isdigit() and o not in before[i]:
                    fprs.add(int(o[1:]))
    return {"gpr": max(gprs) - 2 if gprs else 0, "fpr": max(fprs) if fprs else 0,
            "gpr_set": sorted(gprs), "fpr_set": sorted(fprs)}


def stack_args(insns: list[Insn]) -> bool:
    """Does the function read incoming stack arguments (r11/r12-based access past the frame)?"""
    for ins in insns:
        if ins.op in ("lwz", "lbz", "lhz", "lha", "lfs", "lfd", "lwzu") \
                and len(ins.ops) > 1 and re.search(r"\(r1[12]\)", ins.ops[1]):
            return True
    return False


# ---------------------------------------------------------------- signature index
#
# One pass over a module's listings gives every split function's parameter count, whether it
# is variadic, and how its callers consume its return value.  That index is the whole reason
# the prototypes are evidence and not a guess: the callee's own prologue says which argument
# registers it reads, and every caller says which of them it actually fills in.

SCHEMA = """
CREATE TABLE IF NOT EXISTS relift_sig (
  unit TEXT PRIMARY KEY, module TEXT, stem TEXT,
  gpr INTEGER DEFAULT 0, fpr INTEGER DEFAULT 0, stack INTEGER DEFAULT 0,
  varargs INTEGER DEFAULT 0, ret TEXT DEFAULT '', calls INTEGER DEFAULT 0,
  unset TEXT DEFAULT '', insns INTEGER DEFAULT 0, ts REAL);
CREATE TABLE IF NOT EXISTS relift_call (
  caller TEXT, callee TEXT, gpr INTEGER, fpr INTEGER,
  varargs INTEGER, ret TEXT, ts REAL,
  PRIMARY KEY (caller, callee));
CREATE TABLE IF NOT EXISTS w_relift_tool (
  id INTEGER PRIMARY KEY, tool TEXT, command_exactly_as_run TEXT, input TEXT,
  expected TEXT, observed TEXT, why_it_matters TEXT, workaround_you_used TEXT,
  units_blocked TEXT, bytes_blocked INTEGER, severity TEXT, ts REAL);
CREATE TABLE IF NOT EXISTS w_relift_ledger (
  unit TEXT PRIMARY KEY, bytes INTEGER, pct_before REAL, pct_after REAL,
  exact INTEGER DEFAULT 0, compiler TEXT, flags TEXT, residual_class TEXT,
  note TEXT, ts REAL);
"""


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=60)
    c.executescript(SCHEMA)
    return c


def asm_dir(module: str) -> Path:
    return (ROOT / "build" / "GF7E01" / "asm") if module == "main" \
        else (ROOT / "build" / "GF7E01" / module / "asm")


def modules() -> list[str]:
    out = ["main"]
    for d in sorted((ROOT / "build" / "GF7E01").iterdir()):
        if d.is_dir() and (d / "asm").is_dir():
            out.append(d.name)
    return out


def build_sig_index(module: str, verbose: bool = False) -> dict:
    """Recover one module's signatures; write `relift_sig`/`relift_call`; return a summary."""
    d = asm_dir(module)
    files = sorted(d.glob("*.s"))
    sig: dict[str, dict] = {}
    edges: list[dict] = []
    now = time.time()
    for i, path in enumerate(files):
        stem = path.stem
        insns = parse_asm(path)
        if not insns:
            continue
        a = body_arity(insns)
        unset = unset_reads(insns)
        sig[stem] = {"gpr": a["gpr"], "fpr": a["fpr"], "stack": int(stack_args(insns)),
                     "insns": len(insns),
                     "unset": ",".join(sorted({u["reg"] for u in unset})),
                     "calls": 0, "varargs": 0, "ret": ""}
        for c in call_sites(insns):
            edges.append({"caller": stem, **c})
        if verbose and i % 500 == 0:
            print(f"  {module}: {i}/{len(files)}", file=sys.stderr)
    # Caller evidence: arity a caller fills in, a varargs marker, and how the return is used.
    ret_rank = {"void": 0, "int": 1, "ptr": 2, "float": 3, "double": 4}
    votes: dict[str, dict] = {}
    for e in edges:
        v = votes.setdefault(e["callee"], {"gpr": 0, "fpr": 0, "varargs": 0, "ret": "void",
                                           "calls": 0})
        v["gpr"] = max(v["gpr"], e["gpr"])
        v["fpr"] = max(v["fpr"], e["fpr"])
        v["varargs"] = max(v["varargs"], int(e["varargs"]))
        v["calls"] += 1
        if ret_rank[e["ret"]["class"]] > ret_rank[v["ret"]]:
            v["ret"] = e["ret"]["class"]
    c = conn()
    rows, erows = [], []
    for stem, s in sig.items():
        v = votes.get(stem, {})
        unit = f"{module}:{stem}"
        # The callee's own body outranks every caller estimate: a caller that forwards an
        # untouched parameter never assigns the register, so caller-side counts run low.
        gpr = max(s["gpr"], 1 if v.get("gpr") else 0)
        fpr = max(s["fpr"], 1 if v.get("fpr") else 0)
        rows.append((unit, module, stem, gpr, fpr, s["stack"],
                     int(bool(s["varargs"]) or bool(v.get("varargs"))),
                     v.get("ret") or ("void" if gpr == 0 else "int"),
                     int(v.get("calls") or 0), s["unset"], s["insns"], now))
    for e in edges:
        erows.append((f"{module}:{e['caller']}", e["callee"], e["gpr"], e["fpr"],
                      int(e["varargs"]), e["ret"]["class"], now))
    c.executemany("INSERT OR REPLACE INTO relift_sig VALUES (?,?,?,?,?,?,?,?,?,?,?,?)", rows)
    c.executemany("INSERT OR REPLACE INTO relift_call VALUES (?,?,?,?,?,?,?)", erows)
    c.commit()
    c.close()
    return {"module": module, "functions": len(rows), "edges": len(erows)}


def sig_lookup(module: str) -> dict[str, dict]:
    """`stem -> signature` for one module, from the index (built on demand)."""
    c = conn()
    have = c.execute("SELECT count(*) FROM relift_sig WHERE module=?", (module,)).fetchone()[0]
    c.close()
    if not have:
        build_sig_index(module)
    c = conn()
    out = {}
    for row in c.execute("SELECT stem, gpr, fpr, stack, varargs, ret FROM relift_sig "
                         "WHERE module=?", (module,)):
        out[row[0]] = {"gpr": row[1], "fpr": row[2], "stack": row[3],
                       "varargs": bool(row[4]), "ret": row[5]}
    c.close()
    return out


# ---------------------------------------------------------------- extern typing
#
# CodeWarrior chooses the addressing mode from the *declaration*, not the definition: an
# object it believes fits in small data is loaded through r13/r2 (`lwz r3, g@sda21(r13)`),
# anything else through `lis`+`addi` and a displacement.  `config/*/symbols.txt` records the
# section each shipped symbol landed in, so the declaration can be written to reproduce the
# access the object already uses instead of leaving m2c's `M2C_UNK` placeholder.

# Load width -> the C type a field of that width has.  A declaration whose width disagrees
# with the shipped access makes mwcc emit a narrower load or an extra mask.
WIDTH_TYPE = {"lwz": "s32", "lwzu": "s32", "lbz": "u8", "lbzu": "u8", "lhz": "u16",
              "lhzu": "u16", "lha": "s16", "lfs": "f32", "lfd": "f64",
              "lwzx": "s32", "lbzx": "u8", "lhzx": "u16",
              "stw": "s32", "stwu": "s32", "stb": "u8", "stbu": "u8", "sth": "u16",
              "sthu": "u16", "stfs": "f32", "stfd": "f64", "stwx": "s32", "stbx": "u8"}


def extern_type(name: str, module: str, access: str | None = None) -> str:
    """The declaration a shipped object needs so mwcc reaches it the way retail does."""
    table = M.symbol_table(module)
    info = table.get(name)
    if info is None:
        # Not in the split at all: a compiler-local label or a symbol from another module.
        # An array declaration keeps it out of small data, which is the safe direction: a
        # wrong sda21 is a link error, a wrong lis is one extra instruction.
        return f"extern u8 {name}[];"
    section, size, kind = info
    if kind == "function":
        return ""                      # prototypes are emitted by `recover`
    if section in M.SMALL_DATA:
        typ = WIDTH_TYPE.get(access or "") or ("f64" if size == 8 else
                                               "u8" if size == 1 else
                                               "u16" if size == 2 else
                                               "f32" if section == "sdata2" else "s32")
        const = "const " if section in ("sdata2", "sbss2") else ""
        return f"extern {const}{typ} {name};"
    if access in ("lfs", "lfd") and size in (4, 8):
        return f"extern {'const ' if section == 'rodata' else ''}" \
               f"{'f32' if size == 4 else 'f64'} {name};"
    # Everything else is reached with lis+addi: an array declaration has no small-data width.
    return f"extern u8 {name}[];"


# ---------------------------------------------------------------- the unit's own inputs

SYMREF = re.compile(r"(?<![\w.$])([A-Za-z_$][\w$]*)@(ha|h|l|sda21|sda2|sda21lo)")
LIBRARY_NAMES = re.compile(r"^(?:\.|\.text|\.data|\.bss|\.rodata|\.sdata|\.sbss|cr\d|r\d+|f\d+)")


def symbol_refs(insns: list[Insn]) -> dict[str, str]:
    """`symbol -> the widest load/store mnemonic that touches it` for one listing."""
    out: dict[str, str] = {}
    for ins in insns:
        for o in ins.ops:
            m = SYMREF.search(o)
            if not m:
                continue
            name = m.group(1)
            if LIBRARY_NAMES.match(name) or name.startswith(".L_"):
                continue
            prev = out.get(name)
            if prev is None or (ins.op in WIDTH_TYPE and prev not in WIDTH_TYPE):
                out[name] = ins.op
    return out


def param_bases(insns: list[Insn]) -> dict[str, int]:
    """`register -> parameter index` for the registers that hold an incoming argument.

    A parameter survives in a callee-saved register (`mr r31, r3`), which is how the shipped
    compiler keeps a `this`/struct pointer live across a call.  Following those copies is what
    lets a field access in the middle of the body be attributed to parameter 0 instead of
    being read as an anonymous pointer.
    """
    base = {f"r{i}": i - 3 for i in range(3, 11)}
    changed = True
    while changed:
        changed = False
        for ins in insns:
            if ins.op in ("mr", "or") and len(ins.ops) >= 2:
                d, s = gpr(ins.ops[0]), gpr(ins.ops[1])
                if d and s in base and d not in base:
                    base[d] = base[s]
                    changed = True
    return base


MEMOP = re.compile(r"^(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)$")


def param_fields(insns: list[Insn]) -> dict[int, dict[int, str]]:
    """`param index -> {offset: C type}` from every load/store through a parameter."""
    base = param_bases(insns)
    fields: dict[int, dict[int, str]] = {}
    for ins in insns:
        typ = WIDTH_TYPE.get(ins.op)
        if typ is None:
            continue
        for o in ins.ops[1:]:
            m = MEMOP.match(o)
            if not m:
                continue
            off = int(m.group(1), 0)
            reg = m.group(2)
            if reg not in base or off < 0 or off > 0x8000:
                continue
            fields.setdefault(base[reg], {})[off] = typ
    return fields


FIELD_W = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "s32": 4, "u32": 4, "f32": 4, "f64": 8,
           "void *": 4, "u8 *": 4, "s32 *": 4}


def struct_text(tag: str, fields: dict[int, str]) -> str:
    """A struct whose accessed fields sit at the offsets the object loads them from."""
    lines = [f"typedef struct {tag} {{"]
    cur = 0
    for off in sorted(fields):
        typ = fields[off]
        if off > cur:
            lines.append(f"    u8 pad_{cur:03X}[0x{off - cur:X}];")
        elif off < cur:
            continue                       # overlapping access at a narrower width; keep first
        lines.append(f"    {typ} f_{off:03X};")
        cur = off + FIELD_W.get(typ, 4)
    lines.append(f"}} {tag};")
    return "\n".join(lines)


def ctx_names() -> set[str]:
    """Every name the shipped context already declares; a second, different one is an error."""
    if not CTX.is_file():
        return set()
    text = CTX.read_text(errors="replace")
    return set(re.findall(r"extern\s+[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\s*[\(\[]", text))


CTX_FUNCS: set[str] | None = None


def shipped_signatures() -> set[str]:
    """Function names with a prototype in ctx.h."""
    global CTX_FUNCS
    if CTX_FUNCS is None:
        text = CTX.read_text(errors="replace") if CTX.is_file() else ""
        CTX_FUNCS = set(re.findall(r"extern\s+[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\s*\(", text))
    return CTX_FUNCS


_CTX_DECLS: dict[str, str] | None = None


def shipped_decl(name: str) -> str | None:
    """The ctx.h prototype for `name`, or None.

    The header is authoritative for an SDK function's *parameters* - they were recovered from
    its body, not from a call site - but not always for its return type: the same single
    linear scan typed `fn_80065284` `u32` although every caller compares its `f1`, and a body
    lifted against that declaration keeps the `__m2c_bw` int<->float conversion block that
    retail never had (defect #1081).
    """
    global _CTX_DECLS
    if _CTX_DECLS is None:
        _CTX_DECLS = {}
        if CTX.is_file():
            for line in CTX.read_text(errors="replace").splitlines():
                m = DECL.match(line.strip())
                if m:
                    _CTX_DECLS.setdefault(m.group(2), line.strip())
    return _CTX_DECLS.get(name)


def proto_text(name: str, sig: dict, ret_override: str | None = None) -> str:
    """A prototype from a recovered signature: `ret name(int, f32, ...);`.

    Parameter *order* between the integer and floating-point classes is not recoverable from
    counts alone, and it does not need to be: the EABI assigns r3.. to the integer parameters
    and f1.. to the floating-point ones in source order within each class, so any order that
    keeps the counts and the classes right generates the same call.  Integers first is the
    order that reads best.
    """
    ret = ret_override or sig.get("ret") or "void"
    if ret in ("", None):
        ret = "void"
    if ret == "value":
        ret = "s32"
    args = ["s32"] * int(sig.get("gpr") or 0) + ["f32"] * int(sig.get("fpr") or 0)
    if sig.get("varargs"):
        args.append("...")
    if not args:
        args = ["void"]
    return f"extern {ret} {name}({', '.join(args)});"


RET_TYPE = {"int": "s32", "ptr": "void *", "float": "f32", "double": "f64",
            "u8": "u8", "u16": "u16",
            "value": "s32", "void": "void", "": "void"}
#: How much a call site's use of the result proves about the callee's return.  A site that
#: ignores r3/f1 proves nothing, so `void` is the floor and never wins against real evidence.
#: A masked result (`clrlwi r0, r3, 24`) is more specific than a plain use, so it outranks
#: `int` without pretending to outrank a float or a pointer.
RET_RANK = {"void": 0, "": 0, "int": 1, "value": 1, "u8": 2, "u16": 2,
            "ptr": 2, "float": 3, "double": 4}

#: FPU opcodes whose result operand is single precision.  `f1` read by one of these is an
#: `f32` return; read by any other float op it is an `f64`.  The old test only accepted
#: `stfs`/`frsp`/`fctiwz`, so `fmadds f0,f0,f1,f0` after a float-returning call classified
#: the callee as `double` (and, before the read fix, as none at all).
SINGLE_PRECISION = {"stfs", "frsp", "fctiwz", "fadds", "fsubs", "fmuls", "fdivs",
                    "fmadds", "fmsubs", "fnmadds", "fnmsubs", "fres", "frsqrtes",
                    "fsel", "ps_add", "ps_sub", "ps_mul", "ps_madd", "ps_msub",
                    # `fcmpo cr0, f1, f0` is retail's `x == 0.0f`: one compare on the f32
                    # value already in f1, with no `frsp` because it is already single.
                    # Reading it as f64 was why `fn_80065284` kept the caller's
                    # `__m2c_bw` int<->float block (defect #1081).
                    "fcmpo", "fcmpu"}

# m2c parses its context with a small C parser that knows the primitive typedefs
# (`u8`..`f64`) and nothing else.  A project type (`BOOL`, `Obj`, `DVDCommandBlock`,
# `DVDCBCallback`) is a syntax error there, and one bad host declaration in a context makes
# m2c refuse the whole unit - which is how 17 units became `lift-failed` with a message about
# a declaration that had nothing to do with the body.
# Struct tags this tool emits (`S_<stem>_<n>`) are declared in the same context, so folding
# them to `void *` would throw away the field offsets that were just recovered - and with them
# every `*arg0` and `arg0->f_0E4` in the body, which then stops compiling.
STRUCT_TAG = re.compile(r"^S_\w+$")
PRIMITIVES = {"void", "char", "short", "int", "long", "unsigned", "signed", "float",
              "double", "s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "f32", "f64",
              "const", "volatile"}


def m2c_type(t: str) -> str:
    """Reduce a declaration type to something m2c's parser and mwcc both accept.

    The register class is what the code depends on, and it survives: a pointer stays a
    pointer (`void *`), an integer stays an integer (`s32`).
    """
    t = re.sub(r"\b(asm|extern|static|inline|register|struct|union|enum)\b", " ", t or "")
    t = " ".join(t.split())
    words = [w for w in t.replace("*", " ").split() if w]
    if words and all(w in PRIMITIVES or STRUCT_TAG.match(w) for w in words):
        return t
    return "void *" if "*" in t else "s32"


PARAM_NAME = re.compile(r"^(.*?[\s\*])([A-Za-z_]\w*)\s*$")


def m2c_param(p: str) -> str:
    """Type of one parameter, with its name removed.

    `m2c_type` cannot tell a type from a name, and `S_x *arg0` read as a two-word type
    (`S_x`, `arg0`) folds to `void *` - which is why the recovered struct tags were being
    discarded at exactly the point they were meant to be used.
    """
    m = PARAM_NAME.match(p.strip())
    if m:
        return m2c_type(m.group(1))
    return m2c_type(p)


DECL = re.compile(r"^extern\s+(.*?)\b([A-Za-z_]\w*)\s*\((.*)\)\s*;\s*$")
OBJ_DECL = re.compile(r"^extern\s+(.*?)\b([A-Za-z_]\w*)\s*(\[[^\]]*\])?\s*;\s*$")


def sanitize_decl(line: str) -> str:
    """One `extern ...;` declaration with every non-primitive type folded.

    Objects are kept, not dropped: `extern u8 lbl_8021B150[];` has no parameter list, and a
    parser that only recognises prototypes deleted it - the body then referenced an undefined
    identifier and 180 of the 231 units stopped compiling.
    """
    s = line.strip()
    m = DECL.match(s)
    if m:
        ret, name, params = m.group(1), m.group(2), m.group(3)
        ret = m2c_type(ret)
        if not ret:
            return ""
        if params.strip() in ("", "void"):
            return f"extern {ret} {name}(void);"
        out = []
        for p in (p.strip() for p in params.split(",")):
            if p == "...":
                out.append(p)
                continue
            out.append(m2c_param(p))
        return f"extern {ret} {name}({', '.join(out)});"
    m = OBJ_DECL.match(s)
    if m:
        typ, name, extent = m2c_type(m.group(1)), m.group(2), m.group(3) or ""
        if not typ:
            return ""
        return f"extern {typ} {name}{extent};"
    return ""

# `src/GF7E01[/<module>]/<stem>.c` holds a byte-verified unit.  Its own definition is the
# strongest prototype evidence there is - stronger than anything inferred from a caller,
# because the object that definition compiles to is the retail object.
SRC_DEF = re.compile(
    r"(?m)^([A-Za-z_][\w \t\*]*?)\b(\w+)\s*\(([^;{}]*)\)\s*\{")


def source_prototypes() -> dict[str, str]:
    """`name -> prototype` for every unit already defined in `src/`."""
    out: dict[str, str] = {}
    roots = [ROOT / "src" / "GF7E01"]
    if roots[0].is_dir():
        roots += [d for d in roots[0].iterdir() if d.is_dir()]
    for root in roots:
        for path in sorted(root.glob("*.c")) + sorted(root.glob("*.cp")):
            text = path.read_text(errors="replace")
            for m in SRC_DEF.finditer(text):
                ret, name, params = m.group(1).strip(), m.group(2), m.group(3)
                if name.startswith(("if", "for", "while", "switch", "return")):
                    continue
                out.setdefault(name, f"extern {ret} {name}({params.strip() or 'void'});")
    return out


_SRC_CACHE: dict[str, str] | None = None


def verified_prototypes() -> dict[str, str]:
    global _SRC_CACHE
    if _SRC_CACHE is None:
        _SRC_CACHE = source_prototypes()
    return _SRC_CACHE


def callee_returns_value(module: str, name: str, sig: dict) -> bool:
    """Does the callee's own body ever write r3 or f1?  If so it is not a void function."""
    asm = asm_dir(module) / f"{name}.s"
    if not asm.is_file():
        return False
    try:
        insns = parse_asm(asm)
    except OSError:
        return False
    return any("r3" in writes(i) or "f1" in writes(i) for i in insns)


def retune(decl: str, ret: str) -> str:
    """The same declaration with a different return type."""
    m = DECL.match(decl.strip())
    if not m:
        return decl
    return f"extern {ret} {m.group(2)}({m.group(3)});"


def base_of(ins: Insn) -> tuple[str, int] | None:
    """(base register, displacement) for a memory operand, or None."""
    for o in ins.ops[1:]:
        m = MEMOP.match(o)
        if m:
            return m.group(2), int(m.group(1), 0)
    return None


def pointer_fields(insns: list[Insn]) -> set[tuple[int, int]]:
    """(param, offset) pairs whose loaded value is *only* ever used as an address.

    `lwz r3, 0xe4(r31)` followed by `lwz r0, 0x94(r3)` means the field at 0xe4 is a pointer.
    Declaring it `s32` instead of `void *` changes nothing in that instruction but changes
    every later use in m2c's type propagation, so it is worth the one pass.

    The evidence is the op that *reads* the loaded value, and a pointer claim needs all of
    it: `lwz/stw` with the value as a base says pointer, while `add/sub` and every other
    arithmetic/logic/compare use says integer.  A field whose uses disagree defaults to the
    integer type - `m8:fn_11_26A44` read `f_1B0` from `lwz r0, 0x1b0(r31)` and then only
    `add r0, r4, r0`-ed it into the pointer field at 0x90, and typing it `u8 *` made the
    lifted body fail with "illegal operand" on `&arg0->f_090[arg0->f_1B0]` (defect #1080).
    """
    loaded: dict[str, tuple[int, int]] = {}
    base = param_bases(insns)
    addr_ev: set[tuple[int, int]] = set()
    int_ev: set[tuple[int, int]] = set()
    MEM = {"lwz", "lwzu", "lbz", "lbzu", "lhz", "lhzu", "lha", "lhau", "lfs", "lfsu",
           "lfd", "lfdu", "lwarx", "stw", "stwu", "stb", "stbu", "sth", "sthu", "stfs",
           "stfsu", "stfd", "stfdu", "stwcx."}
    # rA is the base, rB the index: a field in rA is the pointer, a field in rB is the int.
    INDEXED = {"lwzx", "lbzx", "lhzx", "lhax", "lwbrx", "lfsx", "lfdx", "lwarx",
               "stwx", "stbx", "sthx", "stfsx", "stfdx", "stwcx."}
    # Every op that consumes a loaded value as a *number*.  `add`/`subf` are here on purpose:
    # pointer arithmetic is still the pointer field on one side and an integer on the other,
    # and a field that is only ever added to is the integer.
    ARITH = {"add", "addi", "addis", "addic", "addic.", "subf", "subfic", "neg",
             "mullw", "mulli", "mulhw", "mulhwu", "divw", "divwu",
             "slw", "srw", "sraw", "srawi", "rlwinm", "rlwinm.", "rlwnm", "rlwnm.",
             "andi.", "andis.", "ori", "oris", "xori", "xoris", "and", "or", "xor",
             "cntlzw", "extsb", "extsh", "extsb.", "extsh.",
             "cmpwi", "cmplwi", "cmpw", "cmplw", "fcmpu", "fcmpo"}
    for ins in insns:
        b = base_of(ins)
        # The value is the base of another access: that is an address, whatever else it does.
        if b and ins.op in MEM and b[0] in loaded:
            addr_ev.add(loaded[b[0]])
        if ins.op in INDEXED:
            regs = [gpr(o) for o in ins.ops[1:]]
            regs = [r for r in regs if r]
            if regs and regs[0] in loaded:
                addr_ev.add(loaded[regs[0]])
            if len(regs) > 1 and regs[1] in loaded:
                # `lwzx rD, rA, rB`: rB is the index of rA, i.e. the integer.
                int_ev.add(loaded[regs[1]])
        elif ins.op in ARITH:
            for o in ins.ops[1:]:
                r = gpr(o)
                if r and r in loaded:
                    int_ev.add(loaded[r])
        w = writes(ins)
        if len(w) == 1:
            d = next(iter(w))
            if b and ins.op in ("lwz", "lwzu", "addi") and b[0] in base:
                loaded[d] = (base[b[0]], b[1])
            else:
                loaded.pop(d, None)
    return addr_ev - int_ev


def jump_table_targets(asm_text: str, module: str) -> set[str]:
    """Case-target addresses of the jump tables this unit's `bctr` dispatches through.

    dtk splits the table into a data unit, so the code alone cannot say where a `bctr`
    goes.  `match.augment_with_jump_tables` already resolves each entry to the
    `.L_<address>` label m2c needs; the same addresses are what the CFG needs to make a
    case entry reachable.  Returns uppercase 8-digit hex, the spelling `Insn.addr` uses.
    """
    names = set(re.findall(r"jumptable_[0-9A-Za-z_]+", asm_text))
    if not names:
        return set()
    data = M._load_data_asm(module)  # noqa: SLF001 - one implementation of the table read
    lines = data.splitlines()
    out: set[str] = set()
    for name in names:
        try:
            start = next(i for i, line in enumerate(lines) if line.startswith(f".obj {name}"))
        except StopIteration:
            continue
        for line in lines[start:]:
            if line.startswith(".endobj"):
                break
            m = re.match(r"\s*\.4byte\s+(\S+)\+0x([0-9A-Fa-f]+)", line)
            if not m:
                continue
            sym_m = re.match(r"fn_(?:[0-9A-Za-z]+_)?([0-9A-Fa-f]+)$", m.group(1))
            if sym_m:
                out.add(f"{int(sym_m.group(1), 16) + int(m.group(2), 16):08X}")
    return out


def recover(unit: str, relax: bool = False, own_ret_override: str | None = None) -> dict:
    """Everything the retail object says about one unit's missing type information.

    `relax` trades the callee's own arity for the arity this call site fills in.  The callee's
    body is the better evidence, but a prototype with more parameters than the caller has
    values for makes m2c emit `M2C_ERROR(Read from unset register $rN)`, which is a hard
    refusal by design - so the strict pass runs first and the relaxed one is the fallback that
    still produces a body.
    """
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    asm = M.unit_paths(module, stem)["asm"]
    if not asm.is_file():
        return {"unit": unit, "error": f"missing asm {asm}"}
    fname = function_name(asm)
    insns = parse_asm(asm)
    index = sig_lookup(module)
    shipped = shipped_signatures()
    verified = verified_prototypes()
    table = M.symbol_table(module)

    body = body_arity(insns)
    own = dict(index.get(stem) or {})
    own_gpr = max(int(own.get("gpr") or 0), body["gpr"])
    own_fpr = max(int(own.get("fpr") or 0), body["fpr"])
    writes_r3 = any("r3" in writes(i) for i in insns)
    writes_f1 = any("f1" in writes(i) for i in insns)
    own_ret = own.get("ret") or ""
    if own_ret in ("", "void"):
        own_ret = "f32" if writes_f1 else "void"
    own_ret = RET_TYPE.get(own_ret, "s32" if own_ret else "void")
    if own_ret == "s32" and not writes_r3:
        own_ret = "void"
    if own_ret_override:
        own_ret = own_ret_override
    # What a callee can be declared to return when only its own body proves it returns
    # something: a pointer-returning unit ends with `return f(...)`, and declaring `f` as int
    # there is "illegal implicit conversion from 'int' to 'void *'".
    tail_ret = own_ret if own_ret not in ("void", "") else "s32"

    # 1. prototypes for every callee, strongest evidence first:
    #    a byte-verified definition in src/ > the shipped SDK header > the recovered
    #    signature > what this caller alone fills in.
    protos: dict[str, str] = {}
    overridden: set[str] = set()
    calls = call_sites(insns)
    if "proto" in DISABLE:
        calls = []
    by_callee: dict[str, list[dict]] = {}
    for c in calls:
        by_callee.setdefault(c["callee"], []).append(c)
    for name, sites in by_callee.items():
        if not name or not re.match(r"^[A-Za-z_]\w*$", name) or name in (stem, fname):
            continue
        if name in verified:
            # Verified parameters, but the *return* class comes from this call site: a body
            # that assigns a pointer-returning call to an integer local does not compile
            # ("illegal implicit conversion from 'int' to 'void *'"), and the register class
            # is the only thing codegen depends on.  A site that ignores the result is
            # *absence* of evidence, not evidence of `void`: taking it declared
            # `fn_8015EFD0` void in `m2:fn_6_6918` while the next statement consumed f1,
            # which turned the whole 12 KB body into `M2C_ERROR(unset $f1)`.
            ret_cls = max((s["ret"]["class"] for s in sites),
                          key=lambda k: RET_RANK.get(k, 0))
            # Arity: a verified prototype with FEWER parameters than the registers this
            # call site fills cannot be what the caller called - the shipped code wrote
            # r4 (`li r4,0`) before `bl fn_8_40D0`, whose 0-parameter verified prototype
            # came from a single linear scan of its own body.  More arguments than the
            # prototype names is exactly the call, so the site raises the count.
            vparams = len(re.findall(r",", verified[name].split("(", 1)[1])) + 1 \
                if "(" in verified[name] else 0
            shown = [s["gpr"] for s in sites if s["gpr"] >= vparams]
            # The *smallest* site that still shows at least the verified parameters: a site
            # that writes r5 says nothing when another site of the same callee writes only
            # r3 and the extra register happens to hold a stale value (m2:fn_6_153D8 saw
            # `fn_8_4DDC` with 3 GPRs + 2 FPRs from leftovers and would not compile against
            # its verified `void fn(void *)`).
            site_gp = min(shown) if shown else vparams
            decl = retune(verified[name], RET_TYPE.get(ret_cls, "s32"))
            if site_gp > vparams:
                params = [f"s32 a{k}" for k in range(site_gp)]
                decl = re.sub(r"\([^()]*\)", f"({', '.join(params)})", decl, count=1)
            protos[name] = decl
            overridden.add(name)
            continue
        info = table.get(name)
        is_split = bool(info and info[2] == "function")
        if not is_split and name in shipped:
            # A real SDK symbol: the header is authoritative for the parameters, and the
            # call site only for the return class.  Overriding a shipped declaration is gated
            # on the object *contradicting* it - a site that proves a float or a pointer where
            # the header says `u32` is the xoris/0x4330 block in m8:fn_11_26A44 (defect
            # #1081) and nothing else needs touching.
            decl = shipped_decl(name)
            if decl:
                ret_cls = max((s["ret"]["class"] for s in sites),
                              key=lambda k: RET_RANK.get(k, 0))
                want = RET_TYPE.get(ret_cls)
                m = DECL.match(decl)
                have = m.group(1).strip() if m else ""
                if want and ret_cls in ("float", "double", "ptr", "u8", "u16") \
                        and have != want:
                    protos[name] = retune(decl, want)
                    overridden.add(name)
            continue
        sig = dict(index.get(name) or {})
        # A site that shows 0 forwards its own parameters and constrains nothing; among the
        # sites that do show a count, the smallest is the one every site satisfies.  Taking
        # the plain minimum let one pass-through site force an arity of 0, and taking the
        # callee's body let a 3-parameter prototype meet a 2-argument call, which mwcc
        # refuses outright.
        shown = [s["gpr"] for s in sites if s["gpr"]]
        gp = min(shown) if shown else 0
        fp = max(s["fpr"] for s in sites)
        varargs = any(s["varargs"] for s in sites) or bool(sig.get("varargs"))
        if varargs:
            # The prototype must stay variadic: `crclr cr1eq` in the listing is the caller
            # telling the ABI that the callee is variadic, and mwcc only emits it from a
            # variadic prototype.  The *padding* m2c adds for `...` is undone later, in
            # `trim_varargs`, from the argument count this object shows at each `bl`.
            sig.update({"gpr": gp, "fpr": fp, "varargs": True})
        else:
            # The callee's own body is authoritative for arity when the callee is a split
            # unit; the call site fills in when nothing else knows.  Floats always come from
            # the call site: a float parameter m2c cannot fill is an `M2C_ERROR(unset
            # register)`, i.e. a body that cannot be retail by construction.
            if not sig:
                sig = {"gpr": gp, "fpr": fp, "stack": 0, "varargs": False, "ret": "void"}
            else:
                sig["fpr"] = fp
                # The *caller* is what has to be reproduced, so its argument count wins
                # whenever it shows one.  A callee-body count that is higher produces
                # "function call 'f(int, int)' does not match 'f(int, int, int)'" - mwcc
                # refuses a call with fewer arguments than the prototype names.  A zero
                # caller count is not evidence of zero arguments: the arguments are already
                # in the registers because the caller forwards its own parameters, and
                # `f()` in C emits exactly that `bl` with no register setup.
                if gp:
                    sig["gpr"] = gp
        # The caller decides the return *class*: a body that ignores r3 must see `void`, or
        # m2c turns the statement into `return fn(...)`, which the shipped code never does.
        # The strongest evidence among the sites wins (see RET_RANK).
        ret = max((s["ret"]["class"] for s in sites),
                  key=lambda k: RET_RANK.get(k, 0))
        if ret == "void" and callee_returns_value(module, name, sig):
            # The block after this call did not read r3, but m2c's whole-function dataflow
            # may still use the value (a value that survives a branch).  Declaring `void`
            # there produces `p = fn();` against a void prototype, which mwcc refuses with
            # "illegal implicit conversion from 'void' to 'void *'".
            sig["ret"] = tail_ret
            protos[name] = proto_text(name, sig)
            overridden.add(name)
            continue
        sig["ret"] = RET_TYPE.get(ret, "s32")
        protos[name] = proto_text(name, sig)
        overridden.add(name)

    # 2. externs, typed by the section the shipped symbol lives in.  A *function* whose
    #    address is taken (`lis r4, fn_X@ha`) is not a call and not an object: it needs a
    #    declaration, and the index knows its shape.
    externs: dict[str, str] = {}
    refs = {} if "extern" in DISABLE else symbol_refs(insns)
    for name, access in sorted(refs.items()):
        if name in (stem, fname) or name in protos or name in verified:
            continue
        info = table.get(name)
        if info and info[2] == "function":
            sig = index.get(name)
            if sig:
                externs[name] = proto_text(name, dict(sig, varargs=False), ret_override="void")
            else:
                externs[name] = f"extern void {name}();"
            continue
        d = extern_type(name, module, access)
        if d:
            externs[name] = d

    # 3. the unit's own prototype, and a struct per parameter that is dereferenced
    gpr, fpr = own_gpr, own_fpr
    if relax:
        gpr, fpr = body["gpr"], body["fpr"]

    fields = {} if "struct" in DISABLE else param_fields(insns)
    ptrs = pointer_fields(insns)
    structs: list[str] = []
    ptypes: list[str] = []
    for k in range(gpr):
        f = dict(fields.get(k) or {})
        for k2, off in ptrs:
            if k2 == k:
                f[off] = "u8 *"
        if f:
            tag = f"S_{stem}_{k}"
            structs.append(struct_text(tag, f))
            ptypes.append(f"{tag} *arg{k}")
        else:
            ptypes.append(f"s32 arg{k}")
    for k in range(fpr):
        ptypes.append(f"f32 arg{gpr + k}")
    own_proto = ("" if "own" in DISABLE
                 else f"extern {own_ret} {fname}({', '.join(ptypes) or 'void'});")

    unset = unset_reads(insns, jump_table_targets(asm.read_text(errors="replace"), module))
    raw = structs + sorted(protos.values()) + sorted(externs.values())
    decls = [d for d in (sanitize_decl(x) if x.startswith("extern") else x for x in raw) if d]
    return {
        "unit": unit, "module": module, "stem": stem, "fname": fname,
        "insns": len(insns),
        "protos": protos, "externs": externs, "structs": structs,
        "own_proto": own_proto, "unset": unset, "overridden": sorted(overridden),
        "own_ret": own_ret, "relax": relax, "own_ret_override": own_ret_override,
        "calls": calls, "arity": {"gpr": gpr, "fpr": fpr},
        "decls": "\n".join(decls),
        "context": "\n".join(
            ["", "/* ---- recovered from the retail object by tools/relift.py ---- */"]
            + decls + [sanitize_decl(own_proto) or own_proto, ""]),
    }


def filtered_ctx(overridden: set[str]) -> str:
    """The shipped context with every stale prototype this unit overrides removed.

    m2c's C parser rejects a name declared twice with different types, and `ctx.h` declares
    4,631 split functions with arities inferred by a single linear scan that cannot see a
    parameter used as a load base (`lwz r3, 0xe4(r3)` gives arity 0).  Overriding those
    prototypes is the point of this tool, so the stale line has to go rather than conflict.
    """
    if not CTX.is_file():
        return ""
    if not overridden:
        return CTX.read_text(errors="replace")
    pat = re.compile(r"^extern\s[^;]*\b(" +
                     "|".join(re.escape(n) for n in sorted(overridden)) + r")\s*\(", re.M)
    out = []
    for line in CTX.read_text(errors="replace").splitlines():
        if pat.match(line):
            continue
        out.append(line)
    return "\n".join(out)


# ---------------------------------------------------------------- lift

UNSET_ERR = re.compile(r"M2C_ERROR\(/\*\s*Read from unset register \$(\w+)\s*\*/\)")
UNSUPPORTED = re.compile(r"M2C_ERROR\(/\*\s*Unsupported instruction([^*]*)\*/\)")


def _m2c(asm: Path | str, ctx_paths: list[Path], gotos: bool = False) -> tuple[str, str]:
    cmd = [sys.executable, "-m", "m2c", "-t", "ppc-mwcc", "--valid-syntax",
           "--globals", "none"]
    # `asm` may be the retail listing or that listing with its jump-table data appended.
    asm_src = asm if isinstance(asm, Path) else None
    if asm_src is None:
        tmp = WORK / "asm" / f"aug_{abs(hash(asm)):016x}.s"
        tmp.parent.mkdir(parents=True, exist_ok=True)
        tmp.write_text(asm)
        asm_src = tmp
    # A switch is real only when retail dispatches through the CTR; m2c
    # otherwise invents jump tables for straight if/else-if chains (measured:
    # m8:fn_11_13240, no bctr/mtctr in retail, a 19-case switch from m2c).
    # `M2C_NO_SWITCHES=1` forces the off mode even when the unit has a real table -
    # m2c's shape heuristic invents one switch per dense cmp/branch chain, and a unit
    # that already has a table (m2:fn_6_6918: retail 1 switch, m2c 97) has to be lifted
    # without it and have the one real switch written by hand.
    if os.environ.get("M2C_NO_SWITCHES"):
        cmd.append("--no-switches")
    elif not os.environ.get("M2C_SWITCHES"):
        asm_text = asm_src.read_text(errors="replace")
        if not re.search(r"\b(?:bctr|bcctr|mtctr)\b", asm_text):
            cmd.append("--no-switches")
    for c in ctx_paths:
        cmd += ["--context", str(c)]
    if gotos:
        cmd.append("--gotos-only")
    cmd.append(str(asm_src))
    proc = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True,
                          env={**os.environ, "PYTHONPATH": str(ROOT / "tools")})
    return proc.stdout, proc.stderr


def lift(unit: str, rec: dict | None = None, gotos: bool = False) -> dict:
    """m2c + clean for one unit with the recovered context; no compile, no verdict.

    A prototype whose arity exceeds what the call site fills makes m2c refuse with
    `M2C_ERROR(Read from unset register)`.  That refusal is useful evidence - it means the
    callee-body arity was too high for this caller - so the second attempt relaxes the
    prototypes to the arity the object shows and keeps the first result's diagnosis.
    """
    rec = rec or recover(unit)
    if rec.get("error"):
        return {"unit": unit, "built": False, "error": rec["error"], "src": ""}
    asm = M.unit_paths(rec["module"], rec["stem"])["asm"]
    ov = WORK / "ctx" / f"{rec['module']}__{rec['stem']}.h"
    ov.parent.mkdir(parents=True, exist_ok=True)
    ov.write_text(rec["context"])
    ctx_paths = ([CTX] if CTX.is_file() else []) + [ov]
    # A `switch` is only reconstructable if m2c can see the table: dtk splits it into a
    # data unit, so the code's `mtctr` has no definition without the entries copied in.
    input_asm = M.augment_with_jump_tables(asm.read_text(errors="replace"), rec["module"])
    text, err = _m2c(input_asm, ctx_paths, gotos)
    if "Decompilation failure" in text or "Internal error" in text or not text.strip():
        if gotos:
            if not rec.get("relaxed"):
                rec2 = recover(unit, relax=True)
                rec2["relaxed"] = True
                out = lift(unit, rec2, gotos=False)
                out["relaxed"] = True
                if out.get("built"):
                    return out
            return {"unit": unit, "built": False, "error": (err or text)[-800:], "src": ""}
        return lift(unit, rec, gotos=True)
    raw_unset = UNSET_ERR.findall(text)
    unsup = UNSUPPORTED.findall(text)
    unset = raw_unset
    if unset and not rec.get("relaxed") and not gotos:
        rec2 = recover(unit, relax=True)
        rec2["relaxed"] = True
        out = lift(unit, rec2, gotos=False)
        if out.get("built") and not out.get("unset"):
            out["relaxed"] = True
            out["first_pass_unset"] = unset
            return out
    text = M.sanitize_source(text, rec["module"])
    text, counts = __import__("m2c_clean").clean(text)
    # Variadic padding: keep the prototype variadic (so mwcc emits `crclr cr1eq`) and cut the
    # invented arguments back to the count this object shows at each `bl`.
    var_sites = {}
    for c in rec["calls"]:
        if c["varargs"]:
            var_sites.setdefault(c["callee"], []).append(c["gpr"] + c["fpr"])
    if "trim" in DISABLE:
        var_sites = {}
    text, counts["varargs_trim"] = trim_varargs(text, var_sites)
    text, counts["indirect_call"] = fix_indirect_calls(text)
    text, counts["stack_slot"] = declare_stack_slots(text)
    # Whatever is left after the cleaner is a real refusal, not an invented argument.
    unset = UNSET_ERR.findall(text)
    # The recovered declarations are part of the source, not just of m2c's context: a body
    # that compiles only while a side file is on the include path is not a body a drain can
    # install, and `unit_sections` would reject it at the link step anyway.
    head = '#include "types.h"\n'
    if rec["decls"].strip():
        head += "\n" + rec["decls"] + "\n"
    text = head + "\n" + text.lstrip()
    # DEFECT #1079: the body still referenced an UNDECLARED `sp`
    # (`M2C_FIELD(sp, f64 *, -0x10)`) because relift stopped before match.apply_lift_frame - the
    # pass that rewrites m2c's fake stack argument into a calibrated local array. The one tool
    # whose purpose is "lift with the inputs m2c is missing" was emitting a body the pipeline
    # could not score. Apply the frame pass, then the compile-repair pass, exactly as
    # match.lift does; a body handed to a caller must compile.
    # DEFECT #1092: the frame pass is for a body that still uses m2c's fake `sp` argument. A
    # body that ALREADY carries an `sp_frame` declaration (because match.lift ran it) got a
    # SECOND declaration, and the result did not compile. Apply it only when it is needed.
    _needs_frame = ("sp_frame" not in text) and ("(sp)" in text or " sp," in text
                                                or "(s8 *)(sp)" in text or "(sp +" in text)
    try:
        _asm_text = M.unit_paths(rec["module"], rec["stem"])["asm"].read_text(errors="replace")
        _tmp = WORK / "frames" / f"{rec['module']}__{rec['stem']}.c"
        _tmp.parent.mkdir(parents=True, exist_ok=True)
        if _needs_frame:
            text = M.apply_lift_frame(rec["module"], rec["stem"], text, _asm_text, _tmp)
    except Exception as exc:  # noqa: BLE001 - the frame pass is best effort, but say so
        counts["frame_pass_error"] = f"{type(exc).__name__}: {exc}"[:200]
    try:
        _fix = WORK / "frames" / f"{rec['module']}__{rec['stem']}.fixed.c"
        text = M.autofix_compile(text, "GC/2.6", work=_fix)
    except Exception as exc:  # noqa: BLE001
        counts["autofix_error"] = f"{type(exc).__name__}: {exc}"[:200]
    # m2c emits its own copies of the declarations the context already carries; keep the
    # recovered ones and drop the duplicates so the body compiles on its own.
    return {"unit": unit, "built": True, "src": text, "error": "",
            "unset": unset, "unsupported": unsup, "clean": counts,
            "context": str(ov), "insns": rec["insns"]}


# ---------------------------------------------------------------- measure
#
# The bar is `tools/unit_sections.py:one` - the installer's own verdict.  A private scorer
# that disagrees with the drain is how a wave reports 100% and installs nothing.

def _retail_sig(unit: str):
    """Identity of the retail object this unit is scored against, right now.

    A lane measures against `build/GF7E01/obj/<unit>.o`, and any concurrent install, drain
    or re-split REPLACES that object. The same source then scores differently between two
    calls seconds apart - wdiff reported 53.19 and then 100.00 for an identically-hashed body
    (defect #1027), and a lane re-derived a unit the factory had already closed. The
    signature is what tells a measurement that the ground moved under it.
    """
    try:
        import match as _M  # noqa: PLC0415
        module = unit.partition(":")[0] or "main"
        stem = unit.rpartition(":")[2]
        path = _M.unit_paths(module, stem)["retail"]
        st = path.stat()
        return (str(path), st.st_mtime_ns, st.st_size)
    except Exception:  # noqa: BLE001 - no object is a normal state for an unbuilt unit
        return None


def measure(unit: str, source: Path, compiler: str, flags: list[str],
            post: str = "", seq: bool = False, _retry: bool = True) -> dict:
    """Measure one body, retrying ONCE if the retail object changed underneath it."""
    before = _retail_sig(unit)
    out = _measure_once(unit, source, compiler, flags, post, seq)
    after = _retail_sig(unit)
    if _retry and before and after and before != after:
        out = _measure_once(unit, source, compiler, flags, post, seq)
        out["retail_rebuilt"] = True
    return out


def _measure_once(unit: str, source: Path, compiler: str, flags: list[str],
                  post: str = "", seq: bool = False) -> dict:
    import unit_sections as U  # noqa: PLC0415
    import io
    import contextlib
    built: list = []
    buf = io.StringIO()
    try:
        with contextlib.redirect_stdout(buf):
            rc = U.one(unit, str(source), compiler, flags, post, built=built, seq=seq)
    except SystemExit as exc:                      # noqa: PERF203 - a refusal, not a crash
        return {"unit": unit, "ok": False, "pct": 0.0, "built": False,
                "why": f"unit_sections exited {exc.code}", "report": buf.getvalue()}
    except Exception as exc:                       # noqa: BLE001 - name it, do not hide it
        return {"unit": unit, "ok": False, "pct": 0.0, "built": False,
                "why": f"measurement failed: {exc}", "report": buf.getvalue()}
    score = (built[0].get("score") if built else {}) or {}
    report = buf.getvalue()
    seq_exact = folded_exact = None
    size_equal = None
    try:
        import body_report as _BR  # noqa: PLC0415
        import match as _M  # noqa: PLC0415
        from pathlib import Path as _P  # noqa: PLC0415
        if built and built[0].get("built"):
            retail = _P(_M.unit_paths(*(unit.partition(":")[0] or "main",
                                        unit.rpartition(":")[2]))["retail"])
            m = _BR.metrics(_P(built[0]["obj"]), retail)
            seq_exact, folded_exact = m["seq_exact"], m["folded_exact"]
            size_equal = m.get("size_equal")
    except Exception:  # noqa: BLE001
        pass
    return {"unit": unit, "ok": rc == 0, "pct": float(score.get("pct") or 0.0),
            "seq_exact": seq_exact, "folded_exact": folded_exact,
            "size_equal": size_equal,
            "built": bool(built and built[0].get("built")), "score": score,
            "obj": str(built[0]["obj"]) if built else "",
            "report": report, "why": "" if rc == 0 else _first_reason(report)}


def _first_reason(report: str) -> str:
    for line in report.splitlines():
        s = line.strip()
        if s and not s.startswith(("sequence:", "residual:", "pool:")):
            return s.split(": ", 1)[-1] if ": " in s else s
    return ""


def _compile_error(report: str) -> str:
    """The compiler's first complaint, normalised, so a population can be counted.

    `unit_sections` prints the compiler's last 800 characters, which is the *last* error, not
    the first: an implicit-conversion cascade reads as one "illegal operand" and hides the
    cause.  The first `Error:` line is the one to fix.
    """
    lines = report.splitlines()
    for i, line in enumerate(lines):
        if "Error:" in line:
            detail = " ".join(x.strip() for x in lines[i + 1:i + 3])
            return f"{line.split('Error:')[-1].strip()} {detail}"[:160]
    return ""


# ---------------------------------------------------------------- varargs trim
#
# m2c pads a `...` call with every argument register that *might* hold a value, and its
# "might" is per function, not per call: `fn_801E26F4` writes r4 and r5 for an earlier call
# and every later `fn_801E0538(fmt)` comes out with three arguments.  The object says how many
# each call passes (the registers written since the previous call), so the extra arguments are
# removed by position.  The rewrite is gated on the body having exactly as many calls to that
# callee as the listing has `bl`s to it: if the counts disagree the mapping is not a mapping
# and nothing is touched.

CALLTXT = re.compile(r"(?<![\w.>])([A-Za-z_]\w*)\s*\(")
# A call whose callee expression is an *index*: a jump table, a vtable, a dispatch table.
# m2c writes `lbl_8021D268[(arg2 * 4) & 0x1C](args)`, which C rejects with "call of
# non-function" because the expression has integer type.  Casting it to an unprototyped
# function pointer is the smallest edit that makes the same machine code expressible, and
# unprototyped `()` accepts the argument list m2c recovered.
INDIRECT = re.compile(r"\b([A-Za-z_]\w*\s*\[[^\]]*\])\s*\(")


def fix_indirect_calls(text: str) -> tuple[str, int]:
    """`table[i](a, b)` -> `((void (*)())table[i])(a, b)`."""
    n = 0
    out = []
    pos = 0
    for m in INDIRECT.finditer(text):
        if m.start() < pos:
            continue
        expr = m.group(1)
        if text[:m.start()].rstrip().endswith("(") and text[:m.start()].rstrip().endswith("(*"):
            continue
        out.append(text[pos:m.start()])
        out.append(f"((void (*)()){expr})(")
        pos = m.end()
        n += 1
    out.append(text[pos:])
    return "".join(out), n


def _split_args(text: str, open_at: int) -> tuple[list[str], int] | None:
    """Split the argument list of the call whose `(` is at `open_at`; return (args, close).

    Depth-aware: `f(g(a, b), c)` has two arguments, not three, and a naive `split(",")` would
    cut inside the inner call and turn a correct lift into a compile error.
    """
    depth = 0
    i = open_at
    start = open_at + 1
    args: list[str] = []
    while i < len(text):
        ch = text[i]
        if ch in "([{":
            depth += 1
            if depth == 1:
                start = i + 1
        elif ch in ")]}":
            depth -= 1
            if depth == 0:
                last = text[start:i].strip()
                if last or args:
                    args.append(last)
                return args, i
        elif ch == "," and depth == 1:
            args.append(text[start:i].strip())
            start = i + 1
        i += 1
    return None


def trim_varargs(text: str, sites: dict[str, list[int]]) -> tuple[str, int]:
    """Cut m2c's padded variadic arguments down to what each call site passes."""
    if not sites:
        return text, 0
    # Where each variadic callee is called in the body, in order.
    spans: dict[str, list[int]] = {}
    for m in CALLTXT.finditer(text):
        name = m.group(1)
        if name in sites:
            spans.setdefault(name, []).append(m.end() - 1)
    cuts = 0
    edits: list[tuple[int, int, str]] = []
    for name, opens in spans.items():
        counts = sites[name]
        if len(opens) != len(counts):
            continue
        for open_at, keep in zip(opens, counts):
            got = _split_args(text, open_at)
            if got is None:
                continue
            args, close = got
            if len(args) <= keep:
                continue
            edits.append((open_at + 1, close, ", ".join(args[:keep])))
    for start, end, repl in sorted(edits, reverse=True):
        text = text[:start] + repl + text[end:]
        cuts += 1
    return text, cuts


# ---------------------------------------------------------------- recipes
#
# The compiler and flags are part of the measurement, not of the body: a correct body at the
# wrong recipe is a wrong measurement, and `-use_lmw_stmw`, `-O4,s` and `-func_align` change
# the code without changing the source.  Start from the unit's registered home recipe and
# vary only the axes that are genuinely unknown.

def recipes(unit: str, extra: list[tuple[str, list[str]]] | None = None) -> list[tuple[str, list[str]]]:
    import w_small2_registry as R  # noqa: PLC0415
    home_comp, home_flags = R.home(unit)
    out: list[tuple[str, list[str]]] = [(home_comp, list(home_flags))]
    for opt in ("-O4,p", "-O4,s", "-O3,p", "-O2,p"):
        if opt not in home_flags:
            out.append((home_comp, [opt] + list(home_flags)))
    for comp in ("GC/1.3", "GC/2.6", "GC/1.2.5n", "GC/1.1p1"):
        if comp != home_comp:
            out.append((comp, list(home_flags)))
    # The frame shape: a 4+ register save is `stmw`/`lmw` at -use_lmw_stmw on and four `stw`
    # at off, and the shipped image uses both.
    other = [f for f in home_flags if f not in ("-use_lmw_stmw", "off")]
    if "off" in home_flags:
        out.append((home_comp, [f for f in home_flags if f != "off"]))
    else:
        out.append((home_comp, home_flags + ["-use_lmw_stmw", "off"]))
    del other
    seen, uniq = set(), []
    for c, f in out + (extra or []):
        key = (c, tuple(f))
        if key in seen:
            continue
        seen.add(key)
        uniq.append((c, list(f)))
    return uniq


# ---------------------------------------------------------------- residual class

def classify(meas: dict, seq_text: str = "") -> str:
    """One name for what is still different, so the population can be counted."""
    if meas.get("ok"):
        return "exact"
    why = meas.get("why") or ""
    if "does not compile" in why:
        return "compile"
    report = meas.get("report") or ""
    size = re.search(r"\.text: candidate (\d+) B, retail (\d+) B", report)
    if size:
        return f"size:{(int(size.group(1)) - int(size.group(2))) // 4:+d}insn"
    if "relocations differ" in why:
        return "relocation"
    for line in report.splitlines():
        if line.strip().startswith("residual:"):
            seq_text = line.strip()
            break
    low = seq_text.lower()
    if "insert" in low or "delete" in low:
        return "size:aligned"
    if "swap" in low or "reorder" in low or "move" in low:
        return "schedule"
    if "substitute" in low:
        return "opcode-substitution"
    if "register" in low:
        return "regalloc"
    return "text-differs"


def _residual_line(report: str) -> str:
    for line in report.splitlines():
        s = line.strip()
        if s.startswith("residual:"):
            return s.split(":", 1)[1].strip()
    return ""


STACK_SLOT = re.compile(r"\bsp[0-9A-Fa-f]+\b")
LOCAL_DECL = re.compile(r"^[ \t]*(?:const\s+)?(?:u8|u16|u32|s8|s16|s32|f32|f64|int|char"
                        r"|M2C_UNK\d*|void)[ \t\*]+([A-Za-z_]\w*)[ \t]*"
                        r"(?:\[[^\]]*\])?[ \t]*;", re.M)
FUNC_OPEN = re.compile(r"^[A-Za-z_][\w \t\*]*?\b[A-Za-z_]\w*\s*\([^;{}]*\)\s*\{\s*$")


def declare_stack_slots(text: str) -> tuple[str, int]:
    """Declare the stack-slot names m2c invented, per function, when it forgot to.

    m2c models a `sp`-relative access as a local named `sp<offset>` (`sp8`, `spC`).  It
    declares most of them and occasionally uses one it did not, which mwcc reports as
    `undefined identifier 'spC'`.  Declaring the missing ones is mechanical; declaring the
    present ones again is `object 'sp8' redefined`, so the declaration set is per function and
    only the difference is inserted.
    """
    lines = text.splitlines()
    out: list[str] = []
    added = 0
    i = 0
    while i < len(lines):
        line = lines[i]
        out.append(line)
        if not FUNC_OPEN.match(line.rstrip()):
            i += 1
            continue
        # Find this function's body by brace balance.
        depth = line.count("{") - line.count("}")
        body: list[str] = []
        j = i + 1
        while j < len(lines):
            depth += lines[j].count("{") - lines[j].count("}")
            body.append(lines[j])
            j += 1
            if depth <= 0:
                break
        used = set(STACK_SLOT.findall("\n".join(body)))
        # Declarations are collected from the whole text: m2c sometimes declares the slot at
        # file scope (`extern u32 sp10;`) and sometimes inside the function, and a local added
        # on top of a file-scope one is `object 'sp10' redefined`.
        declared = set(LOCAL_DECL.findall(text)) | set(
            re.findall(r"extern\s+[\w ]*\b(sp[0-9A-Fa-f]+)\s*;", text))
        # ... and m2c can declare the same slot twice in one scope (`u32 sp10;` then
        # `M2C_UNK sp10;`), which is `object 'sp10' redefined`.  Keep the first.
        seen: set[str] = set()
        kept: list[str] = []
        for line in body:
            m = LOCAL_DECL.match(line)
            if m and m.group(1) in seen:
                continue
            if m:
                seen.add(m.group(1))
            kept.append(line)
        body = kept
        body_text = "\n".join(body)
        used = set(STACK_SLOT.findall(body_text))
        declared |= seen
        missing = sorted(used - declared)
        for name in missing:
            out.append(f"    u32 {name};")
            added += 1
        out.extend(body)
        i = j
    return "\n".join(out) + ("\n" if text.endswith("\n") else ""), added


def repair_source(text: str, unit: str, compiler: str, flags: list[str],
                  module: str, stem: str) -> str:
    """Make an m2c lift compile, using the project's own rule engine.

    `tools/lift_scaffold.py` is a table of rules written against the compiler's diagnostics
    (cast-conv, ptr-base-deref, unproto, undef-ident, m2c-unset, deref-void, ...) and it takes
    the whole corpus from 93.3 % to 96.7 % compiling.  Writing a second, narrower repair path
    here is how a project ends up with two answers to one question - and the narrower one
    (`match.autofix_compile`, which only answers implicit conversions) left 29 of these 231
    units without a compilable body.

    Every worker gets its own scratch file: two workers writing the same path hand each other's
    text back and "does not compile" is then reported for a source that compiles on its own.
    """
    import lift_scaffold  # noqa: PLC0415 - the rule engine, one implementation
    work = WORK / ".scaffold" / f"{module}__{stem}.c"
    work.parent.mkdir(parents=True, exist_ok=True)
    try:
        ok, fixed, _ctx, _log = lift_scaffold.repair(text, work, compiler, flags)
        return fixed if ok else ""
    except Exception:  # noqa: BLE001 - a repair that fails leaves the body as it was
        return ""


def incumbent_body(unit: str) -> str | None:
    """The body the audit recorded for this unit (the one this wave is compared against)."""
    c = conn()
    row = c.execute("SELECT prior_src FROM w_tools_first_unit WHERE unit=?", (unit,)).fetchone()
    c.close()
    return (row[0] or None) if row else None


# ---------------------------------------------------------------- per-unit driver

def relift_unit(unit: str, budget: int = 8, keep: bool = True) -> dict:
    """Recover, lift and measure one unit.  Returns the ledger row plus the body."""
    out = {"unit": unit, "src": "", "pct": 0.0, "exact": False, "compiler": "",
           "flags": "", "residual_class": "", "note": "", "pct_before": 0.0,
           "unliftable": ""}
    c = conn()
    row = c.execute("SELECT bytes, best_pct, prior_pct FROM w_tools_first_unit WHERE unit=?",
                    (unit,)).fetchone()
    c.close()
    if row:
        out["bytes"] = row[0]
        out["pct_before"] = float(row[1] if row[1] is not None else (row[2] or 0.0))
    if not out.get("bytes"):
        # `w_tools_first_unit` only ever held the units that wave ran, so every other unit
        # was written to the ledger with `bytes=0` and the ledger could not be ordered by
        # size - which is the order a lane is supposed to work in.  The size is in the retail
        # object, which is the same evidence the rest of the row is measured against.
        try:
            module, _, stem = unit.rpartition(":")
            retail = M.unit_paths(module, stem)["retail"]
            out["bytes"] = M.section_map(retail).get(".text", ("", 0, b""))[1]
        except Exception:  # noqa: BLE001 - a size is a convenience, not a measurement
            out["bytes"] = 0
    rec = recover(unit)
    if rec.get("error"):
        out["note"] = rec["error"]
        out["residual_class"] = "no-asm"
        return out
    if rec["unset"]:
        reg = rec["unset"][0]
        out["unliftable"] = f"{reg['reg']}@{reg['addr']}"
        out["residual_class"] = f"unliftable:{reg['reg']}"
        out["note"] = f"{reg['reg']} read with no definition: {reg['insn']}"
        return out
    lifted = lift(unit, rec)
    if not lifted.get("built"):
        out["note"] = (lifted.get("error") or "")[-300:]
        out["residual_class"] = "lift-failed"
        return out
    if lifted.get("unset"):
        # An `M2C_ERROR(unset register)` *argument* is deleted by `m2c_clean` (it is an
        # argument m2c invented, not one the object passes).  A value that survives into the
        # body is not repairable and is reported, never emitted.
        reg = lifted["unset"][0]
        out["unliftable"] = f"m2c:{reg}"
        out["residual_class"] = f"unliftable:{reg}"
        out["note"] = "m2c read an unset register that survives into the body"
        out["src"] = lifted["src"]
        return out
    d = WORK / "bodies" / f"{rec['module']}__{rec['stem']}.c"
    d.parent.mkdir(parents=True, exist_ok=True)
    d.write_text(lifted["src"])
    d.with_suffix(".alt.c").unlink(missing_ok=True)
    best = None
    for comp, flags in recipes(unit)[:budget]:
        m = measure(unit, d, comp, flags)
        m["compiler"], m["flags"] = comp, " ".join(flags)
        if best is None or (m["ok"], m["built"], m["pct"]) > (best["ok"], best["built"], best["pct"]):
            best = m
        if m["ok"]:
            break
    if not best["built"] and best["compiler"]:
        # m2c types an expression from its use, so its output still carries implicit
        # int<->pointer conversions that mwcc refuses.  `match.autofix_compile` is the
        # project's answer (it asks the compiler for the target type and inserts that cast);
        # using it here keeps one implementation of "make this compile" instead of two.
        fixed = repair_source(lifted["src"], unit, best["compiler"], best["flags"].split(),
                              rec["module"], rec["stem"])
        if fixed and fixed != lifted["src"]:
            d.write_text(fixed)
            m = measure(unit, d, best["compiler"], best["flags"].split())
            m["compiler"], m["flags"] = best["compiler"], best["flags"]
            if (m["built"], m["pct"]) > (best["built"], best["pct"]):
                best, lifted = m, dict(lifted, src=fixed)
    if not best["ok"] and best["built"]:
        # One sequence-aligned pass over the winning recipe names the residual in a line.
        best = dict(best, report=measure(unit, d, best["compiler"],
                                        best["flags"].split(), seq=True)["report"])
    # The comparison has to be like for like: the incumbent body measured at its own recorded
    # recipe and the re-lift measured at a different one is not a delta, it is two numbers.
    # Every unit therefore also has its stored body re-measured at the winning recipe, and a
    # re-lift is only ever credited for what it beats.
    # The unit's own return type changes the *shape* of the body: `if (c) return v;` compiles
    # to `bne arm / b end / arm:` where `if (c) return;` compiles to a single inverted
    # branch.  The shipped compiler emitted the two-branch form, which is the difference
    # between 42% and byte-exact on `m4:fn_8_2BD4`.  The return type is not recoverable from
    # the object alone when the function has no caller in the tree, so it is searched: one
    # alternative, one recipe, and only kept when it measures better or exact.
    if not best["ok"]:
        alt = "s32" if (rec.get("own_ret") in ("void", "")) else "void"
        try:
            rec2 = recover(unit, relax=bool(rec.get("relax")), own_ret_override=alt)
            lift2 = lift(unit, rec2)
            if lift2.get("built"):
                d2 = WORK / "bodies" / f"{rec['module']}__{rec['stem']}.alt.c"
                d2.write_text(lift2["src"])
                m2 = measure(unit, d2, best["compiler"], best["flags"].split())
                if (m2["ok"], m2["built"], m2["pct"]) > (best["ok"], best["built"],
                                                         best["pct"]):
                    m2["compiler"], m2["flags"] = best["compiler"], best["flags"]
                    best, lifted = m2, dict(lifted, src=lift2["src"])
                    out["own_ret_alt"] = alt
                else:
                    d2.unlink(missing_ok=True)
        except Exception:  # noqa: BLE001 - the search is a bonus, never a blocker
            pass
    inc = incumbent_body(unit)
    if inc is not None and not best["ok"]:
        saved = d.with_suffix(".before.c")
        saved.write_text(inc)
        mb = measure(unit, saved, best["compiler"], best["flags"].split())
        out["pct_before_here"] = round(mb["pct"], 2)
        if mb["ok"]:
            out["note"] = "stored body is exact at this recipe; the re-lift is not adopted"
    out.update({"pct": best["pct"], "exact": bool(best["ok"]), "compiler": best["compiler"],
                "flags": best["flags"], "src": lifted["src"],
                "residual_class": classify(best, _residual_line(best.get("report") or "")),
                "note": (best.get("report") or "").strip().splitlines()[-1][:300]
                if (best.get("report") or "").strip() else best.get("why", "")[:300]})
    if out.get("pct_before_here") is not None:
        out["note"] = (f"stored@{best['compiler']}={out['pct_before_here']}; "
                       + (out.get("note") or ""))[:400]
    if not best["built"]:
        # m2c models a frame-relative access as a variable named `sp<offset>`.  The caller's
        # stack layout is not in this object - a prototype, a struct layout and a section type
        # cannot recover it - so a body that still needs one is reported, not emitted.  The
        # extab wave named the same class from the other end of the image.
        if STACK_SLOT.search(lifted.get("src") or ""):
            out["residual_class"] = "unliftable:sp"
            out["note"] = ("stack-relative access m2c could not type "
                           "(sp<offset> variable remains); the caller's frame is not in the "
                           "object")
            return out
        err = _compile_error(best.get("report") or "")
        if err:
            out["note"] = ("compile:" + err)[:400]
    return out


def _worker(args: tuple) -> dict:
    unit, budget = args
    tmp = WORK / ".tmp" / str(os.getpid())
    tmp.mkdir(parents=True, exist_ok=True)
    os.environ["MWCC_TMP"] = str(tmp)
    try:
        return relift_unit(unit, budget)
    except Exception as exc:  # noqa: BLE001 - a crashing unit must not stop the wave
        import traceback
        return {"unit": unit, "exact": False, "pct": 0.0, "pct_before": 0.0,
                "residual_class": "error", "note": f"{exc}\n{traceback.format_exc()[-500:]}",
                "src": "", "compiler": "", "flags": "", "unliftable": ""}


# ---------------------------------------------------------------- CLI

def journal(tool: str, cmd: str, observed: str, why: str, fix: str = "",
            severity: str = "medium") -> None:
    c = conn()
    c.execute("INSERT INTO w_relift_tool (tool, command_exactly_as_run, input, expected, "
              "observed, why_it_matters, workaround_you_used, units_blocked, bytes_blocked, "
              "severity, ts) VALUES (?,?,?,?,?,?,?,?,?,?,?)",
              (tool, cmd, "", "", observed, why, fix, "", 0, severity, time.time()))
    c.commit()
    c.close()


def record(rows: list[dict]) -> int:
    """Write the wave's rows without ever demoting a unit that was already exact.

    A unit measured byte-exact is exact: re-running the lift cannot make the same body stop
    matching retail.  An `INSERT OR REPLACE` from a later pass (a re-run that has not yet
    redone the statement-order search) would silently drop it, so an existing `exact` row is
    left alone unless the new row is exact too.
    """
    c = conn()
    now = time.time()
    keep = {r[0] for r in c.execute("SELECT unit FROM w_relift_ledger WHERE exact=1")}
    out = []
    for r in rows:
        if r["unit"] in keep and not r.get("exact"):
            continue
        out.append((r["unit"], int(r.get("bytes") or 0), float(r.get("pct_before") or 0.0),
                    float(r.get("pct") or 0.0), int(bool(r.get("exact"))),
                    r.get("compiler", ""), r.get("flags", ""), r.get("residual_class", ""),
                    (r.get("note") or "")[:400], now))
    c.executemany(
        "INSERT OR REPLACE INTO w_relift_ledger "
        "(unit, bytes, pct_before, pct_after, exact, compiler, flags, residual_class, note, ts)"
        " VALUES (?,?,?,?,?,?,?,?,?,?)", out)
    c.commit()
    c.close()
    return len(out)


def _after(r: dict) -> float:
    return float(r.get("pct") if r.get("pct") is not None else (r.get("pct_after") or 0))


def _before(r: dict) -> float:
    return float(r.get("pct_before") or 0)


def summary(rows: list[dict]) -> str:
    import collections
    n = len(rows)
    exact = [r for r in rows if r.get("exact")]
    before = [_before(r) for r in rows]
    after = [_after(r) for r in rows]
    up = [r for r in rows if _after(r) > _before(r) + 0.01]
    same = [r for r in rows if abs(_after(r) - _before(r)) <= 0.01]
    down = [r for r in rows if _after(r) < _before(r) - 0.01]
    band = [r for r in rows if 3 <= _before(r) <= 50]
    band_exact = [r for r in band if r.get("exact")]
    lines = [
        f"units: {n}",
        f"exact: {len(exact)}  (from the 3-50% band: {len(band_exact)} of {len(band)})",
        f"improved: {len(up)}  unchanged: {len(same)}  lower: {len(down)}",
        f"pct_before mean {sum(before) / max(n, 1):.2f}  median "
        f"{sorted(before)[n // 2] if n else 0:.2f}",
        f"pct_after  mean {sum(after) / max(n, 1):.2f}  median "
        f"{sorted(after)[n // 2] if n else 0:.2f}",
    ]
    for name, cnt in collections.Counter(r.get("residual_class") or "?" for r in rows).most_common():
        lines.append(f"  {name:28s} {cnt}")
    return "\n".join(lines)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", default=None)
    ap.add_argument("--ledger", default=None,
                    help="run every unit in this table (default column `unit`)")
    ap.add_argument("--table", default="w_tools_first_unit")
    ap.add_argument("--jobs", type=int, default=max(2, (os.cpu_count() or 4) - 2))
    ap.add_argument("--budget", type=int, default=8, help="max recipes per unit")
    ap.add_argument("--sig-index", nargs="*", default=None)
    ap.add_argument("--show", default=None, help="print the recovered inputs for one unit")
    ap.add_argument("--lift", default=None, help="write the re-lifted body for one unit")
    ap.add_argument("--check-path", action="store_true")
    ap.add_argument("--summary-only", action="store_true")
    ap.add_argument("--diagnose", action="store_true",
                    help="after the wave, measure instruction content/order for every unit")
    ap.add_argument("--report", action="store_true", help="print the ledger report only")
    ap.add_argument("--disable", default=None,
                    help="comma list of recovered inputs to drop: proto,struct,extern,own,trim")
    ap.add_argument("--tag", default="", help="suffix for the ledger's residual_class")
    ap.add_argument("--ablate", default=None,
                    help="measure into w_relift_ablation under this tag instead of the ledger")
    ap.add_argument("--order-pass", action="store_true",
                    help="search statement order for units whose instruction content is right")
    ap.add_argument("--min-bag", type=float, default=88.0)
    ap.add_argument("--order-budget", type=int, default=44)
    ap.add_argument("--diagnose-only", action="store_true",
                    help="re-measure content and order for the units already in the ledger")
    ap.add_argument("--census", action="store_true",
                    help="count the remaining instruction gap by mnemonic")
    a = ap.parse_args(argv)

    if a.check_path:
        return check_path()
    if a.report:
        c = conn()
        rows = [dict(zip(("unit", "bytes", "pct_before", "pct_after", "exact", "compiler",
                          "flags", "residual_class", "note", "ts"), r))
                for r in c.execute("SELECT unit,bytes,pct_before,pct_after,exact,compiler,"
                                   "flags,residual_class,note,ts FROM w_relift_ledger")]
        c.close()
        print(summary(rows))
        return 0
    if a.sig_index is not None:
        mods = a.sig_index or modules()
        for m in mods:
            r = build_sig_index(m, verbose=True)
            print(f"{m}: {r['functions']} signature(s), {r['edges']} call edge(s)")
        return 0
    if a.show:
        rec = recover(a.show)
        if rec.get("error"):
            print(rec["error"])
            return 1
        print(json.dumps({k: rec[k] for k in ("unit", "insns", "arity", "own_proto",
                                              "unset", "decls")}, indent=1, default=str))
        for c in rec["calls"]:
            print(f"  {c['addr']} {c['callee']}({c['gpr']} int, {c['fpr']} float"
                  f"{' varargs' if c['varargs'] else ''}) -> {c['ret']['class']}")
        return 0
    if a.lift:
        # `--lift` used to take the unit and print the body, although the help said it wrote
        # a file - so `--lift scratch/x.c` died with "missing asm .../x.c.s" and a lane could
        # not save a body outside build/GF7E01/asm.  Both readings now work: a value that
        # names a unit ("m4:fn_8_2BD4") prints the body, and a value that names a path writes
        # it, lifting the unit given by --unit.
        target = a.lift
        as_path = not (":" in target and not target.endswith((".c", ".cp", ".h")))
        if not as_path:
            unit_arg = target
        else:
            unit_arg = a.unit
            if not unit_arg:
                ap.error("--lift <path> needs --unit <module:unit>")
        r = relift_unit(unit_arg, a.budget)
        body = r.get("src") or ""
        if body and not as_path:
            print(body)
        elif body:
            dest = Path(target)
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_text(body + "\n")
            print(f"{unit_arg}: wrote {len(body.splitlines())} line(s) to {dest}")
        else:
            print(r.get("note"))
        print(f"# pct_before={r.get('pct_before')} pct_after={r.get('pct')} "
              f"exact={r.get('exact')} class={r.get('residual_class')} "
              f"recipe={r.get('compiler')} {r.get('flags')}", file=sys.stderr)
        return 0

    if a.order_pass:
        # The order search ranks by the *current* body's content and order, so the diagnosis
        # has to describe the bodies this pass will read.  Chaining `order-pass` straight
        # after a wave left it reading a diagnosis of the previous wave's bodies, and it
        # selected 3 units out of 231 without complaining.  Refresh when stale.
        c = conn()
        stale = c.execute("SELECT (SELECT COUNT(*) FROM w_relift_ledger), "
                          "(SELECT COUNT(*) FROM w_relift_diag WHERE seq_after IS NOT NULL)"
                          ).fetchone()
        ledger_rows = None
        if stale[1] < stale[0]:
            ledger_rows = [dict(zip(("unit", "bytes", "pct_before", "pct_after", "exact",
                                     "compiler", "flags", "residual_class", "note", "ts"), r))
                           for r in c.execute(
                               "SELECT unit,bytes,pct_before,pct_after,exact,compiler,flags,"
                               "residual_class,note,ts FROM w_relift_ledger")]
        units = [r[0] for r in c.execute(
            "SELECT d.unit FROM w_relift_diag d JOIN w_relift_ledger l ON l.unit=d.unit "
            "WHERE d.bag_after >= ? ORDER BY d.bag_after DESC", (a.min_bag,))]
        c.close()
        if ledger_rows:
            print(f"  diagnosis was stale ({stale[1]} of {stale[0]} units); refreshing",
                  file=sys.stderr)
            diagnose_all(ledger_rows, a.jobs)
            c = conn()
            units = [r[0] for r in c.execute(
                "SELECT d.unit FROM w_relift_diag d JOIN w_relift_ledger l ON l.unit=d.unit "
                "WHERE d.bag_after >= ? ORDER BY d.bag_after DESC", (a.min_bag,))]
            c.close()
        print(f"order pass over {len(units)} unit(s) with bag >= {a.min_bag}", file=sys.stderr)
        t0 = time.time()
        from concurrent.futures import ProcessPoolExecutor
        with ProcessPoolExecutor(max_workers=a.jobs) as pool:
            res = list(pool.map(_order_worker,
                                [(u, a.order_budget, a.min_bag) for u in units], chunksize=1))
        improved = [r for r in res if not r.get("skipped")
                    and r.get("shape", 0) > r.get("shape_before", r.get("shape", 0))]
        exact = [r for r in res if r.get("exact")]
        for r in exact:
            p = WORK / "exact" / f"{r['unit'].replace(':', '__')}.c"
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(r["src"])
        print(f"order pass: {len(exact)} exact, {len(improved)} shape-improved, "
              f"{sum(1 for r in res if r.get('skipped'))} skipped  ({time.time() - t0:.0f}s)")
        for r in exact:
            print(f"  EXACT {r['unit']} via {r['transforms']} ({r['compiler']} {r['flags']})")
        return 0

    if a.diagnose_only:
        c = conn()
        rows = [dict(zip(("unit", "bytes", "pct_before", "pct_after", "exact", "compiler",
                          "flags", "residual_class", "note", "ts"), r))
                for r in c.execute("SELECT unit,bytes,pct_before,pct_after,exact,compiler,"
                                   "flags,residual_class,note,ts FROM w_relift_ledger")]
        c.close()
        print(shape_report(diagnose_all(rows, a.jobs)))
        return 0

    units: list[str] = []
    if a.unit:
        units = [a.unit]
    elif a.ledger:
        c = conn()
        tables = {r[0] for r in c.execute(
            "SELECT name FROM sqlite_master WHERE type='table'")}
        table, column = a.table, a.ledger
        if a.ledger in tables:
            # `--ledger` names a table in the tool's own docstring and a column in this
            # parser.  Following the documented command produced
            # `sqlite3.OperationalError: no such column: w_tools_first_unit` before a single
            # unit ran, which is how the opcode-class wave recorded 231 diagnostic rows and
            # zero ledger rows.  Accept both spellings instead of choosing one.
            table, column = a.ledger, "unit"
        units = [r[0] for r in c.execute(f"SELECT {column} FROM {table} ORDER BY {column}")]
        c.close()
    else:
        c = conn()
        units = [r[0] for r in c.execute("SELECT unit FROM w_tools_first_unit ORDER BY bytes")]
        c.close()
    if not units:
        ap.error("no units selected")

    if a.disable is not None:
        os.environ["RELIFT_DISABLE"] = a.disable
        DISABLE.clear()
        DISABLE.update(x.strip() for x in a.disable.split(",") if x.strip())
    t0 = time.time()
    from concurrent.futures import ProcessPoolExecutor
    rows: list[dict] = []
    pending: list[dict] = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for i, r in enumerate(pool.map(_worker, [(u, a.budget) for u in units], chunksize=1), 1):
            rows.append(r)
            pending.append(r)
            # Write as we go.  The whole-batch `record(rows)` below only runs if the pool
            # returns: an interrupted wave (the w_relift run of 21:43 left 231 compiled
            # bodies on disk and ZERO ledger rows) loses every measured unit.  A row per ten
            # units costs one transaction and makes a kill -9 cost ten units, not the wave.
            if len(pending) >= 10:
                record(pending)
                pending.clear()
            if i % 10 == 0 or i == len(units):
                print(f"  {i}/{len(units)}  {time.time() - t0:.0f}s  "
                      f"exact={sum(1 for x in rows if x.get('exact'))}", file=sys.stderr)
    if pending:
        record(pending)
    if a.ablate:
        diag = diagnose_all(rows, a.jobs)
        store_ablation(a.ablate, rows, diag)
        print(shape_report(diag))
        return 0
    record(rows)
    if a.census:
        print("  census: instruction gap by mnemonic...", file=sys.stderr)
        cen = census(rows, a.jobs)
        print(f"  measured {cen['measured']} unit(s)")
        print("  missing (retail has, candidate does not):")
        for m, n in cen["missing"].most_common(18):
            print(f"    {m:12s} {n:5d}  in {cen['units_missing'][m]:3d} unit(s)")
        print("  extra (candidate has, retail does not):")
        for m, n in cen["extra"].most_common(18):
            print(f"    {m:12s} {n:5d}")
    if a.diagnose:
        print("  diagnosing instruction content and order...", file=sys.stderr)
        diag = diagnose_all(rows, a.jobs)
        print(shape_report(diag))
    for r in rows:
        if r.get("exact"):
            p = WORK / "exact" / f"{r['unit'].replace(':', '__')}.c"
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(r["src"])
    print(summary(rows))
    print(f"elapsed {time.time() - t0:.0f}s")
    return 0


def check_path() -> int:
    """Defect 3: nothing on `sys.path` may shadow a stdlib module.

    A helper named `dis.py` sat next to a lane's scripts; with that directory on `sys.path`
    it shadowed the stdlib `dis` module and `inspect` and `dataclasses` failed at import.
    """
    stdlib = set(sys.stdlib_module_names)
    stdlib_dirs = {Path(os.__file__).resolve().parent, Path(os.__file__).resolve().parent / "lib-dynload"}
    bad: list[str] = []
    shadow: list[str] = []
    for entry in sys.path:
        d = Path(entry or ".")
        if not d.is_dir() or d.resolve() in stdlib_dirs:
            continue
        for py in d.glob("*.py"):
            if py.stem in stdlib:
                shadow.append(str(py))
                if py.name == "dis.py":
                    bad.append(str(py))
    for pyc in (ROOT / "scratch").rglob("__pycache__/dis.*.pyc"):
        bad.append(str(pyc))
    for b in bad:
        print(f"shadowing module: {b}")
        try:
            Path(b).unlink()
            print(f"  removed {b}")
        except OSError as exc:
            print(f"  could not remove: {exc}")
    if shadow:
        print(f"{len(shadow)} project file(s) share a stdlib module name: "
              f"{', '.join(sorted(Path(s).name for s in shadow)[:8])}")
    else:
        print("sys.path is clean: no project module shadows a stdlib name")
    return 0




# ---------------------------------------------------------------- statement order
#
# Once the statement *content* is right, what is left is often the order the compiler emitted
# it in.  `shape` (operand-blind order) and `bag` (content) separate the two: bag 100 with
# shape 93 is the same instructions in a different sequence, and no amount of type recovery
# moves it.  `tools/shape_mutate.py` already owns the transform table (statement swap,
# declaration order, block scope, operand order, fold, unroll); this pass applies it to the
# re-lifted body and ranks by `shape_ratio`, never by positional pct.

ORDER_TABLE = """
CREATE TABLE IF NOT EXISTS w_relift_order (
  unit TEXT, variant TEXT, transforms TEXT, shape REAL, seq REAL, bag REAL,
  exact INTEGER, compiler TEXT, flags TEXT, ts REAL,
  PRIMARY KEY (unit, variant));
"""


def _order_variants(text: str, features: dict, depth: int = 2) -> list[tuple[str, str]]:
    """Bodies reachable from `text` by composing the transforms the residual ranks first."""
    import shape_mutate as SM
    ranked = [t for t in SM.rank(SM.TRANSFORMS, features)]
    out: list[tuple[str, str]] = []
    seen = {text}
    frontier = [("", text)]
    for _level in range(depth):
        nxt: list[tuple[str, str]] = []
        for name, body in frontier:
            for tname, fn, _f in ranked:
                try:
                    made = fn(body, {})
                except Exception:  # noqa: BLE001 - a transform must never kill the pass
                    continue
                for label, variant in made:
                    if variant in seen:
                        continue
                    seen.add(variant)
                    tag = f"{name}+{label}" if name else label
                    out.append((tag, variant))
                    nxt.append((tag, variant))
        frontier = nxt
        if not frontier:
            break
    return out


def order_pass(unit: str, jobs: int, min_bag: float = 88.0, budget: int = 44) -> dict:
    """Search statement order for the units whose instruction content is already right."""
    c = conn()
    c.executescript(ORDER_TABLE)
    row = c.execute("SELECT compiler, flags, pct_after FROM w_relift_ledger WHERE unit=?",
                    (unit,)).fetchone()
    diag = c.execute("SELECT bag_after, shape_after, size_text, size_after, residual_after "
                     "FROM w_relift_diag WHERE unit=?", (unit,)).fetchone()
    c.close()
    if not row or not diag or diag[0] is None or diag[0] < min_bag:
        return {"unit": unit, "skipped": True}
    module, _, stem = unit.rpartition(":")
    body = WORK / "bodies" / f"{module}__{stem}.c"
    if not body.is_file():
        return {"unit": unit, "skipped": True}
    import shape_mutate as SM
    import insn_seq
    retail = M.unit_paths(module or "main", stem)["retail"]
    feats = SM.residual_features({"first_differences": [
        {"retail": r, "candidate": c_} for r, c_ in _residual_pairs(diag[4] or "")]})
    variants = _order_variants(body.read_text(), feats)[:budget]
    outdir = WORK / "order" / f"{module}__{stem}"
    outdir.mkdir(parents=True, exist_ok=True)
    comp, flags = row[0] or "GC/1.3", row[1] or ""
    best = {"unit": unit, "shape": diag[1] or 0.0, "variant": "base",
            "transforms": "", "exact": 0, "seq": 0.0, "bag": diag[0]}
    rows = []
    for i, (tag, text) in enumerate(variants):
        p = outdir / f"v{i}.c"
        p.write_text(text)
        m = measure(unit, p, comp, flags.split())
        if not m.get("built"):
            rows.append((tag, 0.0, 0.0, 0.0, 0))
            continue
        info = insn_seq.compare(Path(m["obj"]), retail)
        rows.append((tag, info["shape_ratio"], info["seq_ratio"], info["bag_ratio"],
                     int(m["ok"])))
        if m["ok"]:
            best.update({"shape": info["shape_ratio"], "seq": info["seq_ratio"],
                         "bag": info["bag_ratio"], "exact": 1, "variant": tag,
                         "transforms": tag, "src": text, "compiler": comp,
                         "flags": flags, "pct": m["pct"]})
            break
        if info["shape_ratio"] > best["shape"] + 0.01:
            best.update({"shape": info["shape_ratio"], "seq": info["seq_ratio"],
                         "bag": info["bag_ratio"], "exact": 0, "variant": tag,
                         "transforms": tag, "src": text, "compiler": comp,
                         "flags": flags, "pct": m["pct"]})
    c = conn()
    now = time.time()
    c.executemany("INSERT OR REPLACE INTO w_relift_order VALUES (?,?,?,?,?,?,?,?,?,?)",
                  [(unit, t, t, sh, sq, bg, ex, comp, flags, now)
                   for t, sh, sq, bg, ex in rows])
    # The winning body replaces the one the wave wrote, so the ledger and the diagnosis
    # describe the body that would actually be submitted - not the pre-search draft.
    if best.get("src") and (best.get("exact") or best["shape"] > (diag[1] or 0.0) + 0.01):
        body.write_text(best["src"])
        if best.get("exact"):
            c.execute("UPDATE w_relift_ledger SET exact=1, pct_after=?, compiler=?, flags=?, "
                      "residual_class='exact', note=? WHERE unit=?",
                      (best.get("pct") or 0.0, comp, flags,
                       f"order-pass: {best['transforms']}"[:400], unit))
    c.commit()
    c.close()
    return best


PAIR = re.compile(r"`([^`]*)`\s*->\s*`([^`]*)`")


def _residual_pairs(residual: str) -> list[tuple[str, str]]:
    """`(retail, candidate)` instruction pairs out of an `insn_seq` residual line."""
    return [(a, b) for a, b in PAIR.findall(residual)]


# ---------------------------------------------------------------- diagnosis
#
# `unit_sections` scores position-matched words, and one inserted instruction zeroes every
# word after it: a body that is the shipped function with two instructions in the other order
# measures the same as a body that is not the function at all.  The install verdict stays
# position-matched (it has to - it is byte equality), but "did the re-lift recover the
# statement" is a different question, and `insn_seq` answers it: the multiset of instructions
# (content), the operand-blind order (shape), and the register-folded sequence (seq).

DIAG = """
CREATE TABLE IF NOT EXISTS w_relift_diag (
  unit TEXT PRIMARY KEY, size_text INTEGER, size_after INTEGER, size_before INTEGER,
  seq_after REAL, seq_before REAL, shape_after REAL, bag_after REAL, bag_before REAL,
  residual_after TEXT, residual_before TEXT, ts REAL);
"""


def diagnose(unit: str, row: dict) -> dict:
    """Sequence metrics for the re-lift and for the stored body, on the same recipe."""
    import insn_seq
    module, _, stem = unit.rpartition(":")
    retail = M.unit_paths(module or "main", stem)["retail"]
    out = {"unit": unit}
    for tag, path in (("after", WORK / "bodies" / f"{module}__{stem}.c"),
                      ("before", WORK / "bodies" / f"{module}__{stem}.before.c")):
        if not path.is_file():
            continue
        comp = row.get("compiler") or "GC/1.3"
        flags = (row.get("flags") or "").split()
        d = measure(unit, path, comp, flags)
        if not d.get("built"):
            continue
        info = insn_seq.compare(Path(d["obj"]), retail)
        out[f"seq_{tag}"] = info["seq_ratio"]
        out[f"bag_{tag}"] = info["bag_ratio"]
        out[f"shape_{tag}"] = info["shape_ratio"]
        out[f"size_{tag}"] = len(M.section_bytes(Path(d["obj"])).get(".text", b""))
        out[f"residual_{tag}"] = info["residual"][:400]
        out[f"mne_bag_{tag}"] = info["mnemonic_bag_ratio"]
    out["size_text"] = len(M.section_bytes(retail).get(".text", b""))
    return out


def shape_report(diag: list[dict]) -> str:
    """Shape before/after: the distribution the lane is ranked by, not positional pct."""
    import statistics
    ok = [d for d in diag if d.get("seq_after") is not None]

    def m(key, rows=None):
        vals = [d[key] for d in (rows or ok) if d.get(key) is not None]
        return statistics.mean(vals) if vals else 0.0

    both = [d for d in ok if d.get("seq_before") is not None]
    lines = [f"  measured {len(ok)}/{len(diag)} unit(s); "
             f"{len(both)} have a stored-body comparison"]
    for key in ("seq", "shape", "bag", "mne_bag"):
        lines.append(f"  {key:8s} after {m(key + '_after'):6.2f}"
                     f"   before {m(key + '_before'):6.2f}")
    same = sum(1 for d in ok if d.get("size_after") == d.get("size_text"))
    same_b = sum(1 for d in ok if d.get("size_before") == d.get("size_text"))
    lines.append(f"  same .text size: after {same}/{len(ok)}  stored {same_b}/{len(ok)}")
    bins = [(0, 50), (50, 70), (70, 85), (85, 95), (95, 99.999), (99.999, 200)]
    def hist(key):
        out = []
        for lo, hi in bins:
            out.append(sum(1 for d in ok
                           if d.get(key) is not None and lo <= d[key] < hi))
        return out
    lines.append("  seq bins 0-50,50-70,70-85,85-95,95-100,100  after "
                 + str(hist("seq_after")) + "  before " + str(hist("seq_before")))
    lines.append("  bag bins 0-50,50-70,70-85,85-95,95-100,100  after "
                 + str(hist("bag_after")) + "  before " + str(hist("bag_before")))
    better = sum(1 for d in both if d["seq_after"] > d["seq_before"] + 1)
    worse = sum(1 for d in both if d["seq_after"] < d["seq_before"] - 1)
    lines.append(f"  seq improved {better}  unchanged "
                 f"{len(both) - better - worse}  lower {worse}  (of {len(both)})")
    return "\n".join(lines)


def diagnose_all(rows: list[dict], jobs: int) -> list[dict]:
    from concurrent.futures import ProcessPoolExecutor
    c = conn()
    c.executescript(DIAG)
    cols = {r[1] for r in c.execute("PRAGMA table_info(w_relift_diag)")}
    for name, typ in (("shape_before", "REAL"), ("mne_bag_after", "REAL"),
                      ("mne_bag_before", "REAL")):
        if name not in cols:
            c.execute(f"ALTER TABLE w_relift_diag ADD COLUMN {name} {typ}")
    c.commit()
    c.close()
    with ProcessPoolExecutor(max_workers=jobs) as pool:
        res = list(pool.map(_diag_worker, [(r["unit"], r) for r in rows], chunksize=1))
    c = conn()
    now = time.time()
    c.executemany(
        "INSERT OR REPLACE INTO w_relift_diag "
        "(unit,size_text,size_after,size_before,seq_after,seq_before,shape_after,"
        "bag_after,bag_before,residual_after,residual_before,ts,shape_before,"
        "mne_bag_after,mne_bag_before) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r.get("size_text"), r.get("size_after"), r.get("size_before"),
          r.get("seq_after"), r.get("seq_before"), r.get("shape_after"),
          r.get("bag_after"), r.get("bag_before"),
          (r.get("residual_after") or "")[:400], (r.get("residual_before") or "")[:400], now,
          r.get("shape_before"), r.get("mne_bag_after"), r.get("mne_bag_before"))
         for r in res])
    c.commit()
    c.close()
    return res


ABLATION = """
CREATE TABLE IF NOT EXISTS w_relift_ablation (
  tag TEXT, unit TEXT, pct_before REAL, pct_after REAL, exact INTEGER,
  bag REAL, seq REAL, size_ok INTEGER, residual_class TEXT, ts REAL,
  PRIMARY KEY (tag, unit));
"""


def store_ablation(tag: str, rows: list[dict], diag: list[dict]) -> None:
    by = {d["unit"]: d for d in diag}
    c = conn()
    c.executescript(ABLATION)
    now = time.time()
    c.executemany("INSERT OR REPLACE INTO w_relift_ablation VALUES (?,?,?,?,?,?,?,?,?,?)",
                  [(tag, r["unit"], float(r.get("pct_before") or 0),
                    float(r.get("pct") or 0), int(bool(r.get("exact"))),
                    float(by.get(r["unit"], {}).get("bag_after") or 0),
                    float(by.get(r["unit"], {}).get("seq_after") or 0),
                    int(by.get(r["unit"], {}).get("size_after")
                        == by.get(r["unit"], {}).get("size_text")),
                    r.get("residual_class") or "", now) for r in rows])
    c.commit()
    c.close()


GAP = """
CREATE TABLE IF NOT EXISTS w_relift_gap (
  unit TEXT, mnemonic TEXT, side TEXT, n INTEGER, PRIMARY KEY (unit, mnemonic, side));
"""


def _gap_worker(arg: tuple) -> tuple:
    """Missing/extra instruction mnemonics for one unit, as multiset differences."""
    import collections
    import insn_seq
    unit, row = arg
    tmp = WORK / ".tmp" / str(os.getpid())
    tmp.mkdir(parents=True, exist_ok=True)
    os.environ["MWCC_TMP"] = str(tmp)
    module, _, stem = unit.rpartition(":")
    try:
        retail = M.unit_paths(module or "main", stem)["retail"]
        path = WORK / "bodies" / f"{module}__{stem}.c"
        if not path.is_file():
            return unit, [], []
        d = measure(unit, path, row.get("compiler") or "GC/1.3",
                    (row.get("flags") or "").split())
        if not d.get("built"):
            return unit, [], []
        cand = [i["norm"] for i in insn_seq.instructions(Path(d["obj"]))]
        ret = [i["norm"] for i in insn_seq.instructions(retail)]
        cc, rc = collections.Counter(cand), collections.Counter(ret)
        return (unit,
                [(k.split(" ")[0], v) for k, v in (rc - cc).items()],
                [(k.split(" ")[0], v) for k, v in (cc - rc).items()])
    except Exception:  # noqa: BLE001 - a measurement that fails adds no gap
        return unit, [], []


def census(rows: list[dict], jobs: int) -> dict:
    """What is still different, counted by mnemonic across the whole population.

    A per-unit residual ("one instruction short") is a symptom; the population's answer to
    "short of *what*" is a histogram.  If the missing instructions are frame saves and the
    extra ones are reloads, the wall is the compiler's frame and scheduling decisions and no
    amount of source recovery will move it.  If the missing ones are a `bl`, the body is
    still a statement short.
    """
    import collections
    import insn_seq
    from concurrent.futures import ProcessPoolExecutor

    with ProcessPoolExecutor(max_workers=jobs) as pool:
        res = list(pool.map(_gap_worker, [(r["unit"], r) for r in rows], chunksize=1))
    c = conn()
    c.executescript(GAP)
    c.execute("DELETE FROM w_relift_gap")
    c.executemany("INSERT OR REPLACE INTO w_relift_gap VALUES (?,?,?,?)",
                  [(u, m, s, n) for u, miss, extra in res
                   for s, items in (("missing", miss), ("extra", extra))
                   for m, n in items])
    c.commit()
    c.close()
    miss = collections.Counter()
    extra = collections.Counter()
    units_missing = collections.Counter()
    for u, mi, ex in res:
        for m, n in mi:
            miss[m] += n
            units_missing[m] += 1
        for m, n in ex:
            extra[m] += n
    return {"missing": miss, "extra": extra, "units_missing": units_missing,
            "measured": sum(1 for u, mi, ex in res if mi or ex)}


def _order_worker(args: tuple) -> dict:
    unit, budget, min_bag = args
    tmp = WORK / ".tmp" / str(os.getpid())
    tmp.mkdir(parents=True, exist_ok=True)
    os.environ["MWCC_TMP"] = str(tmp)
    try:
        c = conn()
        row = c.execute("SELECT shape_after FROM w_relift_diag WHERE unit=?",
                        (unit,)).fetchone()
        c.close()
        out = order_pass(unit, 1, min_bag, budget)
        out["shape_before"] = (row[0] if row else 0.0) or 0.0
        return out
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "error": str(exc)[:200], "skipped": True}


def _diag_worker(args: tuple) -> dict:
    unit, row = args
    tmp = WORK / ".tmp" / str(os.getpid())
    tmp.mkdir(parents=True, exist_ok=True)
    os.environ["MWCC_TMP"] = str(tmp)
    try:
        return diagnose(unit, row)
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "error": str(exc)[:200]}


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
