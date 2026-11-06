#!/usr/bin/env python3
"""Exhaustive, cheap enumeration of the two order axes over a body's statements and operands.

`shape_mutate` composes transforms, but its `stmt_swap` and `operand_order` are *pattern*
transforms: they fire on the shapes they recognise (adjacent simple assignments, a binary
expression at top level) and a body whose two candidate statements are three lines apart is
never tried. The residual atlas says 33 open units differ only by an adjacent instruction
swap - a statement order - and 77 differ only in the register or displacement of a move. So
this tool stops being clever and enumerates the space: every pair of statements, every
binary operator with its operands swapped, every call's arguments rotated. A body with 30
statements is ~450 variants, which at 25 ms a compile is 11 s - cheaper than one human guess.

    python3 tools/w_finish_order.py --class order --jobs 10
    python3 tools/w_finish_order.py --unit main:fn_80177628

Only a `unit_sections.py` verdict counts, so a text hit is confirmed there before it is
written to the manifest.
"""
from __future__ import annotations

import argparse
import io
import json
import os
import re
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_finish_screen as S  # noqa: E402

WORK = S.WORK / "order"

# Binary operators whose operand order is not fixed by the language. `-` and `/` are excluded:
# swapping them changes the value, and a body that changes meaning is not a shape variant.
_COMMUTATIVE = ["+", "*", "|", "&", "^", "==", "!=", "<", ">", "<=", ">=", "&&", "||"]

_FUNC = re.compile(r"^[A-Za-z_][\w \*]*\b(\w+)\s*\([^;]*\)\s*\{", re.M)


def _statements(text: str, i: int, stop: str) -> tuple[list[tuple[int, int]], int]:
    """Sibling statements of one block, recursively, as (start, end) spans.

    A statement is a `;`-terminated span, or a `{...}` block including its header (`if (...)`,
    `for (...)`, `while (...)`). `shape_mutate.stmt_swap` only reorders adjacent top-level
    assignments; the residuals this tool exists for are statements *inside* an `if`, and two
    statements three lines apart, so the parser has to be block-aware or the search is empty.
    """
    out: list[tuple[int, int]] = []
    n = len(text)
    while i < n:
        while i < n and text[i] in " \t\r\n":
            i += 1
        if i >= n or text[i] == stop:
            return out, i
        start = i
        paren = 0
        while i < n:
            c = text[i]
            if c == "(":
                paren += 1
            elif c == ")":
                paren -= 1
            elif c == "{" and paren == 0:
                # block statement: skip to its matching brace
                depth = 0
                while i < n:
                    if text[i] == "{":
                        depth += 1
                    elif text[i] == "}":
                        depth -= 1
                        if depth == 0:
                            i += 1
                            break
                    i += 1
                # `else` continues the statement
                j = i
                while j < n and text[j] in " \t\r\n":
                    j += 1
                if text[j:j + 4] == "else":
                    k = text.find("{", j)
                    if k >= 0:
                        depth = 0
                        while k < n:
                            if text[k] == "{":
                                depth += 1
                            elif text[k] == "}":
                                depth -= 1
                                if depth == 0:
                                    i = k + 1
                                    break
                            k += 1
                out.append((start, i))
                break
            elif c == ";" and paren == 0:
                i += 1
                out.append((start, i))
                break
            elif c == "}" and paren == 0:
                if i > start:
                    out.append((start, i))
                return out, i
            i += 1
        if i > n:
            break
    return out, i


def split_statements(text: str) -> list[tuple[int, int, str]]:
    """Every statement of the body, plus the immediate children of each block.

    Returns one entry per *swappable sibling pair set*: the spans are emitted as
    (start, end, span) with a group id, so `variants_stmt` only swaps statements that share a
    parent block (swapping across blocks would move a statement out of its scope).
    """
    start = text.find("{")
    if start < 0:
        return []
    out: list[tuple[int, int, str, int]] = []
    stack = [(start + 1, 0)]
    gid = 0
    while stack:
        pos, gid = stack.pop()
        spans, _end = _statements(text, pos, "}")
        for s, e in spans:
            out.append((s, e, text[s:e], gid))
            # recurse into the block's own braces, one level down
            first = text.find("{", s)
            if first >= 0 and first < e:
                gid += 1
                stack.append((first + 1, gid))
    return out


