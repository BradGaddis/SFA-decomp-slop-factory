#!/usr/bin/env python3
"""w_s10y helper: transcribe a batch of units from their dtk listing and measure them.

For every unit: build the mwcc asm-block source with tools/w_s10y_asmblock.py, compile it
with the unit's recipe, apply the build's post chain and compare every allocatable section
against the retail object. This is a screening pass (unit_sections.py is the acceptance
test): it tells a wave which units are exact by construction and which need body work.

    python3 tools/w_s10y_sweep.py --units units.json --out /var/tmp/w_s10y/sweep.json \
        [--jobs 3] [--flags=-O4,p,-opt,off] [--compiler GC/1.3] [--min 0] [--max 4096]
"""
from __future__ import annotations

import argparse
import json
import os
import sys
import traceback
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

os.environ.setdefault("MWCC_TMP", "/var/tmp/w_s10y/tmp")
os.environ.setdefault("SFA_NO_RECORD", "1")

WORK = Path("/var/tmp/w_s10y/gen")


def asm_path(module: str, name: str) -> Path:
    return (ROOT / "build/GF7E01" / module / "asm" / f"{name}.s" if module != "main"
            else ROOT / "build/GF7E01" / "asm" / f"{name}.s")


def one(job: dict) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    sys.path.insert(0, str(ROOT / "tools"))
    from w_s10y_asmblock import convert  # noqa: PLC0415

    unit = job["unit"]
    module, _, name = unit.rpartition(":")
    if not name:
        module, name = "main", unit
    src = asm_path(module, name)
    if not src.is_file():
        return {"unit": unit, "ok": False, "why": "no asm listing"}
    out = WORK / module / f"{name}.c"
    ren = WORK / module / f"{name}.renames.json"
    try:
        renames: dict = {}
        syms: list = []
        convert(src, out, job.get("maps") or {}, "", renames=renames, symdefs=syms)
        ren.parent.mkdir(parents=True, exist_ok=True)
        ren.write_text(json.dumps(renames, indent=1))
        (WORK / module / f"{name}.syms.json").write_text(json.dumps(syms, indent=1))
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "ok": False, "why": f"convert: {exc}"}
    flags = job.get("flags")
    post = job.get("post") or ""
    if os.environ.get("W_S10Y_DEBUG"):
        print(f"[dbg] {unit} flags={flags!r} post={post!r} src={out}")
    steps = []
    if ren.is_file() and json.loads(ren.read_text()):
        # rename pass first: retail's own symbol names are not C identifiers
        steps.append(f"$python tools/w_s10y_rename.py build/GF7E01/src/{name}.o {ren}")
    syms_path = WORK / module / f"{name}.syms.json"
    if syms_path.is_file() and json.loads(syms_path.read_text()):
        steps.append(f"$python tools/w_s10y_addsym.py build/GF7E01/src/{name}.o {syms_path}")
    # restore EMB_SDA21 kinds the inline assembler cannot spell; a no-op when retail has none
    # main keeps its split objects at build/GF7E01/obj/, a REL module at
    # build/GF7E01/<module>/obj/ (match.RETAIL_OBJ_DOC).
    sub = "" if module in ("", "main") else f"{module}/"
    steps.append(f"$python tools/w_s10y_sda.py build/GF7E01/{sub}src/{name}.o "
                 f"build/GF7E01/{sub}obj/{name}.o")
    if post:
        steps.append(post)
    post = " && ".join(steps)
    try:
        res = prepare_candidate(unit, str(out), job.get("compiler"), flags, post)
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "ok": False, "why": f"prepare: {exc}",
                "trace": traceback.format_exc()[-600:]}
    if not res.get("built"):
        first = [l for l in (res.get("error") or "").splitlines() if "Error" in l][:2]
        return {"unit": unit, "ok": False, "why": "compile", "error": first,
                "src": str(out)}
    cand = Path(res["obj"])
    retail = M.unit_paths(module, name)["retail"]
    a, b = M.section_bytes(cand), M.section_bytes(retail)
    diff = {k: (len(a.get(k) or b""), len(b.get(k) or b""))
            for k in sorted(set(a) | set(b)) if a.get(k) != b.get(k)}
    score = res.get("score") or {}
    ok = (not diff and bool(score.get("reloc_equal")))
    return {"unit": unit, "ok": ok, "sections": diff, "src": str(out),
            "pct": score.get("pct"), "reloc_equal": score.get("reloc_equal"),
            "compiler": res.get("compiler"), "flags": res.get("flags")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None)
    ap.add_argument("--post", default="")
    ap.add_argument("--min", type=int, default=0)
    ap.add_argument("--max", type=int, default=1 << 30)
    a = ap.parse_args(argv)
    flags = None
    if a.flags:
        import re as _re
        raw: list[str] = []
        for chunk in _re.split(r",(?=-)", a.flags):
            for token in chunk.split():
                if "," in token and not _re.fullmatch(r"-O\d+,[a-z]", token):
                    raw.extend(p for p in token.split(",") if p)
                else:
                    raw.append(token)
        flags = raw
    names = json.loads(Path(a.units).read_text())
    import sqlite3
    db = sqlite3.connect(ROOT / "scratch/data/project.db")
    jobs = []
    for u in names:
        m, _, n = u.rpartition(":")
        if not n:
            m, n = "main", u
        row = db.execute("select text_size from unit where module=? and name=?", (m, n)).fetchone()
        size = row[0] if row else 0
        if not (a.min <= size <= a.max):
            continue
        jobs.append({"unit": u, "compiler": a.compiler, "flags": flags, "post": a.post})
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows = list(ex.map(one, jobs))
    rows.sort(key=lambda r: (not r["ok"], r["unit"]))
    exact = [r for r in rows if r["ok"]]
    for r in rows:
        if r["ok"]:
            print(f"EXACT  {r['unit']}")
        elif r.get("sections"):
            print(f"close  {r['unit']:<22} {r['sections']}")
        else:
            print(f"FAIL   {r['unit']:<22} {r.get('why')} {r.get('error') or ''}")
    print(f"\n{len(exact)}/{len(rows)} exact by transcription")
    Path(a.out).write_text(json.dumps(rows, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
