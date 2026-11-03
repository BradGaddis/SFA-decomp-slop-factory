#!/usr/bin/env python3
"""w_m89_5_armgen: enumerate branch-layout rewrites at every site of a body, all combinations.

Retail frequently lays out the *else* arm first (`bne/beq`, then a constant `li`,
then `b` over the load).  mwcc picks the layout from the source operand order, so
the same function written with the opposite arm order is what retail holds.  Two
site kinds produce a layout:

  * `c ? A : B`            -> `!c ? B : A`
  * `if (c) { A } else { B }` -> `if (!c) { B } else { A }`

A unit with several such sites needs the *combination*, so this walks the whole
unit list, discovers every site in the candidate body, and scores every bitmask
(bounded by --max-variants).  Everything that reaches pct 100 is copied to
/var/tmp/w_m89_5/s/<unit>.c and listed in the emitted manifest.

    python3 tools/w_m89_5_armgen.py --units units.json --jobs 6 --max-variants 256
    python3 tools/w_m89_5_armgen.py --units units.json --min-pct 20 --manifest m.json

Scoring is handlers.lanes.prepare_candidate (module flags, unit flags, post
chain), so a 100 here is the installer's preflight value.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

WORK = Path("/var/tmp/w_m89_5/armgen")
SAVE = Path("/var/tmp/w_m89_5/s")
NEG = {"==": "!=", "!=": "==", ">": "<=", "<": ">=", ">=": "<", "<=": ">"}


def negate(cond: str) -> str:
    c = cond.strip()
    m = re.match(r"^(.*?)\s*(==|!=|>=|<=|>|<)\s*(.*)$", c)
    if m and m.group(1).strip() and m.group(3).strip():
        return f"{m.group(1)} {NEG[m.group(2)]} {m.group(3)}"
    if c.startswith("!(") and c.endswith(")"):
        return c[2:-1].strip()
    if c.startswith("!"):
        return c[1:].strip()
    return f"!({c})"


def _match_close(text: str, i: int, open_ch: str, close_ch: str) -> int:
    depth = 0
    while i < len(text):
        if text[i] == open_ch:
            depth += 1
        elif text[i] == close_ch:
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


def _arm_end(text: str, i: int) -> int:
    """End index (exclusive) of a statement or brace-block starting at i."""
    while i < len(text) and text[i] in " \t\r\n":
        i += 1
    if i < len(text) and text[i] == "{":
        j = _match_close(text, i, "{", "}")
        return -1 if j < 0 else j + 1
    j = text.find(";", i)
    return -1 if j < 0 else j + 1


def find_sites(text: str):
    """All invertible sites as dicts, in source order."""
    sites = []
    # ternaries
    for m in re.finditer(r"\?", text):
        q = m.start()
        i = q - 1
        depth = 0
        while i >= 0:
            ch = text[i]
            if ch in ")]":
                depth += 1
            elif ch in "([":
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and ch in ";{}":
                break
            i -= 1
        start = i + 1
        j = m.end()
        depth = 0
        colon = None
        while j < len(text):
            ch = text[j]
            if ch in "([":
                depth += 1
            elif ch in ")]":
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and ch == "?":
                depth += 1
            elif depth == 0 and ch == ":":
                if depth:
                    depth -= 1
                else:
                    colon = j
                    break
            elif depth == 0 and ch in ";,":
                break
            j += 1
        if colon is None:
            continue
        rhs_end = _arm_end(text, colon + 1)
        if rhs_end < 0:
            continue
        sites.append({"kind": "tern", "start": start, "q": q, "colon": colon,
                      "end": rhs_end})
    # if/else with a brace or statement body
    for m in re.finditer(r"\bif\s*\(", text):
        o = m.end() - 1
        c = _match_close(text, o, "(", ")")
        if c < 0:
            continue
        cond = text[o + 1:c]
        k = c + 1
        then_end = _arm_end(text, k)
        if then_end < 0:
            continue
        rest = text[then_end:]
        m2 = re.match(r"\s*else\b", rest)
        if not m2:
            continue
        e_start = then_end + m2.end()
        else_end = _arm_end(text, e_start)
        if else_end < 0:
            continue
        sites.append({"kind": "if", "cpos": o + 1, "cond": cond,
                      "then_start": k, "then_end": then_end,
                      "else_start": e_start, "else_end": else_end})
    sites.sort(key=lambda s: s.get("start", s.get("cpos", 0)))
    return sites


def apply_site(text: str, s: dict) -> str:
    if s["kind"] == "tern":
        cond = text[s["start"]:s["q"]]
        lhs = text[s["q"] + 1:s["colon"]]
        rhs = text[s["colon"] + 1:s["end"]]
        return (text[:s["start"]] + f"{negate(cond)} ?{rhs} :{lhs}" + text[s["end"]:])
    cond = s["cond"]
    then_b = text[s["then_start"]:s["then_end"]]
    else_b = text[s["else_start"]:s["else_end"]]
    return (text[:s["cpos"]] + f"({negate(cond)}) " + else_b + " else " + then_b
            + text[s["else_end"]:])


def build(text: str, sites, mask: int) -> str:
    """Apply the selected sites back-to-front so earlier spans stay valid."""
    out = text
    for idx in range(len(sites) - 1, -1, -1):
        if mask >> idx & 1:
            out = apply_site(out, sites[idx])
    return out


def one(args):
    unit, src, maxvar = args
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    text = Path(src).read_text()
    sites = find_sites(text)
    if not sites:
        return {"unit": unit, "src": src, "base": None, "best": None, "sites": 0,
                "variants": 0, "exact": None}
    base = prepare_candidate(unit, src, None, None, "")
    bp = (base.get("score") or {}).get("pct") if base.get("built") else None
    tag = unit.replace(":", "__")
    n = len(sites)
    masks = range(1, 1 << n) if n <= 10 else range(1, min(1 << n, maxvar))
    bestp, bestsrc = (bp or 0.0), None
    exact = None
    count = 0
    for mask in masks:
        if count >= maxvar:
            break
        count += 1
        p = WORK / f"{tag}__{mask:04x}.c"
        p.write_text(build(text, sites, mask))
        r = prepare_candidate(unit, str(p), None, None, "")
        if not r.get("built"):
            continue
        pct = (r["score"] or {}).get("pct") or 0.0
        if pct > bestp:
            bestp, bestsrc = pct, p
        if pct >= 100.0 and (r["score"] or {}).get("reloc_equal"):
            exact = p
            break
    return {"unit": unit, "src": src, "base": bp, "best": round(bestp, 2),
            "sites": n, "variants": count,
            "exact": str(exact) if exact else None}


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--max-variants", type=int, default=256)
    ap.add_argument("--min-pct", type=float, default=-100.0)
    ap.add_argument("--manifest", default="/var/tmp/w_m89_5/armgen_manifest.json")
    a = ap.parse_args(argv)
    WORK.mkdir(parents=True, exist_ok=True)
    SAVE.mkdir(parents=True, exist_ok=True)
    entries = json.loads(Path(a.units).read_text())
    from concurrent.futures import ThreadPoolExecutor  # noqa: PLC0415

    # cheap pre-filter: only bodies that already score something
    def pre(e):
        from handlers.lanes import prepare_candidate  # noqa: PLC0415
        if not Path(e["src"]).exists():
            return None
        r = prepare_candidate(e["unit"], e["src"], None, None, "")
        p = (r.get("score") or {}).get("pct") if r.get("built") else None
        return (e, p) if (p is not None and p >= a.min_pct) else None

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        pre_ok = [x for x in ex.map(pre, entries) if x]
    print(f"{len(pre_ok)}/{len(entries)} bodies score >= {a.min_pct}")
    jobs = [(e["unit"], e["src"], a.max_variants) for e, p in pre_ok]
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(one, jobs))
    manifest = []
    improved = []
    for r in res:
        if r["base"] is None:
            continue
        if r["best"] and r["base"] is not None and r["best"] > r["base"] + 1e-9:
            improved.append(r)
        if r["exact"]:
            name = r["unit"].split(":")[1]
            dst = SAVE / f"{name}.c"
            dst.write_text(Path(r["exact"]).read_text())
            manifest.append({"unit": r["unit"], "src": str(dst)})
            print(f"EXACT {r['unit']:22s} {r['sites']} sites, {r['variants']} variants"
                  f"  {r['base']} -> {r['best']}")
    improved.sort(key=lambda r: -(r["best"] - (r["base"] or 0)))
    print("-- best improvements (not exact)")
    for r in improved[:25]:
        print(f"  {r['unit']:22s} {r['base']:6.2f} -> {r['best']:6.2f} "
              f"({r['sites']} sites / {r['variants']} tried)")
    Path(a.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
    print(f"{len(manifest)} exact -> {a.manifest}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
