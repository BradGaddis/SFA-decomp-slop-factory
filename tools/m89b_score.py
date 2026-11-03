#!/usr/bin/env python3
"""w_m89b: score + aligned diff for a candidate, exactly as the install would.

One command answers the only two questions a body-grinding wave asks: is it exact,
and if not, which word differs and what is around it.

    python3 tools/m89b_score.py m8:fn_11_7ED0 /var/tmp/w_m89b/s/fn_11_7ED0.c
    python3 tools/m89b_score.py m8:fn_11_7ED0 s.c --ctx 6
    python3 tools/m89b_score.py --batch units.json --jobs 3

Scoring goes through handlers.lanes.prepare_candidate (module flags, unit_mw,
unit_flags, post chain, build_like_install), so pct/ok/reloc_equal/extra mean the
same thing they mean in the integrator preflight.  With --batch the object is kept
under /var/tmp/w_m89b/obj so it can be re-read without a recompile.

Read-only against the tree; writes only under --work.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

WORK = Path("/var/tmp/w_m89b")


def disasm(obj: Path) -> list[str]:
    p = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)])
    out = []
    for line in p.stdout.splitlines():
        m = re.match(r"\s+[0-9a-f]+:\s+(?:[0-9a-f]{2} )+\s*(.*)$", line)
        if m:
            out.append(re.sub(r"\s+", " ", m.group(1)).strip())
    return out


def one(unit: str, src: str, compiler=None, flags=None, post="", ctx=3,
        show=40, listing=False) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    out = prepare_candidate(unit, src, compiler, flags, post)
    res = {"unit": unit, "src": src, "built": out.get("built")}
    if not out.get("built"):
        res["error"] = (out.get("error") or "").strip().splitlines()[-3:]
        return res
    sc = out["score"]
    res.update({
        "compiler": out.get("compiler"), "flags": out.get("flags"),
        "pct": round(sc.get("pct") or 0.0, 2), "ok": bool(sc.get("ok")),
        "reloc_equal": sc.get("reloc_equal"),
        "extra_sections": sc.get("extra_sections"),
        "sections": sc.get("sections"), "obj": out.get("obj"),
    })
    if not sc.get("ok") or listing:
        r = disasm(Path(out["retail"]))
        c = disasm(Path(out["obj"]))
        n = max(len(r), len(c))
        same = sum(1 for i in range(n)
                   if (r[i] if i < len(r) else None) == (c[i] if i < len(c) else None))
        res["retail_words"] = len(r)
        res["cand_words"] = len(c)
        res["pos_equal"] = f"{same}/{n}"
        rows = []
        first = None
        for i in range(n):
            rw = r[i] if i < len(r) else "<end>"
            cw = c[i] if i < len(c) else "<end>"
            if rw != cw and first is None:
                first = i
            rows.append((i, rw, cw, rw == cw))
        res["first_diff"] = first
        shown = []
        if first is not None:
            lo = max(0, first - ctx)
            hi = min(n, first + show)
            for i, rw, cw, eq in rows[lo:hi]:
                shown.append(f"{i:4d} {'  ' if eq else '!!'} R {rw:44s} | C {cw}")
        res["diff"] = shown
        res["retail_listing" if listing else "_"] = 1
    return res


def report(res: dict, quiet: bool = False) -> None:
    if not res.get("built"):
        print(f"COMPILE FAIL {res['unit']}: {res.get('error')}")
        return
    tag = "EXACT" if res["ok"] else "     "
    print(f"{tag} {res['unit']:16s} pct={res['pct']:6.2f} reloc={res['reloc_equal']} "
          f"extra={res['extra_sections']} words={res.get('cand_words')}/{res.get('retail_words')} "
          f"pos={res.get('pos_equal')} diff@{res.get('first_diff')} "
          f"[{res.get('compiler')} {' '.join(res.get('flags') or [])}]")
    if not res["ok"] and not quiet:
        for line in res.get("diff") or []:
            print("   ", line)


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", nargs="?")
    ap.add_argument("src", nargs="?")
    ap.add_argument("--batch", help="JSON list of {unit,src,compiler?,flags?,post?}")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--ctx", type=int, default=3)
    ap.add_argument("--show", type=int, default=40)
    ap.add_argument("--listing", action="store_true")
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)
    if a.batch:
        entries = json.loads(Path(a.batch).read_text())
        with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
            futs = [pool.submit(one, e["unit"], e["src"], e.get("compiler"),
                                e.get("flags"), e.get("post") or "", a.ctx, a.show,
                                a.listing) for e in entries]
            res = [f.result() for f in futs]
        for r in res:
            report(r)
        if a.json:
            Path(a.json).write_text(json.dumps(res, indent=1) + "\n")
        exact = [r for r in res if r.get("ok")]
        print(f"# {len(exact)}/{len(res)} exact")
        return 0
    if not a.unit or not a.src:
        ap.error("unit and src required (or --batch)")
    r = one(a.unit, a.src, ctx=a.ctx, show=a.show, listing=a.listing)
    report(r)
    if a.listing and r.get("built"):
        r2 = disasm(Path(r["obj"]))
        rr = disasm(Path(M.unit_paths(r["unit"].split(":")[0],
                                      r["unit"].split(":")[-1])["retail"]))
        n = max(len(rr), len(r2))
        for i in range(n):
            rw = rr[i] if i < len(rr) else "<end>"
            cw = r2[i] if i < len(r2) else "<end>"
            print(f"{i:4d} {'  ' if rw == cw else '!!'} R {rw:44s} | C {cw}")
    if a.json:
        Path(a.json).write_text(json.dumps(r, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
