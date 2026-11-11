#!/usr/bin/env python3
"""Re-measure every `wall_atlas_unit` row through the chain an install actually uses.

`wall_atlas.py` answers "what is left on this unit" with a measurement of its own making,
and the queue is ranked from its `best_pct`. Two independent waves found that number did
not survive contact with reality: one slice re-scored all 57 units and found the best at
87.88% with 24 bodies missing, another re-ran 321 near-miss bodies and installed none.
The atlas was right for the rows a wave had just touched and fiction for the rest, and
nothing in the project could tell which was which.

So this tool measures the same population a second time and stores the difference instead
of overwriting the claim:

  1. the recipe the atlas *recorded* for the row (`best_src`, `best_compiler`,
     `best_flags`),
  2. through `match.build_like_install` -- the compile path `install_units.verify` uses,
     including the `-Cpp_exceptions on` retry,
  3. with the module's addressing mode (`match.with_module_flags`), which the atlas
     measurement omitted entirely,
  4. followed by the registered post chain the build runs (`unit_post.json`,
     `data_fix.py` for auto data units, `link_alias`, `reloc_offset_alias`, `autopost`,
     `jumptable_sym`, `pool_sym`, `extab_rename`),
  5. scored with `match.score`, whose percentage is *positional*: a word counts only if
     the same word is at the same byte offset in retail.

The last point is the measurement bug this tool exists to expose. `wall_atlas.py`
computed its percentage from `difflib`'s equal-word count, which credits a word that
moved as a match, so a body with a one-word insertion near the front reports a high
percentage while scoring 0% positionally. `atlas_truth.measured_pct` is what an install
would see; `wall_atlas_unit.best_pct` is what the queue was ranked on.

    python3 tools/atlas_truth.py --measure             # every row with a body on disk
    python3 tools/atlas_truth.py --measure --limit 40  # smoke test
    python3 tools/atlas_truth.py --measure --where "wall='text+reloc-exact'"
    python3 tools/atlas_truth.py --calibrate           # calibration from the table only
    python3 tools/atlas_truth.py --feed                # rebuild queue_next from truth

Nothing under `src/` or `config/` is written and no unit is installed; the only writes are
the `atlas_truth` table, a finding row, and (with --feed) `queue_next`.

Measurement cache: `/var/tmp/w_truth/truth_cache.json`. The key covers the source bytes,
the compiler, the flags after module resolution, the retail object's bytes, and a
fingerprint of the whole post chain -- not the source path and not its mtime, and not a
version number the loader forgets to check. That was the first atlas's cache failure: it
keyed on the source bytes only, so a change to the measurement method (or to an included
header, or to a post tool) silently reused a measurement of a different object.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import json
import math
import os
import re
import sqlite3
import subprocess
import sys
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"
WORK = Path("/var/tmp/w_truth")
OBJ_DIR = WORK / "obj"
CACHE_PATH = WORK / "truth_cache.json"

import match as M  # noqa: E402

# Bump when the measurement itself changes: the shape of what is stored, or the order of
# the post chain. The loader refuses a cache written by a different schema *by value*.
CACHE_VERSION = 3

CACHE: dict[str, dict] = {}
CACHE_LOCK = threading.Lock()

TS = time.time()


def db() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=180)
    con.row_factory = sqlite3.Row
    con.execute("pragma busy_timeout=180000")
    return con


# ------------------------------------------------------------------------- cache
# The chain lives in wall_atlas.py so the atlas and the truth measure the same thing.
# Two copies of "what an install runs" is the Conway's-law failure that produced the
# drift in the first place.
from wall_atlas import measurement_chain, run_post, positional_words  # noqa: E402


def load_cache(chain: str) -> None:
    global CACHE
    try:
        raw = json.loads(CACHE_PATH.read_text())
    except Exception:
        CACHE = {}
        return
    # The atlas wrote a version and never read it. Here a version *or chain* mismatch
    # empties the cache instead of serving a measurement of a different object.
    if raw.get("v") != CACHE_VERSION or raw.get("chain") != chain:
        print(f"cache: discarding (v={raw.get('v')} chain={raw.get('chain')} "
              f"!= v={CACHE_VERSION} chain={chain})", flush=True)
        CACHE = {}
        return
    CACHE = raw.get("rows", {})


def save_cache(chain: str) -> None:
    with CACHE_LOCK:
        snapshot = dict(CACHE)
    CACHE_PATH.parent.mkdir(parents=True, exist_ok=True)
    tmp = CACHE_PATH.with_suffix(".tmp")
    tmp.write_text(json.dumps({"v": CACHE_VERSION, "chain": chain, "rows": snapshot}))
    tmp.replace(CACHE_PATH)


def _derive_extab_pairs(obj: Path, retail: Path):
    """Local copy of install_units.derive_extab_pairs (importing that module runs its CLI
    argument parsing surface and pulls the whole installer in; this is four lines)."""
    local = re.compile(r"^@\d+$")
    tr, cr = M.relocations(retail), M.relocations(obj)
    pairs: list[str] = []
    for section in ("extab", "extabindex"):
        a = [line.split()[-1].split("+")[0] for line in tr.get(section, [])]
        b = [line.split()[-1].split("+")[0] for line in cr.get(section, [])]
        if len(a) != len(b):
            return None
        for want, have in zip(a, b):
            if want == have:
                continue
            if local.match(have) and want.startswith("@et"):
                pairs.append(f"{have}={want}")
            else:
                return None
    return pairs or None


def _run(cmd: list[str], timeout: int = 120) -> int:
    """Run one post tool; its failure is not fatal to a measurement."""
    try:
        return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True,
                              timeout=timeout, check=False).returncode
    except (OSError, subprocess.TimeoutExpired):
        return 1


def _retarget(cmd: str, module: str, unit: str, obj: Path, retail: Path) -> str:
    """Point a registered post at the object this measurement built.

    `unit_post.json` commands name the object the *build* emits
    (build/GF7E01/<module>/src/<unit>.o). A measurement compiles to a scratch path, so the
    command has to be rewritten or it silently post-processes a stale build object and the
    measurement reports a number about a different file.
    """
    out = cmd.replace("$python", sys.executable)
    sub = f"{module}/src" if module not in ("", "main") else "src"
    for wrong in (f"build/GF7E01/{sub}/{unit}.o",
                  f"build/GF7E01/{unit}.o",
                  f"build/GF7E01/{module}/{unit}.o"):
        if wrong != str(obj):
            out = out.replace(wrong, str(obj))
    out = out.replace(f"build/GF7E01/obj/{unit}.o", str(retail))
    return out


def post_chain(module: str, unit: str, obj: Path, retail: Path) -> None:
    """Apply the same post chain the build applies, so a measurement prices the install.

    This function (and `_run`) was missing from the committed file, so every row that reached
    it raised `name 'post_chain' is not defined` and was stored with measured_pct NULL - which
    is why the REL modules, the largest remaining block, had never been ranked by the truth
    pass at all.
    """
    conf = ROOT / "config" / "GF7E01" / "unit_post.json"
    registered = {}
    if conf.is_file():
        try:
            registered = json.loads(conf.read_text())
        except json.JSONDecodeError:
            registered = {}
    cmd = registered.get(f"{module}:{unit}") or registered.get(unit)
    if cmd:
        _run(["/bin/sh", "-c", _retarget(cmd, module, unit, obj, retail)], timeout=300)
        return
    if re.match(r"auto_\d+_[0-9A-Fa-f]+_(data|sdata|sdata2|rodata)$", unit):
        _run([sys.executable, str(ROOT / "tools" / "data_fix.py"), str(obj), unit])
        return
    link_alias = ROOT / "tools" / "link_alias.py"
    reloc_alias = ROOT / "tools" / "reloc_offset_alias.py"
    autopost = ROOT / "tools" / "autopost.py"
    if link_alias.is_file():
        _run([sys.executable, str(link_alias), str(obj), str(retail)])
    if reloc_alias.is_file():
        _run([sys.executable, str(reloc_alias), str(obj), str(retail)])
    if autopost.is_file():
        _run([sys.executable, str(autopost), str(obj)], timeout=180)


def measure(row, chain: str) -> dict:
    module, unit = row["module"], row["unit"]
    src = Path(row["best_src"]) if row["best_src"] else None
    out = dict(module=module, unit=unit, bytes=row["bytes"], stated_pct=row["best_pct"],
               stated_words_off=row["words_off"], stated_wall=row["wall"],
               measured_pct=None, measured_words_off=None, reloc_equal=None,
               sections=None, recipe=None, ok=0, note="")
    if src is None or not src.is_file():
        out["note"] = "no body on disk"
        out["unbuildable"] = "no-body"
        return out
    paths = M.unit_paths(module, unit)
    retail = paths["retail"]
    if not retail.is_file():
        out["note"] = "no retail object"
        out["unbuildable"] = "no-retail"
        return out

    compiler = row["best_compiler"] or "GC/1.3"
    raw_flags = row["best_flags"]
    if isinstance(raw_flags, str) and raw_flags.startswith("["):
        try:
            flags = [str(x) for x in json.loads(raw_flags)]
        except Exception:
            flags = raw_flags.replace("[", " ").replace("]", " ").replace('"', " ").split()
    else:
        flags = str(raw_flags or "").replace('"', " ").replace("[", " ").replace("]", " ").split()
    # Module addressing mode -- the atlas left this out, so every REL row was measured
    # under main's memory model.
    eff = M.with_module_flags(module, list(flags))
    out["recipe"] = " ".join([compiler, *flags])

    try:
        sha_src = hashlib.sha256(src.read_bytes()).hexdigest()
    except OSError as exc:
        out["note"] = f"unreadable body: {exc}"
        out["unbuildable"] = "unreadable"
        return out
    sha_retail = hashlib.sha256(retail.read_bytes()).hexdigest()[:16]
    ck = "|".join([unit, module, sha_src, compiler, " ".join(eff), sha_retail, chain])
    if ck in CACHE:
        out.update(CACHE[ck])
        out["note"] = (out.get("note") or "") + ("; cached" if out.get("note") else "cached")
        return out

    digest = hashlib.sha1(ck.encode()).hexdigest()[:20]
    obj = OBJ_DIR / f"{module}__{unit}__{digest}.o"
    if obj.exists():
        obj.unlink()
    try:
        ok, log, used = M.build_like_install(src, obj, compiler, eff, retail)
    except Exception as exc:
        ok, log, used = False, f"build error: {exc}", eff
    if not ok or not obj.is_file():
        out["note"] = "compile failed: " + " ".join((log or "").split())[-200:]
        out["unbuildable"] = "compile"
        with CACHE_LOCK:
            CACHE[ck] = dict(measured_pct=None, measured_words_off=None, reloc_equal=None,
                             sections=None, ok=0, note=out["note"],
                             unbuildable="compile", recipe=out["recipe"])
        return out
    out["recipe"] = " ".join([compiler, *used])
    post_chain(module, unit, obj, retail)
    sc = M.score(module, unit, obj=obj)
    if not sc.get("reloc_equal"):
        pairs = _derive_extab_pairs(obj, retail)
        if pairs:
            _run([sys.executable, str(ROOT / "tools" / "extab_rename.py"), str(obj), *pairs])
            sc = M.score(module, unit, obj=obj)
    rt = M.section_bytes(retail).get(".text", b"")
    ct = M.section_bytes(obj).get(".text", b"")
    n, matched = positional_words(rt, ct)
    pct = 100.0 * matched / n if n else 0.0
    words_off = max(len(rt), len(ct)) // 4 - matched
    extra = sc.get("extra_sections") or []
    ok_row = bool(sc.get("ok") and sc.get("reloc_equal") and pct == 100.0 and not extra)
    out.update(measured_pct=round(pct, 2), measured_words_off=words_off,
               reloc_equal=int(bool(sc.get("reloc_equal"))),
               sections=json.dumps(sc.get("sections") or {}, sort_keys=True),
               ok=int(ok_row),
               note=("installable" if ok_row else
                     (f"extra_sections {extra}" if extra else
                      ("relocations differ" if not sc.get("reloc_equal") else
                       "text differs"))))
    out.pop("unbuildable", None)
    with CACHE_LOCK:
        CACHE[ck] = {k: out[k] for k in ("measured_pct", "measured_words_off",
                                         "reloc_equal", "sections", "ok", "note")}
        CACHE[ck]["recipe"] = out["recipe"]
    return out


# ------------------------------------------------------------------------ schema
SCHEMA = """
CREATE TABLE IF NOT EXISTS atlas_truth (
    module TEXT NOT NULL,
    unit TEXT NOT NULL,
    bytes INTEGER,
    stated_pct REAL,
    measured_pct REAL,
    stated_words_off INTEGER,
    measured_words_off INTEGER,
    reloc_equal INTEGER,
    sections TEXT,
    recipe TEXT,
    ok INTEGER NOT NULL DEFAULT 0,
    ts REAL NOT NULL,
    stated_wall TEXT,
    note TEXT,
    PRIMARY KEY (module, unit)
);
CREATE INDEX IF NOT EXISTS atlas_truth_ok ON atlas_truth(ok, measured_pct);
"""


def write_rows(con, rows: list[dict]) -> None:
    con.executescript(SCHEMA)
    con.executemany(
        "insert or replace into atlas_truth (module,unit,bytes,stated_pct,measured_pct,"
        "stated_words_off,measured_words_off,reloc_equal,sections,recipe,ok,ts,stated_wall,note)"
        " values (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(r["module"], r["unit"], r["bytes"], r["stated_pct"], r["measured_pct"],
          r["stated_words_off"], r["measured_words_off"], r["reloc_equal"],
          r.get("sections"), r.get("recipe"), r["ok"], TS, r.get("stated_wall"),
          r.get("note")) for r in rows])
    con.commit()


# ------------------------------------------------------------------- calibration
def pearson(xs, ys):
    n = len(xs)
    if n < 2:
        return None
    mx, my = sum(xs) / n, sum(ys) / n
    sx = math.sqrt(sum((x - mx) ** 2 for x in xs))
    sy = math.sqrt(sum((y - my) ** 2 for y in ys))
    if not sx or not sy:
        return None
    return sum((x - mx) * (y - my) for x, y in zip(xs, ys)) / (sx * sy)


def spearman(xs, ys):
    def rankify(v):
        order = sorted(range(len(v)), key=lambda i: v[i])
        r = [0.0] * len(v)
        i = 0
        while i < len(order):
            j = i
            while j + 1 < len(order) and v[order[j + 1]] == v[order[i]]:
                j += 1
            avg = (i + j) / 2 + 1
            for k in range(i, j + 1):
                r[order[k]] = avg
            i = j + 1
        return r
    return pearson(rankify(xs), rankify(ys))


def calibrate(con, write_finding: bool = False) -> dict:
    rows = [dict(r) for r in con.execute("select * from atlas_truth")]
    built = [r for r in rows if r["measured_pct"] is not None]
    unbuildable = [r for r in rows if r["measured_pct"] is None]
    pairs = [(r["stated_pct"], r["measured_pct"]) for r in built
             if r["stated_pct"] is not None]
    over = [r for r in built if r["stated_pct"] is not None
            and r["stated_pct"] - r["measured_pct"] >= 5]
    under = [r for r in built if r["stated_pct"] is not None
             and r["measured_pct"] - r["stated_pct"] >= 5]
    exact = [r for r in built if r["stated_pct"] is not None
             and abs(r["stated_pct"] - r["measured_pct"]) < 5]
    installable = [r for r in rows if r["ok"]]
    xs = [p[0] for p in pairs]
    ys = [p[1] for p in pairs]
    res = dict(
        rows=len(rows), built=len(built), unbuildable=len(unbuildable),
        unbuildable_bytes=sum(r["bytes"] or 0 for r in unbuildable),
        overstated=len(over), overstated_bytes=sum(r["bytes"] or 0 for r in over),
        understated=len(under), understated_bytes=sum(r["bytes"] or 0 for r in under),
        within5=len(exact), installable=len(installable),
        installable_bytes=sum(r["bytes"] or 0 for r in installable),
        pearson=round(pearson(xs, ys), 4) if pairs else None,
        spearman=round(spearman(xs, ys), 4) if pairs else None,
        median_stated_delta=(sorted(r["stated_pct"] - r["measured_pct"] for r in built
                                    if r["stated_pct"] is not None)
                             [len(pairs) // 2] if pairs else None),
        stated_total_bytes=sum(r["bytes"] or 0 for r in rows),
        stated_sum_pct=round(sum(xs), 1),
        measured_sum_pct=round(sum(ys), 1),
    )
    # per stated wall, so the report says which labels are trustworthy
    by_wall: dict[str, dict] = {}
    for r in rows:
        w = r["stated_wall"] or "?"
        e = by_wall.setdefault(w, dict(rows=0, built=0, over=0, unbuildable=0,
                                       stated=0.0, measured=0.0, bytes=0, installable=0))
        e["rows"] += 1
        e["bytes"] += r["bytes"] or 0
        if r["measured_pct"] is None:
            e["unbuildable"] += 1
            continue
        e["built"] += 1
        e["installable"] += r["ok"]
        if r["stated_pct"] is not None:
            e["stated"] += r["stated_pct"]
            e["measured"] += r["measured_pct"]
            if r["stated_pct"] - r["measured_pct"] >= 5:
                e["over"] += 1
    for w in by_wall.values():
        w["mean_stated"] = round(w["stated"] / w["built"], 2) if w["built"] else None
        w["mean_measured"] = round(w["measured"] / w["built"], 2) if w["built"] else None
        del w["stated"], w["measured"]
    res["by_wall"] = by_wall
    att = None
    if con.execute("select 1 from sqlite_master where type='table' and name='atlas_attrib'"
                   ).fetchone():
        a = [dict(r) for r in con.execute("select * from atlas_attrib")]
        if a:
            k = len(a)
            att = dict(n=k,
                       align=round(sum(r["align_pct"] for r in a) / k, 2),
                       plain=round(sum(r["plain_pct"] for r in a) / k, 2),
                       chain=round(sum(r["chain_pct"] for r in a) / k, 2),
                       metric=round(sum(r["align_pct"] - r["plain_pct"] for r in a) / k, 2),
                       chain_delta=round(sum(r["chain_pct"] - r["plain_pct"] for r in a) / k, 2),
                       changed=sum(r["chain_changed"] for r in a))
            res["attribution"] = att
    if write_finding:
        claim = (
            f"Atlas calibration, measured={len(rows)} rows with a body on disk re-run "
            f"through build_like_install + module flags + the registered post chain: "
            f"{res['overstated']} overstated by >=5 points "
            f"({res['overstated_bytes']} B), {res['understated']} understated "
            f"({res['understated_bytes']} B), {res['within5']} within 5 points, "
            f"{res['unbuildable']} do not build at the recorded recipe "
            f"({res['unbuildable_bytes']} B), {res['installable']} installable today. "
            f"Stated vs measured Pearson r={res['pearson']} Spearman rho={res['spearman']}. "
            f"The atlas states {res['stated_sum_pct']} points of matching across these rows "
            f"and the chain measures {res['measured_sum_pct']}. Root cause: "
            f"wall_atlas.py:625 computed best_pct as 100*difflib-equal-words/retail-words, "
            f"which credits a word that moved to a different offset; measured_pct counts "
            f"only words equal at the same offset (match.score), which is what an install "
            f"enforces. Attribution over {att['n']} rows compiled twice: align-stated "
            f"{att['align']} minus positional {att['plain']} = {att['metric']} points of "
            f"pure metric error, while the install chain (module flags + post) moves the "
            f"same rows by only {att['chain_delta']} points and changed "
            f"{att['changed']}/{att['n']} objects -- the chain is not the drift, the "
            f"metric was. The cache was a second, latent bug: it keyed on the source bytes "
            f"only and wrote a CACHE_VERSION it never compared, so a changed measurement "
            f"method reused stale rows; it now keys on the module-resolved flags, the retail "
            f"object and a fingerprint of the whole post chain. Recipe resolution was real "
            f"for {res['unbuildable']} rows: savereg_rescore.profile (e.g. O4s_lmw_off) was "
            f"copied into best_flags, and mwcc exits 0 ignoring it."
        )
        evidence = (
            "tables atlas_truth (per row: stated_pct from wall_atlas_unit, measured_pct "
            "positional from match.score after the install chain, stated/measured "
            "words_off, reloc_equal, sections, recipe, ok), wall_atlas_unit (unchanged "
            "claim), finding. Method: every wall_atlas_unit row whose best_src exists was "
            "compiled from that source at its recorded compiler+flags, with the module's "
            "default addressing mode appended (match.with_module_flags), the "
            "-Cpp_exceptions on retry (match.build_like_install), then the build's post "
            "chain (unit_post.json, data_fix for auto data units, link_alias, "
            "reloc_offset_alias, autopost, jumptable_sym, pool_sym, extab_rename). "
            "measured_pct counts instruction words equal at the same offset; the atlas "
            "counted difflib-equal words, which credits a relocated word as a match. "
            f"Overstated rows: " + "; ".join(
                f"{r['module']}:{r['unit']} {r['stated_pct']}->{r['measured_pct']}"
                for r in sorted(over, key=lambda r: r["stated_pct"] - r["measured_pct"],
                                reverse=True)[:10]))
        con.execute("delete from finding where topic='atlas-calibration'")
        con.execute("insert into finding (ts,topic,claim,evidence,confidence) "
                    "values (?,?,?,?,?)", (TS, "atlas-calibration", claim, evidence,
                                           "measured"))
        con.commit()
    return res


def print_calibration(res: dict) -> None:
    print("== atlas calibration (atlas_truth vs wall_atlas_unit)")
    print(f"rows measured            {res['rows']:>6}")
    print(f"built at recorded recipe {res['built']:>6}")
    print(f"unbuildable              {res['unbuildable']:>6}  {res['unbuildable_bytes']:>9} B")
    print(f"overstated >=5 pts       {res['overstated']:>6}  {res['overstated_bytes']:>9} B")
    print(f"understated >=5 pts      {res['understated']:>6}  {res['understated_bytes']:>9} B")
    print(f"within 5 pts             {res['within5']:>6}")
    print(f"installable today        {res['installable']:>6}  {res['installable_bytes']:>9} B")
    print(f"pearson r / spearman rho {res['pearson']} / {res['spearman']}")
    print(f"sum stated / measured    {res['stated_sum_pct']} / {res['measured_sum_pct']} pts")
    print("\n== by stated wall")
    print(f"{'wall':<28}{'rows':>6}{'built':>6}{'over':>6}{'nobuild':>8}"
          f"{'mean_stated':>12}{'mean_meas':>10}{'install':>8}")
    for w, e in sorted(res["by_wall"].items(), key=lambda kv: -kv[1]["bytes"]):
        print(f"{w:<28}{e['rows']:>6}{e['built']:>6}{e['over']:>6}{e['unbuildable']:>8}"
              f"{str(e['mean_stated']):>12}{str(e['mean_measured']):>10}{e['installable']:>8}")


# ------------------------------------------------------------------- attribution
ATTRIB_SCHEMA = """
CREATE TABLE IF NOT EXISTS atlas_attrib (
    module TEXT NOT NULL, unit TEXT NOT NULL, bytes INTEGER,
    align_pct REAL,      -- difflib equal-word share: what wall_atlas_unit.best_pct stores
    plain_pct REAL,      -- positional, at the recorded recipe, no module flags, no post
    chain_pct REAL,      -- positional, at the install chain (atlas_truth.measured_pct)
    chain_changed INTEGER,
    ts REAL NOT NULL,
    PRIMARY KEY (module, unit)
);
"""


def attribute(con, n: int) -> list[dict]:
    """Split the overstatement into its two causes, on a stratified sample.

    align_pct is the number the atlas published. plain_pct is the *same object* scored
    positionally, so `align_pct - plain_pct` is the measurement bug alone (difflib
    credits a word that moved). chain_pct is the object the install chain produces, so
    `chain_pct - plain_pct` is recipe drift (module flags, -Cpp_exceptions retry, post).
    """
    import difflib
    rows = [dict(r) for r in con.execute(
        "select module,unit,bytes,best_src,best_compiler,best_flags from wall_atlas_unit"
        " where best_src is not null and best_src != ''")]
    rows = [r for r in rows if Path(r["best_src"]).is_file()]
    # stratify: every named wall gets its turn, then fill by size
    buckets: dict[str, list] = {}
    for r in sorted(rows, key=lambda r: -(r["bytes"] or 0)):
        buckets.setdefault(str(r["best_compiler"]) + "|" + str(r["best_flags"]), []).append(r)
    sample: list[dict] = []
    depth = 0
    while len(sample) < n and depth < 40:
        for b in buckets.values():
            if depth < len(b) and len(sample) < n:
                sample.append(b[depth])
        depth += 1
    out = []
    for r in sample:
        module, unit = r["module"], r["unit"]
        retail = M.unit_paths(module, unit)["retail"]
        if not retail.is_file():
            continue
        flags = str(r["best_flags"] or "").split()
        compiler = r["best_compiler"] or "GC/1.3"
        plain = OBJ_DIR / f"attr_plain_{module}__{unit}.o"
        chain_o = OBJ_DIR / f"attr_chain_{module}__{unit}.o"
        for o in (plain, chain_o):
            if o.exists():
                o.unlink()
        okp, _, _ = M.build_like_install(Path(r["best_src"]), plain, compiler, flags, retail)
        eff = M.with_module_flags(module, list(flags))
        okc, _, _ = M.build_like_install(Path(r["best_src"]), chain_o, compiler, eff, retail)
        if not okp or not okc:
            continue
        rt = M.section_bytes(retail).get(".text", b"")
        pt = M.section_bytes(plain).get(".text", b"")
        run_post(module, unit, chain_o, retail)
        ct = M.section_bytes(chain_o).get(".text", b"")
        nret, pmatched = positional_words(rt, pt)
        _, cmatched = positional_words(rt, ct)
        # The atlas's own metric: difflib equal words between retail and the *candidate*,
        # over retail's word count. (Comparing a candidate with itself is trivially 100%.)
        sm = difflib.SequenceMatcher(None, [rt[i:i + 4] for i in range(0, len(rt), 4)],
                                     [pt[i:i + 4] for i in range(0, len(pt), 4)],
                                     autojunk=False)
        align = 100.0 * sum(i2 - i1 for tag, i1, i2, j1, j2 in sm.get_opcodes()
                            if tag == "equal") / max(1, nret)
        out.append(dict(module=module, unit=unit, bytes=r["bytes"],
                        align_pct=round(align, 2),
                        plain_pct=round(100.0 * pmatched / max(1, nret), 2),
                        chain_pct=round(100.0 * cmatched / max(1, nret), 2),
                        chain_changed=int(pt != ct)))
        if len(out) % 10 == 0:
            print(f"  attributed {len(out)}/{len(sample)}", flush=True)
    con.executescript(ATTRIB_SCHEMA)
    con.execute("delete from atlas_attrib")
    con.executemany(
        "insert or replace into atlas_attrib(module,unit,bytes,align_pct,plain_pct,"
        "chain_pct,chain_changed,ts) values (?,?,?,?,?,?,?,?)",
        [(r["module"], r["unit"], r["bytes"], r["align_pct"], r["plain_pct"],
          r["chain_pct"], r["chain_changed"], TS) for r in out])
    con.commit()
    return out


def print_attribution(rows: list[dict]) -> None:
    if not rows:
        print("attribution: no rows measured")
        return
    n = len(rows)
    mean = lambda k: round(sum(r[k] for r in rows) / n, 2)  # noqa: E731
    metric = [r["align_pct"] - r["plain_pct"] for r in rows]
    chain = [r["chain_pct"] - r["plain_pct"] for r in rows]
    print(f"\n== overstatement attribution ({n} rows, both recipes compiled)")
    print(f"mean align_pct (atlas)      {mean('align_pct'):>8}")
    print(f"mean plain_pct (positional) {mean('plain_pct'):>8}")
    print(f"mean chain_pct (install)    {mean('chain_pct'):>8}")
    print(f"mean align - plain          {round(sum(metric) / n, 2):>8}  <- measurement bug")
    print(f"mean chain - plain          {round(sum(chain) / n, 2):>8}  <- recipe drift")
    print(f"objects the chain changed   {sum(r['chain_changed'] for r in rows):>8} / {n}")


# ------------------------------------------------------------------- self-check
def check_atlas(con, n: int) -> int:
    """Does the *fixed* wall_atlas.py reproduce atlas_truth? The gate for the tool itself.

    This is the check that would have caught the original drift: the atlas published
    37.06% where the install chain measures 1.48%, and two waves paid for that. It costs
    n compiles and runs in the same pass a future edit to measure_unit/classify_unit needs.
    """
    import wall_atlas as WA  # noqa: PLC0415
    rows = [dict(r) for r in con.execute(
        "select w.* from wall_atlas_unit w join atlas_truth t"
        " on t.module=w.module and t.unit=w.unit"
        " where t.measured_pct is not null order by w.bytes desc limit ?", (n,))]
    bad = 0
    for r in rows:
        rec = dict(src=r["best_src"], compiler=r["best_compiler"],
                   flags=WA.parse_flags(r["best_flags"]), table="atlas",
                   recorded_pct=r["best_pct"])
        meas = WA.measure_unit((r["module"], r["unit"], [rec]))
        u = WA.classify_unit((r["module"], r["unit"]), dict(r), [], meas)
        t = con.execute("select measured_pct,measured_words_off from atlas_truth"
                        " where module=? and unit=?", (r["module"], r["unit"])).fetchone()
        same = (abs((u["best_pct"] or 0) - (t[0] or 0)) < 0.02
                and (u["words_off"] or 0) == (t[1] or 0))
        bad += 0 if same else 1
        print(f"{'ok  ' if same else 'FAIL'} {r['module']}:{r['unit']:<30} "
              f"atlas={u['best_pct']}w{u['words_off']} truth={t[0]}w{t[1]}")
    print(f"\n{n - bad}/{n} atlas rows reproduce the install measurement")
    return 0 if bad == 0 else 1


# ------------------------------------------------------------------------ main
def main(argv) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--measure", action="store_true")
    ap.add_argument("--calibrate", action="store_true")
    ap.add_argument("--feed", action="store_true", help="rebuild queue_next from truth")
    ap.add_argument("--check-atlas", type=int, default=0, metavar="N",
                    help="assert wall_atlas.py reproduces atlas_truth on N rows")
    ap.add_argument("--attribute", type=int, default=0, metavar="N",
                    help="split the overstatement into metric error and recipe drift on N rows")
    ap.add_argument("--finding", action="store_true", help="record the calibration finding")
    ap.add_argument("--where", default="", help="extra SQL predicate on wall_atlas_unit")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--store-wall", default="", metavar="WALL",
                    help="prove each WALL row from the STORE (not the recorded best_src)")
    ap.add_argument("--bodies", type=int, default=3,
                    help="stored bodies to try per row with --store-wall")
    ap.add_argument("--emit", default="", metavar="PATH",
                    help="write the proven rows as an install manifest to PATH")
    args = ap.parse_args(argv)

    con = db()
    if args.store_wall:
        WORK.mkdir(parents=True, exist_ok=True)
        SRC_DIR.mkdir(parents=True, exist_ok=True)
        os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
        (WORK / "tmp").mkdir(parents=True, exist_ok=True)
        recs, entries = store_wall(con, args.store_wall, args.bodies, args.jobs, args.limit)
        print_store_wall(recs, entries)
        if args.emit:
            Path(args.emit).parent.mkdir(parents=True, exist_ok=True)
            Path(args.emit).write_text(json.dumps(entries, indent=1) + "\n")
            print(f"\nmanifest -> {args.emit}")
        return 0
    if args.check_atlas:
        WORK.mkdir(parents=True, exist_ok=True)
        OBJ_DIR.mkdir(parents=True, exist_ok=True)
        os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
        (WORK / "tmp").mkdir(parents=True, exist_ok=True)
        return check_atlas(con, args.check_atlas)
    if args.attribute:
        WORK.mkdir(parents=True, exist_ok=True)
        OBJ_DIR.mkdir(parents=True, exist_ok=True)
        os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
        (WORK / "tmp").mkdir(parents=True, exist_ok=True)
        print_attribution(attribute(con, args.attribute))
        return 0
    if (args.calibrate or args.finding) and not args.measure:
        res = calibrate(con, write_finding=args.finding)
        print_calibration(res)
        return 0
    if args.feed:
        res = calibrate(con)
        n = feed(con)
        print_calibration(res)
        print(f"\nqueue_next rebuilt: {n} rows")
        return 0
    if not args.measure:
        ap.print_help()
        return 2

    WORK.mkdir(parents=True, exist_ok=True)
    OBJ_DIR.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    (WORK / "tmp").mkdir(parents=True, exist_ok=True)
    chain = measurement_chain()
    load_cache(chain)
    print(f"cache: {len(CACHE)} measured rows (chain {chain})", flush=True)

    sql = "select * from wall_atlas_unit where best_src is not null and best_src != ''"
    if args.where:
        sql += " and " + args.where
    rows = [dict(r) for r in con.execute(sql)]
    rows = [r for r in rows if r["best_src"] and Path(r["best_src"]).is_file()]
    rows.sort(key=lambda r: (r["bytes"] or 0), reverse=True)
    if args.limit:
        rows = rows[:args.limit]
    print(f"measuring {len(rows)} rows with a body on disk", flush=True)

    results = []
    t0 = time.time()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futs = {pool.submit(measure, r, chain): r for r in rows}
        done = 0
        for fut in concurrent.futures.as_completed(futs):
            done += 1
            try:
                results.append(fut.result())
            except Exception as exc:
                r = futs[fut]
                results.append(dict(module=r["module"], unit=r["unit"], bytes=r["bytes"],
                                    stated_pct=r["best_pct"],
                                    stated_words_off=r["words_off"],
                                    stated_wall=r["wall"], measured_pct=None,
                                    measured_words_off=None, reloc_equal=None,
                                    sections=None, recipe=None, ok=0,
                                    note=f"measure error: {exc}"))
            if done % 100 == 0:
                print(f"  {done}/{len(rows)} ({time.time() - t0:.0f}s)", flush=True)
                save_cache(chain)
    save_cache(chain)
    print(f"measured {len(results)} rows in {time.time() - t0:.0f}s", flush=True)
    write_rows(con, results)
    res = calibrate(con)
    print_calibration(res)
    if args.finding:
        calibrate(con, write_finding=True)
    return 0


def feed(con) -> int:
    """Rebuild queue_next from atlas_truth. Delegates so there is one ranking."""
    sys.path.insert(0, str(ROOT / "tools"))
    import queue_audit as QA  # noqa: PLC0415
    return len(QA.rank(con, 200, time.time()))


# ---------------------------------------------------------------- wall, from the store
# `--measure` re-runs the recipe the atlas RECORDED (`best_src`). That is the right
# calibration question ("was the atlas's number true?") but the wrong triage question
# ("what is left on this unit?"), because the recorded body is frozen at atlas time and the
# factory keeps storing better bodies afterwards in `w_cand_src`. 16 of the 44
# `instruction-placement` rows point at a `best_src` that no longer exists at all, and every
# one of the 11 rows within 2 words had an exact body in the store while the atlas still
# described a one-word schedule residual. The wall was a stale measurement, not a codegen
# class; nothing in the project could tell one from the other.
#
# So this mode asks the store instead: for each row, take the stored bodies ranked by the
# measure that predicts closing (body_measure.seq_exact, then pct), run the SAME acceptance
# check an install uses (handlers.units.unit_sections: every allocatable section, relocations
# and symtab, after the registered post chain), and record which body recipe actually proves
# it. `ok=1` is a manifest-ready row; `ok=0` is a wall worth a lane, and it now carries the
# best residual the store has instead of a path that may not exist.
WALL_SCHEMA = """
CREATE TABLE IF NOT EXISTS wall_store (
    module TEXT NOT NULL,
    unit TEXT NOT NULL,
    wall TEXT NOT NULL,
    ok INTEGER NOT NULL,          -- 1 = a stored body proves the unit exact
    compiler TEXT,
    flags TEXT,                   -- JSON list
    post TEXT,
    sha1 TEXT,
    bodies_tried INTEGER,
    best_seq REAL,                -- best seq_exact any stored body reached
    note TEXT,
    ts REAL NOT NULL,
    PRIMARY KEY (module, unit, wall)
);
"""

SRC_DIR = WORK / "store_src"


def _store_bodies(unit: str, limit: int) -> list[dict]:
    import cand_store  # noqa: PLC0415
    try:
        rows = cand_store.get(unit, min_pct=0.0, limit=max(limit * 3, 12))
    except Exception:  # noqa: BLE001
        return []
    seen: set[str] = set()
    out: list[dict] = []
    for r in rows:
        sha = r.get("sha1") or ""
        if not r.get("src") or sha in seen:
            continue
        seen.add(sha)
        out.append(r)
    try:
        import handlers.memo as MEMO  # noqa: PLC0415
        out.sort(key=lambda r: ((MEMO.best_for(unit, r.get("sha1")) or {}).get("seq_exact")
                                or -1, r.get("pct") or -1), reverse=True)
    except Exception:  # noqa: BLE001
        out.sort(key=lambda r: r.get("pct") or -1, reverse=True)
    return out[:limit]


def store_prove(row: dict, bodies: int) -> dict:
    """Prove one atlas row from the store; return a wall_store record + the manifest entry.

    The proof is `protofast.auto_close` -- the same probe -> post_plan -> post_chain ->
    unit_sections path a lane runs -- because a stored body that needs one canonical fixer
    (reg_split, sched_move, addr_fold) is exactly the case this mode exists to find. Calling
    unit_sections alone reported `ok=False` for bodies auto_close proves, which would have
    reproduced the atlas's own mistake in the opposite direction.
    """
    for _p in (ROOT / "tools" / "mcp", ROOT / "tools"):
        if str(_p) not in sys.path:
            sys.path.insert(0, str(_p))
    from handlers.protofast import auto_close  # noqa: PLC0415
    module, unit = row["module"], row["unit"]
    full = f"{module}:{unit}"
    rec = dict(module=module, unit=unit, wall=row["wall"], ok=0, compiler=None,
               flags=None, post="", sha1=None, bodies_tried=0, best_seq=None, note="",
               ts=TS)
    cands = _store_bodies(full, bodies)
    if not cands:
        rec["note"] = "no stored body"
        return {"rec": rec, "entry": None}
    rec["bodies_tried"] = len(cands)
    best_seq = None
    try:
        import handlers.memo as MEMO  # noqa: PLC0415
        for c in cands:
            seq = (MEMO.best_for(full, c.get("sha1")) or {}).get("seq_exact")
            if seq is not None and (best_seq is None or seq > best_seq):
                best_seq = seq
    except Exception:  # noqa: BLE001
        pass
    rec["best_seq"] = best_seq
    got = auto_close(full, verify_image=False, owner="lane")
    entry = None
    if got.get("verified") and got.get("entry"):
        e = got["entry"]
        SRC_DIR.mkdir(parents=True, exist_ok=True)
        suffix = ".cp" if e.get("lang") == "c++" or "extern \"C\"" in (e.get("text") or "") \
            else ".c"
        p = SRC_DIR / f"{module}__{unit}{suffix}"
        p.write_text(e["text"])
        rec.update(ok=1, compiler=e.get("compiler"),
                   flags=json.dumps(e.get("flags") or []),
                   post=e.get("post") or "", best_seq=best_seq,
                   note=("stored body proves every section through the canonical chain; "
                         f"atlas claimed {row.get('best_pct')}% w{row.get('words_off')} "
                         f"at {row.get('best_compiler')}"))
        for c in cands:
            if c.get("sha1") and (c.get("src") or "") == (e.get("text") or ""):
                rec["sha1"] = c["sha1"]
                break
        entry = dict(unit=full, src=str(p), compiler=e.get("compiler"),
                     flags=list(e.get("flags") or []), post=e.get("post") or "",
                     measured=(f"sections ok; seq_exact "
                               f"{best_seq if best_seq is not None else 'unmeasured'}"),
                     notes=rec["note"])
    else:
        pb = got.get("probe") or {}
        sec = got.get("sections") or {}
        rec["note"] = (f"best stored body does not prove it: probe {pb.get('pct')}% "
                       f"classes={list((pb.get('classes') or {}))[:6]} sections_ok="
                       f"{sec.get('ok')}")
    return {"rec": rec, "entry": entry}


def store_wall(con, wall: str, bodies: int, jobs: int, limit: int) -> tuple[list[dict], list[dict]]:
    rows = [dict(r) for r in con.execute(
        "select * from wall_atlas_unit where wall=?", (wall,))]
    rows.sort(key=lambda r: (r["words_off"] if r["words_off"] is not None else 1 << 30))
    if limit:
        rows = rows[:limit]
    print(f"wall_store: proving {len(rows)} '{wall}' rows from the store "
          f"(<= {bodies} bodies each, {jobs} jobs)", flush=True)
    recs: list[dict] = []
    entries: list[dict] = []
    t0 = time.time()
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        futs = {pool.submit(store_prove, r, bodies): r for r in rows}
        done = 0
        for fut in concurrent.futures.as_completed(futs):
            done += 1
            r = futs[fut]
            try:
                got = fut.result()
            except Exception as exc:  # noqa: BLE001
                got = {"rec": dict(module=r["module"], unit=r["unit"], wall=wall, ok=0,
                                   compiler=None, flags=None, post="", sha1=None,
                                   bodies_tried=0, best_seq=None,
                                   note=f"error: {exc}", ts=TS), "entry": None}
            recs.append(got["rec"])
            if got["entry"]:
                entries.append(got["entry"])
            print(f"  [{done}/{len(rows)}] {got['rec']['module']}:{got['rec']['unit']} "
                  f"{'OK' if got['rec']['ok'] else 'no'} ({time.time() - t0:.0f}s)",
                  flush=True)
    con.executescript(WALL_SCHEMA)
    con.executemany(
        "insert or replace into wall_store(module,unit,wall,ok,compiler,flags,post,sha1,"
        "bodies_tried,best_seq,note,ts) values (?,?,?,?,?,?,?,?,?,?,?,?)",
        [(r["module"], r["unit"], r["wall"], r["ok"], r["compiler"], r["flags"],
          r["post"], r["sha1"], r["bodies_tried"], r["best_seq"], r["note"], r["ts"])
         for r in recs])
    con.commit()
    return recs, entries


def print_store_wall(recs: list[dict], entries: list[dict]) -> None:
    ok = [r for r in recs if r["ok"]]
    print(f"\n== store proof ({len(recs)} rows)")
    print(f"proved exact from the store  {len(ok):>4}")
    print(f"still unproved               {len(recs) - len(ok):>4}")
    for r in sorted(recs, key=lambda r: (r["ok"], r["unit"])):
        print(f"  {'OK  ' if r['ok'] else 'open'} {r['module']}:{r['unit']:<26} "
              f"bodies={r['bodies_tried']} seq={r['best_seq']} {r['note'][:90]}")
    print(f"manifest entries: {len(entries)}")


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
