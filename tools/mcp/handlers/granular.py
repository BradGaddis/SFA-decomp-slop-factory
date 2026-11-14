#!/usr/bin/env python3
"""Granular diffing with optional feedback, diagnostics and a step-by-step session.

The ladder below `insn_diff`'s instruction text:

  insn_fields   the 32-bit word decoded into fields (opcode/rd/ra/rb/imm/branch)
  block_diff    basic blocks aligned and classified (identical/moved/masked/different)
  cfg_diff      control-flow edges, loop headers, missing/extra edges
  source_diff   token/statement-level source diff (which construct changed)
  symbol_diff   per-symbol table diff (name/type/bind/size/section)
  section_layout_diff  section order/alignment/size/NOBITS layout
  reloc_expr_diff      symbol+addend arithmetic per relocation slot

Every result is an ENVELOPE: summary, diagnostics (coverage and limits), feedback (a lever
per difference, with the project's measured yield), and next.  Feedback is optional and can
be recorded as tool_suggestion rows so tool_effect measures whether the advice paid.

ONE UNIT ONLY.  An object path skips compiling; otherwise exactly one translation unit is
compiled through prepare_candidate.  No build_tree/configure/ninja/link/install, ever.
"""
from __future__ import annotations

import difflib
import hashlib
import json
import re
import shutil
import time
from pathlib import Path

import body_report as BR
import match as M
import paths

ROOT = paths.ROOT


# --------------------------------------------------------------------------- object access

def _resolve(unit: str):
    from paths import resolve_unit  # noqa: PLC0415
    r = resolve_unit(unit)
    return r["module"], r["unit"], f"{r['module']}:{r['unit']}"


def _recipe(module: str, name: str, compiler, flags):
    if compiler and flags:
        return compiler, list(flags)
    try:
        from handlers.lanes import resolve_recipe  # noqa: PLC0415
        c, f = resolve_recipe(module, name)
        return compiler or c, list(flags or f)
    except Exception:  # noqa: BLE001
        return compiler or "GC/2.6", list(flags or ["-O4,p"])


def _base_text(source, text, full):
    if text:
        return text
    if source:
        try:
            return paths.input_path(source).read_text(errors="replace")
        except (OSError, ValueError):
            # A path outside the project (or a missing file) is a bad argument, not a crash:
            # paths.input_path raises ValueError for it and the caller must get the same
            # "no body" refusal every other missing-input path returns.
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


def _stage(text, module, name, tag, suffix=None):
    ext = M.stage_suffix(module, name, text, suffix)
    d = ROOT / "scratch" / "granular" / module
    d.mkdir(parents=True, exist_ok=True)
    h = hashlib.sha1(text.encode()).hexdigest()[:10]
    p = d / f"{name}.{tag}.{h}{ext}"
    if not p.is_file() or p.read_text(errors="replace") != text:
        p.write_text(text)
    return p


def _objects(unit: str, source=None, text=None, object=None, compiler=None,
             flags=None, post="", suffix=None) -> tuple:
    """(obj, retail, tuple, diagnostics) for one unit.  One compile at most."""
    module, name, full = _resolve(unit)
    retail = M.retail_obj(name, module)
    diag = {"compiled": False, "object": None, "retail": str(retail), "error": ""}
    if object:
        try:
            obj = paths.input_path(object)
        except Exception as exc:  # noqa: BLE001
            diag["error"] = f"object unreadable: {type(exc).__name__}: {exc}"
            return None, retail, None, diag
    else:
        base = _base_text(source, text, full)
        if base is None:
            diag["error"] = "no body: pass source=, text= or object="
            return None, retail, None, diag
        comp, fl = _recipe(module, name, compiler, flags if flags is not None else None)
        stage = _stage(base, module, name, "diff", suffix)
        try:
            from handlers.lanes import prepare_candidate  # noqa: PLC0415
            out = prepare_candidate(full, str(stage), comp, fl, post or "")
        except Exception as exc:  # noqa: BLE001
            diag["error"] = f"{type(exc).__name__}: {exc}"[:400]
            return None, retail, None, diag
        if not out.get("built"):
            diag["error"] = (out.get("error") or "compile failed")[:400]
            return None, retail, None, diag
        obj = Path(out["obj"])
        # prepare_candidate is content-addressed: an identical body already measured returns
        # the stored object without compiling.  Saying "compiled" for that was a false claim
        # in the one diagnostic a caller uses to know how much work a diff cost.
        cached = bool(out.get("cached"))
        diag.update({"compiled": not cached, "cached": cached, "object": str(obj),
                     "compiler": comp, "flags": fl,
                     "source": str(stage.relative_to(ROOT))})
    try:
        m = BR.metrics(obj, retail)
    except Exception as exc:  # noqa: BLE001
        diag["error"] = f"metrics: {type(exc).__name__}: {exc}"
        return obj, retail, None, diag
    tup = [1 if m["size_equal"] else 0, 1 if m["multiset_equal"] else 0,
           m["seq_exact"], m["folded_exact"]]
    return obj, retail, tup, diag


