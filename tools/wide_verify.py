#!/usr/bin/env python3
"""Re-verify a wide-matrix harvest and split its near-misses into classes.

`tools/prior_harvest.py` measures `.text` on the whole compiler x flag matrix and stops
there: a row that reads 100% may still fail the install, because the criterion that matters
is the whole object - every section retail owns, the relocation kinds, and no extra section.
`install_units.verify` is the authority on that, and this tool applies the *same* chain
(build with the `-Cpp_exceptions on` retry, the registered post step, link_alias,
reloc_offset_alias, autopost, jumptable_sym/pool_sym, and the extab rename with its derived
fallback, then the symbol-binding check) so a verdict here is the verdict the install will
give.

What survives as `clean` is what `--manifest` may carry. What measures 100% text but fails
on relocations or sections is reported as `needs-tu`: the body reproduces the code but the
unit cannot be promoted without a translation-unit change, which moves main.dol. Everything
else is a near miss and is left to the lanes that own that failure class.

    python3 tools/wide_verify.py --db /var/tmp/w_wide/wide.db --out /var/tmp/w_wide/obj \\
        --jobs 8 --manifest /var/tmp/w_wide/clean.json

Every verdict is written to `wide_verify` in the same database.
"""
from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import mwcomment  # noqa: E402

CONF = ROOT / "config" / "GF7E01"
WORK = Path("/var/tmp/w_wide/obj")
SCHEMA = """
create table if not exists wide_verify (
  unit text primary key, module text, src text, compiler text, flags text,
  pct real, reloc_equal int, extra text, sections text, binding text,
  cls text, ts real);
"""


def stage_source(src: Path) -> Path:
    """Short, unique basename: mwcc reads no more than 63 characters of it."""
    import hashlib
    st = src.stat()
    tag = hashlib.sha1(f"{src}:{st.st_mtime_ns}:{st.st_size}".encode()).hexdigest()[:16]
    suf = ".cp" if src.suffix.lower() in (".cp", ".cpp", ".cc") else ".c"
    dst = WORK / "src" / f"v{tag}{suf}"
    if not dst.exists():
        dst.parent.mkdir(parents=True, exist_ok=True)
        tmp = dst.with_suffix(dst.suffix + f".{os.getpid()}.tmp")
        tmp.write_bytes(src.read_bytes())
        tmp.replace(dst)
    return dst


def post_chain(obj: Path, retail: Path, stem: str) -> None:
    """Exactly the postprocessing `install_units.verify` applies before scoring."""
    snap = mwcomment.snapshot(obj)
    try:
        registered = json.loads((CONF / "unit_post.json").read_text())
    except Exception:  # noqa: BLE001 - no registry is the same as no registered step
        registered = {}
    post = registered.get(stem) or registered.get(f"wide:{stem}")
    if post:
        subprocess.run(post.replace("$python", sys.executable), shell=True, cwd=ROOT,
                       capture_output=True, check=False)
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)
    if not post:
        for tool in ("jumptable_sym.py", "pool_sym.py"):
            t = ROOT / "tools" / tool
            if t.is_file():
                subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                               capture_output=True, check=False)
    try:
        renames = json.loads((CONF / "extab_rename.json").read_text()).get(stem)
    except Exception:  # noqa: BLE001
        renames = None
    if renames:
        subprocess.run([sys.executable, str(ROOT / "tools" / "extab_rename.py"),
                        str(obj), *renames], capture_output=True, check=False)
    mwcomment.resync(snap, obj)


def extab_pairs(obj: Path, retail: Path) -> list[str]:
    """Positional map of a candidate's @N extab labels onto retail's @etb_/@eti_ names."""
    import re
    local = re.compile(r"^@\d+$")
    tr, cr = M.relocations(retail), M.relocations(obj)
    pairs: list[str] = []
    for section in ("extab", "extabindex"):
        a = [line.split()[-1].split("+")[0] for line in tr.get(section, [])]
        b = [line.split()[-1].split("+")[0] for line in cr.get(section, [])]
        if len(a) != len(b):
            return []
        for want, have in zip(a, b):
            if want == have:
                continue
            if local.match(have) and want.startswith("@et"):
                pairs.append(f"{have}={want}")
            else:
                return []
    return pairs


