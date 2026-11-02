#!/usr/bin/env python3
"""Audit every source of "what to work on" and rank the survivors by expected value.

The work queue was never checked against the split it points into. A drain found 60 of
257 pending manifest entries aimed at units that were already `matched`, and 5 at units
the split no longer defines: `install_units.py` dropped them one by one while the chunk
reported success, so a wave could spend a session installing nothing. That rot returns
every time a unit is renamed, carved or merged, and no tool measured it.

This tool classifies each row of every work source into exactly one bucket:

    installable      unit exists in the current split, is not matched, and (when a body
                     is recorded) the body is on disk and can define the symbol the
                     split assigns -- directly, or through the one rename shim that
                     install_units.py already applies.
    matched          unit exists but `unit.status == 'matched'`: there is nothing to do.
    unit-gone        the split no longer defines (module, unit).
    source-gone      a body path is recorded and the file is missing.
    symbol-mismatch  the body defines a different symbol and the shim cannot repair it
                     (zero or several non-static definitions, no retail symbol).

`queue` and `claim` carry no body path, so their (a) is "unit exists and is unmatched";
their rows cannot be `source-gone` or `symbol-mismatch` by construction.

Cheap by design: the bulk of the work is existence checks, `nm` on retail objects and a
regex parse of candidate sources. Nothing is compiled.

    python3 tools/queue_audit.py                  # audit + rank, write tables, print
    python3 tools/queue_audit.py --prune          # also rewrite queue/claims/manifests,
                                                  # and mark stale atlas rows
    python3 tools/queue_audit.py --json           # machine-readable summary only
    python3 tools/queue_audit.py --top 50         # shorter ranking

After a split change run:

    python3 tools/queue_audit.py --prune
    python3 tools/workqueue.py --build
    python3 tools/wall_atlas.py --build
    python3 tools/queue_audit.py --rank
"""
from __future__ import annotations

import argparse
import concurrent.futures
import json
import re
import sqlite3
import subprocess
import sys
import time
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import wall_atlas as WA  # noqa: E402  (probability lives there so it cannot drift)

DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"
BUILD = ROOT / "build" / "GF7E01"
NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
PENDING = ROOT / "build" / "scratch" / "queue" / "pending"
BATCH = ROOT / "build" / "scratch" / "queue" / "batch.json"
CACHE_DIR = Path("/var/tmp/w_queue")
SYM_CACHE = CACHE_DIR / "retail_syms.json"

CLASSES = ("installable", "matched", "unit-gone", "source-gone", "symbol-mismatch")

SCHEMA = """
CREATE TABLE IF NOT EXISTS queue_audit (
    ts REAL NOT NULL, source TEXT NOT NULL, class TEXT NOT NULL,
    rows INTEGER NOT NULL, bytes INTEGER NOT NULL,
    PRIMARY KEY (ts, source, class)
);
CREATE TABLE IF NOT EXISTS queue_audit_row (
    ts REAL NOT NULL, source TEXT NOT NULL, ref TEXT NOT NULL,
    module TEXT NOT NULL, unit TEXT NOT NULL, class TEXT NOT NULL,
    src TEXT, note TEXT
);
CREATE TABLE IF NOT EXISTS queue_audit_stale (
    source TEXT NOT NULL, module TEXT NOT NULL, unit TEXT NOT NULL,
    class TEXT NOT NULL, ref TEXT NOT NULL, reason TEXT, ts REAL NOT NULL,
    PRIMARY KEY (source, module, unit, class)
);
CREATE TABLE IF NOT EXISTS queue_next (
    rank INTEGER PRIMARY KEY,
    module TEXT NOT NULL, unit TEXT NOT NULL, bytes INTEGER,
    wall TEXT, best_body TEXT, recipe TEXT,
    first_diff_off INTEGER, first_diff_retail TEXT, first_diff_cand TEXT,
    best_pct REAL, prob REAL, ev REAL, ts REAL,
    measured_pct REAL, truth_ok INTEGER, prob_basis TEXT
);
CREATE INDEX IF NOT EXISTS queue_audit_row_unit ON queue_audit_row(source, module, unit);
"""


