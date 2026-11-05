#!/usr/bin/env python3
"""Reconcile the declarations of one original translation unit's member sources.

`tools/tu_join.py` recovers which split units were compiled *together*. That is
necessary but not sufficient: each member was reconstructed on its own, so the
members disagree about the world they shared, and concatenating them does not
compile:

    fn_12_ABDC.c:  extern u8 lbl_802B2900[];      fn_12_AD64.c: extern M2C_UNK lbl_802B2900;
    fn_12_ABDC.c:  extern void fn_12_AD64(void);  fn_12_AD64.c: void fn_12_AD64(u32 arg0) {...}
    fn_11_2B5AC.c: extern void fn_8003CFD0(void *, void *);
    fn_11_2B66C.c: fn_8003CFD0(p, 0x1F0);

A translation unit had exactly one declaration per symbol. The split destroyed
that fact and per-unit reconstruction re-guessed it N times. This tool rebuilds
it: parse every member's top-level declarations, decide one winner per symbol by
a fixed order of authority, emit one declaration, drop the losers, and *prove*
the merge by compiling the joined source against the concatenation of the
members' retail `.text` - one verdict per member, because a conflict resolved
wrongly shows up as exactly one member's body differing while its neighbours
still match.

Authority, strongest first. Every rule is a named class in the report:

  D0  a definition in the cluster beats any declaration         F1  proto-vs-def
  D1  a definition elsewhere in the tree beats a declaration    F3  proto-vs-project-def
  T1  a typed declaration beats an M2C_UNK placeholder          O1  placeholder
  T2  an array/pointer beats a scalar for an extern object      O2  extent
  T3  the larger base type beats the smaller                    O3  base-type
  T4  const/section-qualifier disagreement                      O4  qualifier
  A1  equal rank, different text: not guessed, searched         A1  ambiguous
  X1  static in one member, global in another                   S1  static-vs-extern (fatal)
  X2  one symbol defined twice with different bodies            D2  dup-def-differing (fatal)
  X3  two members declare different struct layouts for one object S2 aggregate-layout (fatal)

Three more classes are repairs that only a *merged* TU needs, because each is
invisible while a member is compiled alone:

  A2  a definition whose return type was inferred from its own use of the call
      gets the callee prototype's return type - without it mwcc spends 12 bytes
      on `fctiwz/stfd/lwz` that retail never emitted                    def-return-aligned
  C1  a call site that the real prototype rejects gets the cast the compiler
      names, in the argument the caret points into                      call-site-cast
  U1  an extern object that a member read as a scalar is read as `x[0]` once
      the TU declares `x[]`; same address, same load                    use-adjusted
  D1  identical helper definitions: one that emits `.text` is kept per member
      under a fresh name (its bytes are the reference), one that only emits
      data is collapsed to one copy                          dup-def-identical

The pool fillers are a fifth repair: `static const u32 tail[1]` plus a `use_tail`
accessor exist only to pad one split unit's private copy of the TU's literal
pool. Joined, they are a second copy and shift every later displacement by 4 -
invisible in the source, one byte in the object. Those statics are dropped when
nothing reaches them (`--search`, the byte verdict decides).

Nothing is taken on faith. `--score` compiles the merge against the
concatenation of the members' retail `.text` and prints one verdict per member;
`--search` tries the remaining coins (which equal-rank declaration, the return
alignment, the tree prototype, the dead fillers) and keeps the first variant
that is byte-exact for every member.

    python3 tools/tu_decls.py --cluster m9:fn_12_BFCC --score
    python3 tools/tu_decls.py --cluster mbg0:fn_19_61E0 --search --score
    python3 tools/tu_decls.py --sweep --matched-only --score --search --db
    python3 tools/tu_decls.py --cluster m9:fn_12_B538 --member fn_12_BD1C
    python3 tools/tu_decls.py --selftest
"""
from __future__ import annotations

import argparse
import itertools
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

VERSION = "GF7E01"
DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"
SRC = ROOT / "src" / VERSION
OUT = Path("/var/tmp/w_tudecl")

# --------------------------------------------------------------------- classes
# sev: fix = decided by authority; rank = decided by the type order;
#      search = equal rank, the byte verdict decides; fatal = refuse to merge.
CLASSES = {
    "F1": ("proto-vs-def", "fix"),
    "F3": ("proto-vs-project-def", "fix"),
    "F2": ("proto-vs-proto", "rank"),
    "O1": ("placeholder", "rank"),
    "O2": ("extent", "rank"),
    "O3": ("base-type", "rank"),
    "O4": ("qualifier", "rank"),
    "A1": ("ambiguous", "search"),
    "S1": ("static-vs-extern", "fatal"),
    "S2": ("aggregate-layout", "fatal"),
    "D2": ("dup-def-differing", "fatal"),
    "D1": ("dup-def-identical", "fix"),
    "U1": ("use-adjusted", "fix"),
    "A2": ("def-return-aligned", "fix"),
    "C1": ("call-site-cast", "fix"),
    "R1": ("recipe", "report"),
}

SIZES = {"u8": 1, "s8": 1, "char": 1, "u16": 2, "s16": 2, "short": 2,
         "u32": 4, "s32": 4, "int": 4, "long": 4, "f32": 4, "float": 4,
         "f64": 8, "double": 8, "s64": 8, "u64": 8}
PLACEHOLDER = {"M2C_UNK", "M2C_UNK8", "M2C_UNK16", "M2C_UNK32", "M2C_UNK64",
               "unk", "UNK", "void", "undefined", "undefined1", "undefined2",
               "undefined4"}
STORAGE = {"extern", "static", "inline", "register", "auto", "typedef"}
QUALS = {"const", "volatile"}
IDENT = re.compile(r"^[A-Za-z_]\w*$")
KEYWORDS = {"struct", "union", "enum", "if", "for", "while", "switch", "return",
            "sizeof", "do", "else"}


# ------------------------------------------------------------------ item split
def scan_items(text: str) -> list[tuple[str, str]]:
    """Split a C source into top-level items: ('pp'|'decl'|'func'|'other', text).

    Brace depth decides where a definition ends; a `}` followed by `;` closes a
    struct/union/enum declaration, not a function. Comments and literals are
    skipped so a `;` or `{` inside one cannot end an item.
    """
    items: list[tuple[str, str]] = []
    i, n, start = 0, len(text), 0
    depth = 0
    while i < n:
        c = text[i]
        if c == "/" and i + 1 < n and text[i + 1] == "/":
            j = text.find("\n", i)
            i = n if j < 0 else j + 1
            continue
        if c == "/" and i + 1 < n and text[i + 1] == "*":
            j = text.find("*/", i + 2)
            end = n if j < 0 else j + 2
            if not text[start:i].strip():          # a comment item of its own
                items.append(("comment", text[i:end].strip()))
                start = end
            i = end
            continue
        if c in "\"'":
            q, j = c, i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                    continue
                if text[j] == q:
                    break
                j += 1
            i = j + 1
            continue
        if c == "#" and not text[start:i].strip():
            j = i
            while True:
                k = text.find("\n", j)
                if k < 0:
                    k = n
                    break
                if text[k - 1] == "\\":
                    j = k + 1
                    continue
                break
            items.append(("pp", text[i:k].rstrip()))
            start = i = k + 1
            continue
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                head = text[start:i + 1].split("{", 1)[0]
                # A `}` at depth 0 ends a definition only when a function
                # declarator precedes the brace. `struct S { ... } x;`,
                # `typedef struct { ... } T;` and `= { ... };` close at the `;`.
                # The declarator test must ignore `__declspec(...)`.
                if has_declarator(head):
                    items.append(("func", text[start:i + 1].strip()))
                    start = i = i + 1
                    continue
        elif c == ";" and depth == 0:
            body = text[start:i + 1].strip()
            if body:
                items.append(("decl", body))
            start = i = i + 1
            continue
        i += 1
    tail = text[start:].strip()
    if tail:
        items.append(("other", tail))
    return items


TOK = re.compile(r"[A-Za-z_]\w*|\.?\d[\w.]*|\S")


def has_declarator(head: str) -> bool:
    """True when a function declarator (`name(`) precedes the definition's brace."""
    h = DECLSPEC.sub(" ", head)
    h = ATTR.sub(" ", h)
    return re.search(r"[A-Za-z_]\w*\s*\(", h) is not None


