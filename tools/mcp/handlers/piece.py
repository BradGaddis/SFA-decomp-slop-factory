#!/usr/bin/env python3
"""Piece-wise body editing: source line <-> instruction offset, and one-span edits.

WHY THIS EXISTS
---------------
A whole-body edit makes an agent hold the entire function in its head: one register
choice, one expression shape, one statement order. But the residual is local: "rD is r30
here", "this displacement is 0x10 not 0x14". The compiler is whole-function, so a local
edit cannot be locally guaranteed - but it can be made cheap to TRY and precisely
observable, which is what this module does.

  body_piece_map   compile one body with -g, read CodeWarrior's `.line` table, and map every
                   source line to the instruction range it owns, with the residual class of
                   each word, the statement's span, and a lever per line (focus=register
                   ranks the lines that choose registers).  The agent edits a line, not a
                   function.
  piece_edit       replace one line span (or try several replacements for it), compile one
                   translation unit, and report the tuple delta, the words that changed, and
                   which lines are still hot.  `variants=` turns it into a knob search.
  piece_strategies apply the registered source-shape transforms (declaration order,
                   statement swap, operand/argument order, block scope, ...) and keep only
                   the variants whose edit stays inside the span; declaration order and
                   statement swap are the register levers.

The `.line` table is CodeWarrior's, not DWARF 2: an 8-byte header (u32 size, u32 first
address) followed by 10-byte records { u32 line; u16 0xFFFF; u16 addr_hi; u16 addr_lo }.
A record with line 0 is the end sentinel.  Addresses are offsets into `.text` for the
whole TU, and they are non-decreasing.  `-g` is measurement-neutral: the same source
compiles to identical `.text` and relocations with and without it (checked below by the
selftest), so the piece object is the object the tuple describes.

ONE UNIT ONLY.  An object path skips compiling entirely; otherwise exactly one translation
unit is compiled through prepare_candidate.  No build_tree/configure/ninja/link/install.
"""
from __future__ import annotations

import difflib
import re
import struct
from pathlib import Path

import body_report as BR
import match as M
import paths

ROOT = paths.ROOT
_LINE_RECORD = 10
_LINE_HEADER = 8
_REGISTER = re.compile(r"\br(\d+)\b")
# The same vocabulary insn_fields uses, so a piece says WHICH knob moves the residual.
_LEVER = {
    "opcode": "source rewrite (semantic)",
    "rd": "prologue_move/reg_subobj", "ra": "reg_subobj", "rb": "reg_split",
    "imm": "addr_form_pre/base_mat", "branch": "branch_split/dead_branch_insert",
}
_FOCUS = {"register": {"rd", "ra", "rb"}, "immediate": {"imm"},
          "branch": {"branch"}, "opcode": {"opcode"}}


# --------------------------------------------------------------------------- object access

def _resolve(unit: str):
    from paths import resolve_unit  # noqa: PLC0415
    r = resolve_unit(unit)
    return r["module"], r["unit"], f"{r['module']}:{r['unit']}"


def _recipe(module: str, name: str, compiler, flags):
    try:
        from handlers.lanes import resolve_recipe  # noqa: PLC0415
        c, f = resolve_recipe(module, name, compiler, flags)
        return c or "GC/2.6", list(f or [])
    except Exception:  # noqa: BLE001
        return compiler or "GC/2.6", list(flags or ["-O4,p"])


def _base_text(source, text, full) -> str | None:
    if text:
        return text
    if source:
        try:
            return paths.input_path(source).read_text(errors="replace")
        except (OSError, ValueError):
            return None
    try:
        import db  # noqa: PLC0415
        con = db.connect()
        try:
            row = con.execute(
                "SELECT path FROM candidate WHERE unit=? AND path IS NOT NULL "
                "ORDER BY ts DESC LIMIT 1", (full,)).fetchone()
        finally:
            con.close()
    except Exception:  # noqa: BLE001
        return None
    if row and row[0]:
        try:
            return (ROOT / row[0]).read_text(errors="replace")
        except OSError:
            return None
    return None


def _stage(text: str, module: str, name: str, tag: str):
    from handlers.granular import _stage as granular_stage  # noqa: PLC0415
    return granular_stage(text, module, name, tag)


def _build(full: str, module: str, name: str, text: str, compiler, flags, post: str,
           tag: str, debug: bool = True) -> tuple[dict, Path]:
    comp, fl = _recipe(module, name, compiler, flags)
    if debug and "-g" not in fl:
        fl = [*fl, "-g"]
    stage = _stage(text, module, name, tag)
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    return prepare_candidate(full, str(stage), comp, fl, post or ""), stage


def _tuple(obj, retail) -> list:
    m = BR.metrics(Path(obj), Path(retail))
    return [1 if m["size_equal"] else 0, 1 if m["multiset_equal"] else 0,
            m["seq_exact"], m["folded_exact"]]


def _words(obj) -> bytes:
    return (M.section_bytes(Path(obj)) or {}).get(".text", b"")


# --------------------------------------------------------------------------- ELF sections

