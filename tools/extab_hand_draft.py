#!/usr/bin/env python3
"""Draft extab units with m2c under an inferred prototype, then sweep to byte-exact.

`build/GF7E01/ctx.h` only declares symbols some earlier unit referenced, and an `auto_fn_*`
unit has no entry at all. Without an entry m2c cannot see the ABI, so a leaf taking
(r3 = f32*, r4 = f32*, f1 = f32) comes back as `u32 f(f32,f32,f32,f32,f32,f32)` full of
"Read from unset register $r3". One extra `extern` line in the context fixes the whole body:
m2c assigns parameter registers from the declaration (measured on auto_fn_800E33E0: 11
unset-register errors -> a clean structured body).

The prototype is inferred from m2c itself rather than from a register liveness guess: lift
once against the stock context, read the "Read from unset register $rN" set out of that
output, then declare every argument register up to the highest one seen. Lift again, and
sweep compiler x flags. Two spellings of the GPR arguments (`void *` and `s32`) are tried
because the same machine code is reachable from either.

    python3 tools/extab_hand_draft.py --limit 60 --jobs 8
    python3 tools/extab_hand_draft.py --units auto_fn_800E33E0_text
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import sqlite3
import subprocess
import sys
import traceback
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "extab_hand_draft"
CTX = ROOT / "build" / "GF7E01" / "ctx.h"

COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]
EXC = ["-Cpp_exceptions", "on"]
FLAGSETS = [
    ["-O4,p"] + EXC,
    ["-O4,s"] + EXC,
    ["-O3,p"] + EXC,
    ["-O2,p"] + EXC,
    ["-O4,p"] + EXC + ["-sdata", "0", "-sdata2", "0"],
    ["-O4,s"] + EXC + ["-use_lmw_stmw", "off"],
    ["-O4,p"] + EXC + ["-fp_contract", "off"],
    ["-O4,p"] + EXC + ["-opt", "nopeephole"],
]

UNSET = re.compile(r"Read from unset register \$([rf])(\d+)")
M2C = shutil.which("m2c") or str(Path.home() / ".local/bin/m2c")

LINE = re.compile(r"^/\*\s*[0-9A-F]{8}\s+[0-9A-F]{8}\s+[0-9A-F]{2}(?: [0-9A-F]{2}){3}\s*\*/\s*(.*)$")
NO_DEST = {
    "cmpwi", "cmpi", "cmpw", "cmplwi", "cmpli", "cmplw", "fcmpu", "fcmpo",
    "stb", "sth", "stw", "stfs", "stfd", "stbu", "sthu", "stwu", "stfsu", "stfdu",
    "stbx", "sthx", "stwx", "stfsx", "stfdx", "stfiwx", "stwcx.", "stwc.", "sthc.",
    "stfsux", "stfdux", "stfwx", "stbux", "sthux", "stwux",
    "trap", "tw", "twi", "nop", "sync", "isync", "eieio",
}
GPR = [f"r{i}" for i in range(3, 11)]
FPR = [f"f{i}" for i in range(1, 9)]


def _regs(text: str) -> list[str]:
    return re.findall(r"\b(r\d+|f\d+)\b", text.split("#")[0])


def arg_regs(lines: list[str]) -> tuple[int, int]:
    """Highest GPR/FPR argument index read before written: (hi_gpr, hi_fpr)."""
    defined: set[str] = set()
    hi_g, hi_f = 2, 0
    for raw in lines:
        m = LINE.match(raw.strip())
        if not m:
            continue
        ins = m.group(1).split("#")[0].strip()
        if not ins:
            continue
        parts = ins.split(None, 1)
        op = parts[0]
        rest = parts[1] if len(parts) > 1 else ""
        regs = _regs(rest)
        if op.startswith("b") or op in ("bctrl", "bl", "blr", "bdnz", "bdz", "bc"):
            continue
        writes = [] if op in NO_DEST else regs[:1]
        srcs = regs[1:] if writes else regs
        for r in srcs:
            if r in defined:
                continue
            if r in GPR:
                hi_g = max(hi_g, int(r[1:]))
            elif r in FPR:
                hi_f = max(hi_f, int(r[1:]))
        defined.update(writes)
    return hi_g, hi_f



def _m2c(asm_path: Path, ctx: Path, gotos: bool) -> str:
    cmd = [M2C, "-t", "ppc-mwcc", "--valid-syntax", "--context", str(ctx)]
    if gotos:
        cmd.append("--gotos-only")
    cmd.append(str(asm_path))
    env = {**os.environ, "PYTHONPATH": f"{ROOT / 'tools'}:{os.environ.get('PYTHONPATH', '')}"}
    proc = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True, env=env)
    return proc.stdout if proc.stdout.strip() else ""


def unit_protos(asm_path: Path) -> list[tuple[str, int, int]]:
    """(name, hi_gpr, hi_fpr) per .fn block in the unit."""
    out: list[tuple[str, list[str]]] = []
    cur = None
    for raw in asm_path.read_text(errors="replace").splitlines():
        s = raw.strip()
        if s.startswith(".fn "):
            cur = (s.split()[1].rstrip(","), [])
            out.append(cur)
        elif s.startswith(".endfn"):
            cur = None
        elif cur is not None:
            cur[1].append(raw)
    return [(n, *arg_regs(ls)) for n, ls in out]


def lift(module: str, unit: str, base: Path) -> list[str]:
    """m2c lifts of one unit under prototypes inferred from its argument registers."""
    paths = M.unit_paths(module, unit)
    asm_text = paths["asm"].read_text(errors="replace")
    aug = M.augment_with_jump_tables(asm_text, module)
    asm_path = paths["asm"]
    if aug != asm_text:
        asm_path = base.with_suffix(".asm.s")
        asm_path.write_text(aug)
    stock = CTX.read_text() if CTX.is_file() else ""
    protos = unit_protos(asm_path)
    variants = []
    for gtype in ("void *", "s32"):
        decls = []
        for name, g, f in protos:
            args = [gtype] * (g - 2) + ["f32"] * f
            decls.append(f"extern void {name}({', '.join(args) if args else 'void'});")
        variants.append(decls)
    texts = []
    for i, decls in enumerate(variants):
        ctx = _ctx(stock, decls, base.with_suffix(f".ctx{i}.h"))
        text = _m2c(asm_path, ctx, False) or _m2c(asm_path, ctx, True)
        if text and "Decompilation failure" not in text:
            texts.append(text)
    return texts


def _ctx(stock: str, decls: list[str], path: Path) -> Path:
    path.write_text(stock + "\n/* inferred unit prototypes */\n" + "\n".join(decls) + "\n")
    return path



def _fn_name(asm_path: Path) -> str:
    for raw in asm_path.read_text(errors="replace").splitlines():
        s = raw.strip()
        if s.startswith(".fn "):
            return s.split()[1].rstrip(",")
    return "fn_unknown"


def one(job: tuple[str, str, str]) -> dict:
    module, unit, outdir = job
    out = Path(outdir)
    (out / "lift").mkdir(parents=True, exist_ok=True)
    stem = f"{module}__{unit}"
    src = out / "lift" / f"{stem}.c"
    res = {"unit": unit, "module": module, "exact": False, "pct": 0.0}
    try:
        raws = lift(module, unit, out / stem)
    except SystemExit:
        return {**res, "why": "lift-failed"}
    except Exception:
        return {**res, "why": "lift-error:" + traceback.format_exc(limit=0).strip()[:90]}
    if not raws:
        return {**res, "why": "m2c-failed"}
    srcs = []
    for i, raw in enumerate(raws):
        try:
            text = M.sanitize_source(raw, module)
        except Exception:
            text = raw
        if "#include" not in text:
            text = '#include "types.h"\n\n' + text
        p = src if i == 0 else out / "lift" / f"{stem}.v{i}.c"
        p.write_text(text)
        srcs.append(p)
    obj = out / f"{stem}.o"
    best = None
    for cand in srcs:
        if not M.build(cand, obj, "GC/1.3", ["-O4,p"] + EXC)[0]:
            fixed = None
            try:
                fixed = M.autofix_compile(cand.read_text(), compiler="GC/1.3")
            except Exception:
                fixed = None
            if not fixed:
                continue
            cand.write_text(fixed)
        for comp in COMPILERS:
            for flags in FLAGSETS:
                ok, _log = M.build(cand, obj, comp, flags)
                if not ok:
                    continue
                r = M.score(module, unit, obj)
                if r.get("ok"):
                    keep = out / f"{stem}.{comp.replace('/', '_')}.c"
                    keep.write_text(cand.read_text())
                    return {**res, "exact": True, "pct": 100.0, "compiler": comp,
                            "flags": flags, "src": str(keep), "why": "exact"}
                pct = r.get("pct") or 0.0
                if best is None or pct > best["pct"]:
                    best = {"pct": pct, "compiler": comp, "flags": flags, "src": str(cand),
                            "first_diff": r.get("first_diff"), "sections": r.get("sections")}
    if best is None:
        return {**res, "why": "no-compile", "src": str(srcs[0])}
    keep = out / f"{stem}.best.c"
    keep.write_text(Path(best["src"]).read_text())
    best["src"] = str(keep)
    return {**res, **best,
            "why": f"near {best['pct']:.2f}% {best['compiler']} {' '.join(best['flags'])}"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*")
    ap.add_argument("--module", default="main")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--out", default=str(OUT))
    ap.add_argument("--tag", default="extab-draft-sweep")
    ap.add_argument("--retry", action="store_true")
    a = ap.parse_args(argv)

    conn = sqlite3.connect(DB)
    conn.execute("create table if not exists extab_hand_draft_tried (unit text primary key)")
    if a.units:
        units = [(a.module, u) for u in a.units]
    else:
        rows = list(conn.execute(
            "select module, unit from queue where blocker='extab' order by bytes"))
        done = set() if a.retry else {r[0] for r in
                                      conn.execute("select unit from extab_hand_draft_tried")}
        units = [(m, u) for m, u in rows if u not in done]
        if a.limit:
            units = units[: a.limit]

    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    results = []
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for r in pool.map(one, [(m, u, str(out)) for m, u in units], chunksize=1):
            results.append(r)
            if r.get("exact"):
                print(f"EXACT {r['module']}:{r['unit']} {r['compiler']} "
                      f"{' '.join(r['flags'])}", flush=True)
    exact = [r for r in results if r.get("exact")]
    manifest = []
    for r in exact:
        e = {"unit": r["unit"], "src": r["src"], "compiler": r["compiler"], "flags": r["flags"]}
        if r["module"] != "main":
            e["module"] = r["module"]
        manifest.append(e)
    (out / "manifest.json").write_text(json.dumps(manifest, indent=1) + "\n")
    (out / "best.json").write_text(json.dumps(
        sorted((r for r in results if not r.get("exact")),
               key=lambda r: -(r.get("pct") or 0.0)), indent=1) + "\n")
    conn.executemany("insert or ignore into extab_hand_draft_tried values (?)",
                     [(r["unit"],) for r in results])
    try:
        conn.executemany(
            "insert into attempt (ts, unit, approach, tool, match_pct, bytes_equal, notes)"
            " values (strftime('%s','now'),?,?,?,?,?,?)",
            [(r["unit"], a.tag, r.get("compiler") or "", r.get("pct") or 0.0,
              1 if r.get("exact") else 0, (r.get("why") or "")[:200]) for r in results])
    except sqlite3.Error:
        pass
    conn.commit()
    why: dict[str, int] = {}
    for r in results:
        k = (r.get("why") or "").split()[0]
        why[k] = why.get(k, 0) + 1
    print(json.dumps({"tried": len(results), "exact": len(exact), "why": why}, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
