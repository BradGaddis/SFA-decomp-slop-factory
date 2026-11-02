#!/usr/bin/env python3
"""Score Ghidra's decompilation of every unmatched unit, next to m2c's best.

`ghidra_lift.py` matches one Ghidra function to one unit, which is enough for a
sample but not for a census: a unit with several functions needs all of them in
the translation unit, and no lane has ever compared the two reconstructions
across the population.  This driver assembles each unmatched unit's *complete*
Ghidra body set (all of its function addresses, in address order), repairs it
with `gh2_remedy`, makes it compile with `lift_scaffold`, and scores it against
the retail object with the same `match.score` the install lane uses.

Output is a database row per unit, so the comparison survives the session:

    gh2_atlas(module, unit, bytes, m2c_pct, gh_pct, delta, built, ok, reloc,
              extra, nfuncs, nhave, err, compiler, flags, src, ts)

It does not install, link, or touch src/ or config/.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import gh2_remedy as R  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
BLOCK = re.compile(r"/\* ==== (\S+) @ ([0-9a-fA-Fx]+) ==== \*/")

SCHEMA = """
CREATE TABLE IF NOT EXISTS gh2_atlas (
    module TEXT NOT NULL, unit TEXT NOT NULL,
    bytes INTEGER, m2c_pct REAL, gh_pct REAL, delta REAL,
    built INTEGER, ok INTEGER, reloc INTEGER, extra TEXT,
    nfuncs INTEGER, nhave INTEGER, err TEXT,
    compiler TEXT, flags TEXT, src TEXT, ts REAL,
    PRIMARY KEY (module, unit));
"""

LOCAL_DECL = re.compile(r"^\s*([A-Za-z_][\w ]*?)\s*\*?\s*(\w+)\s*;\s*$", re.M)
CALL_ASSIGN = re.compile(r"(\w+)\s*=\s*([A-Za-z_]\w*)\s*\(")
KEYWORDS = {
    "if", "while", "for", "switch", "return", "do", "else", "sizeof", "case",
    "goto", "break", "continue", "default", "typedef", "struct", "union", "enum",
}


def connect() -> sqlite3.Connection:
    conn = sqlite3.connect(DB, timeout=60)
    conn.execute("PRAGMA busy_timeout=60000")
    conn.executescript(SCHEMA)
    return conn


def split_functions(text: str) -> list[dict]:
    out, pos = [], 0
    marks = list(BLOCK.finditer(text))
    for i, m in enumerate(marks):
        end = marks[i + 1].start() if i + 1 < len(marks) else len(text)
        body = text[m.end():end].strip()
        if body:
            out.append({"name": m.group(1), "addr": int(m.group(2), 16), "body": body})
    return out


def func_names() -> dict[int, str]:
    """address -> the split's name, from symbols.txt function entries."""
    out: dict[int, str] = {}
    for line in (ROOT / "config" / "GF7E01" / "symbols.txt").read_text(errors="replace").splitlines():
        m = re.match(r"^(\S+)\s*=\s*(\.\w+):(0x[0-9A-Fa-f]+);\s*//\s*type:function", line)
        if m:
            out[int(m.group(3), 16)] = R.sanitize(m.group(1))
    return out


def callee_prototypes(body: str, names: set[str]) -> str:
    """Declare the renamed callees, with the return type their use implies.

    Ghidra's call sites assign to its own temporaries (`fVar1`, `puVar9`), whose
    declared type is printed at the top of the body, so the return type is
    recoverable rather than invented.  A call whose result is discarded gets
    `u32`, which keeps the call legal without inventing a void function.
    """
    ltypes: dict[str, str] = {}
    for m in LOCAL_DECL.finditer(body):
        ty = " ".join(m.group(1).split())
        ltypes.setdefault(m.group(2), ty)
    ret: dict[str, str] = {}
    for m in CALL_ASSIGN.finditer(body):
        lhs, fn = m.group(1), m.group(2)
        if fn not in names or fn in KEYWORDS:
            continue
        ty = ltypes.get(lhs, "u32")
        ty = re.sub(r"\b(undefined8|undefined4|undefined2|undefined1|undefined)\b",
                    lambda g: R.TYPE_MAP[g.group(1)], ty)
        ret[fn] = ty
    lines = []
    for fn in sorted(names):
        lines.append(f"extern {ret.get(fn, 'u32')} {fn}();")
    return "\n".join(lines)


PREAMBLE = '#include "types.h"\n'
GHIDRA_TYPES = """\
typedef unsigned int size_t;
typedef int ssize_t;
typedef int ptrdiff_t;
typedef int intptr_t;
typedef unsigned int uintptr_t;
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef signed long long int64_t;
typedef unsigned long long uint64_t;
typedef int bool;
typedef void (*code_t)();
#define true 1
#define false 0
"""


