#!/usr/bin/env python3
"""Turn a residual word into source-shape variants, mechanically, and keep the best one.

The last wave proved that the residual on most near-miss units is a *compiler
canonicalisation*, not a wrong statement:

  * constant-copy folding      (`mr r31,r30` in retail, `li r31,0` in every spelling)
  * sub-pointer materialisation (retail two `addi`, every source spelling folds to one)
  * load hoisting               (retail reloads a table pointer each iteration, MWCC hoists)
  * copy batching               (retail 8 `lfd` then 8 `stfd`, MWCC interleaves)

Those are *source-shape* differences: the same semantics, written the way the original was
written. A human tries them one at a time and loses the plot after three; a machine can try
every composition and keep the best. This tool is that machine.

WHAT IT DOES
    1. takes a unit and its residual. The residual is read from `insn_diff` (the first
       diverging instruction windows) or from `--residual-file`; the instruction *text* is
       what drives the variant order, so no human tells it what to try first.
    2. derives features from that residual - `li`/`mr` substitution, a repeated `lwz`, a run
       of `lfd`/`stfd`, `lbz` against `lwz`, two `addi` against one - and ranks the
       transforms by which feature they address.
    3. enumerates the source-shape lattice, composed greedily across rounds: `volatile`,
       declaration order, block scope, cast/pointer shape, chained assignment, loop unroll,
       `bool`/`u8`/`u16`/`u32` width, and the recipe axis (`-proc`, the real `-opt` axis from
       `tools/opt_lattice.py`, `-O` level) starting from the unit's OWN compiler
       (`tools/w_small2_registry.py`), because a GC/1.2.5n SDK unit measured at GC/2.6 reads
       28.85% for a body that is exact.
    4. scores each (variant, recipe) with the cheap .text filter, confirms a hit with
       `unit_sections.one` - the install bar, cross-unit preflights included - and emits a
       manifest entry only for a unit that bar accepts.

    python3 tools/shape_mutate.py --unit mbg0:fn_19_98A0 --source <body.c>
    python3 tools/shape_mutate.py --unit mbg0:fn_19_98A0 --dry-run        # variants only
    python3 tools/shape_mutate.py --unit mbg0:fn_19_98A0 --emit-manifest scratch/work/w_tool3/m.json

Every attempt is journalled in `w_tool3_mutate`, so a later wave can ask which transform
closed which residual instead of re-deriving it.
"""
from __future__ import annotations

import argparse
import json
import multiprocessing as mp
import os
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_tool3" / "mutate"

# Types whose width a residual can disagree about, and the order they are tried in.
_WIDTHS = ["bool", "u8", "u16", "u32", "s32", "int"]


# --------------------------------------------------------------------------- residual
_DIFF_HINT = [
    # (feature, regex over "retail<TAB>candidate" instruction text)
    ("constcopy", r"\bli r\d+,\s*-?\d+|\bmr r\d+,\s*r\d+"),
    ("subptr", r"\baddi r\d+,\s*r\d+,\s*0x[0-9a-f]+"),
    ("hoist", r"\blwz r\d+,\s*0x[0-9a-f]+\(r\d+\)"),
    ("batch", r"\b(?:lfd|stfd|psq_l|psq_st) f?\d+"),
    ("width", r"\b(?:lbz|lhz|sth|stb)\b"),
    ("chained", r"\bstw r\d+,\s*0x[0-9a-f]+\(r\d+\)"),
]


def residual_features(residual: dict | str) -> dict[str, float]:
    """How strongly the residual points at each source-shape axis.

    The residual is instruction text, not C: `li` where retail has `mr` is a folded copy,
    a repeated `lwz` off one base is a hoisted load, a run of `lfd`/`stfd` is a batched copy,
    and two lines that are the same instructions in the other order are an operand swap (the
    scheduler follows the source's operand order, so retail loading the right-hand factor
    first means the original spelled the multiplication the other way round).
    """
    if isinstance(residual, dict):
        rows = residual.get("first_differences") or []
        text = "\n".join(f"{r.get('retail', '')}\t{r.get('candidate', '')}" for r in rows)
        text += "\n" + "\n".join(residual.get("alignment") or [])
    else:
        rows = []
        text = str(residual or "")
    scores: dict[str, float] = {name: 0.0 for name, _ in _DIFF_HINT}
    scores["order"] = 0.0
    for line in text.splitlines():
        retail, _, cand = line.partition("\t")
        for name, pat in _DIFF_HINT:
            if re.search(pat, retail or line):
                scores[name] += 2.0 if (retail or cand) else 1.0
    # A residual that names two `addi` on the same base, or a `lwz` that repeats, is a shape
    # claim stronger than the per-line count: weight the whole-window evidence.
    if len(re.findall(r"\baddi r\d+,\s*r\d+,\s*0x[0-9a-f]+", text)) >= 2:
        scores["subptr"] += 3.0
    if len(re.findall(r"\b(?:lfd|stfd)\b", text)) >= 4:
        scores["batch"] += 3.0
    if re.search(r"\bli r\d+,\s*0(?:\s|$)", text) and re.search(r"\bmr r\d+,\s*r\d+", text):
        scores["constcopy"] += 4.0
    if len(re.findall(r"\blwz r\d+,\s*0x([0-9a-f]+)\(r\d+\)", text)) >= 3:
        scores["hoist"] += 3.0
    for a, b in zip(rows, rows[1:]):
        if not (a.get("candidate") and b.get("retail")):
            continue
        if (_tail(a["candidate"]) == _tail(b["retail"])
                and _tail(b.get("candidate", "")) == _tail(a["retail"])):
            scores["order"] += 6.0
    return scores