def _words(obj: Path, retail: Path) -> tuple:
    a = (M.section_bytes(obj) or {}).get(".text", b"")
    b = (M.section_bytes(retail) or {}).get(".text", b"")
    return a, b


def _texts(obj: Path) -> list[str]:
    try:
        import insn_diff  # noqa: PLC0415
        return list(insn_diff.instructions(obj))
    except Exception:  # noqa: BLE001
        return []


# --------------------------------------------------------------------------- feedback

_LEVER = {
    "opcode": "source rewrite (semantic)", "rd": "prologue_move/reg_subobj",
    "ra": "reg_subobj", "rb": "reg_split", "imm": "addr_form_pre/base_mat",
    "branch": "branch_split/dead_branch_insert", "symbol": "reloc_offset_alias",
    "addend": "reloc_offset_alias", "type": "ins_word/lwz_addr", "size": "array_size",
    "align": "lcf_align/align16", "bind": "fix_cpp_linkage", "missing": "add declaration",
}


def _feedback(unit: str, classes: list[tuple], feedback: str, history: bool,
              record: bool, tool: str, limit: int = 8) -> list[dict]:
    if feedback == "none" or not classes:
        return []
    try:
        from handlers.prior import fix_index  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        fix_index = None
    try:
        from handlers.efficacy import suggestion_add  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        suggestion_add = None
    out = []
    n = 5 if feedback == "brief" else max(1, min(int(limit), 40))
    for cls, count, where in classes[:n]:
        klass = {"rd": "register-home", "ra": "register-home", "rb": "register-home",
                 "imm": "displacement", "opcode": "semantic", "branch": "branch-shape",
                 "size": "size", "symbol": "relocation", "addend": "relocation",
                 "align": "layout"}.get(cls, cls)
        levers = [_LEVER.get(cls, "inspect")]
        gain = count
        if fix_index:
            try:
                fi = fix_index(klass, limit=5)
                fx = [f["fixer"] for f in (fi.get("fixers") or [])]
                if fx:
                    levers = fx[:3]
                gain = max(gain, sum(int(f.get("closed_units") or 0)
                                     for f in (fi.get("fixers") or [])))
            except Exception:  # noqa: BLE001
                pass
        item = {"class": cls, "residual_class": klass, "where": where[:4] if isinstance(where, list) else where,
                "count": count, "lever": levers[0], "levers": levers,
                "expected_gain": gain, "cost": 1}
        if history:
            item["history"] = "fix_index" if fix_index else "unavailable"
        if record and suggestion_add:
            try:
                s = suggestion_add(tool, unit, f"{cls}:{levers[0]}",
                                   {"where": item["where"], "count": count},
                                   gain, 1)
                item["suggestion_id"] = s.get("suggestion_id")
            except Exception:  # noqa: BLE001
                pass
        out.append(item)
    return out


def _envelope(tool: str, unit: str, summary: dict, diagnostics: dict,
              feedback: list, next_text: str, diff: dict) -> dict:
    return {"tool": tool, "unit": unit, "summary": summary,
            "diagnostics": diagnostics, "feedback": feedback, "next": next_text,
            "diff": diff}


# --------------------------------------------------------------------------- insn fields

def _raw_fields(w: int) -> dict:
    return {"opcode": w >> 26, "rd": (w >> 21) & 31, "ra": (w >> 16) & 31,
            "rb": (w >> 11) & 31, "imm16": w & 0xffff, "li": w & 0x03fffffc,
            "aa": (w >> 1) & 1, "lk": w & 1}


_BRANCH_OPCODES = {16, 17, 18, 19}


def _field_class(a: dict, b: dict) -> str:
    if a["opcode"] != b["opcode"]:
        return "branch" if a["opcode"] in _BRANCH_OPCODES or b["opcode"] in _BRANCH_OPCODES \
            else "opcode"
    for key in ("rd", "ra", "rb"):
        if a[key] != b[key]:
            return key
    if a["imm16"] != b["imm16"] or a["li"] != b["li"]:
        return "branch" if a["opcode"] in _BRANCH_OPCODES else "imm"
    return "other"