def elf_sections(path) -> dict[str, bytes]:
    """Every section's bytes, keyed by name; empty on a non-ELF input."""
    try:
        data = Path(path).read_bytes()
    except OSError:
        return {}
    if len(data) < 52 or data[:4] != b"\x7fELF" or data[5] != 2:  # 32-bit big-endian only
        return {}
    try:
        shoff = struct.unpack_from(">I", data, 0x20)[0]
        shentsize = struct.unpack_from(">H", data, 0x2E)[0]
        shnum = struct.unpack_from(">H", data, 0x30)[0]
        shstr = struct.unpack_from(">H", data, 0x32)[0]
        if not shoff or not shnum or shentsize < 40 or shstr >= shnum:
            return {}

        def header(index):
            base = shoff + index * shentsize
            name, _typ, _flags, _addr, off, size, _link, _info, _align, _ent = \
                struct.unpack_from(">10I", data, base)
            return name, off, size

        _n, str_off, str_size = header(shstr)
        names = data[str_off:str_off + str_size]
        out = {}
        for index in range(shnum):
            name_off, off, size = header(index)
            end = names.find(b"\0", name_off)
            name = names[name_off:end if end >= 0 else None].decode("latin-1")
            out[name] = data[off:off + size]
        return out
    except (struct.error, IndexError, ValueError):
        return {}


def line_table(obj) -> tuple[list[dict], dict]:
    """(records, diagnostics) for CodeWarrior's `.line` section.

    Each record is {line, addr, end}; `end` is the next record's address (or the last
    sentinel), so a record owns [addr, end).  line 0 is the end sentinel and is not
    returned as a record.
    """
    raw = elf_sections(obj).get(".line") or b""
    diag = {"line_section": len(raw), "records": 0, "layout": "code warrior .line",
            "note": ""}
    if len(raw) < _LINE_HEADER:
        diag["note"] = ("no .line section: the object was built without -g, so the map "
                        "falls back to block addresses only")
        return [], diag
    declared = int.from_bytes(raw[:4], "big")
    if declared != len(raw):
        diag["note"] = f".line declares {declared} B but the section is {len(raw)} B"
    recs = []
    for off in range(_LINE_HEADER, len(raw) - (_LINE_RECORD - 1), _LINE_RECORD):
        line = int.from_bytes(raw[off:off + 4], "big")
        marker = int.from_bytes(raw[off + 4:off + 6], "big")
        hi = int.from_bytes(raw[off + 6:off + 8], "big")
        low = int.from_bytes(raw[off + 8:off + 10], "big")
        if marker != 0xFFFF:
            diag["note"] = f"unknown record marker 0x{marker:X}; the map is unreliable"
            return [], diag
        recs.append({"line": line, "addr": (hi << 16) | low})
    if not recs:
        return [], diag
    recs.sort(key=lambda r: r["addr"])
    out = []
    for index, rec in enumerate(recs):
        end = recs[index + 1]["addr"] if index + 1 < len(recs) else rec["addr"]
        if rec["line"] == 0:
            continue
        if end <= rec["addr"]:
            continue
        out.append({"line": rec["line"], "addr": rec["addr"], "end": end})
    diag["records"] = len(out)
    diag["text_size"] = recs[-1]["addr"] if recs else 0
    return out, diag


# --------------------------------------------------------------------------- instruction classes

def _fields(word: int) -> dict:
    return {"opcode": word >> 26, "rd": (word >> 21) & 31, "ra": (word >> 16) & 31,
            "rb": (word >> 11) & 31, "imm16": word & 0xFFFF, "li": word & 0x03FFFFFC,
            "aa": (word >> 1) & 1, "lk": word & 1}


_BRANCH = {16, 17, 18, 19}


def word_class(cand: int, retail: int) -> str:
    """The field that differs, in the same vocabulary insn_fields reports."""
    a, b = _fields(cand), _fields(retail)
    if a["opcode"] != b["opcode"]:
        return "branch" if a["opcode"] in _BRANCH or b["opcode"] in _BRANCH else "opcode"
    for key in ("rd", "ra", "rb"):
        if a[key] != b[key]:
            return key
    if a["imm16"] != b["imm16"] or a["li"] != b["li"]:
        return "branch" if a["opcode"] in _BRANCH else "imm"
    return "other"


def _registers(text: str) -> list[int]:
    return sorted({int(m.group(1)) for m in _REGISTER.finditer(text or "")})


def _aligned_words(a: bytes, b: bytes):
    """(cand_words, retail_words, blocks, matched_cand, matched_retail) by sequence align.

    `body_report._exact` -- the measure every lane quotes as "sequence-exact" -- is the
    fraction of words that sit in a `difflib` matching block.  The map must use the SAME
    alignment or the two numbers contradict each other: measured on
    `main:auto_fn_8003F224_text`, a post-chained body stored at 99.15 % seq reported 77
    positional residual words, so 2 of every 3 lines the map called hot were already right
    and the lane rewrote them for nothing.

    `autojunk=False` is not optional: at 200+ words difflib treats every element that recurs
    in >1 % of the sequence as junk, and on PowerPC that is `blr`, `nop` and every shared
    load/store, so the LCS would drop real matches.  `_exact` disables it for this reason.
    """
    ca = [a[i:i + 4] for i in range(0, len(a) - 3, 4)]
    cb = [b[i:i + 4] for i in range(0, len(b) - 3, 4)]
    sm = difflib.SequenceMatcher(None, ca, cb, autojunk=False)
    blocks = sm.get_matching_blocks()
    matched_a: set[int] = set()
    matched_b: set[int] = set()
    for i, j, n in blocks:
        matched_a.update(range(i, i + n))
        matched_b.update(range(j, j + n))
    return ca, cb, blocks, matched_a, matched_b