# --------------------------------------------------------------------- split truth
def split_units() -> set[tuple[str, str]]:
    """(module, unit) pairs the current split defines -- the same authority install_units
    uses. The `unit` table is derived and can lag one rename behind; the split is truth."""
    path = BUILD / "config.json"
    if not path.is_file():
        raise SystemExit(f"no split config at {path}: run dtk split first")
    data = json.loads(path.read_text())
    out = {("main", u["name"]) for u in data["units"]}
    for module in data.get("modules", []):
        out |= {(module["name"], u["name"]) for u in module["units"]}
    return out


def unit_status(conn: sqlite3.Connection) -> dict[tuple[str, str], str]:
    return {(r[0], r[1]): r[2] for r in conn.execute("select module,name,status from unit")}


def norm(unit: str, module: str | None) -> tuple[str, str]:
    """`m4:fn_8_D20` + module column and bare `fn_801...` + module both occur."""
    if not unit:
        return (module or "main", "")
    if ":" in unit:
        m, u = unit.split(":", 1)
        return (m or module or "main", u)
    return (module or "main", unit)


# -------------------------------------------------------------------- source symbols
KW = {
    "if", "for", "while", "switch", "return", "sizeof", "do", "else", "case", "defined",
    "__attribute__", "__declspec", "extern", "static", "inline", "void", "int", "char",
    "float", "double", "unsigned", "signed", "long", "short", "const", "struct", "union",
    "enum", "typedef", "asm", "__asm__", "goto",
}