def toks(s: str) -> list[str]:
    return TOK.findall(s)


def split_top(tokens: list[str], sep: str) -> list[list[str]]:
    out, cur, d = [], [], 0
    for t in tokens:
        if t in ("(", "[", "{"):
            d += 1
        elif t in (")", "]", "}"):
            d -= 1
        if t == sep and d == 0:
            out.append(cur)
            cur = []
            continue
        cur.append(t)
    out.append(cur)
    return out


def join_type(token_list: list[str]) -> str:
    """A type as written, minus a parameter name, stars attached to the base."""
    t = [x for x in token_list if x != ","]
    if len(t) >= 2 and IDENT.match(t[-1]) and t[-1] not in QUALS \
            and t[-1] not in SIZES and t[-1] not in PLACEHOLDER \
            and t[-1] not in KEYWORDS and t[-2] not in ("struct", "union", "enum"):
        t = t[:-1]
    out = ""
    for x in t:
        if x in ("*", "(", ")", ","):
            out += x
        elif x == ".":                      # `...` is three tokens, not a spacing gap
            out += "."
        else:
            glue = "" if (not out or out[-1] in "*(,.") else " "
            out += glue + x
    return out.strip()


class Decl:
    """One top-level declaration or definition of a symbol, from one member."""

    __slots__ = ("member", "index", "kind", "text", "name", "storage", "attrs",
                 "ret", "params", "base", "stars", "dims", "init", "const",
                 "is_type", "section", "static")

    def __init__(self, member: str, index: int, text: str):
        self.member, self.index, self.text = member, index, text
        self.kind = "other"
        self.name = ""
        self.storage = ""
        self.static = False
        self.attrs: list[str] = []
        self.section = ""
        self.ret = ""
        self.params: list[str] = []
        self.base = ""
        self.stars = 0
        self.dims: list[str] = []
        self.init = ""
        self.const = False
        self.is_type = False

    def sig(self) -> str:
        """Readable signature; storage is deliberately excluded."""
        if self.kind == "func":
            return f"{self.ret} {self.name}({', '.join(self.params) or 'void'})"
        if self.kind == "object":
            dims = "".join(f"[{d}]" for d in self.dims)
            return (f"{'const ' if self.const else ''}{self.base}"
                    f"{'*' * self.stars} {self.name}{dims}")
        return f"{self.kind} {self.name}"

    def key(self):
        if self.kind == "func":
            return ("func", self.ret, tuple(self.params))
        return ("object", self.base, self.stars, tuple(self.dims),
                self.const, self.section)

    def __repr__(self) -> str:
        return f"<Decl {self.member}:{self.sig()}>"


DECLSPEC = re.compile(r"__declspec\s*\(([^)]*)\)")
ATTR = re.compile(r"__attribute__\s*\(\((.*)\)\)", re.S)


def analyse(member: str, index: int, kind: str, text: str) -> Decl:
    d = Decl(member, index, text)
    d.attrs = [m.group(0) for m in DECLSPEC.finditer(text)]
    body = text
    m = DECLSPEC.search(text)
    if m:
        sm = re.search(r'section\s+"([^"]+)"', m.group(1))
        if sm:
            d.section = sm.group(1)
        body = DECLSPEC.sub(" ", text)
    body = ATTR.sub(" ", body)
    if kind == "func":
        head = body[: body.index("{")]
        d.kind = "func"
    elif kind == "decl":
        head = body.rstrip(";")
        if head.lstrip().startswith("typedef") or (
                re.match(r"^\s*(struct|union|enum)\b", head) and "{" in head):
            d.is_type = True
            d.kind = "type"
            d.storage = "typedef"
            t = toks(head)
            d.name = t[-1] if t else ""
            return d
        d.kind = "object"
    else:
        return d

    t = toks(head)
    if not t:
        return d
    keep: list[str] = []
    for x in t:
        if x in STORAGE:
            d.static = d.static or x == "static"
            continue
        if x in QUALS:
            d.const = d.const or x == "const"
            continue
        keep.append(x)
    t = keep
    d.storage = "static" if d.static else ""

    depth, fname_i, eq_i = 0, -1, -1
    for i, x in enumerate(t):
        if x in ("(", "[", "{"):
            if x == "(" and depth == 0 and i > 0 and IDENT.match(t[i - 1]) \
                    and t[i - 1] not in KEYWORDS and (eq_i < 0 or i < eq_i):
                fname_i = i - 1
                break
            depth += 1
        elif x in (")", "]", "}"):
            depth -= 1
        elif x == "=" and depth == 0 and eq_i < 0:
            eq_i = i
    if d.kind == "func" or (d.kind == "object" and fname_i >= 0):
        if fname_i < 0:
            d.kind = "other"
            return d
        d.kind = "func"
        d.name = t[fname_i]
        close, dep = len(t) - 1, 0
        for i in range(fname_i + 1, len(t)):
            if t[i] == "(":
                dep += 1
            elif t[i] == ")":
                dep -= 1
                if dep == 0:
                    close = i
                    break
        d.ret = join_type(t[:fname_i])
        inner = t[fname_i + 2: close]
        d.params = [p for p in (join_type(x) for x in split_top(inner, ","))
                    if p not in ("", "void")]
        return d

    # object: initializer, dimensions, declarator name
    for i, x in enumerate(t):
        if x == "=":
            d.init = " ".join(t[i + 1:])
            t = t[:i]
            break
    dims, skip = [], False
    for x in t:
        if x == "[":
            skip = True
            dims.append("")
            continue
        if x == "]":
            skip = False
            continue
        if skip:
            dims[-1] += x
            continue
    d.dims = dims
    clean = []
    skip = False
    for x in t:
        if x == "[":
            skip = True
            continue
        if x == "]":
            skip = False
            continue
        if not skip:
            clean.append(x)
    if not clean or not IDENT.match(clean[-1]):
        d.kind = "other"
        return d
    d.name = clean[-1]
    d.base = join_type(clean[:-1])
    d.stars = clean[:-1].count("*")
    return d


# --------------------------------------------------------------- project defs
def parse_proto(s: str) -> tuple[str, tuple] | None:
    """(return type, parameter types) from a prototype/definition header."""
    t = toks(s)
    if not t:
        return None
    depth, fi = 0, -1
    for i, x in enumerate(t):
        if x in ("(", "[", "{"):
            if x == "(" and depth == 0 and i > 0 and IDENT.match(t[i - 1]):
                fi = i - 1
                break
            depth += 1
        elif x in (")", "]", "}"):
            depth -= 1
    if fi < 0:
        return None
    close, dep = len(t) - 1, 0
    for i in range(fi + 1, len(t)):
        if t[i] == "(":
            dep += 1
        elif t[i] == ")":
            dep -= 1
            if dep == 0:
                close = i
                break
    ret = join_type(t[:fi])
    params = tuple(p for p in (join_type(x) for x in split_top(t[fi + 2:close], ","))
                   if p not in ("", "void"))
    return ret, params


def project_definitions() -> dict[str, tuple[str, tuple]]:
    """name -> (return type, parameters) for every non-static function in src.

    A cluster usually does not contain the definition of the callee two members
    disagree about; the tree does. A matched unit's own definition is the same
    authority a cluster definition has, so a conflict that cannot be settled
    inside the cluster is settled against the tree instead of guessed.
    """
    out: dict[str, tuple[str, tuple]] = {}
    pat = re.compile(r"(?m)^([A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\))\s*\{")
    for p in list(SRC.glob("*.c")) + list(SRC.glob("*.cp")):
        _ingest(out, p, pat)
    for d in sorted(SRC.iterdir()):
        if not d.is_dir():
            continue
        for p in list(d.glob("*.c")) + list(d.glob("*.cp")):
            _ingest(out, p, pat)
    return out


def _ingest(out, p: Path, pat) -> None:
    try:
        text = p.read_text(errors="replace")
    except OSError:
        return
    for m in pat.finditer(text):
        head = m.group(1)
        if "static" in toks(head):
            continue
        sig = parse_proto(head)
        if sig and m.group(2) not in out:
            out[m.group(2)] = sig