def assemble(unit: str, bodies: list[tuple[int, str]], names: dict[int, str]) -> str:
    chunks, decls, callees = [], {}, set()
    defined = {names[a] for a, _ in bodies if a in names}
    known = set(names.values())
    for addr, body in bodies:
        rep = R.Repair(body, names)
        text, d = rep.run()
        decls.update(d)
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", text):
            if m.group(1) in known:
                callees.add(m.group(1))
        chunks.append(text)
    joined = "\n".join(chunks)
    # Ghidra's raw import already carries the split's names for globals,
    # functions and strings it could seed; they need declarations just like the
    # ones this repair introduced.
    for ident in set(re.findall(r"\b([A-Za-z_]\w*)\b", joined)):
        if ident in decls or ident in defined or ident in callees:
            continue
        if ident in known:
            decls[ident] = "@fn"
            callees.add(ident)
            continue
        ty = R.hint_type(ident)
        if ty:
            decls[ident] = ty
    head = [PREAMBLE, GHIDRA_TYPES]
    head += R.decl_lines(decls)
    protos = callee_prototypes(joined, callees - defined)
    if protos:
        head.append(protos)
    return "\n".join(head) + "\n" + joined + "\n"


def derive_extab_pairs(obj: Path, retail: Path) -> list[str] | None:
    """Positional map from a candidate's local @N extab symbols to retail's names.

    The installer derives this itself at install time; measuring without the
    same rewrite marks every unit that owns an exception table as
    reloc-different, which is a tool artefact, not a body defect.
    """
    tr, cr = M.relocations(retail), M.relocations(obj)
    pairs = []
    for section in ("extab", "extabindex"):
        a = [line.split()[-1].split("+")[0] for line in tr.get(section, [])]
        b = [line.split()[-1].split("+")[0] for line in cr.get(section, [])]
        if len(a) != len(b):
            return None
        for want, have in zip(a, b):
            if want == have:
                continue
            if re.fullmatch(r"@\w+", have) and want.startswith("@et"):
                pairs.append(f"{have}={want}")
            else:
                return None
    return pairs or None


def fix_extab(module: str, unit: str, obj: Path, retail: Path) -> None:
    pairs = derive_extab_pairs(obj, retail) or M.extab_rename_pairs(module, unit, obj)
    if pairs:
        subprocess.run([sys.executable, str(ROOT / "tools" / "extab_rename.py"),
                        str(obj), *pairs], capture_output=True, check=False)


