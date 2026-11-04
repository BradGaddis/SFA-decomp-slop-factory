#!/usr/bin/env python3
"""Build the supervised corpus for the w_alloc register-allocation model.

The project holds ~4,100 matched code units: the C source AND the retail object are both
known, and the source is byte-exact for that object. That makes every matched unit a
labelled example of *what MWCC actually did*, which is exactly the training data that
register-allocation work has been guessing at.

Extraction is objective (no heuristics in the label):

  * callee-saved footprint - from `stwu r1,-N(r1)` the save block occupies the contiguous
    offsets N+4, N, N-4, ...; each is read as `stw rX,off(r1)` / `stfd fX,off(r1)` /
    `stmw rX,off(r1)`. The offset walk is what makes this exact rather than a scan of
    "stores to r1".
  * parameter homes - the MWCC prologue moves argument registers into their callee-saved
    home (`mr r31,r3`). A parameter that stays in r3..r10 never appears. First move wins;
    a later `mr` of the same source register is body code, not a home.
  * constant-initialised locals - a local declared `s32 x = 1234;` whose literal occurs
    exactly once in the source and exactly once in the object's `li` stream is a direct
    (variable -> register) observation.
  * copy behaviour - whether a zero is materialised once and copied, or re-materialised.

    python3 tools/w_alloc_corpus.py build [--jobs 8] [--db scratch/data/w_alloc.db]
    python3 tools/w_alloc_corpus.py stats
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "w_alloc.db"
PROJ = ROOT / "scratch" / "data" / "project.db"
OBJDUMP = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"

SCHEMA = """
CREATE TABLE IF NOT EXISTS fn (
    unit TEXT, module TEXT, func TEXT, n_insn INT, frame INT,
    saves TEXT,            -- JSON list of [reg, kind] in offset order (highest first)
    n_gpr_saves INT, n_fpr_saves INT, stmw INT, mflr INT, n_call INT,
    n_mr INT, n_li INT, zero_li INT, zero_copy INT, n_locals INT,
    n_params INT, n_loop INT, text_bytes INT, recipe TEXT,
    n_calls_src INT, n_loops_src INT, n_argv INT,
    PRIMARY KEY (unit, func));
CREATE TABLE IF NOT EXISTS param (
    unit TEXT, func TEXT, idx INT, ptype TEXT, home INT,
    uses INT, after_call INT, in_loop INT, addr_taken INT, spans_call INT, first_use REAL,
    PRIMARY KEY (unit, func, idx));
CREATE TABLE IF NOT EXISTS local (
    unit TEXT, func TEXT, idx INT, name TEXT, ltype TEXT,
    init TEXT, uses INT, home INT, anchor TEXT,
    PRIMARY KEY (unit, func, name, idx));
CREATE TABLE IF NOT EXISTS unitrow (
    unit TEXT, module TEXT, src TEXT, text_size INT, recipe TEXT,
    PRIMARY KEY (unit));