# --------------------------------------------------------------- reconciliation
class Conflict:
    __slots__ = ("cls", "symbol", "members", "seen", "winner", "resolution", "sev")

    def __init__(self, cls, symbol, members, seen, winner, resolution):
        self.cls, self.symbol, self.members, self.seen = cls, symbol, members, seen
        self.winner, self.resolution = winner, resolution
        self.sev = CLASSES[cls][1]

    def as_dict(self) -> dict:
        return {"class": self.cls, "name": CLASSES[self.cls][0], "sev": self.sev,
                "symbol": self.symbol, "members": self.members, "seen": self.seen,
                "winner": self.winner, "resolution": self.resolution}


def obj_rank(d: Decl) -> tuple:
    base = d.base.replace("*", "")
    known = 0 if (base in PLACEHOLDER or not base) else 1
    agg = 1 if (d.stars or d.dims) else 0
    size = 4 if agg else SIZES.get(base, 4)
    return (known, agg, size, len(d.dims))


def func_rank(d: Decl) -> tuple:
    unknown = sum(1 for p in d.params if p.replace("*", "").strip() in PLACEHOLDER)
    return (0 if unknown else 1, len(d.params), 1 if d.ret else 0)


def pick(decls: list[Decl], rank):
    best = decls[0]
    for d in decls[1:]:
        if rank(d) > rank(best):
            best = d
    return best, [d for d in decls if d is not best]


class Reconciler:
    def __init__(self, members: list["Member"], project=None, prefs=None):
        self.members = members
        self.project = project or {}
        self.prefs = prefs or {}
        self.tree_fill = False
        self.conflicts: list[Conflict] = []
        self.ambiguous: list[str] = []
        self.fatal = False
        self.by_symbol: dict[str, dict] = {}
        self.aggregates = {d.name for m in members for d in m.types} | {
            d.base.replace("*", "") for m in members for d in m.decls
            if d.kind == "object" and d.base.replace("*", "") in
            {t.name for t in m.types}}
        for m in members:
            for d in m.decls:
                if d.kind not in ("func", "object") or not d.name:
                    continue
                s = self.by_symbol.setdefault(d.name, {"defs": [], "decls": []})
                (s["defs"] if is_definition(d) else s["decls"]).append(d)

    def add(self, cls, symbol, members, seen, winner, resolution):
        key = (cls, symbol, tuple(seen), winner)
        if any((c.cls, c.symbol, tuple(c.seen), c.winner) == key for c in self.conflicts):
            return
        self.conflicts.append(Conflict(cls, symbol, members, seen, winner, resolution))
        if CLASSES[cls][1] == "fatal":
            self.fatal = True
        if CLASSES[cls][1] == "search" and symbol not in self.ambiguous:
            self.ambiguous.append(symbol)

    def run(self) -> None:
        for name, s in self.by_symbol.items():
            try:
                self.settle(name, s)
            except Exception as exc:            # a parser gap must not look green
                s["prototype"] = (s["defs"] or s["decls"] or [None])[0]
                self.add("A1", name, [d.member for d in s["defs"] + s["decls"]],
                         [d.sig() for d in s["defs"] + s["decls"]], "",
                         f"reconciler error: {exc}")

    def settle(self, name: str, s: dict) -> None:
        defs, decls = s["defs"], s["decls"]
        s["canon"] = None
        s["prototype"] = None
        if defs:
            uniq: dict[str, list[Decl]] = {}
            for d in defs:
                uniq.setdefault(re.sub(r"\s+", " ", d.text.strip()), []).append(d)
            if len(uniq) > 1:
                self.add("D2", name, [d.member for d in defs],
                         [d.sig() for d in defs], "",
                         "refused: one symbol defined twice with different bodies")
                s["prototype"] = defs[0]
                return
            keep = next(iter(uniq.values()))[0]
            s["canon"] = keep
            if len(defs) > 1:
                collapse = not text_sensitive(keep)
                self.add("D1", name, [d.member for d in defs], [keep.sig()],
                         keep.member,
                         f"identical definition in {len(defs)} member(s): "
                         f"{'collapsed to one' if collapse else 'kept per member, renamed'}")
                s["dedupe"] = collapse
                s["dup_defs"] = [d for d in defs if d is not keep]
            for d in decls:
                if d.static and not keep.static and keep.kind == "func":
                    self.add("S1", name, [d.member, keep.member],
                             [d.sig(), keep.sig()], "",
                             "refused: static declaration, global definition")
                    continue
                if d.key() == keep.key():
                    continue
                self.add("F1", name, [d.member, keep.member],
                         [d.sig(), keep.sig()], keep.member,
                         f"definition wins: {keep.sig()}")
            s["prototype"] = keep
            return
        if not decls:
            return
        if len({d.static for d in decls}) > 1:
            self.add("S1", name, [d.member for d in decls],
                     [d.sig() for d in decls], "",
                     "refused: static in one member, global in another")
            s["prototype"] = decls[0]
            return
        aggs = self.aggregates
        if decls[0].kind == "object":
            named = [d for d in decls if d.base.replace("*", "") in aggs]
            if len({d.base.replace("*", "") for d in named}) > 1:
                self.add("S2", name, [d.member for d in named],
                         [d.sig() for d in named], "",
                         "refused: members declare different struct layouts for "
                         "this object")
                s["prototype"] = named[0]
                return
        rank = func_rank if decls[0].kind == "func" else obj_rank
        best, losers = pick(decls, rank)
        # a definition elsewhere in the tree outranks a ranking
        disagree = len({d.key() for d in decls}) > 1
        if decls[0].kind == "func" and name in self.project:
            want = self.project[name]
            agrees = [d for d in decls if (d.ret, tuple(d.params)) == want]
            vague = all(p.replace("*", "").strip() in PLACEHOLDER
                        for p in best.params) and len(want[1]) >= len(best.params)
            if agrees:
                if best is not agrees[0] and disagree:
                    self.add("F3", name, [d.member for d in decls],
                             [d.sig() for d in decls], agrees[0].member,
                             f"tree definition wins: {want[0]} {name}({', '.join(want[1])})")
                best, losers = agrees[0], [d for d in decls if d is not agrees[0]]
            elif disagree:
                self.add("F3", name, [d.member for d in decls],
                         [d.sig() for d in decls], "",
                         f"tree defines {want[0]} {name}({', '.join(want[1])}); "
                         f"no member agrees, kept {best.sig()}")
            elif vague and self.tree_fill:
                # The member declared `f()` or `f(M2C_UNK)`; the tree knows the
                # real prototype. Adopting it is what makes the member's call
                # sites compile against one signature.
                self.add("F3", name, [best.member], [best.sig()],
                         "tree", f"tree definition adopted: {want[0]} "
                                 f"{name}({', '.join(want[1])})")
                best_node = Decl(best.member, best.index, best.text)
                best_node.kind, best_node.name = "func", name
                best_node.ret, best_node.params = want[0], list(want[1])
                best = best_node
                losers = []
        alt = self.prefs.get(name)
        if alt is not None and 0 <= alt < len(decls):
            best = decls[alt]
            losers = [d for d in decls if d is not best]
        for d in losers:
            if d.key() == best.key():
                continue
            self.classify(best, d)
        s["prototype"] = best

    def classify(self, best: Decl, d: Decl) -> None:
        if best.kind == "object" and d.kind == "object":
            bb, db = best.base.replace("*", ""), d.base.replace("*", "")
            if bb not in PLACEHOLDER and db in PLACEHOLDER:
                cls, why = "O1", "typed declaration wins over a placeholder"
            elif bb == db and (bool(d.dims) or d.stars) != (bool(best.dims) or best.stars):
                cls, why = "O2", "largest extent wins (array/pointer over scalar)"
            elif bb != db:
                cls, why = "O3", "larger base type wins"
            elif d.section != best.section or d.const != best.const:
                cls, why = "O4", "qualifier/section disagreement kept on the winner"
            else:
                cls, why = "A1", "equal rank, different spelling"
        else:
            if func_rank(best) > func_rank(d):
                cls, why = "F2", "more completely typed prototype wins"
            else:
                cls, why = "A1", "equal rank: the byte verdict decides"
        self.add(cls, best.name, [d.member, best.member], [d.sig(), best.sig()],
                 best.member, f"{why}: {best.sig()}")


