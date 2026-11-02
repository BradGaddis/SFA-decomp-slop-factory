#!/usr/bin/env python3
"""Score every prior body against its *new per-function* split unit, in one pass.

The split-repair lane broke 44 collapsed `.text` regions into per-function units.
233 of the new units already had a finished body on disk, but that body was scored
against the *collapsed* unit (one object holding 41 functions), so it measured ~0%
and was never reconsidered.  Re-pairing body -> per-function retail object is the
whole trick: nothing about the source has to change for it to be exact.

This driver does the re-pairing in the cheapest order that can still succeed:

  * one short staged copy of the body per unit (mwcc ignores a source basename
    after 63 characters, and a wave's scratch path is often longer than that);
  * `.text` compared before the post chain runs, because the post chain is three
    Python processes and the comparison is a byte slice -- a body whose `.text`
    already differs cannot be rescued by a relocation retarget;
  * the six recipes the corpus actually needs, then the remaining compilers in
    the order the retail prologue idiom implies (`prior_harvest.narrow_compilers`).

Results go to the project database (`split_score` per recipe, `split_sweep` per
unit), never to a text ledger, and `--manifest` emits the `integrate.py --submit`
shape for whatever is exact.

    MWCC_TMP=/var/tmp/w_new2/tmp python3 tools/split_prior_sweep.py \\
        --jobs 6 --manifest /var/tmp/w_new2/manifest.json
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sqlite3
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import mwcomment  # noqa: E402
import prior_harvest as P  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
POST = ["link_alias.py", "reloc_offset_alias.py", "autopost.py"]

# The six recipes the lane's own measurements justify (order = cost order).
FLAGSETS = [
    ["-O4,p"],
    ["-O3,p"],
    ["-O4,p", "-opt", "nostrength"],
    ["-O4,p", "-opt", "nocse"],
    ["-O4,s", "-use_lmw_stmw", "off"],
    ["-O4,p", "-fp_contract", "off"],
]
# Recipes a 6-recipe matrix cannot reach, measured elsewhere in this project:
# `-opt nopeephole` (a body that needs it scores ~0 without it), `-opt nopropagation`
# (keeps a constant-count loop unrolled), `-sdata 0` (pins pool placement),
# `-schedule off` (retail SDK code), and the shared-save prologue family.
EXTRA_FLAGSETS = [
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-opt", "nopropagation"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-schedule", "off"],
    ["-O4,s", "-use_lmw_stmw", "off", "-func_align", "8"],
    ["-O4,p", "-fp_contract", "off", "-opt", "nopeephole"],
]
# Length-gate recipes: the three cheapest shapes whose `.text` size can differ.
GATE = [
    ["-O4,p"],
    ["-O4,s", "-use_lmw_stmw", "off"],
    ["-O4,p", "-opt", "nopeephole"],
]
# Every function split out of one `.text` region came from one TU, so one compiler
# serves the whole region. Measured on `main:__GXSetTmemConfig`: the same body is
# 100% under GC/1.0/1.1/1.2.5n and 14.55% under GC/1.3. So a body at 14% is NOT
# evidence of a wrong body -- never prune a compiler on percentage. Learn the
# region's compiler from the first unit that lands and try it first for the rest.

SCHEMA = """
create table if not exists split_score (
  unit text, module text, src text, sha text, compiler text, flags text,
  pct real, text_equal int, ok int, extra text, ts real,
  primary key (module, unit, sha, compiler, flags));
create index if not exists split_score_unit on split_score(unit);
create table if not exists split_sweep (
  unit text, module text, bytes int, pct real, ok int, compiler text, flags text,
  src text, note text, tried int, ts real,
  primary key (module, unit));
"""


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=60)
    c.executescript(SCHEMA)
    return c


REGION_C: dict[tuple[str, str], str] = {}
REGION_LOCK = threading.Lock()


def pairs(only: list[str] | None = None) -> list[dict]:
    """The 233 new units that already have a prior body, biggest first."""
    c = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    rows = c.execute(
        "select d.module, d.unit, d.bytes, p.path, d.region from split_repair_detail d "
        "join split_prior p on p.module=d.module and p.func=d.unit "
        "where d.has_prior=1 order by d.bytes desc, d.unit").fetchall()
    out = []
    for module, unit, nbytes, path, region in rows:
        if only and unit not in only:
            continue
        out.append({"module": module, "unit": unit, "bytes": nbytes,
                    "src": Path(path), "region": region})
    return out


def stage(src: Path) -> tuple[Path, str]:
    """A short, immutable copy: mwcc truncates a source basename after 63 chars."""
    data = src.read_bytes()
    sha = hashlib.sha256(data).hexdigest()
    suf = ".cp" if src.suffix.lower() in (".cp", ".cpp", ".cc") else ".c"
    dst = Path("/var/tmp/w_new2/src") / f"b{sha[:16]}{suf}"
    if not dst.exists():
        dst.parent.mkdir(parents=True, exist_ok=True)
        tmp = dst.with_name(dst.name + f".{os.getpid()}.tmp")
        tmp.write_bytes(data)
        tmp.replace(dst)
    return dst, sha


def post_chain(obj: Path, retail: Path) -> None:
    snap = mwcomment.snapshot(obj)
    for tool in POST:
        t = ROOT / "tools" / tool
        if t.is_file():
            import subprocess  # noqa: PLC0415
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False, cwd=ROOT)
    mwcomment.resync(snap, obj)


def compilers_for(module: str, unit: str, region: str) -> tuple[list[str], str]:
    """The prologue idiom narrows the list; a region's own hit goes straight to front."""
    asm = Path(M.unit_paths(module, unit)["asm"])
    narrowed, why = P.narrow_compilers(list(P.COMPILERS), asm)
    with REGION_LOCK:
        learned = REGION_C.get((module, region))
    if learned and learned in narrowed:
        return [learned] + [c for c in narrowed if c != learned], why + " + region"
    return narrowed, why