# --------------------------------------------------------------------------- declarations
_DECL = re.compile(
    r"^(?P<indent>\s+)"
    r"(?P<qual>(?:(?:const|volatile|register|static|unsigned|signed)\s+)*)"
    r"(?P<base>struct\s+\w+|union\s+\w+|[A-Za-z_]\w*)"
    r"(?P<stars>\s*\*+\s*|\s+)"
    r"(?P<name>[A-Za-z_]\w*)"
    r"(?P<array>\s*\[[^\]]*\])?"
    r"(?P<init>\s*=\s*[^;{}]+)?"
    r";\s*$")
_CONTROL = {"return", "if", "while", "for", "switch", "case", "do", "else", "goto",
            "break", "continue", "sizeof"}


def _decl(line: str) -> dict | None:
    """Parse a local declaration line, or None.

    A line is a declaration when the shape parses AND no `(` appears before the initialiser:
    that is what separates `u8 *o = *(u8 **) arg0;` (a declaration whose init is a cast) from
    `int f(void);` (a prototype) and `foo(x);` (a call). Rejecting every line with a
    parenthesis made the largest class of lifted bodies - an initialised pointer local -
    invisible to every declaration transform.
    """
    if not line.rstrip().endswith(";"):
        return None
    m = _DECL.match(line)
    if not m:
        return None
    d = m.groupdict()
    if d["base"] in _CONTROL:
        return None
    if "(" in line.split("=", 1)[0]:
        return None
    d["line"] = line
    d["ptr"] = d["stars"].count("*")
    return d


def _render(d: dict) -> str:
    return (f"{d['indent']}{d['qual']}{d['base']}{d['stars']}{d['name']}"
            f"{d['array'] or ''}{d['init'] or ''};")


def _map_decls(src: str, fn) -> str:
    lines = src.splitlines()
    for i, line in enumerate(lines):
        d = _decl(line)
        if d is None:
            continue
        nd = fn(d)
        if nd is None or nd == d:
            continue
        lines[i] = _render(nd)
    return "\n".join(lines) + ("\n" if src.endswith("\n") else "")


def _decl_runs(src: str) -> list[tuple[int, int]]:
    """[start, end) line ranges of consecutive local declarations inside a function body."""
    lines = src.splitlines()
    runs, start = [], None
    for i, line in enumerate(lines):
        is_decl = _decl(line) is not None
        if is_decl and start is None:
            start = i
        elif not is_decl and start is not None:
            runs.append((start, i))
            start = None
    if start is not None:
        runs.append((start, len(lines)))
    # A run touching line 0 is a file-scope block, not a function body: keep it out.
    return [r for r in runs if r[0] > 0 and r[1] - r[0] >= 2]


# --------------------------------------------------------------------------- transforms
def t_volatile(src: str, ctx: dict) -> list[tuple[str, str]]:
    """`volatile` on the pointer locals: the original may have read memory every time."""
    def add(d):
        if "volatile" in d["qual"] or (d["ptr"] == 0 and not d["array"]):
            return None
        d = dict(d)
        d["qual"] = ("volatile " + d["qual"]).strip() + " "
        return d
    out = _map_decls(src, add)
    return [("volatile", out)] if out != src else []


def t_decl_order(src: str, ctx: dict) -> list[tuple[str, str]]:
    """Declaration order: MWCC assigns registers in declaration order, so order is codegen."""
    lines = src.splitlines()
    runs = _decl_runs(src)
    if not runs:
        return []
    variants: list[tuple[str, str]] = []

    def rewrite(order, only: int | None = None) -> str:
        """Apply `order` to every declaration run (or to the one starting at `only`)."""
        new = list(lines)
        for a, b in runs:
            if only is not None and a != only:
                continue
            new[a:b] = order(lines[a:b])
        return "\n".join(new) + ("\n" if src.endswith("\n") else "")

    variants.append(("decl-order:reverse",
                     rewrite(lambda block: list(reversed(block)))))
    variants.append(("decl-order:byptr",
                     rewrite(lambda block: sorted(
                         block, key=lambda l: -(_decl(l) or {}).get("ptr", 0)))))
    # Adjacent pairs, one swap per variant. A residual whose only trace is `r31` where retail
    # has `r28` is the register MWCC gave one of two locals: reversing a three-declaration run
    # gives the wrong permutation, while swapping exactly the pair that matters is a hit.
    for a, b in runs:
        for i in range(a, b - 1):
            def swap(block, _i=i - a):
                out = list(block)
                if _i + 1 < len(out):
                    out[_i], out[_i + 1] = out[_i + 1], out[_i]
                return out
            variants.append((f"decl-order:swap{i}", rewrite(swap, only=a)))
            if len(variants) >= 7:
                return [(n, s) for n, s in variants if s != src]
    return [(n, s) for n, s in variants if s != src]