def _strip(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    text = re.sub(r'"(?:\\.|[^"\\])*"', '""', text)
    return re.sub(r"'(?:\\.|[^'\\])*'", "''", text)


def source_symbols(path: Path) -> set[str]:
    """Non-static function names a source defines, found without compiling.

    install_units.py only looks at `nm` T/W symbols, so static helpers do not count.
    The parse is deliberately conservative: a definition is `name(...)` followed by
    `{`, the name is not a keyword and the declaration prefix does not say `static`.
    """
    try:
        text = _strip(path.read_text(errors="replace"))
    except OSError:
        return set()
    out: set[str] = set()
    for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", text):
        name = m.group(1)
        if name in KW:
            continue
        depth = 0
        j = m.end() - 1
        while j < len(text):
            ch = text[j]
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        if depth:
            continue
        k = j + 1
        while k < len(text) and text[k] in " \t\r\n":
            k += 1
        if k < len(text) and text[k] == ":":       # C++ ctor initialiser list
            while k < len(text) and text[k] not in "{;":
                k += 1
        if k >= len(text) or text[k] != "{":
            continue
        pre = text[:m.start()]
        if re.search(r"(=|return|else|\.|->)\s*$", pre):
            continue
        cut = max(pre.rfind(";"), pre.rfind("}"), pre.rfind("{"))
        decl = pre[cut + 1:]
        if re.search(r"\bstatic\b", decl):
            continue
        out.add(name.split("::")[-1] if "::" in name else name)
    return out


def _nm_defined(obj: Path) -> set[str]:
    if not obj.is_file():
        return set()
    text = subprocess.run([str(NM), "--defined-only", str(obj)],
                          capture_output=True, text=True).stdout
    return {p[2] for line in text.splitlines() if len(p := line.split()) >= 3
            and p[1] in ("T", "W")}


class Symbols:
    """Retail T/W symbols, cached by object mtime+size so a warm audit skips `nm`."""

    def __init__(self, use_cache: bool = True) -> None:
        self.use_cache = use_cache
        self.cache: dict[str, list] = {}
        if use_cache and SYM_CACHE.is_file():
            try:
                self.cache = json.loads(SYM_CACHE.read_text())
            except (OSError, json.JSONDecodeError):
                self.cache = {}
        self.dirty = False

    def get(self, module: str, unit: str) -> set[str]:
        base = BUILD if module == "main" else BUILD / module
        obj = base / "obj" / f"{unit}.o"
        key = f"{module}:{unit}"
        try:
            st = obj.stat()
        except OSError:
            return set()
        stamp = [int(st.st_mtime), st.st_size]
        hit = self.cache.get(key)
        if self.use_cache and hit and hit[:2] == stamp:
            return set(hit[2])
        syms = sorted(_nm_defined(obj))
        self.cache[key] = stamp + [syms]
        self.dirty = True
        return set(syms)

    def save(self) -> None:
        if not (self.use_cache and self.dirty):
            return
        CACHE_DIR.mkdir(parents=True, exist_ok=True)
        tmp = SYM_CACHE.with_suffix(".tmp")
        tmp.write_text(json.dumps(self.cache))
        tmp.replace(SYM_CACHE)


# ------------------------------------------------------------------------ classify
def binding(module: str, unit: str, src: str, syms: Symbols) -> tuple[str, str]:
    """Can install_units.py make this body define the split's symbol?

    Direct match, or exactly one non-static definition that the existing `#define`
    shim can rename onto a symbol the retail object defines. Data units have no T/W
    symbols, so the check cannot speak for them and passes.
    """
    want = syms.get(module, unit)
    if not want:
        return ("", "")
    have = source_symbols(Path(src))
    if have & want:
        return ("", "")
    if len(have) == 1:
        return ("", "")                    # install_units.py rewrites it with a shim
    if not have:
        return ("symbol-mismatch", f"no function definition in {Path(src).name} "
                                   f"(retail {', '.join(sorted(want)[:2])})")
    return ("symbol-mismatch",
            f"{len(have)} definitions, none retail ({', '.join(sorted(have)[:3])})")


def classify(module: str, unit: str, src: str | None, known: set, status: dict,
             syms: Symbols) -> tuple[str, str]:
    if (module, unit) not in known:
        return ("unit-gone", f"not in build/GF7E01/config.json")
    if status.get((module, unit)) == "matched":
        return ("matched", "unit.status=matched")
    if src:
        p = Path(src)
        if not p.is_file():
            return ("source-gone", str(p))
        cls, note = binding(module, unit, src, syms)
        return (cls or "installable", note)
    return ("installable", "")


# ------------------------------------------------------------------------ sources
def manifest_files() -> list[Path]:
    if not PENDING.is_dir():
        return []
    return sorted(PENDING.glob("*.json"))


def _manifest_rows(path: Path, source: str) -> list[dict]:
    out = []
    try:
        entries = json.loads(path.read_text())
    except (OSError, json.JSONDecodeError) as exc:
        return [dict(source=source, ref=path.name, module="?", unit="?", src=None,
                     bytes=0, parse_error=f"unreadable manifest: {exc}")]
    if not isinstance(entries, list):
        return [dict(source=source, ref=path.name, module="?", unit="?", src=None,
                     bytes=0, parse_error="manifest is not a list")]
    for e in entries:
        if not isinstance(e, dict):
            out.append(dict(source=source, ref=path.name, module="?", unit="?", src=None,
                            bytes=0, parse_error="manifest entry is not an object"))
            continue
        m, u = norm(str(e.get("unit", "")), e.get("module"))
        out.append(dict(source=source, ref=path.name, module=m, unit=u,
                        src=e.get("src"), bytes=0, entry=e))
    return out


def collect(conn: sqlite3.Connection) -> list[dict]:
    """One entry per auditable row, tagged with the table/file it came from."""
    rows: list[dict] = []
    for module, unit, size in conn.execute("select module,unit,bytes from queue"):
        rows.append(dict(source="queue", ref="queue", module=module, unit=unit,
                         src=None, bytes=size or 0))
    for module, unit, size, src in conn.execute(
            "select module,unit,bytes,best_src from wall_atlas_unit"):
        rows.append(dict(source="wall_atlas_unit", ref="wall_atlas_unit", module=module,
                         unit=unit, src=src, bytes=size or 0))
    have_status = conn.execute(
        "select 1 from sqlite_master where type='table' and name='claim'").fetchone()
    if have_status:
        for unit, module, agent, st in conn.execute(
                "select unit,module,agent,status from claim"):
            m, u = norm(unit, module)
            rows.append(dict(source="claim", ref=f"{agent}:{st}", module=m, unit=u,
                             src=None, bytes=0))
    for path in manifest_files():
        rows.extend(_manifest_rows(path, f"manifest:pending/{path.name}"))
    # The drain's live aggregate is what actually gets installed, so it is a work source
    # too. It is read-only here: rewriting a file an install is reading is not an audit.
    if BATCH.is_file():
        rows.extend(_manifest_rows(BATCH, "manifest:batch"))
    return rows


def audit(conn: sqlite3.Connection, workers: int = 16, use_cache: bool = True):
    known = split_units()
    status = unit_status(conn)
    syms = Symbols(use_cache)
    rows = collect(conn)

    def one(r):
        if "parse_error" in r:
            return "unit-gone", r["parse_error"]
        return classify(r["module"], r["unit"], r["src"], known, status, syms)

    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as pool:
        results = list(pool.map(one, rows))
    syms.save()
    for r, (cls, note) in zip(rows, results):
        r["class"], r["note"] = cls, note
    return rows, known


# ------------------------------------------------------------------------- writing
def write_audit(conn: sqlite3.Connection, rows: list[dict], ts: float) -> None:
    conn.executescript(SCHEMA)
    conn.execute("delete from queue_audit")
    conn.execute("delete from queue_audit_row")
    agg: Counter = Counter()
    byt: Counter = Counter()
    for r in rows:
        agg[(r["source"], r["class"])] += 1
        byt[(r["source"], r["class"])] += r["bytes"] or 0
    conn.executemany(
        "insert into queue_audit(ts,source,class,rows,bytes) values(?,?,?,?,?)",
        [(ts, s, c, n, byt[(s, c)]) for (s, c), n in agg.items()])
    conn.executemany(
        "insert into queue_audit_row(ts,source,ref,module,unit,class,src,note)"
        " values(?,?,?,?,?,?,?,?)",
        [(ts, r["source"], r["ref"], r["module"], r["unit"], r["class"], r["src"], r["note"])
         for r in rows])
    conn.commit()


def histogram(conn: sqlite3.Connection) -> list[dict]:
    """Aggregate per family so 20+ pending files do not bury the signal."""
    fam: dict[str, Counter] = {}
    for source, cls, n, b in conn.execute(
            "select source,class,rows,bytes from queue_audit"):
        if source.startswith("manifest:pending/"):
            family = "manifest:pending"
        else:
            family = source
        e = fam.setdefault(family, Counter())
        e[cls] += n
        e["bytes_" + cls] += b
    out = []
    for family in sorted(fam):
        e = fam[family]
        counts = {c: e.get(c, 0) for c in CLASSES}
        out.append(dict(source=family, total=sum(counts.values()), **counts,
                        installable_bytes=e.get("bytes_installable", 0)))
    return out


def print_histogram(hist: list[dict]) -> None:
    print(f"{'source':<34} {'installable':>11} {'matched':>8} {'unit-gone':>10} "
          f"{'source-gone':>12} {'sym-mismatch':>13} {'total':>7}")
    for h in hist:
        print(f"{h['source']:<34} {h['installable']:>11} {h['matched']:>8} "
              f"{h['unit_gone'] if 'unit_gone' in h else h['unit-gone']:>10} "
              f"{h['source-gone']:>12} {h['symbol-mismatch']:>13} {h['total']:>7}")
    print()
    tot = {c: sum(h[c] for h in hist) for c in CLASSES}
    print(f"{'ALL SOURCES':<34} {tot['installable']:>11} {tot['matched']:>8} "
          f"{tot['unit-gone']:>10} {tot['source-gone']:>12} "
          f"{tot['symbol-mismatch']:>13} {sum(tot.values()):>7}")


# -------------------------------------------------------------------------- prune
def prune(conn: sqlite3.Connection, rows: list[dict], known: set, ts: float) -> dict:
    """Rewrite each source down to the installable set; mark atlas rot, never delete it."""
    counts = Counter()
    bad = {(r["source"], r["module"], r["unit"]): r for r in rows
           if r["class"] != "installable" and "parse_error" not in r}
    # Marks are current operational state, not a ledger: an old mark on a unit that has
    # since come back would otherwise keep a valid unit out of claim.py forever. The
    # per-run audit rows in queue_audit keep the history.
    conn.execute("delete from queue_audit_stale")

    # 1. queue: derived from `unit`, so dropping rot is a no-op for the next build.
    for module, unit in list(conn.execute("select module,unit from queue")):
        if (module, unit) not in known or ((("queue", module, unit) in bad)):
            conn.execute("delete from queue where module=? and unit=?", (module, unit))
            counts["queue_removed"] += 1
            conn.execute(
                "insert or replace into queue_audit_stale"
                "(source,module,unit,class,ref,reason,ts) values(?,?,?,?,?,?,?)",
                ("queue", module, unit, bad.get(("queue", module, unit), {}).get(
                    "class", "unit-gone"), "queue", bad.get(
                    ("queue", module, unit), {}).get("note", "not in split"), ts))

    # 2. claims: a lease on a unit that cannot be installed is a wasted session.
    #    Mark it stale and drop the lease so claim.py can hand the unit out again if
    #    the unit comes back; nothing is deleted.
    for unit, module in conn.execute(
            "select unit,module from claim where status='working'").fetchall():
        m, u = norm(unit, module)
        if (m, u) in known and not status_ok(conn, m, u):
            continue
        info = bad.get(("claim", m, u), {})
        conn.execute("update claim set status='stale', lease_until=0, why=? where unit=?",
                     (f"queue_audit: {info.get('class', 'rot')} {info.get('note', '')}".strip(),
                      unit))
        counts["claims_marked_stale"] += 1
        conn.execute(
            "insert or replace into queue_audit_stale(source,module,unit,class,ref,reason,ts)"
            " values(?,?,?,?,?,?,?)",
            ("claim", m, u, info.get("class", "unit-gone"), "claim",
             info.get("note", ""), ts))

    # 3. manifests: rewrite atomically to the installable entries; delete an empty file
    #    so the drain never spends a chunk installing zero units.
    for path in manifest_files():
        try:
            entries = json.loads(path.read_text())
        except (OSError, json.JSONDecodeError):
            counts["manifest_unreadable"] += 1
            continue
        if not isinstance(entries, list):
            counts["manifest_unreadable"] += 1
            continue
        keep = []
        for e in entries:
            m, u = norm(str(e.get("unit", "")), e.get("module"))
            source = f"manifest:pending/{path.name}"
            info = bad.get((source, m, u))
            if not info and (m, u) in known and not status_ok(conn, m, u) \
                    and not is_rot_body(m, u, e.get("src")):
                keep.append(e)
            else:
                cls = (info or {}).get("class", "unit-gone")
                conn.execute(
                    "insert or replace into queue_audit_stale"
                    "(source,module,unit,class,ref,reason,ts) values(?,?,?,?,?,?,?)",
                    (source, m, u, cls, path.name,
                     (info or {}).get("note", ""), ts))
        dropped = len(entries) - len(keep)
        counts["manifest_entries_dropped"] += dropped
        if dropped:
            if keep:
                tmp = path.with_suffix(".json.tmp")
                tmp.write_text(json.dumps(keep, indent=1) + "\n")
                tmp.replace(path)
            else:
                path.unlink()
                counts["manifest_files_removed"] += 1

    # 4. wall_atlas_unit: keep the row (it is evidence), mark it stale so claim/atlas
    #    consumers can refuse it. atlas_queue is derived and is rebuilt by wall_atlas.
    for (source, m, u), r in bad.items():
        if source != "wall_atlas_unit":
            continue
        conn.execute(
            "insert or replace into queue_audit_stale(source,module,unit,class,ref,reason,ts)"
            " values(?,?,?,?,?,?,?)",
            ("wall_atlas_unit", m, u, r["class"], "wall_atlas_unit", r["note"], ts))
        counts["atlas_marked_stale"] += 1
    for m, u in conn.execute("select module,unit from atlas_queue").fetchall():
        if (m, u) not in known or status_ok(conn, m, u):
            conn.execute("delete from atlas_queue where module=? and unit=?", (m, u))
            counts["atlas_queue_removed"] += 1
    conn.commit()
    return dict(counts)


def status_ok(conn: sqlite3.Connection, module: str, unit: str) -> bool:
    r = conn.execute("select status from unit where module=? and name=?",
                     (module, unit)).fetchone()
    return bool(r and r[0] == "matched")


def is_rot_body(module: str, unit: str, src: str | None) -> bool:
    """Fallback used only by prune's manifest pass; the audit pass already computed the
    real class, this recomputes just enough when a file changed under us."""
    if not src:
        return False
    if not Path(src).is_file():
        return True
    return False


# ------------------------------------------------------------------------- ranking
def ensure_columns(conn: sqlite3.Connection, table: str, spec: dict) -> None:
    """Derived tables outlive a schema change; add columns instead of failing the insert."""
    have = {r[1] for r in conn.execute(f"pragma table_info({table})")}
    for name, typ in spec.items():
        if name not in have:
            conn.execute(f"alter table {table} add column {name} {typ}")


QUEUE_NEXT_EXTRA = {"measured_pct": "REAL", "truth_ok": "INTEGER", "prob_basis": "TEXT"}


def rank(conn: sqlite3.Connection, top: int, ts: float,
         classes: dict | None = None) -> list[dict]:
    """bytes x P(close), P from the atlas. Only rows that can actually be installed.

    `wall_atlas_unit.best_pct` is an *alignment* score (difflib equal words), and the
    queue was ranked on it. atlas_truth holds the same population re-measured through
    the install chain with a positional score, so wherever a measurement exists it — not
    the claim — drives the probability; a body that does not build at its recorded
    recipe cannot be a near-miss at any percentage.
    """
    conn.executescript(SCHEMA)
    ensure_columns(conn, "queue_next", QUEUE_NEXT_EXTRA)
    known = split_units()
    status = unit_status(conn)
    syms = Symbols() if classes is None else None
    truth: dict[tuple[str, str], sqlite3.Row] = {}
    if conn.execute("select 1 from sqlite_master where type='table' and name='atlas_truth'"
                    ).fetchone():
        truth = {(r["module"], r["unit"]): r for r in conn.execute(
            "select module,unit,measured_pct,measured_words_off,ok,stated_pct from atlas_truth")}
    rows = []
    for r in conn.execute("select * from wall_atlas_unit"):
        m, u = r["module"], r["unit"]
        src = r["best_src"]
        if classes is not None:
            ok = classes.get(("wall_atlas_unit", m, u)) == "installable"
        else:
            ok = classify(m, u, src, known, status, syms)[0] == "installable"
        if not ok:
            continue
        # A row the atlas flagged (mislabel) or whose only body is a Metrowerks `asm` block has
        # a percentage that no reconstruction produced: the assembler reproduced retail. Ranking
        # such a row put main:tu_c16 (8860 B, "100%") at the top of the list, and install_units
        # rejects asm blocks anyway. Never send a wave at one.
        if r["mislabel"] or (r["wall"] or "") == "asm-block":
            continue
        t = truth.get((m, u))
        measured = t["measured_pct"] if t is not None else None
        measured_words = t["measured_words_off"] if t is not None else None
        use_pct = measured if measured is not None else r["best_pct"]
        use_words = measured_words if measured_words is not None else r["words_off"]
        prob = max(0.005, min(0.97, WA.probability({
            "wall": r["wall"], "words_off": use_words, "bytes": r["bytes"],
            "best_pct": use_pct, "size_match": r["size_match"],
            "delta": r["size_delta"], "unit": u})))
        basis = "measured" if measured is not None else "stated"
        # A body that is no longer on disk is not a near-miss, it is a from-scratch authoring
        # job with a remembered score. 58 of the 200 ranked rows were in that state and carried
        # half the list's total expected value (7,640 of 15,517) on the strength of a best_pct
        # whose source nobody can open - so the top of the list sent waves at bodies that do not
        # exist. Cap those at the rate from-scratch authoring actually achieves.
        if not src or not Path(src).is_file():
            prob = min(prob, 0.12)
            basis = "no-body-cap"
        elif t is not None and measured is None:
            # measured and did not compile: the recorded recipe cannot be rebuilt at all.
            prob = min(prob, 0.05)
            basis = "unbuildable-cap"
        ev = (r["bytes"] or 0) * prob
        recipe = " ".join(x for x in (r["best_compiler"], r["best_flags"]) if x)
        rows.append(dict(module=m, unit=u, bytes=r["bytes"], wall=r["wall"],
                         best_body=src, recipe=recipe, prob=round(prob, 3),
                         ev=round(ev, 1), best_pct=r["best_pct"],
                         measured_pct=measured, truth_ok=(t["ok"] if t is not None else None),
                         prob_basis=basis,
                         first_diff_off=r["first_diff_off"],
                         first_diff_retail=r["retail_insn"],
                         first_diff_cand=r["cand_insn"]))
    rows.sort(key=lambda r: -r["ev"])
    rows = rows[:top]
    conn.execute("delete from queue_next")
    conn.executemany(
        "insert into queue_next(rank,module,unit,bytes,wall,best_body,recipe,"
        "first_diff_off,first_diff_retail,first_diff_cand,best_pct,prob,ev,ts,"
        "measured_pct,truth_ok,prob_basis)"
        " values(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(i + 1, r["module"], r["unit"], r["bytes"], r["wall"], r["best_body"],
          r["recipe"], r["first_diff_off"], r["first_diff_retail"],
          r["first_diff_cand"], r["best_pct"], r["prob"], r["ev"], ts,
          r["measured_pct"], r["truth_ok"], r["prob_basis"])
         for i, r in enumerate(rows)])
    conn.commit()
    return rows