def insn_fields(unit: str, source: str | None = None, text: str | None = None,
                object: str | None = None, compiler: str | None = None,
                flags: list[str] | None = None, post: str = "", suffix: str | None = None,
                feedback: str = "brief", history: bool = False, record: bool = False,
                limit: int = 40, max_items: int = 200) -> dict:
    """Field-level instruction diff: opcode / rd / ra / rb / immediate / branch.

    Turns "word 38 differs" into "rD is r30 vs r31" or "displacement 0x10 vs 0x14", with a
    confusion matrix and optional lever feedback.  ONE compile (or pass object=).
    """
    obj, retail, tup, diag = _objects(unit, source, text, object, compiler, flags,
                                      post, suffix)
    if obj is None:
        return {"tool": "insn_fields", "unit": _resolve(unit)[2], "error": diag["error"],
                "diagnostics": diag}
    a, b = _words(obj, retail)
    n = min(len(a), len(b)) // 4
    texts_a, texts_b = _texts(obj), _texts(retail)
    cls_count: dict[str, int] = {}
    rows = []
    for i in range(n):
        wa = int.from_bytes(a[i * 4:i * 4 + 4], "big")
        wb = int.from_bytes(b[i * 4:i * 4 + 4], "big")
        if wa == wb:
            continue
        cls = _field_class(_raw_fields(wa), _raw_fields(wb))
        cls_count[cls] = cls_count.get(cls, 0) + 1
        if len(rows) < max(1, min(int(max_items), 2000)):
            rows.append({"off": f"0x{i * 4:X}", "class": cls,
                         "retail": texts_b[i] if i < len(texts_b) else "",
                         "candidate": texts_a[i] if i < len(texts_a) else "",
                         "retail_word": f"{wb:08X}", "cand_word": f"{wa:08X}",
                         "fields": {k: [v, _raw_fields(wb)[k]]
                                    for k, v in _raw_fields(wa).items()
                                    if v != _raw_fields(wb)[k]}})
    classes = [(k, v, [r["off"] for r in rows if r["class"] == k])
               for k, v in sorted(cls_count.items(), key=lambda kv: -kv[1])]
    fb = _feedback(_resolve(unit)[2], classes, feedback, history, record, "insn_fields")
    truncated = len(rows) >= max(1, min(int(max_items), 2000)) and sum(cls_count.values()) > len(rows)
    diag.update({"words": n, "differing": sum(cls_count.values()),
                 "decoded": "raw-word decoder", "size_delta_words": (len(a) - len(b)) // 4,
                 "truncated": truncated, "remaining": max(0, sum(cls_count.values()) - len(rows))})
    return _envelope("insn_fields", _resolve(unit)[2],
                     {"tuple": tup, "by_class": cls_count, "differences": len(rows)},
                     diag, fb,
                     "a single field class on most words is one lever, not N edits",
                     {"rows": rows})


# --------------------------------------------------------------------------- blocks / cfg

def _branch_target(w: int) -> tuple[int | None, bool, bool]:
    """(target byte offset, is_link, is_absolute) for a b/bc encoding."""
    if (w >> 26) not in (16, 17, 18):
        return None, False, False
    li = w & 0x03fffffc
    if li & 0x02000000:
        li -= 0x04000000
    aa = bool((w >> 1) & 1)
    lk = bool(w & 1)
    return li, lk, aa


def _is_terminator(text: str) -> bool:
    m = (text or "").split(" ", 1)[0].lower()
    return m in ("b", "bc", "bclr", "bctr", "blr", "rfi", "trap", "tw", "td", "sc")