def t_block_scope(src: str, ctx: dict) -> list[tuple[str, str]]:
    """Move a local declaration into the block where it is first used (defeats hoisting)."""
    lines = src.splitlines()
    variants: list[tuple[str, str]] = []
    for i, line in enumerate(lines):
        d = _decl(line)
        if d is None or d["ptr"] == 0 or d["init"]:
            continue
        name = re.escape(d["name"])
        use = None
        for j in range(i + 1, len(lines)):
            if re.search(rf"\b{name}\b", lines[j]):
                use = j
                break
        if use is None:
            continue
        # innermost `{` at or before the use, and after the declaration's own line
        depth, target = 0, None
        for j in range(use, i, -1):
            if "}" in lines[j]:
                depth += lines[j].count("}")
            if "{" in lines[j]:
                if depth == 0:
                    target = j
                    break
                depth -= lines[j].count("{")
        if target is None:
            continue
        new = list(lines)
        moved = new.pop(i)
        # `use`/`target` are indices before the pop; recompute on the shortened list
        shift = 1 if i <= target else 0
        insert_at = target - shift + 1
        new.insert(insert_at, moved)
        variants.append((f"block-scope:{d['name']}", "\n".join(new)
                         + ("\n" if src.endswith("\n") else "")))
        if len(variants) >= 3:
            break
    return variants


def t_cast_shape(src: str, ctx: dict) -> list[tuple[str, str]]:
    """`(T*)(p + n)` against `(T*)p + n`: retail materialises the sub-pointer either way."""
    out: list[tuple[str, str]] = []
    a = re.sub(r"\((\w+)\s*\*\)\s*\(([A-Za-z_]\w*)\s*\+\s*([^()]+?)\)",
               r"(\1*)\2 + \3", src)
    if a != src:
        out.append(("cast:deref-inline", a))
    b = re.sub(r"\((\w+)\s*\*\)\s*([A-Za-z_]\w*)\s*\+\s*([0-9]+)",
               r"(\1*)(\2 + \3)", src)
    if b != src:
        out.append(("cast:paren-offset", b))
    return out


def t_index_shape(src: str, ctx: dict) -> list[tuple[str, str]]:
    """`p[k]` against `*(p + k)` for pointers the file declares (never for arrays)."""
    ptrs = set()
    for line in src.splitlines():
        d = _decl(line)
        if d and d["ptr"] and not d["array"]:
            ptrs.add(d["name"])
    if not ptrs:
        return []
    out: list[tuple[str, str]] = []
    for name in sorted(ptrs):
        new = re.sub(rf"\b{re.escape(name)}\[([^\[\]]+)\]",
                     rf"*({name} + \1)", src)
        if new != src:
            out.append((f"index:{name}", new))
    # `*(p + k)` back to `p[k]`
    rev = re.sub(r"\*\(([A-Za-z_]\w*)\s*\+\s*([^()]+?)\)", r"\1[\2]", src)
    if rev != src:
        out.append(("index:reverse", rev))
    return out[:3]


def t_chained_assign(src: str, ctx: dict) -> list[tuple[str, str]]:
    """`a = b = x;` against `b = x; a = x;`: the store order is a schedule difference."""
    out: list[tuple[str, str]] = []
    split = re.sub(r"\b([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*=\s*([^;=]+);",
                   r"\2 = \3; \1 = \3;", src)
    if split != src:
        out.append(("chained:split", split))
    join = re.sub(r"\b([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*|\d+);[ \t]*\n(\s*)([A-Za-z_]\w*)\s*=\s*\2;",
                  r"\4 = \1 = \2;", src)
    if join != src:
        out.append(("chained:join", join))
    return out


_UNROLL = re.compile(
    r"for\s*\(\s*(?P<i>[A-Za-z_]\w*)\s*=\s*0\s*;\s*(?P=i)\s*<\s*(?P<n>\d+)\s*;"
    r"\s*(?P=i)\s*\+\+\s*\)\s*\{(?P<body>[^{}]*)\}")


def t_unroll(src: str, ctx: dict) -> list[tuple[str, str]]:
    """A counted copy loop to straight-line statements (retail batches its copies)."""
    out: list[tuple[str, str]] = []
    for m in _UNROLL.finditer(src):
        body, var, n = m.group("body"), m.group("i"), int(m.group("n"))
        if n > 8 or n < 2:
            continue
        if len(re.findall(rf"\b{var}\b", body)) > 2:
            continue
        expanded = []
        for k in range(n):
            for line in body.strip().splitlines():
                expanded.append(re.sub(rf"\[{var}\]", f"[{k}]", line.rstrip()))
        indent = re.search(r"[ \t]*$", src[:m.start()].rsplit("\n", 1)[-1]).group(0)
        out.append((f"unroll:{n}", src[:m.start()] + ("\n".join(expanded))
                    + src[m.end():]))
        break
    return out


def t_width(src: str, ctx: dict) -> list[tuple[str, str]]:
    """`bool` / `u8` / `u16` / `u32` for the flag-like scalars (store width follows the type)."""
    lines = src.splitlines()
    flags = []
    for line in lines:
        d = _decl(line)
        if d is None or d["ptr"] or d["array"]:
            continue
        if d["base"] not in _WIDTHS:
            continue
        name = re.escape(d["name"])
        body = "\n".join(lines)
        if re.search(rf"if\s*\(\s*{name}\s*\)", body) or re.search(
                rf"\b{name}\s*=\s*(?:0|1|TRUE|FALSE)\b", body):
            flags.append(d["base"])
    if not flags:
        return []
    cur = flags[0]
    out: list[tuple[str, str]] = []
    for want in _WIDTHS:
        if want == cur:
            continue
        new = _map_decls(src, lambda d, w=want, c=cur: (
            {**d, "base": w} if (d["ptr"] == 0 and not d["array"] and d["base"] == c) else None))
        if new != src:
            out.append((f"width:{cur}->{want}", new))
    return out