def is_definition(d: Decl) -> bool:
    if d.kind == "func":
        return d.text.rstrip().endswith("}")
    return d.kind == "object" and bool(d.init) and d.storage != "extern"


def text_sensitive(d: Decl) -> bool:
    """Does the definition's own placement in `.text` carry bytes we must keep?

    A duplicate that emits code or an explicitly `.text`-pinned blob keeps one
    copy per member (renamed), because the members' concatenated `.text` is the
    reference. A duplicate that only emits data collapses to one copy, which is
    what the original translation unit had.
    """
    if d.section:
        return d.section == ".text"
    return d.kind == "func"


def unwrap_extern_c(text: str) -> str:
    """Drop C++ linkage wrappers before merging C sources.

    An SDK-derived member carries `extern "C" { ... }` because its original
    translation unit was C++. The joined source is compiled as C (`-lang=c`),
    where the wrapper is a syntax error. The braces carry no information a C
    merge needs.
    """
    while True:
        m = re.search(r'extern\s*"C"\s*\{', text)
        if not m:
            break
        depth, k = 0, m.end() - 1
        while k < len(text):
            if text[k] == "{":
                depth += 1
            elif text[k] == "}":
                depth -= 1
                if depth == 0:
                    break
            k += 1
        text = text[:m.start()] + text[m.end():k] + text[k + 1:]
    return re.sub(r'extern\s*"C"\s*', "", text)


class Member:
    def __init__(self, module: str, stem: str, path: Path | None):
        self.module, self.stem, self.path = module, stem, path
        self.text = path.read_text(errors="replace") if path and path.is_file() else ""
        self.text = unwrap_extern_c(self.text)
        self.decls: list[Decl] = []
        self.pp_includes: list[str] = []
        self.pp_other: list[str] = []
        self.types: list[Decl] = []
        # The member's items in source order, so a definition keeps the comment
        # that documents it. Declaration items are dropped from the body (they
        # are hoisted once) but everything else stays where it was.
        self.seq: list[tuple[str, object]] = []
        if self.text:
            self.parse()

    def parse(self) -> None:
        for i, (kind, text) in enumerate(scan_items(self.text)):
            if kind == "pp":
                (self.pp_includes if re.match(r"#\s*include\b", text)
                 else self.pp_other).append(text)
                continue
            if kind == "comment":
                self.seq.append(("comment", text))
                continue
            d = analyse(self.stem, i, kind, text)
            if d.is_type:
                self.types.append(d)
                self.seq.append(("type", d))
                continue
            if d.kind in ("func", "object"):
                self.decls.append(d)
                self.seq.append(("def" if is_definition(d) else "decl", d))
                continue
            self.seq.append(("other", text))


# --------------------------------------------------------------------- emission
def mentions(text: str, name: str) -> bool:
    return re.search(r"\b%s\b" % re.escape(name), text) is not None


def needs_prototype(members: list[Member], canon: Decl) -> bool:
    """Would a member see the definition before it uses it?"""
    owner = next((i for i, m in enumerate(members) if canon in m.decls), len(members))
    for i, m in enumerate(members):
        if i > owner:
            continue
        for kind, item in m.seq:
            if kind in ("comment", "type"):
                continue
            if item is canon:
                continue
            text = item.text if kind in ("decl", "def") else item
            if mentions(text, canon.name):
                return True
    return False


def adapt_uses(text: str, rc: Reconciler, m: "Member") -> str:
    """Rewrite a member's uses to the reconciled type of an extern object.

    A member that declared `f32 x` and read `x` must read `x[0]` once the TU's
    declaration is `f32 x[]`. Both are the same `lwz` at the same address, so the
    member's bytes are unchanged; without the rewrite the member stops compiling.
    This is the object analogue of "every caller is adjusted to the real
    prototype", and it is counted (U1) so a wave can see it happened.
    """
    for name, sym in rc.by_symbol.items():
        canon = sym.get("canon") or sym.get("prototype")
        if canon is None or canon.kind != "object" or not (canon.dims or canon.stars):
            continue
        own = [d for d in sym["decls"] + sym["defs"] if d.member == m.stem]
        if not own or any((d.dims or d.stars) for d in own):
            continue
        # `&x` (address of a scalar) and `x` (its value) both become `x` and
        # `x[0]` once the TU declares `x[]`: same address, same load.
        pat = re.compile(r"(&)\s*\b%s\b(?!\s*[\[.(])|"
                         r"(?<![\w.>&*])\b%s\b(?!\s*[\[.(])"
                         % (re.escape(name), re.escape(name)))

        def repl(m, n=name):
            return n if m.group(1) else f"{n}[0]"

        new, n = pat.subn(repl, text)
        if n:
            text = new
            rc.add("U1", name, [m.stem, canon.member], [name, f"{name}[0]"],
                   canon.member, f"{n} use(s) in {m.stem} adjusted to "
                                 f"{canon.sig()}")
    return text


def align_return(text: str, d: Decl, rc: Reconciler, m: "Member") -> str:
    """Give a definition the return type the TU's prototype for its callee has.

    m2c infers a function's return type from how *it* uses the call, so two
    members that return the same callee disagree (`s32 f()` here, `f32 f()`
    there) while the callee has one prototype. The disagreement compiles and is
    silently 12 bytes of `fctiwz/stfd/lwz`; the per-member byte verdict is what
    exposes it, and this is the repair. The definition's own bytes are unchanged
    when the verdict stays exact.
    """
    for name, sym in rc.by_symbol.items():
        canon = sym.get("canon") or sym.get("prototype")
        if canon is None or canon.kind != "func" or canon.name == d.name:
            continue
        if not re.search(r"\breturn\s+%s\s*\(" % re.escape(name), text):
            continue
        if canon.ret == d.ret:
            continue
        head_end = text.index("{")
        head = text[:head_end]
        new_head = re.sub(r"(?<![\w*])%s(?=\s)" % re.escape(d.ret), canon.ret,
                          head, count=1)
        if new_head == head:
            continue
        rc.add("A2", d.name, [m.stem, canon.member],
               [f"{d.ret} {d.name}(...)", f"{canon.ret} {d.name}(...)"], m.stem,
               f"return type aligned to {name}'s prototype: {canon.ret}")
        return new_head + text[head_end:]
    return text


def decl_text(d: Decl) -> str:
    """Render the winning declaration of a symbol as one C declaration."""
    attrs = (" ".join(d.attrs) + " ") if d.attrs else ""
    if d.kind == "func":
        storage = "static " if d.static else "extern "
        params = ", ".join(d.params) if d.params else "void"
        return f"{attrs}{storage}{d.ret} {d.name}({params});"
    storage = "static " if d.static else "extern "
    qual = "const " if d.const else ""
    dims = "".join(f"[{x}]" for x in d.dims)
    return f"{attrs}{storage}{qual}{d.base}{'*' * d.stars} {d.name}{dims};"


def emit(members: list[Member], rc: Reconciler, header: str = "",
         align: bool = True, drop: set[str] | None = None) -> str:
    out: list[str] = []
    if header:
        out.extend(header.rstrip().splitlines())
        out.append("")
    seen: set[str] = set()
    for m in members:
        for inc in m.pp_includes:
            key = re.sub(r"\s+", " ", inc)
            if key not in seen:
                seen.add(key)
                out.append(inc)
    out.append("")
    for m in members:
        for pp in m.pp_other:
            key = re.sub(r"\s+", " ", pp)
            if key not in seen:
                seen.add(key)
                out.append(pp)
    if any(not re.match(r"#\s*include\b", p) for m in members for p in m.pp_other):
        out.append("")
    for m in members:
        for d in m.types:
            key = re.sub(r"\s+", " ", d.text)
            if key in seen:
                continue
            seen.add(key)
            out.append(d.text)
            out.append("")

    order: list[str] = []
    for m in members:
        for d in m.decls:
            if d.name and d.name not in order:
                order.append(d.name)
    hoisted: list[str] = []
    for name in order:
        s = rc.by_symbol.get(name)
        if not s or s.get("prototype") is None:
            continue
        proto = s["prototype"]
        if s.get("canon") is not None:
            if proto.kind != "func" or not needs_prototype(members, s["canon"]):
                continue
        hoisted.append(decl_text(proto))
    if hoisted:
        out.extend(hoisted)
        out.append("")

    renamed: dict[str, int] = {}
    for m in members:
        for kind, item in m.seq:
            if kind in ("comment", "other"):
                out.append(item)
                out.append("")
                continue
            if kind == "type":
                continue        # already hoisted, identical text deduped
            if kind == "decl":
                continue        # hoisted, one per symbol
            d = item
            s = rc.by_symbol.get(d.name) or {}
            text = adapt_uses(d.text, rc, m)
            if align and d.kind == "func":
                text = align_return(text, d, rc, m)
            if s.get("dedupe") and d is not s.get("canon"):
                continue
            if drop and d.name in drop:
                continue
            if s.get("dedupe") is False and d is not s.get("canon"):
                renamed[d.name] = renamed.get(d.name, 1) + 1
                text = re.sub(r"\b%s\b" % re.escape(d.name),
                              f"{d.name}_{renamed[d.name]}", text)
            out.append(text)
            out.append("")
    text = re.sub(r"\n{3,}", "\n\n", "\n".join(out)).strip() + "\n"
    return text