def repair(src: Path, unit: str) -> Path | None:
    """Run the scaffold's diagnostic rule engine; the corpus compile rate is 89%.

    A body that hit `Too many errors printed, aborting program` is not a wrong
    body, it is an unparseable one (`extern f32 @268_8038AA50;` is two rules away
    from compiling), and an unparseable body measures zero everywhere.
    """
    out = Path("/var/tmp/w_new2/rep")
    out.mkdir(parents=True, exist_ok=True)
    import subprocess  # noqa: PLC0415
    subprocess.run([sys.executable, str(ROOT / "tools" / "lift_scaffold.py"),
                    "--src", str(src), "--out", str(out), "--jobs", "1", "--quiet"],
                   capture_output=True, check=False, cwd=ROOT,
                   env=dict(os.environ, MWCC_TMP=os.environ.get("MWCC_TMP", "/var/tmp/w_new2/tmp")))
    cand = out / f"{src.stem}.c"
    if cand.is_file() and cand.read_bytes() != src.read_bytes():
        return cand
    return None


def sweep_unit(p: dict, recipes: list[list[str]], bodies: list[Path]) -> dict:
    module, unit, region = p["module"], p["unit"], p.get("region") or ""
    paths = M.unit_paths(module, unit)
    retail = Path(paths["retail"])
    rt_text = M.section_bytes(retail).get(".text", b"")
    comps, why = compilers_for(module, unit, region)
    work = Path("/var/tmp/w_new2/obj") / f"{module}__{unit}__{os.getpid()}"
    work.mkdir(parents=True, exist_ok=True)
    obj = work / "c.o"
    rows: list[tuple] = []
    best = {"pct": -1.0, "ok": False, "compiler": "", "flags": ""}
    state = {"tried": 0, "nocompile": False, "log": "", "src": bodies[0]}

    def attempt(body: Path, body_sha: str, comp: str, flags: list[str]) -> dict | None:
        state["tried"] += 1
        if obj.exists():
            obj.unlink()
        ok, log, used = M.build_like_install(body, obj, comp, list(flags), retail)
        if not ok or not obj.is_file():
            state["nocompile"] = True
            tail = (log or "").strip().splitlines()[-1:] or [""]
            state["log"] = tail[0][:200]
            return None
        cb = M.section_bytes(obj)
        ct = cb.get(".text", b"")
        text_equal = ct == rt_text
        # Word percent without the post chain (it cannot change .text).
        words = len(rt_text) // 4
        eq = sum(1 for i in range(min(words, len(ct) // 4))
                 if rt_text[i * 4:i * 4 + 4] == ct[i * 4:i * 4 + 4])
        pct = 100.0 * eq / words if words else (100.0 if text_equal else 0.0)
        okk = False
        extra = ""
        if text_equal:
            post_chain(obj, retail)
            sc = M.score(module, unit, obj, retail)
            pct = sc["pct"]
            okk = bool(sc["ok"])
            extra = ",".join(sc.get("extra_sections") or [])
        rows.append((unit, module, str(state["src"]), body_sha, comp,
                     " ".join(flags), pct, int(text_equal), int(okk), extra,
                     time.time()))
        if pct > best["pct"] or (okk and not best["ok"]):
            best.update(pct=pct, ok=okk, compiler=comp, flags=" ".join(flags))
        if okk:
            with REGION_LOCK:
                REGION_C.setdefault((module, region), comp)
            return best
        return {"len_ok": len(ct) == len(rt_text)}

    def run_one(body: Path, body_sha: str) -> dict | None:
        """Gate every (body, compiler) pair on retail's `.text` LENGTH, then spend.

        Byte equality implies equal length, so a build of the wrong size can never
        be exact -- one readelf instead of a twelve-recipe matrix. Measured: this
        turns a 240-compile unit into ~20 compiles and loses no exact body, because
        the gate is run on every body *and* every compiler before it prunes.
        """
        for comp in comps:
            length_ok = False
            for flags in GATE:
                r = attempt(body, body_sha, comp, flags)
                if r is best:
                    return best
                if r and r.get("len_ok"):
                    length_ok = True
            if not length_ok:
                continue
            for flags in recipes:
                if flags in GATE:
                    continue
                r = attempt(body, body_sha, comp, flags)
                if r is best:
                    return best
        return None

    hit = None
    for body in bodies:
        st = stage(body)
        state["src"] = body
        hit = run_one(*st)
        if hit:
            break
    if hit is None and best["pct"] < 0:
        fixed = repair(stage(bodies[0])[0], unit)
        if fixed is not None:
            state["src"] = fixed
            state["nocompile"] = False
            hit = run_one(fixed, hashlib.sha256(fixed.read_bytes()).hexdigest())
    note = ("exact" if hit else
            "nocompile" if best["pct"] < 0 else
            "near" if best["pct"] >= 90 else "no-match")
    return {"unit": unit, "module": module, "bytes": p["bytes"], "best": best,
            "rows": rows, "tried": state["tried"],
            "note": note if hit or note != "nocompile" else f"nocompile ({state['log']})",
            "why": why, "src": str(state["src"])}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--manifest", default="")
    ap.add_argument("--roots", nargs="*", default=["/var/tmp", "/tmp/opencode"],
                    help="wave scratch roots searched for alternate bodies")
    ap.add_argument("--max-src", type=int, default=4,
                    help="bodies scored per unit; 0 = the recorded prior only")
    ap.add_argument("--extra", action="store_true",
                    help="also try the width-recovery recipes (nopeephole, sdata, ...)")
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv)
    if not os.environ.get("MWCC_TMP"):
        os.environ["MWCC_TMP"] = "/var/tmp/w_new2/tmp"
    todo = pairs(a.unit or None)
    if not todo:
        raise SystemExit("no (unit, prior body) pairs to sweep")
    recipes = FLAGSETS + (EXTRA_FLAGSETS if a.extra else [])
    # The recorded prior body is rarely the only body: a 15 KB SDK TU that *contains*
    # the function is byte-exact for it (measured on fn_8015B244), and every wave keeps
    # its work somewhere different, so a second body has to be found by name, not read
    # from one table. `prior_harvest.collect` already knows the four spellings and the
    # obj/src staging trap.
    found: dict[str, list[Path]] = {}
    if a.max_src > 0:
        found = P.collect(a.roots, {p["unit"]: p["unit"] for p in todo})

    def bodies_for(p: dict) -> list[Path]:
        out = [p["src"]]
        for c in P.dedupe(found.get(p["unit"], [])):
            if c.resolve() != p["src"].resolve():
                out.append(c)
        seen, keep = set(), []
        for c in out:
            try:
                h = hashlib.sha256(c.read_bytes()).hexdigest()
            except OSError:
                continue
            if h in seen:
                continue
            seen.add(h)
            keep.append(c)
        return keep[: max(1, a.max_src)]

    t0 = time.time()
    results = []
    work = [(p, recipes, bodies_for(p)) for p in todo]
    with ThreadPoolExecutor(a.jobs) as ex:
        for r in ex.map(lambda t: sweep_unit(t[0], t[1], t[2]), work):
            results.append(r)
            if not a.quiet:
                b = r["best"]
                print(f"{r['module']}:{r['unit']:24s} {r['bytes']:5d}B "
                      f"{b['pct']:7.2f}% {r['note'][:40]:40s} "
                      f"{b['compiler'] or '-':10s} {b['flags']}", flush=True)
    c = conn()
    for r in results:
        c.executemany(
            "insert or replace into split_score values (?,?,?,?,?,?,?,?,?,?,?)", r["rows"])
        c.execute("insert or replace into split_sweep values (?,?,?,?,?,?,?,?,?,?,?)",
                  (r["unit"], r["module"], r["bytes"], r["best"]["pct"],
                   int(r["best"]["ok"]), r["best"]["compiler"], r["best"]["flags"],
                   r["src"], r["note"], r["tried"], time.time()))
    c.commit()
    c.close()
    exact = [r for r in results if r["best"]["ok"]]
    man = [{"unit": r["unit"], "module": r["module"], "src": r["src"],
            "compiler": r["best"]["compiler"],
            "flags": r["best"]["flags"].split()} for r in exact]
    if a.manifest:
        Path(a.manifest).write_text(json.dumps(man, indent=1) + "\n")
    by = {}
    for r in results:
        band = ("<=64" if r["bytes"] <= 64 else "65-256" if r["bytes"] <= 256
                else "257-1k" if r["bytes"] <= 1024 else ">=1k")
        e = by.setdefault(band, [0, 0, 0])
        e[0] += 1
        if r["best"]["ok"]:
            e[1] += 1
            e[2] += r["bytes"]
    print(json.dumps({
        "units": len(results), "exact": len(exact),
        "exact_bytes": sum(r["bytes"] for r in exact),
        "bands": by, "seconds": round(time.time() - t0, 1),
        "manifest": a.manifest}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