def _aligned_attribution(a: bytes, b: bytes, records: list[dict],
                         texts: list[str] | None = None) -> dict:
    """Per source line: the words that are wrong, extra, or missing under alignment.

    A positional compare (word i of the candidate against word i of retail) is only valid
    while the two streams are in step.  The moment one word is inserted or deleted every
    later word is reported as wrong -- exactly the failure `word i` diffing has, one level
    down.  This aligns first (`difflib.get_opcodes`) and then charges each unmatched word to
    the source line that owns it, so `residual` agrees with
    `body_report.metrics()["seq_exact"]` instead of overstating it by an order of magnitude.

    Returns `{"classes": {line: {class: n}}, "extra": ..., "missing": ..., "matched",
    "words", "shifted"}`.  `classes` are wrong words whose line exists; `extra` are
    candidate words retail does not have; `missing` are retail words no candidate word
    matches (charged to the line at the alignment hole -- the line that has to emit it);
    `shifted` are equal words the LCS matched elsewhere, which are not a defect.
    """
    ca, cb, _blocks, matched_a, _matched_b = _aligned_words(a, b)
    if not ca:
        return {"classes": {}, "extra": {}, "missing": {}, "matched": 0, "words": 0,
                "shifted": 0}
    texts = texts or []

    def line_at(index: int) -> int | None:
        if not records:
            return None
        index = max(0, min(index, len(ca) - 1))
        return _line_for(records, index * 4)

    def _add(bucket: dict, line, cls: str) -> None:
        per = bucket.setdefault(line, {})
        per[cls] = per.get(cls, 0) + 1

    classes: dict = {}
    extra: dict = {}
    missing: dict = {}
    registers: dict = {}
    shifted = 0
    # `get_opcodes` is the part of the alignment a positional compare cannot express.
    # difflib tags are relative to the FIRST sequence: 'delete' means `a` (the candidate)
    # has words `b` (retail) does not; 'insert' means retail has words the body lacks.
    sm = difflib.SequenceMatcher(None, ca, cb, autojunk=False)
    opcodes = sm.get_opcodes()
    unmatched_c = [i for tag, i1, i2, _j1, _j2 in opcodes if tag != "equal"
                   for i in range(i1, i2)]
    unmatched_r = [j for tag, _i1, _i2, j1, j2 in opcodes if tag != "equal"
                   for j in range(j1, j2)]
    if len(unmatched_c) == len(unmatched_r) and unmatched_c:
        # Same number of words on both sides: a pure substitution set, so pair them in
        # order.  Walking the opcodes instead would report a moved word as one wrong word
        # PLUS one extra and one hole, which triples a residual that is one instruction
        # wide.
        for i, j in zip(unmatched_c, unmatched_r):
            if ca[i] == cb[j]:
                shifted += 1
                continue
            line = line_at(i)
            _add(classes, line,
                 word_class(int.from_bytes(ca[i], "big"), int.from_bytes(cb[j], "big")))
            if line is not None:
                registers[line] = sorted(set(registers.get(line, [])) | set(
                    _registers(texts[i] if i < len(texts) else "")))
        return {"classes": classes, "extra": extra, "missing": missing,
                "registers": registers, "matched": len(matched_a), "words": len(ca),
                "shifted": shifted}
    for tag, i1, i2, j1, j2 in opcodes:
        if tag == "equal":
            continue
        if tag == "delete":
            for i in range(i1, i2):
                _add(extra, line_at(i), "extra")
            continue
        if tag == "insert":
            for _j in range(j1, j2):
                _add(missing, line_at(i1), "missing")
            continue
        paired = min(i2 - i1, j2 - j1)
        for k in range(paired):
            i, j = i1 + k, j1 + k
            if ca[i] == cb[j]:
                # Same word, matched to a different retail copy: a moved instruction, not a
                # wrong one.  Counting it as residual sent the lane after a line that
                # already reproduces retail's word.
                shifted += 1
                continue
            cls = word_class(int.from_bytes(ca[i], "big"), int.from_bytes(cb[j], "big"))
            line = line_at(i)
            _add(classes, line, cls)
            if line is not None:
                registers[line] = sorted(set(registers.get(line, [])) | set(
                    _registers(texts[i] if i < len(texts) else "")))
        for i in range(i1 + paired, i2):
            _add(extra, line_at(i), "extra")
        for _j in range(j1 + paired, j2):
            _add(missing, line_at(min(i2, len(ca) - 1)), "missing")
    return {"classes": classes, "extra": extra, "missing": missing,
            "registers": registers, "matched": len(matched_a), "words": len(ca),
            "shifted": shifted}



