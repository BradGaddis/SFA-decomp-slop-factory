#!/usr/bin/env python3
"""Carve one oversized auto unit into the SDK translation units it was linked from.

dtk cuts the image by address, so a range it cannot attribute arrives as a single
`auto_NN_<addr>_text` unit holding dozens of functions. The OS/PPC library ranges are
the largest of these, and their bodies are not a reconstruction target at all: they are
functions of the shipped Dolphin SDK sources in `src/sdk`, compiled byte-exactly.

The bytes are the map: compile every `src/sdk/**/*.c` with the measured SDK recipe, index
each function body, and walk the retail function sequence. Relocation sites are masked in
the comparison because retail's split object carries linked bytes where a fresh object
carries an unresolved field; everything else must be equal, which is what makes an
alignment a fact rather than a guess. A maximal run of consecutive retail functions that
land on the same source file, in that source's own function order, is one retail object.

    python3 tools/sdk_carve.py --unit main:auto_03_8012D438_text          # report runs
    python3 tools/sdk_carve.py --unit main:auto_03_8012D438_text --score  # score each run
    python3 tools/sdk_carve.py --unit main:auto_03_8012D438_text --score --tile  # splits

`--tile` writes one entry per carved run *and* one `gap_*` entry for every range in the
span that no run claims. A carve that only writes the runs leaves dtk to invent an
`auto_*` unit for each gap, and a generated object's `.comment` can spin mwldeppc
forever; covering the span removes that failure mode by construction.

Every measurement is written to a sqlite database (`--db`), never to a text ledger.
"""
from __future__ import annotations

import argparse
import json
import re
import shutil
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sdk_match as S  # noqa: E402

SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
WORK = ROOT / "build" / "scratch" / "sdk_carve"
DTK = ROOT / "build" / "tools" / "bin" / "dtk"
COMPILER = "GC/1.2.5n"
# The recipe measured for this image's SDK objects (see sdk_units.py): the shipped
# libraries were built by CodeWarrior 2.3.3 with asserts live and -O4,p.
FLAGS = ["-nodefaults", "-proc", "gekko", "-align", "powerpc", "-enum", "int", "-fp",
         "hardware", "-Cpp_exceptions", "off", "-maxerrors", "1", "-nosyspath",
         "-fp_contract", "on", "-str", "reuse", "-multibyte", "-O4,p", "-inline", "auto",
         "-D__GEKKO__", "-DSDK_REVISION=1", "-I-", "-Iinclude", "-Iinclude/libc", "-Isrc",
         "-ir", "src", "-cwd", "source"]

INSN = re.compile(r"/\* ([0-9A-F]{8}) [0-9A-F]{8}\s+([0-9A-F ]+)\*/")
FN = re.compile(r"^\.fn (\w+)")
INDEX_VERSION = 2
SCHEMA = """
create table if not exists run (
  unit text, seq int, file text, start int, end int, bytes int, funcs int,
  names text, names_sdk text, pct real, note text,
  primary key (unit, seq));
create table if not exists align (
  unit text, addr int, size int, name text, file text, sdk_name text, how text,
  primary key (unit, addr));
"""


def retail_funcs(module: str, unit: str) -> tuple[list[tuple[str, int, bytes]], set[str]]:
    """([(name, address, body)], {names retail exports}) from the split assembly."""
    asm = M.unit_paths(module, unit)["asm"]
    out: list[list] = []
    exported: set[str] = set()
    cur = None
    for line in Path(asm).read_text(errors="replace").splitlines():
        s = line.strip()
        m = FN.match(s)
        if m:
            cur = [m.group(1), None, b""]
            out.append(cur)
            if s.endswith("global"):
                exported.add(m.group(1))
            continue
        m = INSN.search(line)
        if m and cur is not None:
            if cur[1] is None:
                cur[1] = int(m.group(1), 16)
            cur[2] += bytes(int(x, 16) for x in m.group(2).split())
    return [(n, a, b) for n, a, b in out], exported