def score_unit(job: dict) -> dict:
    module, unit = job["module"], job["unit"]
    paths = M.unit_paths(module, unit)
    retail = paths["retail"]
    src = job["src"]
    obj = Path(job["out"]) / (unit + "." + job.get("variant", "src") + ".o")
    row = {"module": module, "unit": unit, "src": str(src),
           "bytes": job["bytes"], "m2c_pct": job["m2c_pct"],
           "nfuncs": job["nfuncs"], "nhave": job["nhave"],
           "compiler": "GC/1.3", "flags": "-O4,p", "err": ""}
    if not retail.is_file():
        row.update(built=0, ok=0, err="no retail object")
        return row
    if not Path(src).is_file():
        row.update(built=0, ok=0, err="no ghidra body for this unit")
        return row
    flags = M.with_module_flags(module, ["-O4,p"])
    ok, log, used = M.build_like_install(src, obj, "GC/1.3", flags, retail)
    row["flags"] = " ".join(used)
    if not ok:
        row.update(built=0, ok=0, gh_pct=0.0,
                   err=(log.strip().splitlines() or ["?"])[-1][:300])
        return row
    sc = M.score(module, unit, obj, retail)
    if not sc.get("reloc_equal"):
        fix_extab(module, unit.split(":")[-1], obj, retail)
        sc = M.score(module, unit, obj, retail)
    row.update(built=1, ok=int(bool(sc.get("ok"))),
               gh_pct=float(sc.get("pct") or 0.0),
               reloc=sc.get("reloc_equal"), extra=sc.get("extra_sections"))
    row["delta"] = row["gh_pct"] - (row["m2c_pct"] or 0.0)
    return row


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--c", required=True)
    ap.add_argument("--module", default="main")
    ap.add_argument("--out", default="/var/tmp/w_gh2/atlas")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--only", default="", help="comma-separated unit names")
    ap.add_argument("--calibrate", type=int, default=0,
                    help="score N already-matched units instead: a repair that "
                         "cannot reproduce a known-exact unit is broken")
    a = ap.parse_args(argv)
    out = Path(a.out)
    (out / "src").mkdir(parents=True, exist_ok=True)
    (out / "src_nofold").mkdir(parents=True, exist_ok=True)
    (out / "obj").mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(out / "tmp"))

    funcs = split_functions(Path(a.c).read_text(errors="replace"))
    by_addr = {f["addr"]: f["body"] for f in funcs}
    names = func_names()

    conn = connect()
    where = "u.status='matched'" if a.calibrate else "u.status!='matched'"
    rows = list(conn.execute(
        "SELECT u.name, u.functions, u.text_size, wa.bytes, wa.best_pct "
        "FROM unit u LEFT JOIN wall_atlas_unit wa "
        "  ON wa.module=u.module AND wa.unit=u.name "
        f"WHERE u.module=? AND {where} ORDER BY u.name", (a.module,)))
    if a.calibrate:
        rows = [r for r in rows if r[2] <= 400][: a.calibrate]
    fnrows: dict[str, list[int]] = {}
    for unit, addr in conn.execute(
            "SELECT unit, address FROM function WHERE module=? ORDER BY address", (a.module,)):
        fnrows.setdefault(unit, []).append(addr)

    jobs = []
    for unit, nfuncs, text_size, bytes_, best in rows:
        if a.only and unit not in a.only.split(","):
            continue
        addrs = fnrows.get(unit, [])
        bodies = [(ad, by_addr[ad]) for ad in addrs if ad in by_addr]
        jobs.append({"module": a.module, "unit": unit, "bytes": bytes_ or text_size,
                     "m2c_pct": best or 0.0, "nfuncs": nfuncs,
                     "nhave": len(bodies), "addrs": addrs, "bodies": bodies,
                     "out": str(out / "obj")})
    if a.limit:
        jobs = jobs[:a.limit]
    print(f"gh2_atlas: {len(jobs)} unmatched units, "
          f"{sum(1 for j in jobs if j['bodies'])} have Ghidra bodies", flush=True)

    for j in jobs:
        for variant, fold in (("src", "1"), ("src_nofold", "0")):
            src = out / variant / (j["unit"] + ".c")
            if j["bodies"]:
                os.environ["GH2_FOLD"] = fold
                src.write_text(assemble(j["unit"], j["bodies"], names))
            j.setdefault("srcs", {})[variant] = out / variant.replace("src", "fixed") / (j["unit"] + ".c")
    os.environ["GH2_FOLD"] = "1"

    # Ghidra's bodies need the same diagnostic-driven scaffold pass m2c's do:
    # a Ghidra TU routinely has ten errors (its own types, unknown globals,
    # unprototyped callees), and mwcc aborts before any of it is measurable.
    for variant in ("src", "src_nofold"):
        subprocess.run([sys.executable, str(ROOT / "tools" / "lift_scaffold.py"),
                        "--dir", str(out / variant), "--out", str(out / variant.replace("src", "fixed")),
                        "--jobs", str(a.jobs), "--quiet"],
                       cwd=ROOT, check=False)

    t0 = time.time()
    tasks = []
    for j in jobs:
        for variant, src in j["srcs"].items():
            tasks.append({**j, "src": src, "variant": variant})
    results = []
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for i, row in enumerate(pool.map(score_unit, tasks), 1):
            results.append(row)
            if i % 200 == 0:
                el = time.time() - t0
                print(f"  {i}/{len(tasks)}  {el:.0f}s  "
                      f"({el / i:.2f}s/unit)", flush=True)
    # Keep the better spelling per unit: which of Ghidra's access casts to keep
    # is not decidable from the source alone, only from the bytes it produces.
    best: dict[str, dict] = {}
    for r in results:
        cur = best.get(r["unit"])
        key = lambda x: (x.get("built") or 0, x.get("gh_pct") or 0.0)
        if cur is None or key(r) > key(cur):
            best[r["unit"]] = r
    results = list(best.values())
    conn.executemany(
        "INSERT OR REPLACE INTO gh2_atlas VALUES "
        "(:module,:unit,:bytes,:m2c_pct,:gh_pct,:delta,:built,:ok,:reloc,:extra,"
        ":nfuncs,:nhave,:err,:compiler,:flags,:src,:ts)",
        [{"module": r["module"], "unit": r["unit"], "bytes": r.get("bytes"),
          "m2c_pct": r.get("m2c_pct", 0.0), "gh_pct": r.get("gh_pct", 0.0),
          "delta": r.get("delta", 0.0), "built": r.get("built", 0),
          "ok": r.get("ok", 0), "reloc": r.get("reloc"),
          "extra": json.dumps(r.get("extra") or []),
          "nfuncs": r.get("nfuncs"), "nhave": r.get("nhave"), "err": r.get("err", "")[:300],
          "compiler": r.get("compiler"), "flags": r.get("flags"), "src": r.get("src"),
          "ts": time.time()} for r in results])
    conn.commit()
    built = [r for r in results if r.get("built")]
    hits = [r for r in built if r.get("ok")]
    print(f"gh2_atlas: {len(built)} built, {len(hits)} exact of {len(results)}")
    for r in sorted(hits, key=lambda r: -(r.get("bytes") or 0))[:20]:
        print(f"  HIT {r['unit']}  {r['bytes']}B  m2c={r['m2c_pct']:.1f}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