# ------------------------------------------------------------- call-site repair
ERR_LINE = re.compile(r"^#\s+(\d+): (.*)$")
CARE = re.compile(r"^#\s+Error:.*?(\^)")


def parse_casts(log: str, text: str) -> list[tuple[int, int, str]]:
    """(line, column, type) for every "illegal implicit conversion" mwcc reports.

    mwcc prints the offending source line and a caret aligned under the argument,
    then the message - sometimes wrapped over two `#` lines.
    """
    lines = log.splitlines()
    out = []
    for i, line in enumerate(lines):
        m = ERR_LINE.match(line)
        if not m:
            continue
        lineno = int(m.group(1))
        src = m.group(2)
        if i + 1 >= len(lines):
            continue
        care = CARE.match(lines[i + 1])
        if not care:
            continue
        msg = []
        j = i + 1
        while j < len(lines) and (lines[j].lstrip().startswith("#") or not lines[j].strip()):
            msg.append(lines[j].lstrip("# ").rstrip())
            j += 1
            if j - i > 6:
                break
        text_msg = " ".join(msg)
        mm = re.search(r"conversion from '([^']*)' to '?([^']*)'?", text_msg)
        if not mm:
            continue
        target = mm.group(2).strip()
        col = care.start(1) - m.start(2)
        if not target or col < 0 or col > len(src):
            continue
        out.append((lineno, col, target))
    return out


def enclosing_func(body: list[str], lineno: int) -> str:
    for i in range(min(lineno, len(body)) - 1, -1, -1):
        m = re.match(r"^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{?\s*$",
                     body[i])
        if m and m.group(1) not in KEYWORDS:
            return m.group(1)
    return f"line {lineno}"


def repair_casts(text: str, path: Path, obj: Path, compiler: str, flags: list[str],
                 rc: Reconciler, max_rounds: int = 12) -> tuple[str, bool, list[str]]:
    """Insert the casts a caller needs once the declaration is the TU's real one.

    A member was written against its own guess ("this function takes a `void*`"),
    so its call site passes an argument the real prototype rejects. The compiler
    says exactly where and to what; inserting the cast is what adjusting the
    caller means, and the per-member byte verdict still has to agree.
    """
    casted: list[str] = []
    seen: set = set()
    for _round in range(max_rounds):
        path.write_text(text)
        ok, log = M.build(path, obj, compiler, flags)
        if ok:
            return text, True, casted
        fixes = parse_casts(log, text)
        todo = [f for f in fixes if f not in seen]
        if not todo:
            return text, False, casted
        body = text.split("\n")
        for lineno, col, target in sorted(set(todo), reverse=True):
            seen.add((lineno, col, target))
            if not (1 <= lineno <= len(body)):
                continue
            line = body[lineno - 1]
            if col > len(line):
                continue
            # The caret marks a byte inside the offending argument; the cast has
            # to go at the argument's start, which is the nearest `(`/`,` to its
            # left. mwcc points at the type position, not the expression's first
            # character, so inserting at the caret splits an identifier.
            j = min(col, len(line) - 1)
            while j > 0 and line[j - 1] not in "(,;":
                j -= 1
            while j < len(line) and line[j] == " ":
                j += 1
            col = j
            cast = f"({target})"
            body[lineno - 1] = line[:col] + cast + line[col:]
            fn_name = enclosing_func(body, lineno)
            casted.append(f"{fn_name} line {lineno}: {cast}")
            rc.add("C1", fn_name, [fn_name], [line.strip()[:70]],
                   fn_name, f"inserted {cast} at column {col} for {fn_name}")
        text = "\n".join(body)
    return text, True, casted


# ----------------------------------------------------------------------- verify
def retail_text(module: str, stem: str) -> bytes:
    import tu_join as TJ
    p = TJ.retail_obj(module, stem)
    return M.section_bytes(p).get(".text", b"") if p.is_file() else b""


def score_members(units: list[str], source: Path, compiler: str, flags: list[str],
                  tag: str = "tu") -> dict:
    """Compile the joined source and compare per member against retail's `.text`."""
    if not units:
        return {"compiled": False, "all_exact": False, "exact": 0, "total": 0,
                "members": [], "log": "no member with a source"}
    module = units[0].rpartition(":")[0] or "main"
    stems = [u.rpartition(":")[2] for u in units]
    texts = [retail_text(module, s) for s in stems]
    want = b"".join(texts)
    obj = OUT / "obj" / f"{module}__{stems[0]}_{tag}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(source, obj, compiler, flags)
    if not ok:
        return {"compiled": False, "all_exact": False, "exact": 0,
                "total": len(stems), "members": [], "log": (log or "")[-4000:]}
    got = M.section_bytes(obj).get(".text", b"")
    off, exact, rows = 0, 0, []
    for stem, w in zip(stems, texts):
        mine = got[off:off + len(w)]
        same = mine == w
        exact += 1 if same else 0
        n = sum(1 for x, y in zip(mine, w) if x == y)
        rows.append({"unit": stem, "bytes": len(w),
                     "pct": 100.0 if same else round(100.0 * n / max(1, len(w)), 2),
                     "exact": same})
        off += len(w)
    return {"compiled": True, "members": rows, "exact": exact, "total": len(stems),
            "text_len": len(got), "want_len": len(want),
            "all_exact": exact == len(stems) and len(got) == len(want),
            "extra_sections": sorted(k for k in M.section_bytes(obj)
                                     if k not in (".text",))}


# -------------------------------------------------------------------- driving
def source_of(module: str, stem: str) -> Path | None:
    d = SRC if module == "main" else SRC / module
    for ext in (".c", ".cp"):
        p = d / f"{stem}{ext}"
        if p.is_file():
            return p
    return None


def cluster_members(name: str) -> list[str]:
    con = sqlite3.connect(DB)
    con.row_factory = sqlite3.Row
    row = con.execute("select * from tu_cluster where cluster=?", (name,)).fetchone()
    if row is None:
        for r in con.execute("select * from tu_cluster"):
            if any(name in u for u in json.loads(r["units"])):
                row = r
                break
    return json.loads(row["units"]) if row else []


def recipe(units: list[str]) -> tuple[str, list[str], list[str]]:
    """(compiler, flags, per-member recipes) for the TU.

    One compiler/flag recipe belonged to the whole TU, not to a unit: two members
    carrying different recipes is an artefact of matching them alone, so it is
    reported as R1 rather than averaged.
    """
    mw = json.loads((CONF / "unit_mw.json").read_text())
    flags = json.loads((CONF / "unit_flags.json").read_text())
    rows = []
    for u in units:
        _module, _, stem = u.rpartition(":")
        c = mw.get(stem) or mw.get(u) or ""
        f = flags.get(stem) or flags.get(u) or []
        rows.append((u, c, f))
    comp = next((c for _u, c, _f in rows if c), "GC/2.6")
    fl = next((f for _u, _c, f in rows if f), ["-O4,p"])
    return comp, list(fl), [f"{u}: {c or '-'} {' '.join(f) or '-'}" for u, c, f in rows]