_OPERAND = (r"(?:[A-Za-z_]\w*(?:\s*\[[^\[\]]*\])?(?:\s*\([^()]*\))?"
            r"|\d+(?:\.\d*)?[fF]?(?:[eE][+-]?\d+)?|0[xX][0-9A-Fa-f]+)")


def _tail(insn: str) -> str:
    """The memory/operand part of an instruction, without its destination register.

    `lfs f1, 0x1c(r5)` and `lfs f2, 0x1c(r5)` load the same word into different registers;
    a residual that swaps only the register halves is not a transposition, and a residual
    that swaps the addresses is. Comparing the part after the first comma is what tells them
    apart.
    """
    return insn.split(",", 1)[1].strip() if "," in insn else insn.strip()
_COMMUTATIVE = re.compile(
    rf"(?<![\w.\]])({_OPERAND})\s*([*&|^])\s*({_OPERAND})(?![\w(\[])")


def t_operand_order(src: str, ctx: dict) -> list[tuple[str, str]]:
    """Swap the operands of a commutative binary expression.

    MWCC materialises the operands of `a * b` in source order and the scheduler keeps them
    there, so retail's `lfs f1,0x1c(r5)` before `lfs f2,0(r4)` where every spelling of
    `lbl[a] * lbl2[b]` emits them the other way means the original wrote the factors the
    other way round. This is the "scheduler swap" residual, mechanised: only commutative
    operators, only operand shapes with no call side effects, one occurrence per variant so a
    hit names the expression that closed it.
    """
    out: list[tuple[str, str]] = []
    for i, m in enumerate(_COMMUTATIVE.finditer(src)):
        left, op, right = m.group(1), m.group(2), m.group(3)
        if "(" in left+right and not re.match(r"^[A-Za-z_]\w*\s*\([^()]*\)$", left + right):
            continue
        # `-0.064103f * x` is `(-c) * x`: swapping the visible operands would move the unary
        # minus onto `x` and change the value. Same for `!`, `~`, a cast-like prefix and an
        # opening parenthesis (operator precedence). Only swap a clean binary expression.
        j = m.start() - 1
        while j >= 0 and src[j] in " \t":
            j -= 1
        if j >= 0 and src[j] in "-+!~*/%&|^":
            continue
        new = src[:m.start()] + f"{right} {op} {left}" + src[m.end():]
        out.append((f"order:{op}:{i}", new))
        if len(out) >= 16:
            break
    return out


_SIMPLE_ASSIGN = re.compile(
    r"^(?P<indent>\s+)(?P<lhs>[A-Za-z_]\w*(?:\[[^\[\]]*\]|->\w+|\.\w+)*)\s*"
    r"=\s*(?P<rhs>[^;=]+);\s*$")


def t_stmt_swap(src: str, ctx: dict) -> list[tuple[str, str]]:
    """Swap two adjacent simple assignments: retail's store order is the source's order.

    MWCC emits `a->x = e1; a->y = e2;` in statement order, so retail storing `f28` before
    `f20` where the candidate stores `f20` first means the original wrote the two assignments
    the other way round. `main:auto_fn_8001A938_text` is exactly this: the residual is
    `stw r0,0x28(r31)` one slot later than retail, and the only statement whose order can
    move it is the pair of field stores. Statements are only swapped when neither RHS reads
    the other's LHS, so no value can change.
    """
    lines = src.splitlines()
    out: list[tuple[str, str]] = []
    for i in range(len(lines) - 1):
        a, b = _SIMPLE_ASSIGN.match(lines[i]), _SIMPLE_ASSIGN.match(lines[i + 1])
        if not a or not b or a.group("indent") != b.group("indent"):
            continue
        lhs_a, lhs_b = a.group("lhs"), b.group("lhs")
        if re.search(rf"\b{re.escape(lhs_b)}\b", a.group("rhs")) or \
                re.search(rf"\b{re.escape(lhs_a)}\b", b.group("rhs")):
            continue
        new = list(lines)
        new[i], new[i + 1] = new[i + 1], new[i]
        out.append((f"stmt-swap:{lhs_a}<->{lhs_b}"[:48],
                    "\n".join(new) + ("\n" if src.endswith("\n") else "")))
        if len(out) >= 8:
            break
    return out


_CAST = re.compile(r"\(\s*(?:const\s+|volatile\s+)?[A-Za-z_]\w*"
                   r"(?:\s+[A-Za-z_]\w*)*\s*\**\s*\)")


def _has_call(expr: str) -> bool:
    """True when the expression calls something (a fold would move the call)."""
    return "(" in _CAST.sub("", expr)


def t_fold_local(src: str, ctx: dict) -> list[tuple[str, str]]:
    """Inline a single-use local with a side-effect-free initialiser.

    One fewer live value is one fewer callee-saved register, and MWCC's register numbers
    follow the live set: retail's `lwz r6,0(r3)` against the candidate's `lwz r4,0(r3)` is a
    different live set, not a different statement. The inverse spelling (`T t = e; ... t`)
    is what a human writes when the value is needed twice; this transform is the other half.
    """
    lines = src.splitlines()
    out: list[tuple[str, str]] = []
    for i, line in enumerate(lines):
        d = _decl(line)
        if d is None or d["array"] or not d["init"] or _has_call(d["init"]):
            continue
        name = d["name"]
        uses = [j for j, l in enumerate(lines) if j != i
                and re.search(rf"\b{re.escape(name)}\b", l) and _decl(l) is None]
        if len(uses) != 1:
            continue
        init = d["init"].lstrip("= ").strip()
        new = list(lines)
        new[uses[0]] = re.sub(rf"\b{re.escape(name)}\b", f"({init})", new[uses[0]])
        new.pop(i)
        out.append((f"fold-local:{name}", "\n".join(new)
                    + ("\n" if src.endswith("\n") else "")))
        if len(out) >= 4:
            break
    return out