def _instructions(obj) -> list[str]:
    try:
        import insn_diff  # noqa: PLC0415
        return list(insn_diff.instructions(Path(obj)))
    except Exception:  # noqa: BLE001
        return []


_CONTROL = ("if", "for", "while", "switch", "do", "else")


def statement_span(lines: list[str], line: int, cap: int = 80) -> tuple[int, int]:
    """The 1-based [start, end] of the statement that begins at `line`.

    The compiler attributes a statement's instructions to the line the statement STARTS on,
    so an agent handed "line 11" would otherwise replace the `if` header and leave its body
    dangling. This expands to the whole statement: to the `;` at depth zero, or through the
    matching brace, and it follows an `else` that belongs to the same if. Best-effort and
    capped: past the cap it returns the single line rather than swallowing a function.
    """
    total = len(lines)
    if line < 1 or line > total:
        return (line, line)
    start = line - 1
    # A function definition's signature is its own edit (a parameter type, a qualifier):
    # expanding it would hand the agent the whole function body to replace.
    first = lines[start].strip()
    keyword = re.match(r"[A-Za-z_]\w*", first)
    if (keyword and keyword.group(0) not in _CONTROL and first.endswith("{")
            and "(" in first and ")" in first and "=" not in first.split("(")[0]):
        return (line, line)
    paren = brace = 0
    last = start
    index = start
    while index < total and index - start < cap:
        text = lines[index]
        terminated = False
        for char in text:
            if char == "(":
                paren += 1
            elif char == ")":
                paren = max(0, paren - 1)
            elif char == "{":
                brace += 1
            elif char == "}":
                brace = max(0, brace - 1)
                if brace == 0 and paren == 0:
                    terminated = True
            elif char == ";" and brace == 0 and paren == 0:
                terminated = True
        last = index
        stripped = text.strip()
        # A `;` INSIDE a for-header is not the end of the statement: the header can own a
        # body on the next line, and ending there left `for (...)` without its body.
        complete = brace == 0 and paren == 0 and terminated
        if complete:
            nxt = index + 1
            while nxt < total and not lines[nxt].strip():
                nxt += 1
            if (brace == 0 and nxt < total and lines[nxt].strip().startswith("else")
                    and stripped.endswith("}")):
                index = nxt
                continue
            return (line, last + 1)
        index += 1
    if last > start:
        return (line, start + 1)  # too long to be one statement: do not guess
    return (line, line)


def _line_for(records: list[dict], offset: int) -> int | None:
    current = None
    for rec in records:
        if rec["addr"] <= offset < rec["end"]:
            return rec["line"]
        if rec["addr"] > offset:
            break
        current = rec["line"]
    return current