def binding(obj: Path, name: str) -> str:
    nm = M.BIN / "powerpc-eabi-nm"
    out = M.run([str(nm), "--defined-only", str(obj)]).stdout
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[2] == name:
            return parts[1]
    return ""


def one(row: dict) -> dict:
    unit, module, stem = row["unit"], row["module"], row["unit"].split(":", 1)[-1]
    retail = M.unit_paths(module, stem)["retail"]
    src = stage_source(Path(row["src"]))
    obj = WORK / "verify" / f"{module}__{stem}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, _log, used = M.build_like_install(src, obj, row["compiler"],
                                          list(json.loads(row["flags"])), retail)
    if not ok:
        return {**row, "cls": "rebuild-fail", "pct": 0.0, "reloc_equal": 0,
                "extra": "", "sections": "", "binding": ""}
    post_chain(obj, retail, stem)
    r = M.score(module, stem, obj, retail=retail)
    if not (r.get("ok") and r.get("reloc_equal")):
        pairs = extab_pairs(obj, retail)
        if pairs:
            subprocess.run([sys.executable, str(ROOT / "tools" / "extab_rename.py"),
                            str(obj), *pairs], capture_output=True, check=False)
            r = M.score(module, stem, obj, retail=retail)
    want_b, got_b = binding(retail, stem), binding(obj, stem)
    if want_b and got_b and want_b.isupper() != got_b.isupper():
        cls = "binding"
    elif r.get("ok") and r.get("pct") == 100.0 and r.get("reloc_equal") \
            and not r.get("extra_sections"):
        cls = "clean"
    elif r.get("pct") == 100.0:
        cls = "needs-tu"
    else:
        cls = "near"
    return {**row, "cls": cls, "pct": r.get("pct"), "flags": json.dumps(used),
            "reloc_equal": 1 if r.get("reloc_equal") else 0,
            "extra": ",".join(r.get("extra_sections") or []),
            "sections": json.dumps(r.get("sections", {})),
            "binding": f"{want_b}|{got_b}"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--db", default="/var/tmp/w_wide/wide.db")
    ap.add_argument("--out", default="/var/tmp/w_wide/obj")
    ap.add_argument("--min-pct", type=float, default=99.0,
                    help="only re-verify units whose best measured text is this close")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--manifest", default="")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--sweep-db", default="",
                    help="verify the text-exact rows of a tools/extab_sweep.py database "
                         "instead of the wide_score table; every row is scored as a whole "
                         "unit, which is the only verdict the install accepts")
    a = ap.parse_args(argv)

    global WORK
    WORK = Path(a.out)
    import sqlite3
    if a.sweep_db:
        return verify_sweep(a)
    con = sqlite3.connect(a.db)
    con.executescript(SCHEMA)
    rows = [dict(zip(("unit", "module", "src", "compiler", "flags", "pct"), r)) for r in
            con.execute("""
                select s.unit, s.module, s.src, s.compiler, s.flags, max(s.pct)
                from wide_score s
                group by s.unit having max(coalesce(s.pct,-1)) >= ?
                order by max(s.pct) desc""", (a.min_pct,))]
    # One row per unit: the best (compiler, flags) that produced it.
    picked = {}
    for r in rows:
        bare = r["unit"].split(":", 1)[-1]
        best = con.execute("""
            select src, compiler, flags from wide_score
            where unit=? and module=? and pct=(select max(pct) from wide_score
                                              where unit=? and module=?)
            limit 1""", (bare, r["module"], bare, r["module"])).fetchone()
        # wide_score stores the bare unit; the manifest needs module:unit or install_units
        # assumes "main" and copies a REL unit's source into the executable's tree.
        key = f"{r['module']}:{bare}"
        if best:
            picked[key] = {**r, "unit": key, "src": best[0], "compiler": best[1],
                           "flags": json.dumps(best[2].split())}
    con.close()
    todo = [picked[u] for u in picked
            if u not in {x[0] for x in sqlite3.connect(a.db).execute(
                "select unit from wide_verify")}]
    if a.limit:
        todo = todo[: a.limit]
    print(f"{len(todo)} units to verify at >= {a.min_pct}%", flush=True)
    out = sqlite3.connect(a.db)
    done = 0
    results = []
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for r in ex.map(one, todo):
            results.append(r)
            out.execute("insert or replace into wide_verify values (?,?,?,?,?,?,?,?,?,?,?,?)",
                        (r["unit"], r["module"], r["src"], r["compiler"], r["flags"],
                         r["pct"], r["reloc_equal"], r["extra"], r["sections"],
                         r["binding"], r["cls"], time.time()))
            done += 1
            if done % 25 == 0:
                out.commit()
                print(f"  {done}/{len(todo)}", flush=True)
    out.commit()
    out.close()
    clean = [r for r in results if r["cls"] == "clean"]
    if a.manifest:
        Path(a.manifest).write_text(json.dumps(
            [{"unit": r["unit"], "src": r["src"], "compiler": r["compiler"],
              "flags": json.loads(r["flags"]), "post": ""} for r in clean], indent=1) + "\n")
    from collections import Counter
    print(f"classes: {dict(Counter(r['cls'] for r in results))}")
    for r in results:
        if r["cls"] != "clean":
            print(f"  {r['cls']:12s} {r['unit']:34s} {r['pct']} reloc={r['reloc_equal']} "
                  f"extra={r['extra']}")
    return 0