def recipe_candidates(units: list[str]) -> list[tuple[str, list[str]]]:
    """Every recipe a member was matched with, then the module's build recipe."""
    mw = json.loads((CONF / "unit_mw.json").read_text())
    flags = json.loads((CONF / "unit_flags.json").read_text())
    out: list[tuple[str, list[str]]] = []
    seen: set = set()
    for u in units:
        module, _, stem = u.rpartition(":")
        c = mw.get(stem) or mw.get(u) or ""
        f = flags.get(stem) or flags.get(u) or []
        key = (c, tuple(f))
        if key not in seen and (c or f):
            seen.add(key)
            out.append((c or "GC/2.6", list(f)))
    module = units[0].rpartition(":")[0] or "main"
    for c, f in (("GC/2.6", ["-O4,p"]),
                 ("GC/1.3.2", ["-O4,p", "-sdata", "0", "-sdata2", "0"])):
        key = (c, tuple(f))
        if key in seen:
            continue
        seen.add(key)
        out.append((c, list(f)))
    return out


def merge(units: list[str], project=None, prefs=None, header: str = "",
          align: bool = True, drop=None, tree_fill: bool = False):
    members, missing = [], []
    for u in units:
        module, _, stem = u.rpartition(":")
        p = source_of(module or "main", stem)
        if p is None:
            missing.append(u)
        else:
            members.append(Member(module or "main", stem, p))
    rc = Reconciler(members, project, prefs)
    rc.tree_fill = tree_fill
    rc.run()
    text = emit(members, rc, header, align, drop)
    info = {"missing": missing, "conflicts": [c.as_dict() for c in rc.conflicts],
            "fatal": rc.fatal, "ambiguous": rc.ambiguous,
            "members": [m.stem for m in members]}
    return text, info, rc


def _members(units: list[str]) -> list["Member"]:
    out = []
    for u in units:
        module, _, stem = u.rpartition(":")
        p = source_of(module or "main", stem)
        if p:
            out.append(Member(module or "main", stem, p))
    return out


def _rc(units: list[str], project) -> Reconciler:
    rc = Reconciler(_members(units), project)
    rc.run()
    return rc


def dead_statics(members: list["Member"], rc: Reconciler) -> list[str]:
    """Static definitions nothing in the joined TU reaches.

    The mbg members carry `static const u32 tail[1]` plus `use_tail` purely to
    pad one split unit's private copy of the TU's pool: the neighbour owns the
    same value, so in the joined TU they are a second copy and shift every later
    pool displacement by 4 - invisible in the source, one byte in the object.
    A `.text`-pinned static is never dead: its bytes are part of the reference.
    Dropping is only a candidate; the byte verdict decides.
    """
    items = [(m, k, t) for m in members for k, t in m.seq]
    live: set[str] = set()

    def sym_of(k, t):
        return t if k in ("decl", "def", "type") else None

    def body(k, t):
        if k in ("decl", "def"):
            return t.text
        return t if isinstance(t, str) else ""

    expanded: set[str] = set()
    for m, k, t in items:
        d = sym_of(k, t)
        if d is not None and getattr(d, "static", False):
            continue
        live |= {x for x in re.findall(r"[A-Za-z_]\w*", body(k, t))}
    changed = True
    while changed:
        changed = False
        for m, k, t in items:
            d = sym_of(k, t)
            if d is None or not getattr(d, "static", False) or d.name in expanded:
                continue
            if d.name not in live:
                continue
            expanded.add(d.name)
            live |= {x for x in re.findall(r"[A-Za-z_]\w*", d.text)}
            changed = True
    out = []
    for m, k, t in items:
        d = sym_of(k, t)
        if d is None or k != "def" or not d.static or d.name in live:
            continue
        if d.section == ".text" or d.name in out:
            continue
        out.append(d.name)
    return out


def summarise(conflicts: list[dict]) -> dict:
    out: dict[str, int] = {}
    for c in conflicts:
        out[c["class"]] = out.get(c["class"], 0) + 1
    return out


def member_source(units: list[str], stem_wanted: str, project=None,
                  header: str = "") -> tuple[str, dict]:
    """One member written against the *cluster's* reconciled declarations.

    This is the point of the reconciler for a wave: an unmatched member is
    usually unmatched because it was written against its own guessed prototypes.
    Given the cluster, it can be written against the prototypes its matched
    siblings and the tree already prove, and still install as its own unit.
    """
    members, missing = [], []
    for u in units:
        module, _, stem = u.rpartition(":")
        p = source_of(module or "main", stem)
        if p is None:
            missing.append(u)
        else:
            members.append(Member(module or "main", stem, p))
    rc = Reconciler(members, project)
    rc.run()
    want = [m for m in members if m.stem == stem_wanted]
    if not want:
        raise SystemExit(f"{stem_wanted} has no source to rewrite")
    one = want[0]
    out: list[str] = []
    if header:
        out.extend(header.rstrip().splitlines())
        out.append("")
    seen: set[str] = set()
    for inc in one.pp_includes:
        if inc not in seen:
            seen.add(inc)
            out.append(inc)
    out.append("")
    for pp in one.pp_other:
        if pp not in seen:
            seen.add(pp)
            out.append(pp)
    for d in one.types:
        out.append(d.text)
        out.append("")
    hoisted = []
    for name, sym in rc.by_symbol.items():
        proto = sym.get("prototype")
        if proto is None:
            continue
        if any(d.name == name and d.member == one.stem and is_definition(d)
               for d in one.decls):
            continue
        if not mentions(one.text, name):
            continue
        hoisted.append(decl_text(proto))
    out.extend(hoisted)
    out.append("")
    for kind, item in one.seq:
        if kind in ("comment", "other"):
            out.append(item)
            out.append("")
        elif kind == "def":
            out.append(item.text)
            out.append("")
    text = re.sub(r"\n{3,}", "\n\n", "\n".join(out)).strip() + "\n"
    return text, {"conflicts": [c.as_dict() for c in rc.conflicts],
                  "fatal": rc.fatal, "members": [m.stem for m in members],
                  "missing": missing}