def _blocks(words: bytes, texts: list[str]) -> list[dict]:
    total = len(words) // 4
    starts = {0}
    for i in range(total):
        w = int.from_bytes(words[i * 4:i * 4 + 4], "big")
        target, _lk, abs_ = _branch_target(w)
        if target is not None:
            off = target if abs_ else i * 4 + target
            if off % 4 == 0 and 0 <= off // 4 < total:
                starts.add(off // 4)
        if _is_terminator(texts[i] if i < len(texts) else ""):
            if i + 1 < total:
                starts.add(i + 1)
    order = sorted(starts)
    blocks = []
    for k, s in enumerate(order):
        e = order[k + 1] if k + 1 < len(order) else total
        if e <= s:
            continue
        blocks.append({"start": s, "end": e,
                       "off": f"0x{s * 4:X}",
                       "sig": tuple((texts[i] if i < len(texts) else "") for i in range(s, e))})
    return blocks


def _mask(text: str) -> str:
    return re.sub(r"\br\d+\b", "rN", text or "")


def _count_block(counter: dict, cls: str, n: int = 1) -> None:
    counter[cls] = counter.get(cls, 0) + n


def _block_row(cls: str, a: dict | None, b: dict | None) -> dict:
    return {"class": cls,
            "cand_off": a["off"] if a is not None else None,
            "retail_off": b["off"] if b is not None else None,
            "cand_words": len(a["sig"]) if a is not None else 0,
            "retail_words": len(b["sig"]) if b is not None else 0}


def block_diff(unit: str, source: str | None = None, text: str | None = None,
               object: str | None = None, compiler: str | None = None,
               flags: list[str] | None = None, post: str = "", suffix: str | None = None,
               feedback: str = "brief", history: bool = False, record: bool = False,
               limit: int = 40, src: str | None = None) -> dict:
    """Align basic blocks and classify identical / moved / register-masked / different.

    `src` is accepted as an alias of `source` (defect #1083): the dispatcher drops unknown
    keyword names, so a caller who spelled it `src` measured the tool's fallback body - a
    cached source from a previous lane - and had no way to notice that the tuple described
    a different file than the one it passed.
    """
    source = source or src
    obj, retail, tup, diag = _objects(unit, source, text, object, compiler, flags, post, suffix)
    if obj is None:
        return {"tool": "block_diff", "unit": _resolve(unit)[2], "error": diag["error"],
                "diagnostics": diag}
    a, b = _words(obj, retail)
    ta, tb = _texts(obj), _texts(retail)
    ba, bb = _blocks(a, ta), _blocks(b, tb)
    sig_a = [x["sig"] for x in ba]
    sig_b = [x["sig"] for x in bb]
    sm = difflib.SequenceMatcher(None, [tuple(map(_mask, s)) for s in sig_a],
                                 [tuple(map(_mask, s)) for s in sig_b], autojunk=False)
    cls_count: dict[str, int] = {}
    all_rows: list[dict] = []
    cap = max(1, min(int(limit), 500))
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            cls = "identical"
        elif tag == "replace" and (i2 - i1) == (j2 - j1) and all(
                tuple(map(_mask, sig_a[i1 + k])) == tuple(map(_mask, sig_b[j1 + k]))
                for k in range(i2 - i1)):
            cls = "register-masked"
        elif tag == "insert" or tag == "delete":
            cls = "moved/extra"
        else:
            cls = "different"
        # A replace block can span DIFFERENT numbers of blocks on the two sides. Walking
        # max(i2-i1, j2-j1) then paired the surplus left-hand blocks with blocks that belong
        # to the NEXT opcode: the same candidate offset appeared twice in the rows and the
        # running word delta reached +373 where the true delta was +4 (lane164 #457). Only
        # min(...) blocks are a pairing; each leftover is a one-sided block.
        paired = min(i2 - i1, j2 - j1)
        for k in range(paired):
            ai, bi = i1 + k, j1 + k
            _count_block(cls_count, cls)
            all_rows.append(_block_row(cls, ba[ai], bb[bi]))
        for k in range(paired, i2 - i1):        # candidate-only blocks
            _count_block(cls_count, "moved/extra")
            all_rows.append(_block_row("moved/extra", ba[i1 + k], None))
        for k in range(paired, j2 - j1):        # retail-only blocks
            _count_block(cls_count, "moved/extra")
            all_rows.append(_block_row("moved/extra", None, bb[j1 + k]))
    rows = all_rows[:cap]
    classes = [(k, v, [r["cand_off"] if r["cand_off"] is not None else r["retail_off"]
                       for r in rows if r["class"] == k])
               for k, v in sorted(cls_count.items(), key=lambda kv: -kv[1])]
    fb = _feedback(_resolve(unit)[2], classes, feedback, history, record, "block_diff")
    diag.update({"cand_blocks": len(ba), "retail_blocks": len(bb),
                 "aligned": sum(v for k, v in cls_count.items()
                                if k in ("identical", "register-masked")),
                 "ambiguous": cls_count.get("different", 0),
                 # `truncated` used to be `len(rows) >= cap`, which is false when the row list
                 # stopped for another reason and true only at exactly the cap; compare the
                 # number of blocks examined instead (lane164 #457).
                 "truncated": len(all_rows) > len(rows),
                 "blocks_examined": len(all_rows)})
    return _envelope("block_diff", _resolve(unit)[2],
                     {"tuple": tup, "by_class": cls_count, "blocks": len(rows)},
                     diag, fb,
                     "a register-masked or moved block is an ordering lever, not a source edit",
                     {"rows": rows})


def cfg_diff(unit: str, source: str | None = None, text: str | None = None,
             object: str | None = None, compiler: str | None = None,
             flags: list[str] | None = None, post: str = "", suffix: str | None = None,
             feedback: str = "brief", history: bool = False, record: bool = False,
             src: str | None = None) -> dict:
    """Control-flow edge diff: successors, conditional fallthrough, back edges (loops).

    `src` is an alias of `source` here for the same reason as block_diff (defect #1083).
    """
    source = source or src
    obj, retail, tup, diag = _objects(unit, source, text, object, compiler, flags, post, suffix)
    if obj is None:
        return {"tool": "cfg_diff", "unit": _resolve(unit)[2], "error": diag["error"],
                "diagnostics": diag}
    def edges(words: bytes, texts: list[str]) -> set:
        total = len(words) // 4
        out = set()
        for i in range(total):
            w = int.from_bytes(words[i * 4:i * 4 + 4], "big")
            text = (texts[i] if i < len(texts) else "")
            mn = text.split(" ", 1)[0].lower()
            target, _lk, abs_ = _branch_target(w)
            if target is not None:
                off = target if abs_ else i * 4 + target
                if off % 4 == 0:
                    out.add((i * 4, off, "branch" if mn in ("b", "bc") else mn))
            if mn in ("bc", "bclr", "bctr") and mn != "bclr" and i + 1 < total:
                out.add((i * 4, (i + 1) * 4, "fallthrough"))
        return out
    a, b = _words(obj, retail)
    ea, eb = edges(a, _texts(obj)), edges(b, _texts(retail))
    missing = sorted(eb - ea)
    extra = sorted(ea - eb)
    back = sorted(e for e in eb if e[1] <= e[0])
    cls_count = {"missing-edge": len(missing), "extra-edge": len(extra),
                 "matched": len(ea & eb), "back-edge": len(back)}
    classes = [("branch", len(missing) + len(extra),
                [f"0x{s:X}->0x{t:X}" for s, t, _ in (missing + extra)[:4]])]
    fb = _feedback(_resolve(unit)[2], classes, feedback, history, record, "cfg_diff")
    diag.update({"cand_edges": len(ea), "retail_edges": len(eb),
                 "ambiguous": len(missing) + len(extra)})
    return _envelope("cfg_diff", _resolve(unit)[2],
                     {"tuple": tup, "by_class": cls_count},
                     diag, fb,
                     "one missing edge with a matching back edge is a loop/branch shape",
                     {"missing": [f"0x{s:X}->0x{t:X}:{k}" for s, t, k in missing[:40]],
                      "extra": [f"0x{s:X}->0x{t:X}:{k}" for s, t, k in extra[:40]],
                      "back_edges": [f"0x{s:X}->0x{t:X}" for s, t, _ in back[:20]]})


# --------------------------------------------------------------------------- source

_TOKEN = re.compile(r"[A-Za-z_]\w*|\d[\w.]*|->|<<|>>|&&|\|\||[=!<>]=|[-+*/%&|^]=|[{}()\[\];,.]|\S")
_KEYWORDS = {"if", "else", "for", "while", "do", "switch", "case", "default", "return",
             "break", "continue", "goto", "sizeof", "typedef", "struct", "union", "enum",
             "static", "const", "volatile", "extern", "inline", "signed", "unsigned"}


def _norm_tokens(text: str) -> list[str]:
    t = re.sub(r"/\*.*?\*/", " ", text or "", flags=re.S)
    t = re.sub(r"//[^\n]*", " ", t)
    return _TOKEN.findall(t)


def source_diff(a: str | None = None, b: str | None = None, text: str | None = None,
                base_text: str | None = None, feedback: str = "brief",
                limit: int = 40) -> dict:
    """Structural source diff: which construct changed, not which line.

    Compares two bodies token-by-token, and labels each hunk by construct (declaration,
    condition, loop, call, assignment, return).  Compile-free.
    """
    left = text if text is not None else a
    right = b if b is not None else base_text
    if left is None or right is None:
        return {"tool": "source_diff", "error": "pass both bodies (a= and b=, or text= and base_text=)"}
    ta, tb = _norm_tokens(left), _norm_tokens(right)
    sm = difflib.SequenceMatcher(None, ta, tb, autojunk=False)
    hunks = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        removed, added = ta[i1:i2], tb[j1:j2]
        joined = " ".join(added or removed)
        if joined in _KEYWORDS or any(k in added for k in ("if", "for", "while", "switch")):
            construct = "control-flow"
        elif "(" in joined and ")" in joined and "=" not in joined:
            construct = "call"
        elif "=" in joined:
            construct = "assignment"
        elif "return" in joined:
            construct = "return"
        else:
            construct = "declaration/expression"
        hunks.append({"construct": construct, "removed": removed[:24],
                      "added": added[:24], "tag": tag})
    classes = [(h["construct"], 1, h["added"][:4] or h["removed"][:4]) for h in hunks]
    fb = _feedback("", classes, feedback, False, False, "source_diff")
    return _envelope("source_diff", "",
                     {"tokens": [len(ta), len(tb)], "hunks": len(hunks)},
                     {"tokens_a": len(ta), "tokens_b": len(tb), "truncated": len(hunks) > limit},
                     fb, "a construct change (order/operator) is a shape lever", {"hunks": hunks[:limit]})


# --------------------------------------------------------------------------- symbol/section

def _readelf(args: list[str]) -> str:
    try:
        return M.run([str(M.BIN / "powerpc-eabi-readelf"), *args]).stdout
    except Exception:  # noqa: BLE001
        return ""


def _symbols(obj: Path) -> dict[str, dict]:
    out = {}
    for line in _readelf(["-sW", str(obj)]).splitlines():
        parts = line.split()
        if len(parts) < 8 or not parts[0].endswith(":"):
            continue
        try:
            value, size, typ, bind, vis, ndx, name = (parts[1], int(parts[2], 0),
                                                       parts[3], parts[4], parts[5],
                                                       parts[6], parts[7])
        except (ValueError, IndexError):
            continue
        if name.startswith("$") or name == "":
            continue
        out[name] = {"value": value, "size": size, "type": typ, "bind": bind,
                     "vis": vis, "ndx": ndx}
    return out


def symbol_diff(unit: str, source: str | None = None, text: str | None = None,
                object: str | None = None, compiler: str | None = None,
                flags: list[str] | None = None, post: str = "", suffix: str | None = None,
                feedback: str = "brief", history: bool = False, record: bool = False,
                limit: int = 40) -> dict:
    """Per-symbol table diff: missing/extra/type/size/bind/section, not just a count."""
    obj, retail, tup, diag = _objects(unit, source, text, object, compiler, flags, post, suffix)
    if obj is None:
        return {"tool": "symbol_diff", "unit": _resolve(unit)[2], "error": diag["error"],
                "diagnostics": diag}
    a, b = _symbols(obj), _symbols(retail)
    missing = sorted(set(b) - set(a))
    extra = sorted(set(a) - set(b))
    changed = []
    for name in sorted(set(a) & set(b)):
        for key in ("type", "size", "bind", "ndx", "vis"):
            if a[name][key] != b[name][key]:
                changed.append({"symbol": name, "field": key,
                                "cand": a[name][key], "retail": b[name][key]})
    cls_count = {"missing": len(missing), "extra": len(extra),
                 "changed": len(changed)}
    classes = [("missing", len(missing), missing[:4]), ("extra", len(extra), extra[:4]),
               ("bind", sum(1 for c in changed if c["field"] == "bind"),
                [c["symbol"] for c in changed if c["field"] == "bind"][:4]),
               ("size", sum(1 for c in changed if c["field"] == "size"),
                [c["symbol"] for c in changed if c["field"] == "size"][:4])]
    fb = _feedback(_resolve(unit)[2], [c for c in classes if c[1]], feedback,
                   history, record, "symbol_diff")
    diag.update({"cand_symbols": len(a), "retail_symbols": len(b),
                 "ambiguous": len(changed)})
    return _envelope("symbol_diff", _resolve(unit)[2],
                     {"tuple": tup, "by_class": cls_count}, diag, fb,
                     "a missing exported name is a linkage / extern \"C\" fix, not a body edit",
                     {"missing": missing[:limit], "extra": extra[:limit],
                      "changed": changed[:limit]})


def _sections(obj: Path) -> list[dict]:
    out = []
    for line in _readelf(["-SW", str(obj)]).splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+"
                     r"([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+(\S*)", line)
        if not m:
            continue
        idx, name, typ, addr, off, size, align, flags = m.groups()
        if "A" not in flags:
            continue
        out.append({"idx": int(idx), "name": name, "type": typ, "addr": int(addr, 16),
                    "off": int(off, 16), "size": int(size, 16),
                    "align": int(align, 16), "flags": flags})
    return out