_CALL2 = re.compile(r"\b([A-Za-z_]\w*)\s*\(\s*([^(),]+?)\s*,\s*([^(),]+?)\s*\)")


def t_arg_order(src: str, ctx: dict) -> list[tuple[str, str]]:
    """Swap the two arguments of a call: argument materialisation order is codegen.

    `fn((u8*)p + 0x55, name)` and `fn(name, (u8*)p + 0x55)` are the same call only when the
    callee is symmetric, which is rare - but the *order the compiler materialises the two
    values* is decided before the types are checked when both are simple, and the residual
    `mr r4,r28` one slot early is exactly that. The variant is cheap to try and the score
    decides; a wrong swap simply does not match.
    """
    out: list[tuple[str, str]] = []
    for i, m in enumerate(_CALL2.finditer(src)):
        a, b = m.group(2).strip(), m.group(3).strip()
        if not re.match(r"^[A-Za-z_]\w*$", a) and not re.match(r"^\([^()]*\)", a):
            continue
        if not re.match(r"^[A-Za-z_]\w*$", b) and not re.match(r"^\([^()]*\)", b):
            continue
        if a == b:
            continue
        new = src[:m.start()] + f"{m.group(1)}({b}, {a})" + src[m.end():]
        out.append((f"arg-order:{m.group(1)}", new))
        if len(out) >= 4:
            break
    return out


def t_decl_init(src: str, ctx: dict) -> list[tuple[str, str]]:
    """Merge `T x;` + `x = e;` into `T x = e;`.

    This is the step that lets `fold_local` reach the shapes a lift produces: m2c writes a
    declaration and an assignment on separate statements, and only the initialized form can
    then be folded back into its single use. Composition is the point - a round merges, the
    next round folds, and the live set shrinks to what retail had.
    """
    lines = src.splitlines()
    out: list[tuple[str, str]] = []
    for i, line in enumerate(lines):
        d = _decl(line)
        if d is None or d["init"] or d["array"]:
            continue
        j = i + 1
        while j < len(lines) and not lines[j].strip():
            j += 1
        if j >= len(lines):
            continue
        m = re.match(rf"^\s*{re.escape(d['name'])}\s*=\s*([^;]+);\s*$", lines[j])
        if not m:
            continue
        new = list(lines)
        new[i] = (f"{d['indent']}{d['qual']}{d['base']}{d['stars']}{d['name']}"
                  f" = {m.group(1).strip()};")
        new.pop(j)
        out.append((f"decl-init:{d['name']}", "\n".join(new)
                    + ("\n" if src.endswith("\n") else "")))
        if len(out) >= 4:
            break
    return out


TRANSFORMS = [
    ("operand_order", t_operand_order, "order"),
    ("stmt_swap", t_stmt_swap, "chained"),
    ("arg_order", t_arg_order, "order"),
    ("decl_init", t_decl_init, "hoist"),
    ("fold_local", t_fold_local, "hoist"),
    ("volatile", t_volatile, "constcopy"),
    ("decl_order", t_decl_order, "constcopy"),
    ("block_scope", t_block_scope, "hoist"),
    ("cast_shape", t_cast_shape, "subptr"),
    ("index_shape", t_index_shape, "subptr"),
    ("chained_assign", t_chained_assign, "chained"),
    ("unroll", t_unroll, "batch"),
    ("width", t_width, "width"),
]


def rank(transforms, features: dict[str, float]):
    """Order the transforms by how much of the residual they address.

    `arg_order` and `operand_order` both answer the "order" feature, and `decl_init` and
    `fold_local` both answer "hoist": when the scores tie, the *direct* mechanism for the
    feature goes first (a transposition is an operand swap, not an argument swap).
    """
    priority = {"operand_order": 0, "stmt_swap": 1, "arg_order": 2, "decl_order": 3,
                "block_scope": 4, "fold_local": 5, "decl_init": 6, "cast_shape": 7,
                "index_shape": 8, "chained_assign": 9, "unroll": 10, "volatile": 11,
                "width": 12}
    return sorted(transforms, key=lambda t: (-features.get(t[2], 0.0),
                                             priority.get(t[0], 50), t[0]))