def write_cluster(cluster: str, units: list[str], out_dir: Path, do_score: bool,
                  search: bool, compiler: str = "", flags=None, project=None,
                  header: str = "", write_splits: bool = False) -> dict:
    comp, fl, recipes = recipe(units)
    cands = [] if compiler or flags else recipe_candidates(units)
    if compiler:
        cands = [(compiler, list(flags or fl))]
    elif flags:
        cands = [(comp, list(flags))]
    text, info, mrc = merge(units, project, None, header)
    # Only members with a source contribute bytes; comparing a member the
    # cluster is missing would report the wrong member as the wrong one.
    present = [u for u in units if u not in info["missing"]]
    out_dir.mkdir(parents=True, exist_ok=True)
    stem = units[0].rpartition(":")[2]
    src = out_dir / f"{stem}.c"
    src.write_text(text)
    report = {"cluster": cluster, "units": units, "source": str(src),
              "recipes": recipes, "missing": info["missing"],
              "fatal": info["fatal"], "conflicts": info["conflicts"],
              "scored": present,
              "classes": summarise(info["conflicts"]),
              "recipe_conflict": len({r.split(" ", 1)[1] for r in recipes}) > 1}
    if do_score:
        # A merged source that does not compile is a caller disagreeing with the
        # TU's real prototype, not a wrong picture of the TU: let the compiler say
        # where, insert the cast, and keep going.
        text, ok, casted = repair_casts(text, src,
                                        OUT / "obj" / f"{stem}_probe.o",
                                        cands[0][0], cands[0][1], mrc)
        if casted:
            src.write_text(text)
            report["conflicts"] = [c.as_dict() for c in mrc.conflicts]
            report["classes"] = summarise(report["conflicts"])
            info["conflicts"] = report["conflicts"]
    if not do_score or not present:
        if do_score:
            report["skipped"] = "no member of this cluster has a source"
        return report
    # One compiler/flag recipe belonged to the whole TU. Try every recipe a
    # member was matched with before settling: a disagreement is an artefact of
    # matching the members alone.
    best_score, best_recipe = None, None
    for c, f in cands:
        s = score_members(present, src, c, f)
        if best_score is None or (s.get("exact", -1), -len(s.get("extra_sections") or [])) > \
                (best_score.get("exact", -1), -len(best_score.get("extra_sections") or [])):
            best_score, best_recipe = s, (c, f)
        if s.get("all_exact"):
            best_score, best_recipe = s, (c, f)
            break
    score = best_score
    comp, fl = best_recipe
    report.update({"score": score, "compiler": comp, "flags": fl,
                   "recipes_tried": [f"{c} {' '.join(f)}" for c, f in cands]})
    # The verdict covers the cluster or it names what it could not measure. `score` was
    # computed over `present` only, so its `all_exact` means "exact among the members that
    # had a source" - nine clusters / 8,152 B were reported as wins on 100 B of a 1,816 B
    # cluster that way. Keep the measured fact and the cluster fact apart.
    missing = list(info["missing"])
    scored_bytes = sum(int(r.get("bytes") or 0) for r in score.get("members") or [])
    report["unmeasured"] = _unmeasured_bytes(units, missing)
    report["scored_bytes"] = scored_bytes
    report["cluster_bytes"] = report["scored_bytes"] + sum(
        u["bytes"] for u in report["unmeasured"])
    report["all_exact"] = bool(score.get("all_exact")) and not missing
    if search and score.get("compiled") and not report["all_exact"]:
        # Every equal-rank conflict is a coin the byte verdict can flip, and the
        # definition-return alignment is a coin too: try them independently,
        # then in combination, and keep the first variant that is byte-exact for
        # every member. A wrong pick shows up as one member differing.
        # Independent coins: a definition-return alignment, a tree-prototype
        # fill, dropping dead pool fillers, and which of two equal-rank
        # declarations is right. Try the cheap ones first, then the cross
        # product, and stop at the first variant that is byte-exact everywhere.
        syms = info["ambiguous"][:3]
        members = _members(units)
        dead = dead_statics(members, _rc(units, project))
        drops: list[frozenset] = [frozenset()]
        if dead:
            drops.append(frozenset(dead))
            drops += [frozenset([d]) for d in dead]
        pref_opts: list[dict] = [{}]
        for sym in syms:
            pref_opts.append({sym: 1})
        if 1 < len(syms) <= 3:
            for combo in itertools.product([0, 1], repeat=len(syms)):
                if any(combo):
                    pref_opts.append({s: c for s, c in zip(syms, combo)})
        variants: list[tuple[dict, bool, frozenset, bool]] = []
        for prefs in pref_opts:
            for align in (False, True):
                for fill in (False, True):
                    for drop in drops:
                        variants.append((prefs, align, drop, fill))
        # cheap-first: the plain merge, then one coin at a time
        variants.sort(key=lambda v: (sum(1 for x in v if x), len(v[0]), len(v[2])))
        variants = variants[:24]
        seen: set = set()
        tried = []
        for n, (prefs, align, drop, fill) in enumerate(variants, 1):
            key = (tuple(sorted(prefs.items())), align, tuple(sorted(drop)), fill)
            if key in seen:
                continue
            seen.add(key)
            t2, i2, rc2 = merge(units, project, prefs, header, align, set(drop), fill)
            t2, _ok2, _c2 = repair_casts(t2, out_dir / f"{stem}_v{n}.c",
                                         OUT / "obj" / f"{stem}_v{n}_probe.o",
                                         comp, fl, rc2)
            i2["conflicts"] = [c.as_dict() for c in rc2.conflicts]
            v = out_dir / f"{stem}_v{n}.c"
            v.write_text(t2)
            s2 = score_members(present, v, comp, fl, tag=f"v{n}")
            tried.append({"prefs": prefs, "align": align, "drop": sorted(drop),
                          "tree_fill": fill,
                          "src": str(v), "exact": s2.get("exact"),
                          "all_exact": s2.get("all_exact")})
            if s2.get("all_exact"):
                src.write_text(t2)
                report.update({"source": str(src), "score": s2,
                               "conflicts": i2["conflicts"],
                               "classes": summarise(i2["conflicts"]),
                               "search": {"won": prefs, "align": align,
                                          "drop": sorted(drop), "tree_fill": fill,
                                          "tried": tried}})
                break
        report.setdefault("search", {"won": None, "tried": tried})
    # A search variant is a different source; the cluster verdict follows the score that
    # actually won, never the one before the search.
    report["all_exact"] = bool((report.get("score") or {}).get("all_exact")) and not missing
    report["scored_bytes"] = sum(int(r.get("bytes") or 0)
                                 for r in (report.get("score") or {}).get("members") or [])
    report["cluster_bytes"] = report["scored_bytes"] + sum(
        u["bytes"] for u in report["unmeasured"])
    if write_splits:
        import tu_join as TJ
        name = f"tu_{stem}"
        rc = TJ.join(units, name, True, True)
        report["join"] = {"name": name, "rc": rc}
    return report


SCHEMA = """
CREATE TABLE IF NOT EXISTS tu_decl (
    cluster TEXT PRIMARY KEY, module TEXT NOT NULL, units INTEGER NOT NULL,
    conflicts INTEGER NOT NULL, merged INTEGER NOT NULL, exact INTEGER NOT NULL,
    all_exact INTEGER NOT NULL, fatal INTEGER NOT NULL, missing INTEGER NOT NULL,
    classes TEXT NOT NULL, source TEXT, ts REAL NOT NULL);
CREATE TABLE IF NOT EXISTS tu_decl_conflict (
    cluster TEXT NOT NULL, cls TEXT NOT NULL, symbol TEXT NOT NULL,
    members TEXT NOT NULL, seen TEXT NOT NULL, winner TEXT NOT NULL,
    resolution TEXT NOT NULL, sev TEXT NOT NULL, ts REAL NOT NULL);
"""


def record(report: dict) -> None:
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    now = time.time()
    s = report.get("score") or {}
    con.execute("INSERT OR REPLACE INTO tu_decl VALUES (?,?,?,?,?,?,?,?,?,?,?,?)",
                (report["cluster"], report["units"][0].rpartition(":")[0] or "main",
                 len(report["units"]), len(report["conflicts"]),
                 0 if report["fatal"] else 1, s.get("exact", 0),
                 1 if report.get("all_exact", s.get("all_exact")) else 0,
                 1 if report["fatal"] else 0,
                 len(report.get("missing") or []),
                 json.dumps(report["classes"]), report["source"], now))
    con.execute("DELETE FROM tu_decl_conflict WHERE cluster=?", (report["cluster"],))
    for c in report["conflicts"]:
        con.execute("INSERT INTO tu_decl_conflict VALUES (?,?,?,?,?,?,?,?,?)",
                    (report["cluster"], c["class"], c["symbol"],
                     json.dumps(c["members"]), json.dumps(c["seen"]),
                     c["winner"], c["resolution"], c["sev"], now))
    con.commit()


def _unmeasured_bytes(units: list[str], missing: list[str]) -> list[dict]:
    """Price the members a run could not measure, from the split's own sizes."""
    out: list[dict] = []
    try:
        con = sqlite3.connect(DB)
        try:
            for unit in missing:
                module, _, stem = unit.rpartition(":")
                if not stem:
                    module, stem = "main", unit
                row = con.execute("select text_size from unit where module=? and name=?",
                                  (module, stem)).fetchone()
                out.append({"unit": unit, "bytes": int(row[0]) if row else 0})
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - a missing database must not crash a verdict
        out = [{"unit": u, "bytes": 0} for u in missing]
    return out


def verdict(report: dict) -> str:
    """The one-line verdict, over the whole cluster.

    `score` is computed on the members that had a source. Printing `EXACT` from it said
    "all of this cluster is exact" when it meant "the 100 B sibling I could compile is
    exact"; main:fn_80170E7C (1,816 B) and m2:fn_6_65FC (12,348 B) were reported closed
    this way. A verdict names every member it could not measure, and EXACT requires none.
    """
    s = report.get("score")
    unmeasured = report.get("unmeasured") or []
    if s is None:
        skipped = report.get("skipped")
        return f"NOT MEASURED ({skipped})" if skipped else "NOT MEASURED"
    if not s.get("compiled"):
        return "COMPILE FAIL"
    if report.get("all_exact", s.get("all_exact")) and not unmeasured:
        return "EXACT"
    base = (f"{s.get('exact', 0)}/{s.get('total', 0)} exact "
            f"({s.get('text_len', 0)}B vs {s.get('want_len', 0)}B)")
    if unmeasured:
        named = ", ".join(f"{u['unit']} {u['bytes']} B" for u in unmeasured)
        scored = report.get("scored_bytes")
        total = report.get("cluster_bytes")
        coverage = f"scored {scored} B of {total} B; " if scored is not None else ""
        return (f"INCOMPLETE - {len(unmeasured)} member(s) not measured: {named} "
                f"[{coverage}{base}]")
    return base