def section_layout_diff(unit: str, source: str | None = None, text: str | None = None,
                        object: str | None = None, compiler: str | None = None,
                        flags: list[str] | None = None, post: str = "", suffix: str | None = None,
                        feedback: str = "brief", history: bool = False,
                        record: bool = False) -> dict:
    """Section order/type/size/alignment/NOBITS diff for the allocatable sections."""
    obj, retail, tup, diag = _objects(unit, source, text, object, compiler, flags, post, suffix)
    if obj is None:
        return {"tool": "section_layout_diff", "unit": _resolve(unit)[2],
                "error": diag["error"], "diagnostics": diag}
    a, b = _sections(obj), _sections(retail)
    ma = {s["name"]: s for s in a}
    mb = {s["name"]: s for s in b}
    rows = []
    for name in sorted(set(ma) | set(mb)):
        ca, cb = ma.get(name), mb.get(name)
        if ca is None or cb is None:
            rows.append({"section": name, "class": "missing" if ca is None else "extra",
                         "cand": ca, "retail": cb})
            continue
        for field in ("type", "size", "align"):
            if ca[field] != cb[field]:
                rows.append({"section": name, "class": field,
                             "cand": ca[field], "retail": cb[field]})
    cls_count: dict[str, int] = {}
    for r in rows:
        cls_count[r["class"]] = cls_count.get(r["class"], 0) + 1
    classes = [(k, v, [r["section"] for r in rows if r["class"] == k])
               for k, v in sorted(cls_count.items(), key=lambda kv: -kv[1])]
    fb = _feedback(_resolve(unit)[2], classes, feedback, history, record,
                   "section_layout_diff")
    diag.update({"cand_sections": len(a), "retail_sections": len(b)})
    return _envelope("section_layout_diff", _resolve(unit)[2],
                     {"tuple": tup, "by_class": cls_count}, diag, fb,
                     "a NOBITS size is a symbol layout; an align delta is a declaration",
                     {"rows": rows[:80]})


