#!/usr/bin/env python3
"""w_bulk_small_arity: enumerate the dropped-call-argument class mechanically.

`main:fn_80190534` was 47/48 words with the single missing instruction `addi r6, r30, 0x1400`
immediately before `bl fn_8019094C`, and its body declared `fn_8019094C(u32, u32, u32)`. The
object states the arity: the caller sets r3..r6 before the `bl`. Declaring the fourth parameter
made it byte-exact.

This enumerates that shape over a set of units:

  * candidate units are size-NEGATIVE (retail longer than the candidate),
  * a retail instruction is missing from the candidate stream, and
  * the next retail instruction is a `bl` / `bctrl`  -> the missing word is argument setup.

For each hit it reports the call target, the word the candidate lacks, the argument registers
retail sets before the call, and the arity the candidate's own source passes. That is the whole
input needed to repair by hand: add the parameter to the prototype in the source.

    python3 tools/w_bulk_small_arity.py --enumerate [--limit N]
    python3 tools/w_bulk_small_arity.py --report
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists w_bulk_small_arity (
  unit text primary key, module text, retail_words int, cand_words int,
  target text, missing text, arg_regs text, src_arity int, retail_arity int,
  verdict text, ts real);
"""

CALL = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)")
ARGSET = re.compile(r"^(?:mr|addi|addis|lis|li|lwz|lha|lhz|lbz|lfs|lfd|la|add)\s+"
                    r"(r(\d+))\s*,")


def split_args(s: str) -> list[str]:
    if not s.strip():
        return []
    out, depth, cur = [], 0, ""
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
    out.append(cur.strip())
    return [a for a in out if a]


def src_arity(text: str, target: str) -> int | None:
    """How many arguments the source passes to `target` (first call site)."""
    for m in CALL.finditer(text):
        if m.group(1) != target:
            continue
        return len(split_args(m.group(2)))
    return None