def print_rank(rows: list[dict], n: int = 20) -> None:
    print(f"\n== next work by bytes x P(close), top {min(n, len(rows))} of {len(rows)}")
    for i, r in enumerate(rows[:n], 1):
        print(f"{i:>3} {r['module']}:{r['unit']:<32} {r['bytes']:>6}B "
              f"{r['wall']:<26} p={r['prob']:<6} ev={r['ev']:>8} "
              f"{r['best_pct'] if r['best_pct'] is not None else '?':>6}%")
        print(f"      body: {r['best_body'] or '-'}")
        print(f"      recipe: {r['recipe'] or '-'}")
        if r["first_diff_retail"]:
            print(f"      @{r['first_diff_off']}: {r['first_diff_retail']}  =>  "
                  f"{r['first_diff_cand']}")


# ---------------------------------------------------------------------------- main
def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--prune", action="store_true")
    ap.add_argument("--rank", action="store_true", help="write queue_next (default on)")
    ap.add_argument("--no-rank", action="store_true")
    ap.add_argument("--top", type=int, default=200)
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--jobs", type=int, default=16)
    ap.add_argument("--no-cache", action="store_true")
    args = ap.parse_args(argv)

    ts = time.time()
    conn = sqlite3.connect(DB, timeout=180)
    conn.row_factory = sqlite3.Row
    conn.execute("pragma busy_timeout=180000")
    conn.executescript(SCHEMA)

    t0 = time.time()
    rows, known = audit(conn, args.jobs, not args.no_cache)
    write_audit(conn, rows, ts)
    hist = histogram(conn)
    result = dict(ts=ts, split_units=len(known), rows=len(rows), histogram=hist)

    pruned = None
    if args.prune:
        pruned = prune(conn, rows, known, ts)
        result["pruned"] = pruned

    ranked = []
    if not args.no_rank:
        classes = {(r["source"], r["module"], r["unit"]): r["class"] for r in rows}
        ranked = rank(conn, args.top, ts, classes)
        result["ranked"] = len(ranked)

    if args.json:
        print(json.dumps(result, indent=1))
        return 0

    print(f"audited {len(rows)} rows against {len(known)} split units "
          f"in {time.time() - t0:.1f}s\n")
    print_histogram(hist)
    if pruned is not None:
        print("\n== prune")
        for k in sorted(pruned):
            print(f"  {k:<26} {pruned[k]}")
    if ranked:
        print_rank(ranked, 20)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