def _pieces(obj, retail, records: list[dict], source_lines: list[str],
            limit: int = 200, focus: str | None = None,
            align: bool = True) -> tuple[list[dict], dict]:
    a, b = _words(obj), _words(retail)
    texts = _instructions(obj)
    # THE MAP IS ALIGNED, NOT POSITIONAL.  A word-at-offset compare is only meaningful while
    # the two streams are in step; one inserted instruction shifts every later word and the
    # map then calls 77 of 175 lines hot on a body that is 99.15 % sequence-exact.  Lanes
    # rewrote those lines for nothing.  `_aligned_attribution` charges the unmatched words
    # to the line that owns them, which is the same alignment `body_report._exact` scores.
    aligned = _aligned_attribution(a, b, records, texts) if align and records else None
    # The MAP is about the candidate body: a body can be longer than retail and those words
    # still belong to a line. Comparing only the shared prefix silently dropped the tail.
    n = len(a) // 4
    by_line: dict[int, dict] = {}
    for index in range(n):
        off = index * 4
        wa = int.from_bytes(a[off:off + 4], "big")
        wb = (int.from_bytes(b[off:off + 4], "big")
              if off + 4 <= len(b) else None)
        line = _line_for(records, off) if records else None
        key = line if line is not None else -1
        piece = by_line.setdefault(key, {"line": key, "start": off, "end": off + 4,
                                         "words": 0, "classes": {}, "registers": [],
                                         "extra": 0, "pos_classes": {},
                                         "pos_extra": 0, "instructions": []})
        piece["end"] = off + 4
        piece["words"] += 1
        if index < len(texts):
            piece["instructions"].append(texts[index])
        if wb is None:
            # Past retail's end: an extra word, not a different one. Counting it as residual
            # made the map disagree with every diff tool that compares the shared prefix.
            piece["pos_extra"] += 1
        elif wa != wb:
            cls = word_class(wa, wb)
            piece["pos_classes"][cls] = piece["pos_classes"].get(cls, 0) + 1
            piece["registers"] = sorted(set(piece["registers"]) | set(
                _registers(texts[index] if index < len(texts) else "")))
    if aligned is not None:
        for piece in by_line.values():
            piece["classes"] = {}
            piece["extra"] = 0
            piece["missing"] = 0
        for line, per in aligned["classes"].items():
            piece = by_line.get(line if line is not None else -1)
            if piece is not None:
                piece["classes"] = dict(per)
                piece["registers"] = aligned["registers"].get(line, [])
        for line, per in aligned["extra"].items():
            piece = by_line.get(line if line is not None else -1)
            if piece is not None:
                piece["extra"] = sum(per.values())
        for line, per in aligned["missing"].items():
            piece = by_line.get(line if line is not None else -1)
            if piece is not None:
                piece["missing"] = sum(per.values())
    out = []
    text_size = len(a)
    wanted = _FOCUS.get(focus or "", set())
    for key, piece in by_line.items():
        line = piece["line"]
        text = ""
        if line and 0 < line <= len(source_lines):
            text = source_lines[line - 1].strip()
        residual = sum(piece["classes"].values())
        positional = sum(piece["pos_classes"].values())
        defect = residual + piece.get("missing", 0)
        body = " ".join(piece["instructions"]).lower()
        if piece["start"] == 0 and re.search(r"\b(stwu|mflr|stmw)\b", body):
            role = "prologue"
        elif piece["end"] >= text_size and re.search(r"\b(blr|bclr)\b", body):
            role = "epilogue"
        else:
            role = "body"
        span = ((line, statement_span(source_lines, line)[1])
                if line and 0 < line <= len(source_lines) else None)
        focus_residual = sum(count for cls, count in piece["classes"].items()
                             if cls in wanted) if wanted else defect
        out.append({
            "line": line if line and line > 0 else None,
            "span": span,
            "focus_residual": focus_residual,
            "levers": sorted({_LEVER.get(cls, "inspect")
                              for cls in piece["classes"] if cls in wanted or not wanted}),
            "source": text[:200], "role": role,
            "start": piece["start"], "end": piece["end"],
            "words": piece["words"], "residual": residual, "defect": defect,
            "missing": piece.get("missing", 0), "extra": piece.get("extra", 0),
            "positional_residual": positional + piece["pos_extra"],
            "classes": piece["classes"], "registers": piece["registers"],
            "instructions": piece["instructions"][:6],
        })
    out.sort(key=lambda p: (p["start"], p["line"] or 0, -p["words"]))
    # A source line's instructions are NOT contiguous: MWCC reorders them, so one line can own
    # 0x0..0x34 while the next owns 0x8..0x38. Emitting each line's own extent made the piece
    # ranges overlap and stop meeting (`piece range 0x0-0x34 does not meet 0x8`, selftest
    # "every instruction belongs to one line range"). The RANGES are therefore the partition
    # [start, next_start); `words` still counts the instructions the line actually owns, which
    # is why a piece may report more words than its range is long.
    for i, piece in enumerate(out):
        piece["end"] = out[i + 1]["start"] if i + 1 < len(out) else text_size
        if piece["end"] < piece["start"]:
            piece["end"] = piece["start"]
    # A residual on the prologue line is a frame/register-save question, not a body edit;
    # rank body lines first so the hottest line is usually the one worth rewriting.
    # `focus=register` is the question "which line chooses this register": it ranks lines by
    # the register-class residual only, instead of by every differing word.
    key = "defect" if not _FOCUS.get(focus or "") else "focus_residual"
    hot = sorted([p for p in out if p.get(key, 0) > 0],
                 key=lambda p: (p["role"] != "body", -p[key]))
    return out[:max(1, min(int(limit), 2000))], {
        "pieces": len(out), "hot": len(hot),
        "residual_words": sum(p["defect"] for p in out),
        "missing_words": sum(p["missing"] for p in out),
        "extra_words": sum(p["extra"] for p in out),
        "positional_residual_words": sum(p["positional_residual"] for p in out),
        "aligned": aligned is not None,
        "shifted_words": (aligned or {}).get("shifted", 0),
        "seq_exact": (round(100.0 * (aligned or {}).get("matched", 0)
                            / max((aligned or {}).get("words", 0), 1), 2)
                      if aligned is not None else None),
        "focus": focus or "any",
        "hot_lines": [p["line"] for p in hot[:12] if p["line"]],
    }