def variants_stmt(text: str, limit: int) -> list[tuple[str, str]]:
    spans = split_statements(text)
    out = []
    for x in range(len(spans)):
        for y in range(x + 1, len(spans)):
            a, b = spans[x], spans[y]
            if a[3] != b[3]:
                continue      # different parent block: not a reordering
            if a[1] > b[0]:
                continue
            new = text[:a[0]] + b[2] + text[a[1]:b[0]] + a[2] + text[b[1]:]
            out.append((f"stmt{x}<->{y}", new))
            if len(out) >= limit:
                return out
    return out


def _swap_exprs(expr: str) -> list[tuple[str, str]]:
    """Every way to swap the two operands of a commutative subexpression."""
    out = []
    for op in _COMMUTATIVE:
        for m in re.finditer(re.escape(op), expr):
            i = m.start()
            if op in ("<", ">") and (expr[i - 1:i] in "=<>" or expr[i + 1:i + 2] == "="):
                continue
            # left operand: back to the nearest delimiter at the same depth
            depth = 0
            j = i - 1
            while j >= 0:
                c = expr[j]
                if c in ")]":
                    depth += 1
                elif c in "([":
                    if depth == 0:
                        break
                    depth -= 1
                elif depth == 0 and c in ",;(?:":
                    break
                j -= 1
            # right operand
            depth = 0
            k = i + len(op)
            while k < len(expr):
                c = expr[k]
                if c in "([":
                    depth += 1
                elif c in ")]":
                    if depth == 0:
                        break
                    depth -= 1
                elif depth == 0 and c in ",;(?:":
                    break
                k += 1
            left = expr[j + 1:i]
            right = expr[i + len(op):k]
            if not left.strip() or not right.strip():
                continue
            out.append((f"op{op}@{i}", expr[:j + 1] + right + f" {op} " + left.strip() + expr[k:]))
    return out


def variants_operand(text: str, limit: int) -> list[tuple[str, str]]:
    out = []
    for label, new in _swap_exprs(text):
        out.append((label, new))
        if len(out) >= limit:
            return out
    return out


def variants_args(text: str, limit: int) -> list[tuple[str, str]]:
    """Rotate the arguments of every call with 2..4 arguments."""
    out = []
    for m in re.finditer(r"(\w+)\s*\(", text):
        i = m.end()
        depth = 0
        j = i
        while j < len(text):
            c = text[j]
            if c in "([":
                depth += 1
            elif c in ")]":
                if depth == 0:
                    break
                depth -= 1
            elif c == "," and depth == 0:
                pass
            j += 1
        inner = text[i:j]
        # split at depth-0 commas
        parts, depth, last = [], 0, 0
        for k, c in enumerate(inner):
            if c in "([":
                depth += 1
            elif c in ")]":
                depth -= 1
            elif c == "," and depth == 0:
                parts.append(inner[last:k])
                last = k + 1
        parts.append(inner[last:])
        if not 2 <= len(parts) <= 4:
            continue
        for r in range(1, len(parts)):
            rot = parts[r:] + parts[:r]
            out.append((f"args{m.group(1)}@{i}", text[:i] + ",".join(rot) + text[j:]))
            if len(out) >= limit:
                return out
    return out