def analyse(unit: str, src: Path, comp: str, flags: list[str]) -> dict:
    import insn_diff
    import w_bulk_small as B
    r = B.measure(unit, src, comp, flags, obj_tag="ar")
    module, _, stem = unit.rpartition(":")
    paths = None
    import match as M
    paths = M.unit_paths(module, stem)
    cand_words = (r.get("cand_words") or 0)
    retail_words = (r.get("retail_words") or 0)
    if cand_words >= retail_words:
        return {"unit": unit, "verdict": "not-size-negative", "cand_words": cand_words,
                "retail_words": retail_words}
    try:
        al = insn_diff.align(Path(paths["obj"]), Path(paths["retail"]), context=1)
    except Exception:  # noqa: BLE001
        return {"unit": unit, "verdict": "no-align"}
    # Find a retail-side instruction that the candidate lacks (` R ` with no ` C ` partner)
    # and whose successor in retail is a call.
    lines = [ln.rstrip() for ln in al.splitlines()]
    text = src.read_text(errors="replace")
    best = None
    for i, ln in enumerate(lines):
        if not re.match(r"^\s+[0-9A-Fa-f]+\s+R ", ln):
            continue
        insn = ln.split("R ", 1)[1].strip()
        # next retail line in the alignment
        nxt = None
        for j in range(i + 1, min(i + 4, len(lines))):
            if re.match(r"^\s+[0-9A-Fa-f]+\s+R ", lines[j]):
                nxt = lines[j].split("R ", 1)[1].strip()
                break
        if not nxt or not (nxt.startswith("bl ") or nxt.startswith("bctrl")):
            continue
        target = nxt.split()[1].split("<")[0] if nxt.startswith("bl ") else "bctrl"
        # argument registers retail sets before the call: walk back over the retail stream
        regs = []
        for j in range(i - 1, max(-1, i - 9), -1):
            m = re.match(r"^\s+[0-9A-Fa-f]+\s+R (\S+(?:\s+\S+)?)\s+(.*)$", lines[j])
            if not m:
                continue
            s = m.group(1) + " " + m.group(2)
            a = ARGSET.match(s.split(" ", 1)[1] if " " in s else s)
            if a:
                regs.append(int(a.group(2)))
        regs = sorted(set(regs))
        arg_regs = [x for x in regs if 3 <= x <= 10]
        ar = src_arity(text, target) if target != "bctrl" else None
        best = {"unit": unit, "target": target, "missing": insn,
                "arg_regs": arg_regs, "src_arity": ar,
                "retail_arity": (max(arg_regs) - 2) if arg_regs else 0,
                "verdict": "candidate"}
        break
    if best is None:
        return {"unit": unit, "verdict": "no-call-arg-shape", "cand_words": cand_words,
                "retail_words": retail_words}
    best.update({"cand_words": cand_words, "retail_words": retail_words})
    if best["src_arity"] is not None and best["retail_arity"] and \
            best["src_arity"] >= best["retail_arity"]:
        best["verdict"] = "arity-already-sufficient"
    return best


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(SCHEMA)
    return c


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--enumerate", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args()
    c = conn()
    if a.report:
        rows = list(c.execute("select unit, target, missing, arg_regs, src_arity, "
                              "retail_arity, verdict from w_bulk_small_arity "
                              "where verdict='candidate' order by unit"))
        print(f"dropped-argument candidates: {len(rows)}")
        for r in rows:
            print(f"  {r[0]:<34} {r[1]:<22} missing `{r[2]}` regs {r[3]} "
                  f"src={r[4]} retail={r[5]}")
        for v, n in c.execute("select verdict, count(*) from w_bulk_small_arity "
                              "group by verdict order by 2 desc"):
            print(f"  [{v}] {n}")
        c.close()
        return 0
    import w_bulk_small as B
    import w_small2_registry as R
    units = [r[0] for r in c.execute(
        "select unit from w_bulk_small_best where size_ok=0 and src_text != '' "
        "and candidateless is null" if False else
        "select unit from w_bulk_small_best where size_ok=0 and src_text != ''")]
    jobs = []
    for u in units:
        row = c.execute("select src_text from w_bulk_small_best where unit=?", (u,)).fetchone()
        if not row or not row[0].strip():
            continue
        p = ROOT / "scratch" / "work" / "w_bulk_small" / "arity" / (
            u.replace(":", "__") + (".cp" if 'extern "C"' in row[0] else ".c"))
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(row[0])
        try:
            comp, flags = R.home(u)
        except Exception:  # noqa: BLE001
            comp, flags = "GC/2.6", ["-O4,p"]
        jobs.append((u, p, comp, list(flags)))
    if a.limit:
        jobs = jobs[: a.limit]
    if not jobs:
        print("arity: nothing to enumerate")
        return 0
    print(f"arity: analysing {len(jobs)} size-negative unit(s)", flush=True)
    t0 = time.time()
    n = 0
    for unit, p, comp, flags in jobs:
        r = analyse(unit, p, comp, flags)
        c.execute("insert or replace into w_bulk_small_arity "
                  "(unit,module,retail_words,cand_words,target,missing,arg_regs,src_arity,"
                  "retail_arity,verdict,ts) values (?,?,?,?,?,?,?,?,?,?,?)",
                  (unit, unit.rpartition(":")[0], r.get("retail_words") or 0,
                   r.get("cand_words") or 0, r.get("target") or "",
                   r.get("missing") or "", str(r.get("arg_regs") or ""),
                   r.get("src_arity") if r.get("src_arity") is not None else -1,
                   r.get("retail_arity") or 0, r.get("verdict") or "", time.time()))
        n += 1
        if n % 20 == 0:
            c.commit()
            print(f"  {n}/{len(jobs)} {time.time()-t0:.0f}s", flush=True)
    c.commit()
    print(f"done {time.time()-t0:.0f}s")
    c.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