def _changed_words(base_obj, obj, limit: int = 120) -> list[dict]:
    a, b = _words(base_obj), _words(obj)
    texts = _instructions(obj)
    rows = []
    for index in range(min(len(a), len(b)) // 4):
        if a[index * 4:index * 4 + 4] == b[index * 4:index * 4 + 4]:
            continue
        if len(rows) >= limit:
            break
        rows.append({"off": f"0x{index * 4:X}",
                     "before": int.from_bytes(a[index * 4:index * 4 + 4], "big"),
                     "after": int.from_bytes(b[index * 4:index * 4 + 4], "big"),
                     "text": texts[index] if index < len(texts) else ""})
    return rows


# --------------------------------------------------------------------------- tools

def body_piece_map(unit: str, source: str | None = None, text: str | None = None,
                   object: str | None = None, compiler: str | None = None,
                   flags: list[str] | None = None, post: str = "true",
                   suffix: str | None = None, limit: int = 200,
                   feedback: str = "brief", focus: str | None = None) -> dict:
    """Map source lines to the instruction range they own, with residual classes.

    Compiles ONE unit with -g (or reads `object=`), parses CodeWarrior's `.line` table and
    reports, per line: offset range, instruction count, which words differ from retail and
    how (opcode/rd/ra/rb/imm/branch), and the registers involved.  `hot` ranks the lines
    that own the residual, so the agent edits the line, not the function.

    `post` defaults to the NO-OP chain ("true"). It used to default to "", which falls back
    to the unit's registered chain, so the map reported the residual of a chain-rewritten
    object: one unit measured [1,1,100,100] this way while its source was 1832 words from
    retail (defect #2966). A lane reading that tuple as "closeness" chases a phantom close.
    """
    module, name, full = _resolve(unit)
    retail = M.retail_obj(name, module)
    diag = {"compiled": False, "cached": False, "object": None, "retail": str(retail),
            "line_table": None, "error": ""}
    if object:
        try:
            obj = paths.input_path(object)
        except (OSError, ValueError) as exc:
            diag["error"] = f"object unreadable: {type(exc).__name__}: {exc}"
            return {"tool": "body_piece_map", "unit": full, "error": diag["error"],
                    "diagnostics": diag}
        # The .line table has line NUMBERS but no text: read the body from source=/text= or,
        # failing that, the unit's newest stored body, so an object-only call still returns
        # the line text and the statement span.
        body = _base_text(source, text, full)
    else:
        body = _base_text(source, text, full)
        if body is None:
            diag["error"] = "no body: pass source=, text= or object="
            return {"tool": "body_piece_map", "unit": full, "error": diag["error"],
                    "diagnostics": diag}
        out, stage = _build(full, module, name, body, compiler, flags, post, "piece")
        if not out.get("built"):
            diag["error"] = (out.get("error") or "compile failed")[:600]
            return {"tool": "body_piece_map", "unit": full, "error": diag["error"],
                    "diagnostics": diag}
        obj = Path(out["obj"])
        cached = bool(out.get("cached"))
        diag.update({"compiled": not cached, "cached": cached, "object": str(obj),
                     "source": str(stage.relative_to(ROOT)),
                     "measurement_note": "-g changes neither .text nor relocations; "
                                         "re-measure without -g before install"})
    records, table_diag = line_table(obj)
    if body is None:
        try:
            body = (ROOT / diag.get("source", "")).read_text(errors="replace")
        except OSError:
            body = ""
    source_lines = (body or "").splitlines()
    pieces, piece_diag = _pieces(obj, retail, records, source_lines, limit, focus)
    diag.update({"line_table": table_diag, **piece_diag,
                 "words": len(_words(obj)) // 4, "decoded": "code warrior .line"})
    fb = []
    if feedback != "none" and piece_diag["hot"]:
        classes: dict[str, int] = {}
        for piece in pieces:
            for cls, count in piece["classes"].items():
                classes[cls] = classes.get(cls, 0) + count
        try:
            from handlers.granular import _feedback  # noqa: PLC0415
            fb = _feedback(full, sorted(classes.items(), key=lambda kv: -kv[1]),
                           feedback, False, False, "body_piece_map")
        except Exception:  # noqa: BLE001
            fb = []
    try:
        tup = _tuple(obj, retail)
    except Exception:  # noqa: BLE001
        tup = None
    next_text = ("edit the hottest line with piece_edit(line=N, replacement=...), then read "
                 "the delta" if piece_diag["hot"] else
                 "no residual: nothing to edit on this body")
    if not records:
        next_text = ("the object has no .line table (built without -g); pass object= from a "
                     "-g build, or use block offsets")
    return {"tool": "body_piece_map", "unit": full, "summary": {
        "tuple": tup, "pieces": piece_diag["pieces"], "hot": piece_diag["hot"],
        "residual_words": piece_diag["residual_words"],
        "focus": piece_diag["focus"],
        "hot_lines": piece_diag["hot_lines"]},
        "diagnostics": diag, "feedback": fb, "next": next_text,
        "diff": {"pieces": pieces}}


def piece_edit(unit: str, line: int | None = None, replacement: str | None = None,
               end_line: int | None = None, source: str | None = None,
               text: str | None = None, variants: list[str] | None = None,
               compiler: str | None = None, flags: list[str] | None = None,
               post: str = "", suffix: str | None = None, limit: int = 40,
               expand: bool = False) -> dict:
    """Replace one source line span, compile ONE unit, and report what moved.

    `line`/`end_line` are 1-based and inclusive; `replacement` may be several lines (or ""
    to delete).  `variants=` tries several replacements for the same span - one compile
    each, bounded by `limit` - and ranks them by the progress tuple.  Reports the tuple
    delta, the words the edit changed, and which lines are still hot afterwards, so a
    whole-function edit becomes a single-line experiment.
    """
    module, name, full = _resolve(unit)
    base = _base_text(source, text, full)
    diag = {"compiled": 0, "cached": 0, "span": None, "error": "",
            "measurement_note": "-g changes neither .text nor relocations; re-measure "
                                "without -g before install"}
    if base is None:
        diag["error"] = "no body: pass source= or text="
        return {"tool": "piece_edit", "unit": full, "error": diag["error"],
                "diagnostics": diag}
    lines = base.splitlines(keepends=True)
    start = int(line) if line is not None else 1
    if end_line is not None:
        end = int(end_line)
    elif expand:
        end = statement_span([x.rstrip("\n") for x in lines], start)[1]
    else:
        end = start
    if start < 1 or end < start or end > max(1, len(lines)):
        diag["error"] = (f"span {start}-{end} is outside the body "
                         f"({len(lines)} lines)")
        return {"tool": "piece_edit", "unit": full, "error": diag["error"],
                "diagnostics": diag}
    diag["span"] = {"start": start, "end": end,
                    "before": [x.rstrip("\n") for x in lines[start - 1:end]]}
    # A caller that passes variants is asking "which replacement wins", not "also try
    # deleting the span"; only an explicit replacement=None AND no variants means delete.
    attempts = [] if variants else [replacement if replacement is not None else ""]
    attempts += list(variants or [])
    attempts = [a for a in attempts if isinstance(a, str)][:max(1, min(int(limit), 200))]
    retail = M.retail_obj(name, module)
    base_obj = None
    base_tuple = None
    try:
        out0, _stage0 = _build(full, module, name, base, compiler, flags, post, "piece_base")
        if out0.get("built"):
            base_obj = Path(out0["obj"])
            base_tuple = _tuple(base_obj, retail)
    except Exception:  # noqa: BLE001
        base_obj = None
    results = []
    for index, candidate_text in enumerate(attempts):
        new_text = "".join(lines[:start - 1]) + (
            candidate_text + ("\n" if candidate_text and not candidate_text.endswith("\n")
                              else "")) + "".join(lines[end:])
        out, stage = _build(full, module, name, new_text, compiler, flags, post,
                            f"piece_{index}")
        if not out.get("built"):
            results.append({"index": index, "replacement": candidate_text[:200],
                            "built": False,
                            "error": (out.get("error") or "compile failed")[:300]})
            continue
        diag["compiled"] += 0 if out.get("cached") else 1
        diag["cached"] += 1 if out.get("cached") else 0
        obj = Path(out["obj"])
        tup = _tuple(obj, retail)
        delta = ([round(a - b, 4) for a, b in zip(tup, base_tuple)]
                 if base_tuple else None)
        improved = (next((d > 0 for d in delta if d), False) if delta else None)
        records, table_diag = line_table(obj)
        pieces, piece_diag = _pieces(obj, retail, records, new_text.splitlines(), limit=400)
        changed = _changed_words(base_obj, obj, limit=40) if base_obj else []
        results.append({
            "index": index, "replacement": candidate_text[:400], "built": True,
            "source": str(stage.relative_to(ROOT)), "tuple": tup, "delta": delta,
            "improved": improved, "words_changed": len(changed),
            "changed": changed[:20], "hot_lines": piece_diag["hot_lines"],
            "hot": piece_diag["hot"], "line_table": table_diag.get("records"),
        })
    ordered = sorted(results, key=lambda r: (r.get("tuple") or [-1] * 4), reverse=True)
    best = ordered[0] if ordered and ordered[0].get("built") else None
    diag.update({"attempts": len(results), "built": sum(1 for r in results if r.get("built")),
                 "base_tuple": base_tuple})
    return {"tool": "piece_edit", "unit": full,
            # `tuple`/`delta` at the top of the summary are the best variant's, which is what
            # the ranking and the call ledger read from every other compile tool.
            "summary": {"span": diag["span"], "base_tuple": base_tuple,
                        "tuple": best["tuple"] if best else None,
                        "delta": best["delta"] if best else None,
                        "best": {k: best[k] for k in ("tuple", "delta", "improved",
                                                      "replacement", "hot",
                                                      "words_changed") if k in best}
                        if best else None,
                        "variants": len(results)},
            "diagnostics": diag, "feedback": [],
            "next": ("keep the best replacement and re-map the body; a variant that moved "
                     "hot lines off this span is the one to take" if best else
                     "no variant compiled: check the compiler diagnostics"),
            "diff": {"results": ordered}}

def _changed_lines(base: str, new: str) -> list[int]:
    """1-based source lines that differ between two bodies (either side)."""
    import difflib  # noqa: PLC0415
    a, b = base.splitlines(), new.splitlines()
    lines: set[int] = set()
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag == "equal":
            continue
        lines.update(range(i1 + 1, i2 + 1))
        lines.update(range(j1 + 1, j2 + 1))
    return sorted(lines)


def piece_strategies(unit: str, line: int | None = None, end_line: int | None = None,
                     expand: bool = True, source: str | None = None,
                     text: str | None = None, transforms: list[str] | None = None,
                     compiler: str | None = None, flags: list[str] | None = None,
                     post: str = "", suffix: str | None = None,
                     budget: int = 24, slack: int = 1) -> dict:
    """Apply the project's registered source-shape transforms to ONE statement.

    `piece_edit(variants=...)` needs the agent to invent the replacement. This applies the
    registered transforms (declaration order, statement swap, operand/argument order, block
    scope, cast/index shape, chained assignment, unroll, width) to the body and keeps only
    the variants whose edit lands INSIDE the statement's span - so the search is about this
    statement, not the function. One compile per kept variant, bounded by `budget`.

    Declaration order and statement swap are the register levers: MWCC allocates
    registers in declaration order, so they change rD/rA without touching the arithmetic.
    Omit `line` to search the whole body (where those declarations live).
    """
    module, name, full = _resolve(unit)
    base = _base_text(source, text, full)
    diag = {"compiled": 0, "cached": 0, "span": None, "error": "", "in_span": 0,
            "variants": 0, "measurement_note": "-g is not used here; the measured object "
                                              "is the one a build would produce"}
    if base is None:
        diag["error"] = "no body: pass source= or text="
        return {"tool": "piece_strategies", "unit": full, "error": diag["error"],
                "diagnostics": diag}
    lines = base.splitlines()
    if line is None and end_line is None:
        # No span named means "search the whole body": that is where declaration order and
        # statement swap live, and they are the transforms that move registers.
        start, end = 1, max(1, len(lines))
    else:
        start = int(line) if line is not None else 1
        if end_line is not None:
            end = int(end_line)
        elif expand:
            end = statement_span(lines, start)[1]
        else:
            end = start
    if start < 1 or end < start or end > max(1, len(lines)):
        diag["error"] = f"span {start}-{end} is outside the body ({len(lines)} lines)"
        return {"tool": "piece_strategies", "unit": full, "error": diag["error"],
                "diagnostics": diag}
    diag["span"] = {"start": start, "end": end}
    try:
        import shape_mutate as SM  # noqa: PLC0415
    except Exception as exc:  # noqa: BLE001
        return {"tool": "piece_strategies", "unit": full,
                "error": f"shape_mutate unavailable: {type(exc).__name__}: {exc}"}
    wanted = {t.strip() for t in (transforms or []) if t.strip()}
    lo, hi = start - max(0, int(slack)), end + max(0, int(slack))
    seen: set[str] = set()
    kept: list[tuple[str, str, str]] = []
    for tname, fn, _feature in SM.TRANSFORMS:
        if wanted and tname not in wanted:
            continue
        try:
            produced = fn(base, {})
        except Exception:  # noqa: BLE001 - a transform that cannot read this body skips it
            continue
        for label, new_text in produced:
            if not isinstance(new_text, str) or new_text == base:
                continue
            changed = _changed_lines(base, new_text)
            if not changed or changed[0] < lo or changed[-1] > hi:
                diag["variants"] += 1
                continue
            digest = f"{tname}:{label}:{len(new_text)}"
            if new_text in seen:
                continue
            seen.add(new_text)
            kept.append((tname, label, new_text))
            diag["variants"] += 1
    diag["in_span"] = len(kept)
    kept = kept[:max(1, min(int(budget), 120))]
    retail = M.retail_obj(name, module)
    base_tuple = None
    try:
        out0, _ = _build(full, module, name, base, compiler, flags, post, "pstrat_base",
                         debug=False)
        if out0.get("built"):
            diag["compiled"] += 0 if out0.get("cached") else 1
            base_tuple = _tuple(Path(out0["obj"]), retail)
    except Exception:  # noqa: BLE001
        base_tuple = None
    results = []
    for index, (tname, label, new_text) in enumerate(kept):
        out, stage = _build(full, module, name, new_text, compiler, flags, post,
                            f"pstrat_{index}", debug=False)
        if not out.get("built"):
            results.append({"transform": tname, "label": label, "built": False,
                            "error": (out.get("error") or "compile failed")[:300]})
            continue
        diag["compiled"] += 0 if out.get("cached") else 1
        diag["cached"] += 1 if out.get("cached") else 0
        tup = _tuple(Path(out["obj"]), retail)
        delta = ([round(a - b, 4) for a, b in zip(tup, base_tuple)]
                 if base_tuple else None)
        results.append({
            "transform": tname, "label": label, "built": True,
            "source": str(stage.relative_to(ROOT)), "tuple": tup, "delta": delta,
            "improved": next((d > 0 for d in delta if d), False) if delta else None,
            "changed_lines": _changed_lines(base, new_text),
        })
    ordered = sorted(results, key=lambda r: (r.get("tuple") or [-1] * 4), reverse=True)
    best = ordered[0] if ordered and ordered[0].get("built") else None
    diag.update({"base_tuple": base_tuple, "tried": len(results),
                 "built": sum(1 for r in results if r.get("built"))})
    if not kept:
        diag["note"] = ("no registered transform changes only this span; widen it with "
                        "line=/end_line= or use piece_edit(variants=...) for a hand edit")
    return {"tool": "piece_strategies", "unit": full,
            "summary": {"span": diag["span"], "base_tuple": base_tuple,
                        "tuple": best["tuple"] if best else None,
                        "delta": best["delta"] if best else None,
                        "best": ({k: best[k] for k in
                                  ("tuple", "delta", "improved", "transform", "label",
                                   "changed_lines") if k in best} if best else None),
                        "in_span": diag["in_span"], "tried": len(results)},
            "diagnostics": diag, "feedback": [],
            "next": ("take the best transform whose delta is positive; declaration order and "
                     "statement swap are the register levers" if best and best.get("improved")
                     else "no transform inside this span improved the tuple; widen the span "
                          "to the surrounding declarations"),
            "diff": {"results": ordered}}