# --------------------------------------------------------------------------- recipes
def recipe_lattice(unit: str, override: str | None = None) -> list[tuple[str, list[str]]]:
    """Home recipe first, then the axes the wave proved: `-proc`, `-opt`, `-O` level.

    The `-opt` cells come from `tools/opt_lattice.py`, which enumerated mwcc's real
    suboption lattice (and checked each cell with `-opt display`); inventing spellings here
    would spend compiles on flags the compiler ignores.

    `override` is `"<compiler>|<flags>"`: the recipe a lane already measured this body's
    best score under. Without it the lattice is built around `w_small2_registry.home()`,
    which is the *registered* recipe, and a body that reads 97.14 % under GC/2.5 measured
    77.14 % here under the registry's GC/1.3 - the beam then optimises the wrong arm and
    the recipe that actually matched is never scored at all.
    """
    import w_small2_registry as R  # noqa: PLC0415
    import opt_lattice  # noqa: PLC0415
    module, _, _stem = unit.rpartition(":")
    if override:
        comp, _, fl = override.partition("|")
        base = []
        for tok in (fl or "").split():
            # `-O4,p` keeps its comma (it is one option). `-O4,p,-sdata,0,-sdata2,0` is
            # the same recipe spelled with comma argv separators, and splitting the first
            # form hands mwcc `-O4` plus an input file `p` ("Specified file 'p' not found").
            parts = tok.split(",")
            if not any(piece.startswith("-") for piece in parts[1:]):
                base.append(tok)
                continue
            cur = parts[0]
            for piece in parts[1:]:
                if piece.startswith("-"):
                    base.append(cur)
                    cur = piece
                elif cur in ("-O4", "-O3", "-O2", "-O1", "-O0"):
                    cur += "," + piece
                else:
                    base.append(cur)
                    cur = piece
            base.append(cur)
    else:
        comp, extras = R.home(unit)
        base = []
        skip = False
        for tok in extras:
            if skip:
                skip = False
                continue
            if tok == "-i":
                skip = True
                continue
            base.append(tok)
    # A REL unit's memory model is not a per-unit fact: configure.py and every measurement
    # path add the module's defaults when the recipe does not name one. Without this the
    # home recipe of an mbg0 unit lacks `-sdata 0 -sdata2 0 -use_lmw_stmw off` and a body
    # that is 93% under the build's recipe reads 27% here.
    base = M.with_module_flags(module or "main", base)
    out: list[tuple[str, list[str]]] = [(comp, list(base))]
    for proc in ("604", "750", "603"):
        out.append((comp, base + ["-proc", proc]))
    for opt in ("-O3,p", "-O2,p"):
        out.append((comp, base + [opt]))
    for axis in ("disable", "orthogonal"):
        for _label, flags in opt_lattice.AXES.get(axis, []):
            out.append((comp, base + list(flags)))
    seen, uniq = set(), []
    for c, f in out:
        key = (c, tuple(f))
        if key not in seen:
            seen.add(key)
            uniq.append((c, f))
    return uniq


# --------------------------------------------------------------------------- scoring
def _job(args: dict) -> dict:
    """Compile one (variant, recipe) and compare .text with retail. Worker-process safe."""
    text, compiler, flags = args["text"], args["compiler"], args["flags"]
    outdir = Path(args["outdir"])
    outdir.mkdir(parents=True, exist_ok=True)
    stem = args["tag"]
    cpath = outdir / f"{stem}{args.get('ext') or '.c'}"
    cpath.write_text(text)
    obj = outdir / f"{stem}.o"
    ok, log = M.build(cpath, obj, compiler, flags)
    res = {"tag": stem, "variant": args["variant"], "transform": args["transform"],
           "compiler": compiler, "flags": " ".join(flags), "src": str(cpath),
           "built": ok, "compiled": bool(ok), "pct": 0.0, "diff_words": 0, "size_ok": False,
           "text_equal": False, "note": "" if ok else log[-200:]}
    # `pct` alone cannot separate "0% because the variant is wrong" from "0% because it does
    # not compile": both are 0.0, and a driver that adopts `r['pct']` unconditionally
    # regressed six units in `w_tools_first` on variants that never built.  `compiled` is the
    # field that makes the two distinguishable, and `usable()` is the guard consumers use.
    if not ok:
        return res
    a = M.section_bytes(obj).get(".text", b"")
    b = M.section_bytes(Path(args["retail"])).get(".text", b"")
    words = min(len(a), len(b)) // 4
    bad = [i for i in range(words) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4]]
    res["pct"] = 100.0 * (words - len(bad)) / words if words else 0.0
    res["diff_words"] = len(bad) + abs(len(a) - len(b)) // 4
    res["size_ok"] = len(a) == len(b)
    res["text_equal"] = res["size_ok"] and not bad
    return res


def usable(row: dict) -> bool:
    """A row a driver may adopt: it compiled.  Never rank an uncompiled variant."""
    return bool(row.get("compiled", row.get("built", False)))


def _init(root: str) -> None:
    os.environ["MWCC_TMP"] = root


def _journal(rows: list[dict], unit: str, rnd: int) -> None:
    try:
        c = sqlite3.connect(DB, timeout=30)
        c.execute("""CREATE TABLE IF NOT EXISTS w_tool3_mutate (
            unit TEXT, round INTEGER, variant TEXT, transform TEXT, compiler TEXT,
            flags TEXT, pct REAL, diff_words INTEGER, text_equal INTEGER, ts REAL,
            PRIMARY KEY (unit, round, variant, compiler, flags))""")
        c.executemany(
            "INSERT OR REPLACE INTO w_tool3_mutate VALUES (?,?,?,?,?,?,?,?,?,?)",
            [(unit, rnd, r["variant"], r["transform"], r["compiler"], r["flags"],
              r["pct"], r["diff_words"], int(r["text_equal"]), time.time()) for r in rows])
        c.commit()
        c.close()
    except sqlite3.Error as exc:  # noqa: BLE001 - bookkeeping must not stop a mutation
        print(f"shape_mutate: journal not written ({exc})", file=sys.stderr)


# --------------------------------------------------------------------------- driver
def best_residual(unit: str, source: Path, compiler: str, flags: list[str]) -> dict:
    """The unit's residual, from `insn_diff` on the body we are about to mutate."""
    import insn_diff  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = prepare_candidate(unit, str(source), compiler, flags, "")
    if not out.get("built"):
        return {"first_differences": [], "alignment": [], "error": out.get("error", "")}
    retail = Path(out["retail"])
    d = insn_diff.diff(Path(out["obj"]), retail)
    d["alignment"] = insn_diff.align(Path(out["obj"]), retail).splitlines()
    return d