def sdk_index():
    """(size, mask) -> [(masked body, source, func)] for every shipped SDK function.

    Cached on disk keyed by every SDK source's mtime/size: a wave re-runs the carve per
    unit, and the 183 compiles behind it are the whole cost of the first one.
    """
    import pickle

    WORK.mkdir(parents=True, exist_ok=True)
    stamp = {str(p.relative_to(ROOT)): [p.stat().st_mtime_ns, p.stat().st_size]
             for p in sorted((ROOT / "src" / "sdk").rglob("*.c"))}
    cache = WORK / "index.pkl"
    if cache.is_file():
        try:
            old = pickle.loads(cache.read_bytes())
            if (old.get("stamp") == stamp and old.get("compiler") == COMPILER
                    and old.get("version") == INDEX_VERSION):
                return old["index"]
        except Exception:
            pass
    index: dict[tuple[int, tuple[int, ...]], list[tuple[bytes, str, int, str]]] = {}
    for src in sorted((ROOT / "src" / "sdk").rglob("*.c")):
        obj = WORK / "obj" / src.stem / (COMPILER.replace("/", "_") + ".o")
        ok, _log = M.build(src, obj, COMPILER, FLAGS)
        if not ok:
            continue
        data = M.section_bytes(obj).get(".text", b"")
        sites = {o & ~3 for o, _t in M.reloc_types(obj).get(".text", [])}
        for order, (name, off, size) in enumerate(S.func_ranges(obj)):
            body = data[off:off + size]
            n = size // 4
            mask = tuple(i for i in range(n) if off + i * 4 in sites)
            words = [body[i * 4:i * 4 + 4] for i in range(n)]
            key = b"".join(b"\0\0\0\0" if i in mask else words[i] for i in range(n))
            index.setdefault((size, mask), []).append(
                (key, str(src.relative_to(ROOT / "src" / "sdk")), order, name))
    cache.write_bytes(pickle.dumps({"stamp": stamp, "compiler": COMPILER,
                                   "version": INDEX_VERSION, "index": index}))
    return index