def reloc_expr_diff(unit: str, source: str | None = None, text: str | None = None,
                    object: str | None = None, compiler: str | None = None,
                    flags: list[str] | None = None, post: str = "", suffix: str | None = None,
                    feedback: str = "brief", history: bool = False,
                    record: bool = False, limit: int = 60) -> dict:
    """Relocation arithmetic diff: symbol vs addend vs type, per slot."""
    obj, retail, tup, diag = _objects(unit, source, text, object, compiler, flags, post, suffix)
    if obj is None:
        return {"tool": "reloc_expr_diff", "unit": _resolve(unit)[2],
                "error": diag["error"], "diagnostics": diag}
    ra = M.relocations(obj)
    rb = M.relocations(retail)

    def split(line: str) -> tuple[str, str, str]:
        p = line.split()
        sym = p[2] if len(p) > 2 else ""
        add = ""
        if "+" in sym:
            sym, add = sym.split("+", 1)
            add = "+" + add
        return (p[0] if p else "", p[1] if len(p) > 1 else "", f"{sym}{add}")

    rows = []
    for sec in sorted(set(ra) | set(rb)):
        a = {split(x)[0]: split(x) for x in ra.get(sec, [])}
        b = {split(x)[0]: split(x) for x in rb.get(sec, [])}
        for off in sorted(set(a) | set(b)):
            ca, cb = a.get(off), b.get(off)
            if ca == cb:
                continue
            if ca and cb and ca[1] != cb[1]:
                cls = "type"
            elif ca and cb and ca[2] != cb[2]:
                sym_a, _, add_a = ca[2].partition("+")
                sym_b, _, add_b = cb[2].partition("+")
                cls = "symbol" if sym_a != sym_b else "addend"
            else:
                cls = "missing" if ca is None else "extra"
            rows.append({"section": sec, "off": off, "class": cls,
                         "cand": ca[2] if ca else "", "retail": cb[2] if cb else ""})
    cls_count: dict[str, int] = {}
    for r in rows:
        cls_count[r["class"]] = cls_count.get(r["class"], 0) + 1
    classes = [(k, v, [f"{r['section']}@{r['off']}" for r in rows if r["class"] == k])
               for k, v in sorted(cls_count.items(), key=lambda kv: -kv[1])]
    fb = _feedback(_resolve(unit)[2], classes, feedback, history, record, "reloc_expr_diff")
    diag.update({"cand_relocs": sum(len(v) for v in ra.values()),
                 "retail_relocs": sum(len(v) for v in rb.values()),
                 "ambiguous": len(rows)})
    return _envelope("reloc_expr_diff", _resolve(unit)[2],
                     {"tuple": tup, "by_class": cls_count, "diffs": len(rows)},
                     diag, fb,
                     "same symbol with a shifted addend is offset arithmetic; a different "
                     "symbol is a naming/linkage fix", {"rows": rows[:limit]})