def verify_sweep(a) -> int:
    """Whole-unit verdict for the text-exact rows a tiered sweep recorded."""
    import sqlite3
    from collections import Counter
    sw = sqlite3.connect(a.sweep_db)
    rows = sw.execute("""
        select unit, path, compiler, flags, rt_size from score
        where text_pct=100 group by unit having max(text_pct)=100""").fetchall()
    sw.close()
    q = sqlite3.connect(ROOT / "scratch" / "data" / "project.db")
    todo = []
    for unit, path, compiler, flags, rt_size in rows:
        mods = [r[0] for r in q.execute("select module from queue where unit=?", (unit,))]
        if not mods:
            mods = [r[0] for r in q.execute("select module from unit where name=?", (unit,))]
        mod = mods[0] if mods else "main"
        for m in mods:
            try:
                if M.unit_paths(m, unit)["retail"].is_file():
                    mod = m
                    break
            except OSError:
                continue
        todo.append({"unit": f"{mod}:{unit}", "module": mod, "src": path,
                     "compiler": compiler, "flags": json.dumps(flags.split())})
    q.close()
    out = sqlite3.connect(a.db)
    out.executescript(SCHEMA)
    print(f"{len(todo)} text-exact units to verify", flush=True)
    results = []
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for r in ex.map(one, todo):
            results.append(r)
            out.execute("insert or replace into wide_verify values (?,?,?,?,?,?,?,?,?,?,?,?)",
                        (r["unit"], r["module"], r["src"], r["compiler"], r["flags"],
                         r["pct"], r["reloc_equal"], r["extra"], r["sections"],
                         r["binding"], r["cls"], time.time()))
    out.commit()
    out.close()
    clean = [r for r in results if r["cls"] == "clean"]
    if a.manifest:
        Path(a.manifest).write_text(json.dumps(
            [{"unit": r["unit"], "src": r["src"], "compiler": r["compiler"],
              "flags": json.loads(r["flags"]), "post": ""} for r in clean], indent=1) + "\n")
    print(f"classes: {dict(Counter(r['cls'] for r in results))}")
    for r in results:
        print(f"  {r['cls']:12s} {r['unit']:34s} {r['pct']} reloc={r['reloc_equal']} "
              f"extra={r['extra']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
