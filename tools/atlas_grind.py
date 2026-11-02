#!/usr/bin/env python3
"""Search the register-home / placement levers on one near-miss unit, ranked honestly.

The wall atlas records one instruction pair per unit. That pair names a class, not a fix:
`lwz r3,8(r29)` vs `lwz r0,8(r29)` is a *home* difference, and the only way to move a home is
to change the front end's creation order (a conversion node, or inlining an expression at its
use) or the number of distinct temporaries. A positional word diff cannot rank those variants:
one inserted instruction shifts every later word. This tool ranks by sequence-alignment cost
(`insn_diff.align`), so a variant that closes a home move sorts to the top even when the
positional count explodes.

    python3 tools/atlas_grind.py --unit main:fn_8019D228 --source c.c --compiler GC/1.3 \\
        --flag -O4,p --jobs 12 --top 12 --keep /var/tmp/w_atlasgrind/x

Exit 0 when a variant is byte-exact with equal relocations.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402
import convnode  # noqa: E402

OUT = Path("/var/tmp/w_atlasgrind")

_ALIGN = re.compile(r"^@@ retail\[(\d+):(\d+)\] candidate\[(\d+):(\d+)\] (\w+)")

TYPES = r"(?:u8|u16|u32|s8|s16|s32|f32|f64|unsigned int|signed int|int|char|void|M2C_UNK)"
DECL = re.compile(r"^[ \t]*(" + TYPES + r")([ \t]+)([A-Za-z_]\w*)[ \t]*=[ \t]*(.+?);[ \t]*$", re.M)
DECL_NOINIT = re.compile(r"^[ \t]*(" + TYPES + r")[ \t]+([A-Za-z_]\w*)[ \t]*;[ \t]*$", re.M)
ASSIGN = re.compile(r"^([ \t]*)([A-Za-z_]\w*)[ \t]*=[ \t]*(.+?);[ \t]*$", re.M)


def alignment_cost(text: str) -> int:
    cost = 0
    for line in text.splitlines():
        m = _ALIGN.match(line)
        if not m:
            continue
        r0, r1 = int(m.group(1)), int(m.group(2))
        c0, c1 = int(m.group(3)), int(m.group(4))
        kind = m.group(5)
        if kind == "replace":
            cost += max(r1 - r0, c1 - c0)
        elif kind == "insert":
            cost += c1 - c0
        else:
            cost += r1 - r0
    return cost


def _uses(name: str, text: str, lo: int = 0, hi: int | None = None) -> list[int]:
    hi = len(text) if hi is None else hi
    return [m.start() for m in re.finditer(r"(?<![A-Za-z0-9_])" + re.escape(name) +
                                           r"(?![A-Za-z0-9_])", text[lo:hi])]


def inline_variants(text: str) -> list[dict]:
    """`t = <expr>;` -> every later use of t becomes `(<expr>)`, the assignment dies.

    A value that is created at its first use is created *later* in the front end's order
    than one created by a leading assignment, so its home moves. This is the promote
    direction the cast sweep never tested.
    """
    out = []
    for m in DECL.finditer(text):
        name, expr = m.group(3), m.group(4)
        if "(" not in expr or expr.count("(") != expr.count(")"):
            continue
        if re.search(r"\b" + re.escape(name) + r"\b", expr):
            continue
        uses = _uses(name, text, m.end())
        # only rewrite uses that are plain value reads (not an lvalue assignment)
        body_start = m.end()
        new_uses = []
        ok = True
        for u in uses:
            before = text[max(0, u - 3):u]
            if re.search(r"[.>]\s*$", before):
                ok = False
                break
            if re.search(r"[+\-*/%&|^]=?\s*$", before) and text[u:u + 1] == "=":
                ok = False
                break
            new_uses.append(u)
        if not ok or not new_uses:
            continue
        new = text
        for u in reversed(new_uses):
            new = new[:u] + "(" + expr + ")" + new[u + len(name):]
        new = text[:m.start()] + text[m.end():]
        # remove the blank line the declaration left behind
        new = re.sub(r"\n[ \t]*\n[ \t]*\n", "\n\n", new)
        out.append({"name": f"inline:{name}", "text": new, "op": "inline-expr"})
    return out


def ssa_variants(text: str) -> list[dict]:
    """Give every assignment of a reused local its own variable.

    The count of *distinct* temporaries, not their names or types, decides which values get
    separate registers. Reusing one temp for three block-local results forces one home.
    """
    out = []
    names: dict[str, int] = {}
    for m in ASSIGN.finditer(text):
        names[m.group(2)] = names.get(m.group(2), 0) + 1
    for name, n in names.items():
        if n < 2:
            continue
        new = text
        # last assignment keeps the name; earlier ones get fresh names per region
        hits = [m for m in ASSIGN.finditer(text) if m.group(2) == name]
        edits = []
        for k, m in enumerate(hits[:-1]):
            fresh = f"{name}_g{k}"
            end = hits[k + 1].start()
            for u in _uses(name, text, m.end(), end):
                edits.append((u, len(name), fresh))
            edits.append((m.start(2), len(name), fresh))
        if not edits:
            continue
        for pos, ln, rep in sorted(edits, reverse=True):
            new = new[:pos] + rep + new[pos + ln:]
        out.append({"name": f"ssa:{name}", "text": new, "op": "temp-split"})
    return out


def reorder_variants(text: str) -> list[dict]:
    """Swap adjacent statement lines and move one statement up/down a slot.

    An inserted/deleted instruction that sits one slot from its retail position is a
    source-order difference: mwcc schedules in source order and never hoists a load across
    an opaque call, so the only reliable way to move it is to move the statement that
    creates it. Statement granularity, not line granularity: only lines that end a
    statement are candidates, and brace lines are never moved.
    """
    lines = text.splitlines(keepends=True)
    stmt = [i for i, ln in enumerate(lines)
            if ln.strip().endswith(";") and not ln.strip().startswith("#")]
    out = []
    for k, i in enumerate(stmt):
        # swap with the next statement line
        if k + 1 < len(stmt):
            j = stmt[k + 1]
            if j == i + 1:
                new = list(lines)
                new[i], new[j] = new[j], new[i]
                out.append({"name": f"swap:{i}+{j}", "text": "".join(new), "op": "swap"})
        # move statement i before statement k-1 (one up) and after k+1 (one down)
        for step in (-1, 1):
            t = k + step
            if not (0 <= t < len(stmt)):
                continue
            j = stmt[t]
            if abs(j - i) != 1:
                continue
            block = [lines[j], lines[i]]
            new = list(lines)
            new[i], new[j] = block
            out.append({"name": f"move:{i}{'<' if step < 0 else '>'}{j}",
                        "text": "".join(new), "op": "move"})
    # declaration reordering: swap adjacent declaration lines (no initialisation only)
    decl = [i for i, ln in enumerate(lines) if DECL_NOINIT.match(ln)]
    for k in range(len(decl) - 1):
        i, j = decl[k], decl[k + 1]
        if j != i + 1:
            continue
        new = list(lines)
        new[i], new[j] = new[j], new[i]
        out.append({"name": f"declswap:{i}+{j}", "text": "".join(new), "op": "declswap"})
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--cast", nargs="*", default=["u32", "s32", "u8", "s8", "voidp", "uint"])
    ap.add_argument("--no-remove", action="store_true")
    ap.add_argument("--no-inline", action="store_true")
    ap.add_argument("--no-ssa", action="store_true")
    ap.add_argument("--reorder", action="store_true")
    ap.add_argument("--only-reorder", action="store_true")
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--top", type=int, default=12)
    ap.add_argument("--keep")
    ap.add_argument("--json")
    args = ap.parse_args(argv)

    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    retail = Path(M.unit_paths(module, stem)["retail"])
    if not retail.is_file():
        raise SystemExit(f"no retail object for {args.unit}")
    flags = args.flag or ["-O4,p"]
    src = Path(args.source)
    text = src.read_text()

    allv = [{"name": "baseline", "text": text, "op": "base"}]
    if args.only_reorder:
        allv += reorder_variants(text)
    else:
        allv += convnode.variants(text, args.cast, not args.no_remove)
        if not args.no_inline:
            allv += inline_variants(text)
        if not args.no_ssa:
            allv += ssa_variants(text)
        if args.reorder:
            allv += reorder_variants(text)
    # de-duplicate identical texts, keep the first (shortest) name
    seen: dict[str, dict] = {}
    uniq = []
    for v in allv:
        if v["text"] in seen:
            continue
        seen[v["text"]] = v
        uniq.append(v)
    allv = uniq

    work = OUT / "sweep" / f"{module}_{stem}"
    work.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(OUT / "tmp"))
    (OUT / "tmp").mkdir(parents=True, exist_ok=True)

    def one(job):
        idx, v = job
        suffix = src.suffix or ".c"
        cpath = work / f"v{idx:05d}{suffix}"
        cpath.write_text(v["text"])
        obj = work / f"v{idx:05d}.o"
        ok, log = M.build(cpath, obj, args.compiler, flags)
        if not ok:
            ok, log = M.build(cpath, obj, args.compiler, flags)
        if not ok:
            return {**v, "i": idx, "compile": False,
                    "error": " / ".join((log.strip().splitlines() or [""])[-2:])[:200]}
        d = D.diff(obj, retail, 400)
        cost = alignment_cost(D.align(obj, retail, 1))
        return {**v, "i": idx, "compile": True, "cost": cost, "diff": d["difference_count"],
                "size": d["candidate_bytes"], "rsize": d["retail_bytes"],
                "reloc": d["relocations_equal"], "nreloc": len(d["relocation_deltas"]),
                "first": d["first_differences"][:3], "obj": str(obj), "cpath": str(cpath)}

    with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        res = list(pool.map(one, enumerate(allv)))
    ok = [r for r in res if r.get("compile")]
    fails = [r for r in res if not r.get("compile")]
    base = next((r for r in ok if r["i"] == 0), None)
    print(f"{args.unit} variants={len(res)} compiled={len(ok)} failed={len(fails)}")
    if base:
        print(f"  baseline cost={base['cost']} diff={base['diff']} "
              f"{base['size']}/{base['rsize']} reloc={'ok' if base['reloc'] else base['nreloc']}")
    ok.sort(key=lambda r: (r["cost"], r["diff"], not r["reloc"]))
    for r in ok[:args.top]:
        mark = " EXACT" if r["diff"] == 0 and r["reloc"] else ""
        print(f"  {r['name'][:44]:44s} cost={r['cost']:<3} diff={r['diff']:<4} "
              f"{r['size']}/{r['rsize']} reloc={'ok' if r['reloc'] else r['nreloc']}{mark}")
        if r["cost"] <= 3:
            for x in r["first"][:3]:
                print(f"      {x['offset']} R {x['retail']}  | C {x['candidate']}")
    if args.keep:
        keep = Path(args.keep)
        keep.mkdir(parents=True, exist_ok=True)
        for r in ok[:max(8, args.top)]:
            nm = re.sub(r"[^A-Za-z0-9_.-]", "_", r["name"])
            (keep / f"{nm}.c").write_text(r["text"])
    if args.json:
        Path(args.json).write_text(json.dumps(
            [{k: v for k, v in r.items() if k != "text"} for r in ok[:80]], indent=1))
    winners = [r for r in ok if r["diff"] == 0 and r["reloc"]]
    return 0 if winners else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