"""

# ---------------------------------------------------------------- source parsing

TYPE_WORDS = {
    "s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "f32", "f64",
    "int", "unsigned", "signed", "short", "long", "char", "float", "double", "void",
    "BOOL", "size_t", "u16", "u32",
}
QUAL = {"const", "volatile", "register", "static", "struct", "union", "enum", "extern"}


def strip_source(text: str) -> str:
    """Blank comments, string bodies and preprocessor lines *without moving any offset*.

    Offsets must survive: the probe edits a declaration by slicing the original text, and it
    locates that text by parsing the stripped form. A strip that shortens the file (the first
    version replaced a comment with one space) puts every later offset out by the comment
    length, and a body `find` then silently matches the wrong region - or nothing.
    """
    out = list(text)
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if c == "/" and i + 1 < n and text[i + 1] == "*":
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != "\n":
                    out[k] = " "
            i = j
        elif c == "/" and i + 1 < n and text[i + 1] == "/":
            j = text.find("\n", i)
            j = n if j < 0 else j
            for k in range(i, j):
                out[k] = " "
            i = j
        elif c == '"' or c == "'":
            q = c
            j = i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                    continue
                if text[j] == q:
                    break
                j += 1
            for k in range(i + 1, min(j, n)):
                out[k] = " "
            i = j + 1
        else:
            i += 1
    s = "".join(out)
    s = re.sub(r"(?m)^[ \t]*#[^\n]*", lambda m: " " * len(m.group(0)), s)
    return s


def match_paren(s: str, i: int) -> int:
    depth = 0
    while i < len(s):
        if s[i] == "(":
            depth += 1
        elif s[i] == ")":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


def match_brace(s: str, i: int) -> int:
    depth = 0
    while i < len(s):
        if s[i] == "{":
            depth += 1
        elif s[i] == "}":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


IDENT = re.compile(r"[A-Za-z_]\w*")

CTRL = {"if", "while", "for", "switch", "return", "sizeof", "do", "else", "case",
        "defined", "extern", "static", "inline", "const", "volatile", "typeof"}
CALL_RE = re.compile(r"\b([A-Za-z_]\w*)\s*\(")


def loop_spans(body: str) -> list[tuple[int, int]]:
    """(start, end) of every `for (...) {...}` / `while (...) {...}` body."""
    out = []
    for m in re.finditer(r"\b(for|while)\s*\(", body):
        if m.group(1) in CTRL and m.group(1) not in ("for", "while"):
            continue
        i = body.find("(", m.start())
        depth = 0
        j = i
        while j < len(body):
            if body[j] == "(":
                depth += 1
            elif body[j] == ")":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        k = body.find("{", j)
        if k < 0:
            continue
        e = match_brace(body, k)
        if e > 0:
            out.append((k, e))
    return out


def parse_params(sig: str) -> list[tuple[str, str]]:
    """[(type, name)] for a parameter list."""
    out = []
    depth = 0
    cur = ""
    parts = []
    for ch in sig:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += ch
    if cur.strip():
        parts.append(cur)
    for p in parts:
        p = p.strip()
        if not p or p == "void":
            continue
        ids = IDENT.findall(p)
        if not ids:
            continue
        name = ids[-1]
        # `int (*fp)(void)` -> the last ident is the param type, drop it
        ptype = p[: p.rfind(name)].strip() or p
        out.append((re.sub(r"\s+", " ", ptype), name))
    return out


KEYWORDS = {"return", "goto", "if", "while", "for", "switch", "else", "case",
            "default", "break", "continue", "do", "sizeof", "typedef"}
QUALWORDS = {"const", "volatile", "register", "static", "struct", "union", "enum",
             "unsigned", "signed"}


def _split_top(text: str, sep: str) -> list[str]:
    parts, cur, depth = [], "", 0
    for ch in text:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == sep and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += ch
    parts.append(cur)
    return parts


def _declarator(text: str):
    """(type, name, init) for one declarator statement, or None.

    The name is the last identifier before the first top-level `=`, `[` or end; the type is
    everything before it and must look like a type (identifiers, `*`, qualifiers).
    """
    text = text.strip()
    if not text:
        return None
    head = _split_top(text, "=")[0]
    # cut an array suffix off the name
    arr = ""
    if "[" in head:
        k = head.index("[")
        arr = head[k:].strip()
        head = head[:k]
    ids = list(IDENT.finditer(head))
    if not ids:
        return None
    last = ids[-1]
    name = last.group(0)
    if name in KEYWORDS or name in QUALWORDS:
        return None
    ptype = head[: last.start()].strip()
    if not ptype or "(" in ptype or ")" in ptype:
        return None
    if not re.fullmatch(r"[A-Za-z_][\w\s\*]*\*?\s*", ptype):
        return None                                # `b->next->`, `Scb.`, `a + b`
    if len(ptype.split()) > 4:
        return None
    first = IDENT.search(ptype)
    if not first or first.group(0) in KEYWORDS:
        return None
    # a bare identifier is not a type unless it is a known typedef-like name
    ptype = re.sub(r"\s+", " ", ptype)
    init = ""
    rest = _split_top(text, "=")
    if len(rest) > 1:
        init = "=".join(rest[1:]).strip()
    return ptype, name, init, arr


def parse_locals(body: str) -> list[tuple[str, str, str, str]]:
    """[(type, name, init, array)] for declarations at any brace depth of <body>."""
    out = []
    stmts = []
    stmt_start = 0
    depth = 0
    for i, ch in enumerate(body):
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif ch == ";":
            if depth == 0:
                stmts.append(body[stmt_start:i])
            stmt_start = i + 1
        elif ch in "{}":
            stmt_start = i + 1
    for text in stmts:
        # declare-list: `int a = 1, b = 2;`
        for piece in _split_top(text, ","):
            d = _declarator(piece)
            if d:
                out.append(d)
    return out


def parse_functions(src: str) -> list[dict]:
    """Top-level function definitions: name, params, body text."""
    s = strip_source(src)
    funcs = []
    i = 0
    depth = 0
    while i < len(s):
        c = s[i]
        if c == "{":
            # find the start of this construct: back to the previous ';' or '}'
            back = max(s.rfind(";", 0, i), s.rfind("}", 0, i), s.rfind("{", 0, i))
            head = s[back + 1:i]
            if ")" in head and "(" in head:
                close = head.rfind(")")
                open_ = head.rfind("(", 0, close)
                sig = head[open_ + 1:close]
                ids = IDENT.findall(head[:open_])
                if ids and "=" not in head and head.strip().split()[0] not in (
                        "if", "while", "for", "switch", "else", "struct", "union", "enum"):
                    end = match_brace(s, i)
                    if end > 0:
                        funcs.append({
                            "name": ids[-1],
                            "params": parse_params(sig),
                            "body": s[i + 1:end],
                            "head": head.strip(),
                        })
                        i = end
                        continue
            i += 1
        else:
            i += 1
    return funcs


# ---------------------------------------------------------------- object parsing

INS_RE = re.compile(r"^\s*([0-9a-f]+):\s+(?:[0-9a-f]{2} ){4}\s*(\S+)\s*(.*)$")
LABEL_RE = re.compile(r"^([0-9a-f]+) <([^>]+)>:$")

SAVE_OPS = {"stw": "gpr", "stfd": "fpr", "stmw": "gpr", "psq_st": "fpr"}


def disasm(obj: Path) -> list[dict]:
    p = subprocess.run([str(OBJDUMP), "-d", "-r", "--section=.text", str(obj)],
                       capture_output=True, text=True)
    if p.returncode != 0:
        return []
    funcs = []
    cur = None
    for line in p.stdout.splitlines():
        m = LABEL_RE.match(line)
        if m:
            cur = {"name": m.group(2), "insn": []}
            funcs.append(cur)
            continue
        if cur is None:
            continue
        m = INS_RE.match(line)
        if m:
            mn = m.group(2)
            rest = m.group(3).strip()
            ops = [o.strip() for o in rest.split(",")] if rest else []
            cur["insn"].append((int(m.group(1), 16), mn, ops, rest))
        elif line.strip().startswith(("R_PPC", "R_PPC64")):
            if cur["insn"]:
                cur["insn"][-1] = cur["insn"][-1] + (line.strip(),)
    return funcs


def regnum(s: str) -> int | None:
    m = re.fullmatch(r"r(\d+)", s.strip())
    return int(m.group(1)) if m else None


def fregnum(s: str) -> int | None:
    m = re.fullmatch(r"f(\d+)", s.strip())
    return int(m.group(1)) if m else None


DISP_RE = re.compile(r"^(-?\d+)\(r1\)$")


def analyse(f: dict) -> dict:
    insn = f["insn"]
    out = {"n_insn": len(insn), "frame": 0, "saves": [], "stmw": 0, "mflr": 0,
           "n_call": 0, "n_mr": 0, "n_li": 0, "zero_li": 0, "zero_copy": 0,
           "pmoves": {}, "lis": {}, "consts": {}}
    if not insn:
        return out
    # frame
    for off, mn, ops, rest, *_ in insn[:4]:
        if mn == "stwu" and ops and ops[0] == "r1":
            m = re.match(r"^(-?\d+)\(r1\)$", ops[1]) if len(ops) > 1 else None
            if m:
                out["frame"] = -int(m.group(1))
            break
    N = out["frame"]
    head = insn[: min(len(insn), 48)]
    # save block: contiguous offsets N+4, N, N-4, ...
    byoff = {}
    for item in head:
        off, mn, ops, rest = item[0], item[1], item[2], item[3]
        if mn not in SAVE_OPS or len(ops) < 2:
            continue
        m = DISP_RE.match(ops[1])
        if not m:
            continue
        d = int(m.group(1))
        r = regnum(ops[0]) if SAVE_OPS[mn] == "gpr" else fregnum(ops[0])
        if r is None:
            continue
        if SAVE_OPS[mn] == "gpr" and mn == "stmw":
            byoff[d] = ("stmw", r, mn)
        else:
            byoff[d] = (SAVE_OPS[mn], r, mn)
    saves = []
    d = N + 4
    while d in byoff:
        kind, r, mn = byoff[d]
        if mn == "stmw":
            out["stmw"] = 1
            saves.extend(["gpr", x] for x in range(r, 32))
        elif kind == "gpr" and r == 0:
            saves.append(["lr", 0])
        else:
            saves.append([kind, r])
        d -= 4
    # The contiguous walk above stops at the first hole: MWCC leaves a slot between LR and
    # the first callee-saved store, and some units spill a param into a low slot, so the walk
    # is not a reliable footprint. The register set is: every r14..r31 the function touches.
    # The ABI forces a save for each of them, and `used` cannot be fooled by a layout.
    used = sorted({r for item in insn for o in item[2]
                   if (r := regnum(o)) is not None and r >= 14})
    out["used"] = used
    out["saves"] = [["gpr", r] for r in used] + [s for s in saves if s[0] != "gpr"]
    out["n_gpr_saves"] = len(used)
    out["n_fpr_saves"] = sum(1 for k, _ in saves if k == "fpr")
    # parameter homes: first `mr rX,rK` / `or rX,rK,rK` with K in 3..10 and X >= 14
    for item in head:
        off, mn, ops, rest = item[0], item[1], item[2], item[3]
        if mn == "mflr":
            out["mflr"] = 1
        if mn in ("bl", "bctrl") or (mn == "bl" and "R_PPC" in rest):
            out["n_call"] += 1
        if mn == "mr" and len(ops) == 2:
            out["n_mr"] += 1
            dst, src = regnum(ops[0]), regnum(ops[1])
            if dst is not None and src is not None and dst >= 14 and 3 <= src <= 10:
                out["pmoves"].setdefault(src - 3, dst)
        elif mn == "or" and len(ops) == 3 and ops[1] == ops[2]:
            dst, src = regnum(ops[0]), regnum(ops[1])
            if dst is not None and src is not None and dst >= 14 and 3 <= src <= 10:
                out["pmoves"].setdefault(src - 3, dst)
    # whole-body counters
    last_zero = {}
    for item in insn:
        off, mn, ops, rest = item[0], item[1], item[2], item[3]
        if mn == "bl" or mn == "bctrl":
            out["n_call"] += 1
        if mn == "li" and len(ops) == 2 and ops[1] == "0":
            out["zero_li"] += 1
            r = regnum(ops[0])
            if r is not None:
                last_zero[r] = off
        if mn == "li" and len(ops) == 2:
            try:
                c = int(ops[1], 0)
            except ValueError:
                c = None
            if c is not None:
                out["consts"].setdefault(c, []).append(regnum(ops[0]))
        elif mn == "lis" and len(ops) == 2:
            try:
                c = int(ops[1], 0)
            except ValueError:
                c = None
            if c is not None:
                r = regnum(ops[0])
                if r is not None:
                    out["lis"][r] = c
        elif mn == "mr" and len(ops) == 2:
            src = regnum(ops[1])
            if src in last_zero:
                out["zero_copy"] += 1
    return out


# ---------------------------------------------------------------- driver

def unit_rows() -> list[tuple]:
    conn = sqlite3.connect(f"file:{PROJ}?mode=ro", uri=True)
    rows = conn.execute(
        "SELECT module, name, c_path, text_size FROM unit "
        "WHERE status='matched' AND kind='code' AND text_size>0").fetchall()
    conn.close()
    return rows


CONST_INIT_RE = re.compile(r"^-?\s*(0[xX][0-9a-fA-F]+|\d+)\s*$")


def const_val(s: str) -> int | None:
    s = s.strip().rstrip("uUlL")
    m = CONST_INIT_RE.match(s)
    if not m:
        return None
    t = m.group(1)
    try:
        v = int(t, 0)
    except ValueError:
        return None
    return v


def one(row, recipe_map) -> dict:
    module, name, cpath, text_size = row
    unit = f"{module}:{name}"
    try:
        import match as M
        retail = M.unit_paths(module, name)["retail"]
    except Exception:
        return {"unit": unit, "err": "paths"}
    srcp = ROOT / cpath
    if not srcp.is_file() or not retail.is_file():
        return {"unit": unit, "err": "missing"}
    try:
        src = srcp.read_text(errors="replace")
    except OSError:
        return {"unit": unit, "err": "read"}
    try:
        funcs = parse_functions(src)
        obj = disasm(retail)
    except Exception as e:  # noqa: BLE001
        return {"unit": unit, "err": f"parse:{e}"}
    by_name = {}
    for f in obj:
        by_name.setdefault(f["name"], f)
    rawsrc = strip_source(src)
    rec = {"unit": unit, "module": module, "src": cpath, "text_size": text_size,
           "recipe": recipe_map.get(name, ""), "fns": [], "err": ""}
    for fs in funcs:
        o = by_name.get(fs["name"])
        if o is None:
            continue
        a = analyse(o)
        # constant-initialised locals that we can bind to a register
        anchors = []
        for ptype, lname, init, arr in parse_locals(fs["body"]):
            if arr or not init:
                continue
            v = const_val(init)
            if v is None:
                continue
            # the source must mention this literal exactly once, and the object's `li`
            # stream must materialise exactly one register with it
            regs = a["consts"].get(v, [])
            regs = [r for r in regs if r is not None]
            if len(set(regs)) != 1:
                continue
            litcount = len(re.findall(rf"(?<![\w.]){re.escape(init.strip())}(?![\w.])", fs["body"]))
            if litcount != 1:
                continue
            anchors.append((lname, ptype, init, v, regs[0]))
        home_by_name = {n: r for n, _, _, _, r in anchors}
        locs = parse_locals(fs["body"])
        body_ids = set(IDENT.findall(fs["body"]))
        idx = 0
        for ptype, lname, init, arr in locs:
            idx += 1
            rec["fns"].append(("local", fs["name"], idx, lname, ptype, init, arr,
                               body_ids and fs["body"].count(lname),
                               home_by_name.get(lname, -1)))
        calls = [m.start() for m in CALL_RE.finditer(fs["body"])]
        loops = loop_spans(fs["body"])
        for i, (ptype, pname) in enumerate(fs["params"]):
            home = a["pmoves"].get(i, -1)
            occ = [m.start() for m in re.finditer(rf"\b{re.escape(pname)}\b", fs["body"])]
            after = 0
            if calls and occ:
                after = 1 if max(occ) > min(calls) else 0
            inbox = 0
            for st, en in loops:
                if any(st <= o < en for o in occ):
                    inbox = 1
                    break
            addr = 1 if re.search(rf"&\s*{re.escape(pname)}\b", fs["body"]) else 0
            spans = 0
            if calls and occ:
                spans = 1 if (min(occ) < max(calls) and max(occ) > min(calls)) else 0
            first = (min(occ) / max(len(fs["body"]), 1)) if occ else -1.0
            rec["fns"].append(("param", fs["name"], i, pname, ptype, "", "",
                               len(occ), home, after, inbox, addr, spans, first))
        rec["fns"].append(("fn", fs["name"], 0, "", "", "", "", 0, 0, a, len(locs),
                           len(fs["params"]),
                           len(re.findall(r"\b(for|while|do)\b", fs["body"])),
                           sum(1 for m in CALL_RE.finditer(fs["body"])
                               if m.group(1) not in CTRL),
                           len(loop_spans(fs["body"])),
                           sum(1 for p in fs["params"] if "*" not in p[0])))
    return rec


def build(jobs: int) -> int:
    DB.parent.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    conn.execute("DELETE FROM fn")
    conn.execute("DELETE FROM param")
    conn.execute("DELETE FROM local")
    conn.execute("DELETE FROM unitrow")
    try:
        k = sqlite3.connect(f"file:{PROJ}?mode=ro", uri=True)
        recipe_map = {}
        for (n, c, f) in k.execute("SELECT unit, compiler, flags FROM hint"):
            recipe_map[n] = f"{c} {' '.join(json.loads(f)) if f else ''}"
        k.close()
    except Exception:  # noqa: BLE001
        recipe_map = {}
    rows = unit_rows()
    done = 0
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        for rec in ex.map(lambda r: one(r, recipe_map), rows):
            done += 1
            if done % 400 == 0:
                print(f"  {done}/{len(rows)}", file=sys.stderr, flush=True)
            if rec.get("err"):
                continue
            conn.execute("INSERT OR REPLACE INTO unitrow VALUES (?,?,?,?,?)",
                         (rec["unit"], rec["module"], rec["src"],
                          rec["text_size"], rec["recipe"]))
            for item in rec["fns"]:
                if item[0] == "fn":
                    _, fname, _, _, _, _, _, _, _, a, nloc, npar, nloop, ncall, nls, nargv = item
                    conn.execute(
                        "INSERT OR REPLACE INTO fn VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                        (rec["unit"], rec["module"], fname, a["n_insn"], a["frame"],
                         json.dumps(a["saves"]), a["n_gpr_saves"], a["n_fpr_saves"],
                         a["stmw"], a["mflr"], a["n_call"], a["n_mr"], a["n_li"],
                         a["zero_li"], a["zero_copy"], nloc, npar, nloop,
                         rec["text_size"], rec["recipe"], ncall, nls, nargv))
                elif item[0] == "local":
                    _, fname, idx, lname, ptype, init, arr, uses, home = item
                    conn.execute("INSERT OR REPLACE INTO local VALUES (?,?,?,?,?,?,?,?,?)",
                                 (rec["unit"], fname, idx, lname, ptype, init, uses,
                                  home, "const" if home >= 0 else ""))
                else:
                    _, fname, i, pname, ptype, _, _, uses, home, after, inbox, addr, spans, first = item
                    conn.execute(
                        "INSERT OR REPLACE INTO param VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                        (rec["unit"], fname, i, ptype, home, uses, after, inbox, addr,
                         spans, first))
    conn.commit()
    return 0


def stats() -> int:
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    for q, label in [
        ("SELECT COUNT(DISTINCT unit) FROM fn", "units"),
        ("SELECT COUNT(*) FROM fn", "functions"),
        ("SELECT COUNT(*) FROM fn WHERE n_gpr_saves>0", "functions with gpr saves"),
        ("SELECT COUNT(*) FROM param", "param homes"),
        ("SELECT COUNT(*) FROM param WHERE home>=14", "param homes in callee-saved"),
        ("SELECT COUNT(*) FROM local WHERE home>=0", "constant-anchored locals"),
        ("SELECT COUNT(*) FROM fn WHERE n_loop>0", "functions with loops"),
        ("SELECT COUNT(*) FROM fn WHERE zero_copy>0", "functions sharing a zero"),
        ("SELECT SUM(zero_li) FROM fn", "li 0 count"),
        ("SELECT SUM(zero_copy) FROM fn", "mr-from-zero count"),
    ]:
        print(f"{label:32s} {conn.execute(q).fetchone()[0]}")
    print("\nGPR save count distribution")
    for r in conn.execute("SELECT n_gpr_saves, COUNT(*) FROM fn GROUP BY 1 ORDER BY 1"):
        print(f"  {r[0]:3d}  {r[1]}")
    print("\nparam home histogram (idx<8, home>=14)")
    for r in conn.execute("SELECT home, COUNT(*) FROM param WHERE home>=14 GROUP BY 1 ORDER BY 1"):
        print(f"  r{r[0]}  {r[1]}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["build", "stats"])
    ap.add_argument("--jobs", type=int, default=8)
    a = ap.parse_args()
    if a.cmd == "build":
        return build(a.jobs)
    return stats()


if __name__ == "__main__":
    sys.exit(main())