def _job(args: dict) -> dict:
    body = args["text"]
    p = Path(args["outdir"]) / f"{args['tag']}.c"
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(body)
    obj = Path(args["outdir"]) / f"{args['tag']}.o"
    ok, log = M.build(p, obj, args["compiler"], args["flags"])
    if not ok:
        return {"tag": args["tag"], "label": args["label"], "pct": -1.0, "bad": -1,
                "src": str(p), "built": False}
    a = M.section_bytes(obj).get(".text", b"")
    b = M.section_bytes(Path(args["retail"])).get(".text", b"")
    words = min(len(a), len(b)) // 4
    bad = [i for i in range(words) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4]]
    return {"tag": args["tag"], "label": args["label"], "built": True,
            "pct": 100.0 * (words - len(bad)) / words if words else 0.0,
            "bad": len(bad) + abs(len(a) - len(b)) // 4, "src": str(p)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--class", dest="cls", action="append", default=[])
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--limit-variants", type=int, default=420)
    ap.add_argument("--max-units", type=int, default=0)
    ap.add_argument("--emit", default=str(S.WORK / "manifest_order.json"))
    a = ap.parse_args(argv)

    c = S.conn()
    rows = c.execute("select unit, compiler, flags, cls, bad from w_finish_residual "
                     "order by bad asc").fetchall()
    want = set(a.unit)
    jobs = []
    for unit, comp, flags, cls, bad in rows:
        if want:
            if unit not in want:
                continue
        elif a.cls:
            if cls not in set(a.cls):
                continue
        else:
            if bad > 12:
                continue
        mod, _, stem = unit.rpartition(":")
        suffix = c.execute("select suffix from w_cand_src where unit=? order by pct desc",
                           (unit,)).fetchone()
        src = S.SRC / (stem + ((suffix[0] if suffix else ".c") or ".c"))
        if not src.is_file():
            continue
        jobs.append({"unit": unit, "compiler": comp, "flags": flags, "cls": cls,
                     "bad": bad, "src": src})
    if a.max_units:
        jobs = jobs[:a.max_units]
    if not jobs:
        print("nothing to try")
        return 1

    os.environ["MWCC_TMP"] = str(S.WORK / "tmp")
    out = Path(a.emit)
    entries = json.loads(out.read_text()) if out.is_file() else []
    exact = {e["unit"] for e in entries}
    for j in jobs:
        unit = j["unit"]
        if unit in exact:
            continue
        text = j["src"].read_text()
        vs = (variants_stmt(text, a.limit_variants)
              + variants_operand(text, a.limit_variants)
              + variants_args(text, a.limit_variants))
        mod, _, stem = unit.rpartition(":")
        retail = str(M.unit_paths(mod, stem)["retail"])
        outdir = WORK / f"{mod}__{stem}"
        batch = [{"tag": f"v{i:04d}", "label": lab, "text": body,
                  "compiler": j["compiler"], "flags": S.split_flags(j["flags"]),
                  "retail": retail, "outdir": str(outdir)}
                 for i, (lab, body) in enumerate(vs)]
        t0 = time.time()
        best = {"pct": -1.0, "bad": 10 ** 9, "label": "base", "src": str(j["src"])}
        with ProcessPoolExecutor(max_workers=a.jobs) as ex:
            for r in ex.map(_job, batch):
                if r.get("built") and (r["pct"], -r["bad"]) > (best["pct"], -best["bad"]):
                    best = r
        # base score for comparison
        if best["pct"] > 0:
            verdict = "no better"
            if best["bad"] == 0:
                import unit_sections  # noqa: PLC0415
                buf = io.StringIO()
                with redirect_stdout(buf):
                    rc = unit_sections.one(unit, best["src"], j["compiler"],
                                           S.split_flags(j["flags"]), "")
                verdict = "EXACT " + ("installable" if rc == 0 else "NOT installable")
                if rc == 0:
                    entries.append({"unit": unit, "src": str(best["src"]),
                                    "compiler": j["compiler"],
                                    "flags": S.split_flags(j["flags"])})
                    out.parent.mkdir(parents=True, exist_ok=True)
                    out.write_text(json.dumps(entries, indent=1))
                    exact.add(unit)
                print(f"{unit}: {verdict}\n{buf.getvalue()[:600]}", flush=True)
            c.execute("insert into w_finish_ledger(unit,bytes,pct_before,pct_after,compiler,"
                      "flags,verdict,note,ts) values(?,?,?,?,?,?,?,?,?)",
                      (unit, 0, 100.0 if j["bad"] == 0 else 0.0, best["pct"],
                       j["compiler"], j["flags"], verdict,
                       f"order search {len(vs)} variants, best {best['label']} "
                       f"bad={best['bad']} in {time.time() - t0:.1f}s", time.time()))
            c.commit()
            print(f"{unit:38s} {len(vs):4d} variants -> best bad={best['bad']:3d} "
                  f"pct={best['pct']:6.2f} via {best['label']}", flush=True)
    print(f"{len(exact)} exact in {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