# --------------------------------------------------------------------------- session

_LEVELS = {"fields": insn_fields, "blocks": block_diff, "cfg": cfg_diff,
           "symbols": symbol_diff, "sections": section_layout_diff,
           "relocs": reloc_expr_diff}


def _session_get(con, session_id: int):
    con.row_factory = __import__("sqlite3").Row
    return con.execute("SELECT * FROM diff_session WHERE id=?", (int(session_id),)).fetchone()


def _diff_level(level: str, unit: str, obj: str, feedback: str, record: bool,
                history: bool = False) -> dict:
    fn = _LEVELS.get(level)
    if fn is None:
        return {"tool": level, "error": f"unknown level {level!r}; use {sorted(_LEVELS)}"}
    return fn(unit, object=obj, feedback=feedback, record=record, history=history)


def diff_session_start(unit: str, source: str | None = None, text: str | None = None,
                       compiler: str | None = None, flags: list[str] | None = None,
                       post: str = "", suffix: str | None = None, level: str = "fields",
                       feedback: str = "brief") -> dict:
    """Compile ONE body, store it, and return the initial granular diff for a session."""
    module, name, full = _resolve(unit)
    obj, retail, tup, diag = _objects(unit, source, text, None, compiler, flags, post, suffix)
    if obj is None:
        return {"tool": "diff_session_start", "unit": full, "error": diag["error"],
                "diagnostics": diag}
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        con.row_factory = __import__("sqlite3").Row
        now = time.time()
        cur = con.execute(
            "INSERT INTO diff_session(ts, updated, unit, level, base_obj, base_tuple, "
            "base_source, current_obj, current_tuple) VALUES (?,?,?,?,?,?,?,?,?)",
            (now, now, full, level, str(obj), json.dumps(tup), diag.get("source"),
             str(obj), json.dumps(tup)))
        con.commit()
        sid = cur.lastrowid
        # The compiled object lives in a lane temp dir that is pruned; copy it under the
        # session so a later step can diff against a durable base.
        sdir = ROOT / "scratch" / "granular" / "sessions" / str(sid)
        sdir.mkdir(parents=True, exist_ok=True)
        stable = sdir / "base.o"
        try:
            shutil.copy2(obj, stable)
        except OSError:
            stable = obj
        con.execute("UPDATE diff_session SET base_obj=?, current_obj=? WHERE id=?",
                    (str(stable), str(stable), sid))
        con.execute(
            "INSERT INTO diff_step(session_id, ts, step, obj, tuple, delta, summary, "
            "diagnostics) VALUES (?,?,?,?,?,?,?,?)",
            (sid, now, 0, str(stable), json.dumps(tup), json.dumps([0, 0, 0, 0]),
             json.dumps({"initial": True}), json.dumps(diag)))
        con.commit()
    finally:
        con.close()
    first = _diff_level(level, full, str(stable), feedback, False)
    return {"tool": "diff_session_start", "session_id": sid, "unit": full, "level": level,
            "tuple": tup, "diagnostics": {**(first.get("diagnostics") or {}), **diag},
            "feedback": first.get("feedback") or [], "summary": first.get("summary"),
            "next": "edit, then diff_session_step(session_id, source=...); each step is one compile"}