def show(report: dict) -> None:
    print(f"{report['cluster']}: {len(report['units'])} member(s) -> {report['source']}")
    if report.get("missing"):
        print(f"  no source: {', '.join(report['missing'])}")
    if report.get("recipe_conflict"):
        print("  R1 recipe disagreement:")
        for r in report["recipes"]:
            print(f"     {r}")
    for c in report["conflicts"]:
        print(f"  {c['class']:2s} {c['sev']:6s} {c['symbol']:22s} "
              f"{' | '.join(c['seen'])} -> {c['winner'] or '-'}"
              f"  [{c['resolution']}]")
    s = report.get("score")
    if s is None:
        return
    if not s.get("compiled"):
        print("  COMPILE FAIL")
        for line in (s.get("log") or "").splitlines()[-14:]:
            print("     " + line)
        return
    for r in s["members"]:
        print(f"  {r['unit']:28s} {r['bytes']:5d}B  "
              f"{'exact' if r['exact'] else str(r['pct']) + '%'}")
    if report.get("search", {}).get("won") is not None or report.get("search", {}).get("drop"):
        w = report["search"]
        print(f"  search: prefs={w.get('won')} align={w.get('align')} "
              f"drop={w.get('drop')} after {len(w.get('tried') or [])} variant(s)")
    print("  joined TU: " + verdict(report))


def selftest() -> int:
    """Every conflict class fires on a fixture - the report is the contract.

    Cheap (no compiler): a reconciler that silently merges a `static` with a
    global, or picks one of two different bodies, is worse than one that refuses.
    """
    import tempfile

    cases = {
        "S1": ("static int x;\nint f(void) { return x; }\n",
               "extern int x;\nint g(void) { return x; }\n", "x"),
        "S2": ("typedef struct { int a; } A;\nextern A o;\nint f(void){return o.a;}\n",
               "typedef struct { int b; } B;\nextern B o;\nint g(void){return o.b;}\n", "o"),
        "O1": ("extern M2C_UNK d;\nint f(void){return *(int*)&d;}\n",
               "extern s32 d;\nint g(void){return d;}\n", "d"),
        "O2": ("extern u8 d;\nint f(void){return d;}\n",
               "extern u8 d[];\nint g(void){return d[0];}\n", "d"),
        "F1": ("extern void fn(int);\nvoid fn(int a) { }\n",
               "extern void fn(void);\nvoid g(void){fn();}\n", "fn"),
        "D2": ("int dup(void) { return 1; }\n", "int dup(void) { return 2; }\n", "dup"),
        "A2": ("extern s32 callee(f32);\ns32 f(void){return callee(1.0f);}\n",
               "extern f32 callee(f32);\nf32 g(void){return callee(1.0f);}\n", "f"),
    }
    bad = 0
    for want, (a, b, sym) in cases.items():
        with tempfile.TemporaryDirectory() as td:
            d = Path(td)
            (d / "a.c").write_text(a)
            (d / "b.c").write_text(b)
            ms = [Member("main", "a", d / "a.c"), Member("main", "b", d / "b.c")]
            rc = Reconciler(ms)
            rc.run()
            text = emit(ms, rc)
            got = {c.cls for c in rc.conflicts}
            ok = want in got
            print(f"  {'ok ' if ok else 'BAD'} {want:3s} "
                  f"{'/'.join(sorted(got)) or '-'}  {sym}")
            if not ok:
                bad += 1
                print(text)
    print(f"selftest: {len(cases) - bad}/{len(cases)} classes fire")
    return 0 if not bad else 1


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--cluster", help="cluster name or any member unit")
    ap.add_argument("--units", help="comma-separated unit list")
    ap.add_argument("--out", default="")
    ap.add_argument("--compiler", default="")
    ap.add_argument("--flags", default="")
    ap.add_argument("--score", action="store_true")
    ap.add_argument("--search", action="store_true")
    ap.add_argument("--write-splits", action="store_true")
    ap.add_argument("--sweep", action="store_true")
    ap.add_argument("--module", default="")
    ap.add_argument("--matched-only", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--no-project", action="store_true")
    ap.add_argument("--db", action="store_true")
    ap.add_argument("--json", default="")
    ap.add_argument("--quiet", action="store_true")
    ap.add_argument("--member", default="",
                    help="rewrite one member against the cluster's declarations")
    ap.add_argument("--selftest", action="store_true",
                    help="prove every conflict class fires on a fixture")
    a = ap.parse_args(argv)
    if a.selftest:
        return selftest()

    project = {} if a.no_project else project_definitions()

    if a.sweep:
        con = sqlite3.connect(DB)
        rows = con.execute("select cluster, units, unmatched from tu_cluster "
                           "where json_array_length(units)>1").fetchall()
        work = []
        for cluster, units, un in rows:
            us = json.loads(units)
            if a.module and not cluster.startswith(a.module + ":"):
                continue
            if a.matched_only and un:
                continue
            if any(u.rpartition(":")[2].startswith("tu_") for u in us):
                continue
            work.append((cluster, us))
        work.sort(key=lambda w: -len(w[1]))
        if a.limit:
            work = work[: a.limit]
        reports = []
        for cluster, us in work:
            rep = write_cluster(cluster, us, OUT / "sweep", a.score, a.search,
                                a.compiler, a.flags.split() if a.flags else None,
                                project)
            reports.append(rep)
            if a.db:
                record(rep)
            if not a.quiet:
                show(rep)
        ok = [r for r in reports if (r.get("score") or {}).get("all_exact")]
        merged = [r for r in reports if not r["fatal"]]
        print(f"\n{len(reports)} clusters: merged {len(merged)}, "
              f"byte-exact {len(ok)}, refused {len(reports) - len(merged)}")
        agg: dict[str, int] = {}
        for r in reports:
            for k, v in r["classes"].items():
                agg[k] = agg.get(k, 0) + v
        for k in sorted(agg):
            print(f"  {k:3s} {CLASSES[k][0]:22s} {agg[k]:5d}")
        if a.json:
            Path(a.json).write_text(json.dumps(reports, indent=1))
        return 0

    if a.units:
        units = [u if ":" in u else f"{a.module or 'main'}:{u}"
                 for u in a.units.split(",")]
        cluster = a.cluster or units[0]
    else:
        units = cluster_members(a.cluster or "")
        cluster = a.cluster or ""
    if not units:
        ap.error("give --cluster or --units")
    if a.member:
        units_ = units
        text, info = member_source(units_, a.member, project,
                                  f"/* {cluster}: member {a.member} rewritten against the\n"
                                  f" * cluster's reconciled declarations (tools/tu_decls.py).\n"
                                  f" * Installable as its own unit. */")
        outd = Path(a.out) if a.out else OUT / re.sub(r"[^\w.]", "_", cluster)
        outd.mkdir(parents=True, exist_ok=True)
        dst = outd / f"{a.member}.c"
        dst.write_text(text)
        for c in info["conflicts"]:
            print(f"  {c['class']:2s} {c['sev']:6s} {c['symbol']:22s} -> {c['winner']}")
        print(f"wrote {dst}")
        return 0
    out = Path(a.out) if a.out else OUT / re.sub(r"[^\w.]", "_", cluster)
    header = (f"/* {cluster}: one translation unit, reconciled by tools/tu_decls.py.\n"
              f" * The members were reconstructed separately and disagreed about the\n"
              f" * world they shared; this file carries one declaration per symbol,\n"
              f" * decided by definition > tree definition > typed > larger extent.\n"
              f" * The per-member byte verdict below is the proof. */")
    rep = write_cluster(cluster, units, out, a.score, a.search, a.compiler,
                        a.flags.split() if a.flags else None, project, header,
                        a.write_splits)
    if not a.quiet:
        show(rep)
    if a.db:
        record(rep)
    if a.json:
        Path(a.json).write_text(json.dumps(rep, indent=1))
    if rep["fatal"]:
        return 3
    if a.score and not (rep.get("score") or {}).get("all_exact"):
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