def masked_key(body: bytes, mask: tuple[int, ...]) -> bytes:
    words = [body[i * 4:i * 4 + 4] for i in range(len(body) // 4)]
    return b"".join(b"\0\0\0\0" if i in mask else words[i] for i in range(len(words)))


def align(index, funcs, unit: str) -> list[tuple[str, int, bytes, str, str]]:
    """[(retail name, addr, body, sdk file, sdk name)] with file runs kept in order.

    Small bodies are ambiguous: `mfmsr; blr` is PPCMfmsr, AICheckInit and a dozen other
    SDK leaves at once, and the first match in file order is almost never the right one.
    What resolves it is the *run*: a function belongs to the same file as its neighbours
    whenever that body exists there, so the assignment is chosen by maximising the bytes
    that continue an open run (Viterbi over "which file was the previous function from").
    """
    # candidate files per function, with the source-order index used so far (unused here)
    cand: list[list[tuple[str, int, str]]] = []
    for name, addr, body in funcs:
        size = len(body)
        hits: list[tuple[str, int, str]] = []
        seen: set[tuple[str, int]] = set()
        for (sz, mask), cands in index.items():
            if sz != size:
                continue
            key = masked_key(body, mask)
            for ckey, src, order, sname in cands:
                if ckey != key or (src, order) in seen:
                    continue
                seen.add((src, order))
                hits.append((src, order, sname))
        cand.append(hits)

    # state: ("", -1) or (source file, index of that file's function); a function may only
    # follow the previous one of the same file in source order, which is what resolves the
    # ties between bodies that differ only in the relocation they carry.
    prev: dict[tuple[str, int], float] = {("", -1): 0.0}
    trail: list[dict[tuple[str, int], tuple[str, int]]] = []
    for i, hits in enumerate(cand):
        size = len(funcs[i][2])
        cur: dict[tuple[str, int], float] = {}
        back: dict[tuple[str, int], tuple[str, int]] = {}
        bp = max(prev.items(), key=lambda kv: kv[1])[0]
        cur[("", -1)] = prev[bp]
        back[("", -1)] = bp
        for src, order, _sname in hits:
            best = None
            for pf, sc in prev.items():
                val = sc + (size if (pf[0] == src and order > pf[1]) else 0)
                if best is None or val > best[0]:
                    best = (val, pf)
            cur[(src, order)] = best[0]
            back[(src, order)] = best[1]
        trail.append(back)
        prev = cur

    state = max(prev.items(), key=lambda kv: kv[1])[0]
    chosen: list[tuple[str, int]] = [("", -1)] * len(funcs)
    for i in range(len(funcs) - 1, -1, -1):
        chosen[i] = state
        state = trail[i][state]
    out = []
    for i, (name, addr, body) in enumerate(funcs):
        src, order = chosen[i]
        sname = ""
        if src:
            for s, o, n in cand[i]:
                if (s, o) == (src, order):
                    sname = n
                    break
        out.append((name, addr, body, src, sname))
    return out


def runs(rows) -> list[dict]:
    out: list[dict] = []
    cur = None
    for name, addr, body, src, sname in rows:
        if src == "":
            cur = None
            continue
        if cur is not None and cur["file"] == src:
            cur["end"] = addr + len(body)
            cur["bytes"] += len(body)
            cur["names"].append(name)
            cur["sdk"].append(sname)
            continue
        cur = {"file": src, "start": addr, "end": addr + len(body), "bytes": len(body),
               "names": [name], "sdk": [sname]}
        out.append(cur)
    return out


def emit_source(src_file: str, keep: list[str], names: list[str], out: Path,
                globalise: set[str] | None = None,
                inline_dropped: bool = True) -> Path:
    """A TU holding exactly this run's function bodies, from the shipped source."""
    import sdk_tu  # noqa: PLC0415 - shares its body-rewriting so the two cannot drift
    import sdk_emit  # noqa: PLC0415
    src = ROOT / "src" / "sdk" / src_file
    includes = sdk_emit.headers_for(str(src))
    body = sdk_tu.emit(src, keep, names, {}, globalise or set(), inline_dropped)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(includes) + "\n\n" + body)
    return out


def score_run(module: str, unit: str, run: dict, out: Path, exported: set[str]) -> dict:
    """Compile the run's source and compare it with the retail bytes of its range.

    Two shapes, cheapest first: dropping every function retail does not keep is right
    when the retained bodies call them out of line; keeping them as weak `__inline` is
    right when retail inlined their bodies into a retained caller (and is the only shape
    that compiles at all when a retained body needs the definition).
    """
    best: dict = {"pct": 0.0, "note": "", "src": ""}
    tag = re.sub(r"[^A-Za-z0-9_]", "_", f"{run['file'].replace('/', '_')}_"
                 f"{run['start']:08X}")
    glob = {sdk for retail, sdk in zip(run["names"], run["sdk"]) if retail in exported}
    for inline_dropped in (False, True):
        cand = out / f"{tag}{'.inl' if inline_dropped else ''}.c"
        emit_source(run["file"], run["sdk"], run["names"], cand, glob, inline_dropped)
        obj = out / "obj" / f"{cand.stem}.o"
        res = {"pct": 0.0, "note": "", "src": str(cand)}
        ok, log = M.build(cand, obj, COMPILER, FLAGS)
        if not ok:
            res["note"] = "build: " + (log.strip().splitlines()[-1][:120] if log else "compile")
        else:
            text = M.section_bytes(obj).get(".text", b"")
            retail_obj = M.unit_paths(module, unit)["retail"]
            rt = M.section_bytes(retail_obj).get(".text", b"")
            unit_start = run["unit_start"]
            want = rt[run["start"] - unit_start:run["end"] - unit_start]
            # A relocation site holds a linked field in retail's object and an unresolved
            # one in ours, so those words carry no information about the body; everything
            # else must be equal. The install path re-checks them after the post chain has
            # resolved every one of them, which is what makes this a screen and not a proof.
            sites = {o & ~3 for o, _t in M.reloc_types(obj).get(".text", [])}
            words = max(1, len(want) // 4)
            eq = 0
            for i in range(0, min(len(text), len(want)), 4):
                if i in sites or text[i:i + 4] == want[i:i + 4]:
                    eq += 1
            res["pct"] = 100.0 * eq / words
            if len(text) != len(want):
                res["note"] = f"len {len(text)} != {len(want)}"
        if res["pct"] > best["pct"]:
            best = res
        if best["pct"] == 100.0:
            break
    return best


def units_from(arg: list[str]) -> list[tuple[str, str]]:
    out = []
    for spec in arg:
        module, _, name = spec.rpartition(":")
        out.append((module or "main", name))
    return out


MARKER = "# --- sdk carve (tools/sdk_carve.py) ---"


def split_ranges() -> dict[str, tuple[int, int]]:
    """{unit: (start, end)} for every .text block the split file already claims."""
    out: dict[str, tuple[int, int]] = {}
    cur = None
    for line in SPLITS.read_text().splitlines():
        m = re.match(r"^(\S+):\s*$", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"^\s+\.text\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", line)
        if m and cur:
            out[cur] = (int(m.group(1), 16), int(m.group(2), 16))
    return out


def tile(module: str, unit: str, funcs, report: list[dict], min_pct: float = 100.0
         ) -> tuple[list[dict], list[str]]:
    """Fully tile the unit's range: one entry per kept run, one per uncovered range.

    dtk turns every range no entry claims into an `auto_*` unit of its own, and the
    object it generates for such a range carries a `.comment` array that can make
    mwldeppc spin instead of link. That is not a reason to strip the section: it is a
    reason never to leave a range unclaimed. Every byte of the span is therefore owned
    by an explicit entry - the carved runs by name, everything else by a `gap_*` entry
    named after the address it starts at - so the split file alone decides the units and
    dtk has nothing to invent.
    """
    span_start, span_end = funcs[0][1], funcs[-1][1] + len(funcs[-1][2])
    starts = {addr for _n, addr, _b in funcs}
    hits = sorted([r for r in report if r["pct"] is not None and r["pct"] >= min_pct],
                  key=lambda r: r["start"])
    ranges = split_ranges()
    problems: list[str] = []
    if unit in ranges:
        problems.append(f"{unit}: already claimed by splits.txt; nothing to carve")
    # Ranges the split file already owns inside this span. dtk itself names a generated
    # range after the symbol at its start when one fits exactly (OSMessage, OSStopwatch),
    # and a re-split rewrites splits.txt in address order - so a span can be partly
    # claimed before it is ever carved. Those blocks are adopted, not contested: a run
    # that is already exactly one block keeps that block's name, and a gap is cut around
    # whatever is claimed so no two entries overlap.
    claimed = sorted((lo, hi, name) for name, (lo, hi) in ranges.items()
                     if name != unit and lo < span_end and hi > span_start)
    cursor = span_start
    wanted: list[dict] = []
    for r in hits:
        if r["start"] < cursor:
            problems.append(f"{unit}: run 0x{r['start']:08X} overlaps the previous one")
            continue
        if r["start"] > cursor:
            wanted.append({"name": "", "start": cursor, "end": r["start"], "src": ""})
        wanted.append({"name": Path(r["file"]).stem, "start": r["start"], "end": r["end"],
                       "file": r["file"], "src": str(Path(r["src"])), "bytes": r["bytes"],
                       "names": r.get("names", []), "sdk": r.get("sdk", [])})
        cursor = r["end"]
    if cursor < span_end:
        wanted.append({"name": "", "start": cursor, "end": span_end, "src": ""})
    entries: list[dict] = []
    for e in wanted:
        exact = next((n for lo, hi, n in claimed if lo == e["start"] and hi == e["end"]), None)
        if exact:
            e = dict(e, name=exact, write=False)   # dtk already named this range
            entries.append(e)
            continue
        # Subtract every claimed block so the new entry covers only free bytes.
        pieces = [(e["start"], e["end"])]
        for lo, hi, _n in claimed:
            nxt = []
            for a, b in pieces:
                if hi <= a or lo >= b:
                    nxt.append((a, b))
                    continue
                if a < lo:
                    nxt.append((a, lo))
                if hi < b:
                    nxt.append((hi, b))
            pieces = nxt
        if [(a, b) for a, b in pieces if a < b] != [(e["start"], e["end"])]:
            if not e["src"]:
                e = dict(e, pieces=pieces)
                entries.append(e)
                continue
            problems.append(f"{unit}: run 0x{e['start']:08X} is partly claimed already")
            continue
        entries.append(dict(e, write=True))
    # Every boundary has to be a function start: the split cuts between symbols, and a
    # unit whose range begins mid-function would be assembled with an invented label.
    flat: list[dict] = []
    for e in entries:
        for a, b in e.get("pieces") or [(e["start"], e["end"])]:
            if a >= b:
                continue
            flat.append(dict(e, start=a, end=b))
    for e in flat:
        if e["start"] not in starts:
            problems.append(f"{unit}: 0x{e['start']:08X} is not a function start")
    if sum(e["end"] - e["start"] for e in flat) != span_end - span_start:
        problems.append(f"{unit}: tile does not cover the span exactly")
    taken = set(re.findall(r"(?m)^(\S+):", SPLITS.read_text()))
    for e in flat:
        if e.get("write") is False:
            continue                      # dtk already names this range; keep its name
        if not e["name"]:
            e["name"] = f"gap_{e['start']:08X}"
        name, n = e["name"], 0
        while name in taken or not name:
            n += 1
            name = f"{e['name']}_{n}"
        taken.add(name)
        e["name"] = name
    return flat, problems
    return entries, problems


def write_tiles(tiles: dict[str, list[dict]]) -> bool:
    """Append every span's tile to splits.txt, keeping the tiles written before it."""
    text = SPLITS.read_text()
    shutil.copyfile(SPLITS, SPLITS.with_suffix(".txt.sdkcarve"))
    new = [e for entries in tiles.values() for e in entries if e.get("write", True)]
    # The section is shared by every carve: replacing it wholesale would drop the
    # blocks of a span carved in an earlier run, and dtk would invent auto units for
    # them again. Keep the blocks this run does not touch.
    kept: list[tuple[str, int, int]] = []
    if MARKER in text:
        for block in text.split(MARKER, 1)[1].split("\n\n"):
            m = re.match(r"^(\S+):\s*\n\t\.text\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)",
                         block.strip())
            if not m:
                continue
            lo, hi = int(m.group(2), 16), int(m.group(3), 16)
            if any(lo < e["end"] and hi > e["start"] for e in new):
                continue
            kept.append((m.group(1), lo, hi))
    blocks = sorted([(e["start"], e["end"], e["name"]) for e in new] + kept)
    body = text.split(MARKER)[0].rstrip()
    SPLITS.write_text(body + f"\n\n{MARKER}\n" + "\n\n".join(
        f"{name}:\n\t.text       start:0x{lo:08X} end:0x{hi:08X}"
        for lo, hi, name in blocks) + "\n")
    return True


def resplit() -> bool:
    """Regenerate objects/asm from the new split, without needing the sources yet."""
    p = subprocess.run([str(DTK), "dol", "split", "--no-update",
                        "config/GF7E01/config.yml", "build/GF7E01"],
                       cwd=str(ROOT), capture_output=True, text=True)
    return p.returncode == 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", required=True)
    ap.add_argument("--db", default=str(ROOT / "scratch" / "data" / "sdk_carve.db"))
    ap.add_argument("--out", default="/var/tmp/w_carve")
    ap.add_argument("--score", action="store_true")
    ap.add_argument("--tile", action="store_true",
                    help="write splits entries for every kept run AND for the ranges "
                         "between them, so dtk never invents an auto_* unit")
    ap.add_argument("--min-pct", type=float, default=100.0)
    ap.add_argument("--min-bytes", type=int, default=16)
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)
    if a.tile and not a.score:
        ap.error("--tile needs --score: the runs it keeps are the ones that measured 100%")

    out = Path(a.out)
    (out / "obj").mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(a.db)
    conn.executescript(SCHEMA)
    index = sdk_index()
    report = []
    for module, unit in units_from(a.unit):
        funcs, exported = retail_funcs(module, unit)
        if not funcs:
            print(f"{unit}: no functions in split assembly", file=sys.stderr)
            continue
        unit_start = funcs[0][1]
        rows = align(index, funcs, unit)
        conn.execute("delete from align where unit=?", (unit,))
        conn.execute("delete from run where unit=?", (unit,))
        for name, addr, body, src, sname in rows:
            conn.execute("insert into align values (?,?,?,?,?,?,?)",
                         (unit, addr, len(body), name, src, sname,
                          "sdk" if src else "-"))
        conn.commit()
        rs = runs(rows)
        for i, r in enumerate(rs):
            r["unit"], r["unit_start"] = unit, unit_start
            if a.score:
                sc = score_run(module, unit, r, out, exported)
                r["pct"], r["note"], r["src"] = sc["pct"], sc["note"], sc["src"]
            else:
                r["pct"], r["note"] = None, ""
                r["src"] = ""
            conn.execute("insert or replace into run values (?,?,?,?,?,?,?,?,?,?,?)",
                         (unit, i, r["file"], r["start"], r["end"], r["bytes"],
                          len(r["names"]), ",".join(r["names"]), ",".join(r["sdk"]),
                          r["pct"], r["note"]))
            report.append({"unit": unit, "file": r["file"], "start": r["start"],
                           "end": r["end"], "bytes": r["bytes"],
                           "funcs": len(r["names"]), "pct": r["pct"],
                           "note": r["note"], "names": r["names"], "sdk": r["sdk"],
                           "src": r["src"]})
            print(f"0x{r['start']:08X}..0x{r['end']:08X} {r['bytes']:6d}B "
                  f"{len(r['names']):2d}fn {r['file']:28s} "
                  f"{'' if r['pct'] is None else f'{r["pct"]:6.2f}'} {r['note']}")
        conn.commit()
    if a.json:
        Path(a.json).write_text(json.dumps(report, indent=1) + "\n")
    if a.tile:
        tiles, plan, bad = {}, [], []
        for module, unit in units_from(a.unit):
            funcs, _exported = retail_funcs(module, unit)
            entries, problems = tile(module, unit, funcs, report, a.min_pct)
            bad += problems
            if problems or not entries:
                continue
            tiles[unit] = entries
            for e in entries:
                plan.append({"unit": e["name"], "src": e["src"], "start": e["start"],
                             "end": e["end"], "file": e.get("file", ""),
                             "names": e.get("names", []), "sdk": e.get("sdk", []),
                             "span": unit})
            print(f"{unit}: {len(entries)} entries, "
                  f"{len([e for e in entries if e['src']])} carved, "
                  f"{sum(e['end'] - e['start'] for e in entries if not e['src'])} B in gaps")
        if bad:
            for b in bad:
                print("  refuse: " + b, file=sys.stderr)
            return 2
        write_tiles(tiles)
        if not resplit():
            shutil.copyfile(SPLITS.with_suffix(".txt.sdkcarve"), SPLITS)
            print("resplit failed; splits.txt restored", file=sys.stderr)
            return 1
        Path(a.out, "carve_plan.json").write_text(json.dumps(plan, indent=1) + "\n")
        print(f"plan -> {Path(a.out) / 'carve_plan.json'}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