def diff_session_step(session_id: int, source: str | None = None, text: str | None = None,
                      compiler: str | None = None, flags: list[str] | None = None,
                      post: str = "", suffix: str | None = None,
                      feedback: str = "brief", record: bool = False) -> dict:
    """Compile ONE new body, record the step, and return the delta against the last step."""
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        row = _session_get(con, session_id)
    finally:
        con.close()
    if row is None:
        return {"tool": "diff_session_step", "error": f"no session {session_id}"}
    if row["ended"]:
        return {"tool": "diff_session_step", "error": "session already ended"}
    unit, level = row["unit"], row["level"]
    prev = json.loads(row["current_tuple"] or "[]")
    obj, _retail, tup, diag = _objects(unit, source, text, None, compiler, flags, post, suffix)
    if obj is None:
        return {"tool": "diff_session_step", "session_id": session_id, "error": diag["error"],
                "diagnostics": diag}
    delta = [(a or 0) - (b or 0) for a, b in zip(tup, prev)] if len(prev) == 4 else None
    con = db.connect()
    try:
        con.row_factory = __import__("sqlite3").Row
        step = con.execute("SELECT COALESCE(MAX(step),0)+1 FROM diff_step WHERE session_id=?",
                           (int(session_id),)).fetchone()[0]
        now = time.time()
        sdir = ROOT / "scratch" / "granular" / "sessions" / str(int(session_id))
        sdir.mkdir(parents=True, exist_ok=True)
        stable = sdir / f"step{step}.o"
        try:
            shutil.copy2(obj, stable)
        except OSError:
            stable = obj
        con.execute("UPDATE diff_session SET updated=?, current_obj=?, current_tuple=? "
                    "WHERE id=?", (now, str(stable), json.dumps(tup), int(session_id)))
        con.execute(
            "INSERT INTO diff_step(session_id, ts, step, obj, tuple, delta, summary, "
            "diagnostics) VALUES (?,?,?,?,?,?,?,?)",
            (int(session_id), now, step, str(stable), json.dumps(tup),
             json.dumps(delta), json.dumps({"delta": delta}), json.dumps(diag)))
        con.commit()
        obj = stable
    finally:
        con.close()
    d = _diff_level(level, unit, str(obj), feedback, record)
    improved = bool(delta and next((x > 0 for x in delta if x), False))
    return {"tool": "diff_session_step", "session_id": session_id, "step": step,
            "tuple": tup, "delta": delta, "improved": improved,
            "diagnostics": {**(d.get("diagnostics") or {}), **diag},
            "feedback": d.get("feedback") or [], "summary": d.get("summary"),
            "next": ("improved: keep the body and take the next lever" if improved
                     else "no improvement: use the diagnostics to change the construct")}


def diff_session_status(session_id: int) -> dict:
    """Steps, base/current tuple, best tuple and body for a session."""
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        con.row_factory = __import__("sqlite3").Row
        row = _session_get(con, session_id)
        if row is None:
            return {"error": f"no session {session_id}"}
        steps = [dict(r) for r in con.execute(
            "SELECT step, ts, obj, tuple, delta, summary, diagnostics FROM diff_step "
            "WHERE session_id=? ORDER BY step", (int(session_id),))]
        # The columns are JSON text; a caller comparing tuples should not have to parse the
        # session's own storage format.
        for entry in steps:
            for key in ("tuple", "delta", "summary", "diagnostics"):
                if isinstance(entry.get(key), str):
                    try:
                        entry[key] = json.loads(entry[key])
                    except (TypeError, ValueError):
                        pass
    finally:
        con.close()
    best = None
    for s in steps:
        tup = s.get("tuple")
        try:
            t = tuple(tup if isinstance(tup, (list, tuple)) else json.loads(tup or "[]"))
        except (TypeError, ValueError):
            continue
        if len(t) == 4 and (best is None or t > best[0]):
            best = (t, s)
    return {"session_id": int(session_id), "unit": row["unit"], "level": row["level"],
            "ended": bool(row["ended"]), "steps": len(steps),
            "base_tuple": json.loads(row["base_tuple"] or "[]"),
            "current_tuple": json.loads(row["current_tuple"] or "[]"),
            "best": {"tuple": list(best[0]), "step": best[1]["step"],
                     "obj": best[1]["obj"]} if best else None,
            "trail": steps}


def diff_session_end(session_id: int) -> dict:
    """Close a session; returns the best step so the body can be kept."""
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        con.row_factory = __import__("sqlite3").Row
        row = _session_get(con, session_id)
        if row is None:
            return {"error": f"no session {session_id}"}
        con.execute("UPDATE diff_session SET ended=? WHERE id=?", (time.time(), int(session_id)))
        con.commit()
    finally:
        con.close()
    return diff_session_status(session_id)