def load_source(unit: str, explicit: str | None) -> tuple[Path, str]:
    if explicit:
        p = Path(explicit)
        return p, p.read_text()
    import cand_store  # noqa: PLC0415
    rows = cand_store.get(unit, 0.0, limit=1)
    if rows:
        module, _, stem = unit.rpartition(":")
        ext = rows[0].get("suffix") or ".c"
        p = WORK / f"{module or 'main'}__{stem}" / f"base{ext}"
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(rows[0]["src"])
        return p, p.read_text()
    raise SystemExit(f"shape_mutate: no --source and no stored candidate for {unit}")


def _top_variants(rows: list[dict], k: int) -> list[tuple[str, str, str]]:
    """The k best-scoring variant bodies of a phase, de-duplicated by source text."""
    ranked = sorted((r for r in rows if usable(r)),
                    key=lambda r: (-r["pct"], r["diff_words"]))
    out, seen = [], set()
    for r in ranked:
        text = Path(r["src"]).read_text()
        if text in seen:
            continue
        seen.add(text)
        out.append((r["variant"], r["transform"], text))
        if len(out) >= k:
            break
    return out


def mutate(unit: str, source: Path, opts) -> dict:
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    text = source.read_text()
    home_comp, home_flags = recipe_lattice(unit, getattr(opts, "home_recipe", None))[0]
    residual = (json.loads(Path(opts.residual_file).read_text())
                if opts.residual_file else best_residual(unit, source, home_comp, home_flags))
    features = residual_features(residual)
    order = rank(TRANSFORMS, features)
    if opts.dry_run:
        print(f"{unit}: features {json.dumps(features, sort_keys=True)}")
        print(f"{unit}: transform order {[t[0] for t in order]}")
        for name, fn, _f in order:
            print(f"  {name}: "
                  f"{[label for label, _ in fn(text, {})] or 'no variant in this body'}")
        return {"dry": True}

    retail = str(M.unit_paths(module, stem)["retail"])
    # The body's extension is the language: a `.cp` compiled as `.c` fails on `extern "C"`
    # (and a C++ body compiled as C reports "does not compile" for a unit that is exact).
    ext = source.suffix or ".c"
    outdir = WORK / f"{module}__{stem}"
    lattice = recipe_lattice(unit, getattr(opts, "home_recipe", None))
    recipes = lattice if not opts.no_recipes else [lattice[0]]
    tmp = WORK / ".tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    budget = opts.max_compiles
    spent = 0
    best = {"variant": "base", "transform": "", "text": text, "pct": -1.0,
            "diff_words": 10 ** 9, "text_equal": False, "compiled": True,
            "compiler": home_comp, "flags": " ".join(home_flags)}

    def score_batch(items: list[dict]) -> list[dict]:
        nonlocal spent
        items = items[:max(0, budget - spent)]
        spent += len(items)
        if not items:
            return []
        with mp.Pool(min(opts.jobs, len(items)), initializer=_init,
                     initargs=(str(tmp),)) as pool:
            return pool.map(_job, items, chunksize=1)

    def consider(rows: list[dict], rnd: int) -> dict | None:
        nonlocal best
        _journal(rows, unit, rnd)
        for r in rows:
            if not usable(r):
                continue
            key = (r["pct"], -r["diff_words"], int(r["text_equal"]))
            bkey = (best["pct"], -best["diff_words"], int(best["text_equal"]))
            if key > bkey:
                best = {"variant": r["variant"], "transform": r["transform"],
                        "text": Path(r["src"]).read_text(), "pct": r["pct"],
                        "diff_words": r["diff_words"], "text_equal": r["text_equal"],
                        "compiler": r["compiler"], "flags": r["flags"]}
        return best

    def jobs_for(variants: list[tuple[str, str, str]], rnd: int,
                 recipe_list: list[tuple[str, list[str]]], phase: str) -> list[dict]:
        import hashlib
        out = []
        for label, transform, body in variants:
            # The tag must be unique per body: 32 characters of a truncated label collided
            # (`decl-order-reverse-volatile-cast`) and two workers wrote the same object.
            digest = hashlib.sha1(body.encode()).hexdigest()[:8]
            for ci, (comp, flags) in enumerate(recipe_list):
                out.append({"tag": f"{phase}{rnd}_"
                                   f"{re.sub(r'[^A-Za-z0-9]+', '-', label)[:28]}_{digest}_{ci}",
                            "variant": label, "transform": transform,
                            "text": body, "compiler": comp, "flags": flags,
                            "outdir": str(outdir / f"{phase}{rnd}"), "retail": retail,
                            "ext": ext})
        return out

    base_rows = score_batch(jobs_for([("base", "", text)], 0, recipes, "b"))
    consider(base_rows, 0)
    if not base_rows:
        return {"error": "base does not compile", "unit": unit}
    print(f"{unit}: base {best['pct']:.2f}% ({best['compiler']} {best['flags']}) "
          f"diff_words={best['diff_words']}")

    home = recipes[0]
    rest = recipes[1:]
    # Beam search, not hill climbing. Half the transforms are neutral on their own and only
    # pay off composed: `decl_init` merges `T x; x = e;` into `T x = e;` without changing a
    # byte, and only then can the next round fold `x` into its single use and shrink the live
    # set to what retail had. A hill climb stops at the neutral step; a narrow beam keeps it.
    beam: list[dict] = [{"text": text, "label": "base", "transform": "", "pct": best["pct"],
                         "diff": best["diff_words"], "chain": 0}]
    seen = {hash(text)}
    for rnd in range(1, opts.rounds + 1):
        if best["text_equal"]:
            break
        variants: list[tuple[str, str, str]] = []
        for body in beam:
            for name, fn, _feat in order:
                try:
                    made = fn(body["text"], {})
                except Exception as exc:  # noqa: BLE001 - a transform must never kill the run
                    print(f"  {name}: transform failed ({exc!r})")
                    continue
                for label, new in made:
                    tag = f"{body['label']}>{label}" if body["label"] != "base" else label
                    if hash(new) in seen:
                        continue
                    seen.add(hash(new))
                    variants.append((tag, name, new))
                    if len(variants) >= opts.max_variants:
                        break
                if len(variants) >= opts.max_variants:
                    break
            if len(variants) >= opts.max_variants:
                break
        if not variants:
            print(f"{unit}: no transform applies to the current beam")
            break
        # Phase 1: every variant under the home recipe. A source-shape change is a codegen
        # change under one recipe; spending 32 compiles per variant to discover that costs
        # 32x for nothing. Phase 2 buys the recipe axis only for the variants that survived.
        home_rows = score_batch(jobs_for(variants, rnd, [home], "h"))
        consider(home_rows, rnd)
        top = _top_variants(home_rows, opts.recipe_top)
        if rest and top:
            consider(score_batch(jobs_for(top, rnd, rest, "r")), rnd)
        # Refill the beam from the merged result, preferring score, then closeness, then the
        # longer chain (a composition that is neutral today is the parent of tomorrow's hit).
        ranked = sorted(home_rows, key=lambda r: (-r["pct"], r["diff_words"],
                                                 -len(r["variant"])))
        beam = []
        for r in ranked:
            if len(beam) >= opts.beam:
                break
            beam.append({"text": Path(r["src"]).read_text(), "label": r["variant"],
                         "transform": r["transform"], "pct": r["pct"],
                         "diff": r["diff_words"], "chain": r["variant"].count(">") + 1})
        print(f"{unit}: round {rnd}: {len(variants)} variant(s) home + {len(top)} x "
              f"{len(rest)} recipe(s) -> best {best['pct']:.2f}% via "
              f"{best['variant'] or 'base'} ({best['compiler']} {best['flags']}); "
              f"beam {[round(b['pct'], 1) for b in beam]}")

    result = {"unit": unit, "pct": best["pct"], "variant": best["variant"],
              "compiler": best["compiler"], "flags": best["flags"],
              "text_equal": best["text_equal"], "diff_words": best["diff_words"],
              "compiles": spent}
    body_path = outdir / f"best{source.suffix or '.c'}"
    outdir.mkdir(parents=True, exist_ok=True)
    body_path.write_text(best["text"])
    result["src"] = str(body_path)
    # `.text` equality is not the install bar. Confirm with the tool that carries the bar:
    # sections, relocations, defined symbols and the four cross-unit preflights.
    import io
    from contextlib import redirect_stdout
    import unit_sections  # noqa: PLC0415
    buf = io.StringIO()
    flags = best["flags"].split()
    with redirect_stdout(buf):
        rc = unit_sections.one(unit, str(body_path), best["compiler"], flags, "")
    result["installable"] = rc == 0
    result["verdict"] = buf.getvalue().strip()
    print(f"{unit}: {result['verdict']}")
    if rc == 0:
        entry = {"unit": unit, "src": str(body_path), "compiler": best["compiler"],
                 "flags": flags}
        result["manifest"] = entry
        print(f"EXACT {unit} {best['compiler']} {' '.join(flags)}  ({spent} compiles)")
        if opts.emit_manifest:
            p = Path(opts.emit_manifest)
            p.parent.mkdir(parents=True, exist_ok=True)
            existing = json.loads(p.read_text()) if p.is_file() else []
            existing.append(entry)
            p.write_text(json.dumps(existing, indent=2) + "\n")
            print(f"manifest: {p}")
    return result


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", default=None,
                    help="body to mutate (default: the best stored candidate for the unit)")
    ap.add_argument("--residual-file", default=None,
                    help="insn_diff JSON (+`alignment` list) to drive the variant order")
    ap.add_argument("--rounds", type=int, default=3)
    ap.add_argument("--jobs", type=int, default=max(2, (os.cpu_count() or 4) - 4))
    ap.add_argument("--max-compiles", type=int, default=400)
    ap.add_argument("--max-variants", type=int, default=64,
                    help="variant bodies screened per round (home recipe), best-N then get recipes")
    ap.add_argument("--recipe-top", type=int, default=3,
                    help="variant bodies that get the full recipe axis each round")
    ap.add_argument("--beam", type=int, default=3,
                    help="bodies kept for the next round (compositions need a beam, not 1)")
    ap.add_argument("--home-recipe", default=None,
                    help='"<compiler>|<flags>" to use as the home cell instead of the '
                         'registered recipe (the recipe a lane measured the body under)')
    ap.add_argument("--no-recipes", action="store_true", help="home recipe only")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--emit-manifest", default=None)
    a = ap.parse_args(argv)
    source, _text = load_source(a.unit, a.source)
    out = mutate(a.unit, source, a)
    if out.get("error"):
        print(f"{a.unit}: {out['error']}")
        return 1
    return 0 if out.get("dry") or out.get("installable") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
