#!/usr/bin/env python3
"""Measure the "text-exact but relocations differ" class, and name each delta.

A unit whose `.text` bytes already equal retail's can still fail the install because
its relocation set differs: PowerPC objects are RELA, so the immediate value a
reference resolves to lives in the *relocation*, not in the section bytes and not in
the symbol name. Two objects with identical `.text` can therefore point at different
addresses, or at the same address under different names. That is the class this tool
measures; it reports both whether the build's own post chain closes it and what the
delta is made of:

    compiler-local      the candidate names its own `@N` (string literal, jump table,
                        pool constant) where retail names a split symbol
    name-not-in-split   an SDK/library name the split does not carry
    name-address-equal  two split symbols at the same address (`A+4` == `B`)
    name-address-differs  both names are split symbols but the addresses disagree
    addend              same symbol, different addend
    shape               a different number of entries in some section
    type / shift        different relocation type, or the streams do not line up

Three modes, one measurement each:

    --manifest M   score a JSON list of {"unit","src","compiler","flags"} rows (the
                   shape band_recover/temp_last emit), with the build's post chain
    --scan         census of every unmatched unit in the queue against every prior
                   candidate body found for it (fast .text prefilter, then the chain)
    --installed    score the installed tree twice - without the post chain and with
                   it - which is the class measured where it actually lives, plus
                   what the chain contributes

Everything is recorded in the `reloclass` table when --record is given, so the next
wave reads the measurement instead of repeating it.

    python3 tools/reloclass.py --installed --jobs 6 --record
    python3 tools/reloclass.py --scan --wide --min-pct 85 --jobs 6
    python3 tools/reloclass.py --manifest /var/tmp/x/clean.json --detail main:fn_8017D1E4
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import reloc_offset_alias as R  # noqa: E402
import link_alias as LINK_ALIAS  # noqa: E402
import autopost as AUTOPOST  # noqa: E402

OUT = ROOT / "build" / "scratch" / "reloclass"
CONF = ROOT / "config" / "GF7E01"

import threading  # noqa: E402

CHAIN_LOCK = threading.Lock()
WIDE = False

ENTRY = re.compile(r"([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+(\S+)"
                   r"(?:\s*\+\s*([0-9A-Fa-fx]+))?")


def reloc_entries(obj: Path) -> dict[str, list[tuple[int, str, str, int]]]:
    """section -> [(offset, type, symbol, addend)] in file order."""
    out: dict[str, list[tuple[int, str, str, int]]] = {}
    cur = ""
    proc = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(obj)])
    for line in proc.stdout.splitlines():
        m = re.match(r"Relocation section '\.rela?(\S+)'", line)
        if m:
            cur = m.group(1)
            out.setdefault(cur, [])
            continue
        m = ENTRY.match(line.strip())
        if m and cur:
            off, _info, rtype, _val, sym, addend = m.groups()
            add = int(addend, 16) if addend else 0
            out[cur].append((int(off, 16) & ~3, rtype, sym.split("+")[0], add))
    return out


def classify(cand: Path, retail: Path) -> tuple[list[str], list[str]]:
    """(class names, evidence lines) for the relocation delta."""
    ce, re_ = reloc_entries(cand), reloc_entries(retail)
    syms = R.split_symbols(R.module_of(retail))
    classes: Counter[str] = Counter()
    evidence: list[str] = []
    for sec in sorted(set(ce) | set(re_)):
        cl, rl = ce.get(sec, []), re_.get(sec, [])
        if len(cl) != len(rl):
            classes["shape"] += 1
            evidence.append(f"{sec}: {len(cl)} entries vs retail {len(rl)}")
            continue
        cl2 = sorted(cl, key=lambda e: (e[0], e[1]))
        rl2 = sorted(rl, key=lambda e: (e[0], e[1]))
        for a, b in zip(cl2, rl2):
            if a == b:
                continue
            coff, ctype, csym, cadd = a
            roff, rtype, rsym, radd = b
            if coff != roff:
                classes["shift"] += 1
                evidence.append(f"{sec}@{roff:04X}: candidate has {csym}{cadd:+d} at {coff:04X}")
                continue
            if ctype != rtype:
                classes["type"] += 1
                evidence.append(f"{sec}@{coff:04X}: {ctype} {csym}{cadd:+d} vs {rtype} {rsym}{radd:+d}")
                continue
            if csym == rsym:
                classes["addend"] += 1
                evidence.append(f"{sec}@{coff:04X}: addend {cadd:+d} vs {radd:+d} on {csym}")
                continue
            # different symbol: is the address provably the same?
            if csym.startswith("@"):
                # A compiler-private name on the candidate side (`@36`): a string
                # literal, a jump table or a pool constant the source did not name.
                # Its address proves nothing (the split reuses `@N` for its own
                # anonymous data), so the retarget is decided by the object's bytes,
                # which pool_sym/jumptable_sym gate on equality.
                classes["compiler-local"] += 1
                evidence.append(f"{sec}@{coff:04X}: {csym}{cadd:+d} (unit-local) -> "
                                f"{rsym}{radd:+d}")
                continue
            if not (syms.get(csym) and syms.get(rsym)):
                # One side is a name the split does not carry (an SDK library name,
                # `_SDA_BASE_`, a compiler-private `@N`). Whether that rename is legal
                # is decided by the alias layer, not by an address proof.
                classes["name-not-in-split"] += 1
                missing = csym if not syms.get(csym) else rsym
                evidence.append(f"{sec}@{coff:04X}: {csym}{cadd:+d} -> {rsym}{radd:+d} "
                                f"({missing} not in split)")
                continue
            same = (syms[csym][0] == syms[rsym][0]
                    and syms[csym][1] + cadd == syms[rsym][1] + radd)
            if same:
                classes["name-address-equal"] += 1
                evidence.append(f"{sec}@{coff:04X}: {csym}{cadd:+d} -> {rsym}{radd:+d} (same address)")
            else:
                classes["name-address-differs"] += 1
                evidence.append(f"{sec}@{coff:04X}: {csym}{cadd:+d} -> {rsym}{radd:+d} (different address)")
    return sorted(classes), evidence


def chain(obj: Path, retail: Path, module: str, stem: str) -> None:
    """Run the same post steps the build runs for this unit."""
    try:
        registered = json.loads((CONF / "unit_post.json").read_text())
    except Exception:
        registered = {}
    post = registered.get(f"{module}:{stem}") or registered.get(stem)
    if post:
        cmd = post.replace("$python", sys.executable)
        obj_path = f"build/GF7E01/src/{stem}.o" if module == "main" \
            else f"build/GF7E01/{module}/src/{stem}.o"
        subprocess.run(cmd.replace(obj_path, str(obj)), shell=True,
                       capture_output=True, cwd=ROOT, check=False)
    import contextlib
    import io
    # The post steps are imported, not spawned, so the whole chain is one process: the
    # redirects they need are process-global, and two threads sharing them restore each
    # other's StringIO over the real stdout (the run then prints nothing at all).
    # Serialise the chain; it is a few milliseconds per object.
    with CHAIN_LOCK, contextlib.redirect_stderr(io.StringIO()), \
            contextlib.redirect_stdout(io.StringIO()):
        for mod in (LINK_ALIAS, R, AUTOPOST):
            mod.main([str(obj), str(retail)])


def check(row: dict) -> dict:
    unit = row["unit"]
    module, _, stem = unit.rpartition(":")
    module, stem = (module or "main"), (stem or unit)
    src = Path(row["src"])
    mine = {"unit": unit, "src": str(src), "compiler": row.get("compiler") or "GC/1.3",
            "flags": row.get("flags") or ["-O4,p"]}
    retail = M.unit_paths(module, stem)["retail"]
    if not src.is_file():
        return {**mine, "verdict": "no-source"}
    if not retail.is_file():
        return {**mine, "verdict": "no-retail"}
    OUT.mkdir(parents=True, exist_ok=True)
    obj = OUT / f"{module}__{stem}.o"
    ok, log, used = M.build_like_install(src, obj, mine["compiler"], mine["flags"], retail)
    mine["flags"] = list(used)
    if not ok:
        return {**mine, "verdict": "compile", "log": log[-300:]}
    chain(obj, retail, module, stem)
    r = M.score(module, stem, obj)
    mine.update({"pct": r.get("pct"), "text": r.get("sections", {}).get(".text"),
                 "reloc": r.get("reloc_equal"), "extra": r.get("extra_sections") or [],
                 "sections": r.get("sections")})
    if r.get("ok") and r.get("reloc_equal") and not mine["extra"]:
        mine["verdict"] = "clean"
        return mine
    if mine["text"] == "ok":
        classes, evidence = classify(obj, retail)
        mine.update({"verdict": "text-exact-reloc-diff",
                     "classes": classes, "evidence": evidence[:6], "obj": str(obj)})
    else:
        mine["verdict"] = "text-diff"
    return mine


SCAN_ROOTS = [Path("/var/tmp"), Path("/tmp"),
              ROOT / "build" / "scratch" / "lift",
              ROOT / "build" / "scratch" / "temp_last"]
MODULES = ("main", "m2", "m3", "m4", "m5", "m6", "m7", "m8", "m9", "m10",
           "mb01a", "mb01b", "mb02", "mb05", "mb10a", "mbg0", "mbg1", "mbg2")
LADDER = [("GC/1.3", ["-O4,p"]), ("GC/2.6", ["-O4,p"]), ("GC/1.2.5n", ["-O4,p"])]
WIDE_COMPILERS = ["GC/1.3", "GC/2.6", "GC/1.2.5n", "GC/1.0", "GC/3.0a3"]
WIDE_FLAGSETS = [["-O4,p"], ["-O4,s"], ["-O3,p"],
                 ["-O4,p", "-sdata", "0", "-sdata2", "0"]]

RETAIL_TEXT: dict[tuple[str, str], bytes] = {}


def retail_text(module: str, stem: str) -> bytes | None:
    key = (module, stem)
    if key not in RETAIL_TEXT:
        path = M.unit_paths(module, stem)["retail"]
        RETAIL_TEXT[key] = M.section_bytes(path).get(".text", b"") if path.is_file() else b""
    return RETAIL_TEXT[key] or None


def unmatched() -> dict[str, str]:
    import sqlite3
    conn = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
    # dtk's synthetic split units (`_unresolved`, `_prolog`, `_epilog`) own no source
    # and are not something a translation unit can replace.
    return {u: m for m, u in conn.execute("SELECT module, unit FROM queue")
            if not u.startswith("_")}


def hints() -> dict[str, tuple[str, list[str]]]:
    import sqlite3
    conn = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
    out = {}
    for unit, comp, flags in conn.execute("SELECT unit, compiler, flags FROM hint"):
        try:
            out[unit] = (comp, json.loads(flags))
        except Exception:
            continue
    return out


def prior_sources(units: dict[str, str]) -> dict[str, list[Path]]:
    """unit -> up to six prior sources, newest first (prior_harvest's ordering)."""
    found: dict[str, list[Path]] = {}
    import os
    for root in SCAN_ROOTS:
        if not root.is_dir():
            continue
        for dirpath, _dirs, files in os.walk(root):
            for f in files:
                if not f.endswith((".c", ".cp")):
                    continue
                stem = f.rsplit(".", 1)[0]
                unit = stem if stem in units else None
                if unit is None:
                    for mod in MODULES:
                        if stem.startswith(mod + "_") and stem[len(mod) + 1:] in units:
                            unit = stem[len(mod) + 1:]
                            break
                if unit is None:
                    continue
                p = Path(dirpath) / f
                found.setdefault(unit, []).append(p)
    for name in found:
        found[name].sort(key=lambda p: p.stat().st_mtime, reverse=True)
        found[name] = found[name][:6]
    return found


def scan_one(job) -> dict:
    unit, module, sources, hint = job
    retail = M.unit_paths(module, stem_of(unit))["retail"]
    want = retail_text(module, stem_of(unit))
    base = {"unit": f"{module}:{unit}" if module != "main" else unit}
    if want is None:
        return {**base, "verdict": "no-retail"}
    if not sources:
        return {**base, "verdict": "no-source"}
    matrix = [hint] if hint else []
    if WIDE:
        for comp in WIDE_COMPILERS:
            for flags in WIDE_FLAGSETS:
                if module != "main" and "-sdata" not in flags:
                    matrix.append((comp, flags + ["-sdata", "0", "-sdata2", "0"]))
                else:
                    matrix.append((comp, flags))
    else:
        for comp, flags in LADDER:
            if module != "main" and "-sdata" not in flags:
                matrix.append((comp, flags + ["-sdata", "0", "-sdata2", "0"]))
            else:
                matrix.append((comp, flags))
    obj = OUT / f"{module}__{unit}.o"
    best = {**base, "verdict": "text-diff", "pct": 0.0}
    for i, src in enumerate(sources):
        for comp, flags in matrix:
            ok, _log = M.build(src, obj, comp, flags)
            if not ok:
                continue
            got = M.section_bytes(obj).get(".text", b"")
            if got != want:
                words = min(len(got), len(want)) // 4
                same = sum(1 for k in range(words)
                           if got[k * 4:k * 4 + 4] == want[k * 4:k * 4 + 4])
                pct = 100.0 * same / words if words else 0.0
                if pct > best.get("pct", 0.0):
                    best = {**base, "verdict": "text-diff", "pct": round(pct, 2),
                            "src": str(src), "compiler": comp, "flags": flags}
                continue
            # Relocations only matter once the bytes agree; the build's own post
            # chain is the thing under test, so run it before scoring.
            row = [{**base, "src": str(src), "compiler": comp, "flags": list(flags)}][0]
            r = check(row)
            if r["verdict"] == "clean":
                return r
            if r["verdict"] == "text-exact-reloc-diff":
                return r
            best = r
    return best


def scan_chunk(chunk) -> list[dict]:
    """One worker process: score a slice of units.

    Processes, not threads: `match.build` serialises wibo with a file lock, and a
    thread pool of workers that all block on the same lock *and* import the post
    steps in-process deadlocked at 1060 units (11 threads parked on the lock while
    no compile was running). A process per slice keeps each worker independent and
    the parent free to stream results as they land.
    """
    return [scan_one(job) for job in chunk]


def stem_of(unit: str) -> str:
    return unit.rpartition(":")[2] or unit


def scan(args) -> int:
    global WIDE
    WIDE = bool(getattr(args, "wide", False))
    units = unmatched()
    if getattr(args, "min_pct", 0):
        import sqlite3
        conn = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
        seen = {u: p for u, p in conn.execute(
            "SELECT unit, MAX(pct) FROM reloclass WHERE verdict='text-diff' GROUP BY unit")}
        keep = {u: p for u, p in seen.items() if (p or 0) >= args.min_pct}
        units = {u: m for u, m in units.items()
                 if u in keep or f"{m}:{u}" in keep}
    if args.detail:
        units = {k: v for k, v in units.items() if f"{v}:{k}" == args.detail
                 or k == args.detail}
    if args.limit:
        units = dict(list(units.items())[: args.limit])
    hints_ = hints()
    sources = prior_sources(units)
    jobs = [(u, m, sources.get(u, []), hints_.get(u) or hints_.get(f"{m}:{u}"))
            for u, m in units.items()]
    OUT.mkdir(parents=True, exist_ok=True)
    size = max(1, args.chunk)
    chunks = [jobs[i:i + size] for i in range(0, len(jobs), size)]
    from concurrent.futures import ProcessPoolExecutor, as_completed
    results = []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        futures = [pool.submit(scan_chunk, c) for c in chunks]
        for f in as_completed(futures):
            for r in f.result():
                results.append(r)
                if r["verdict"] in ("clean", "text-exact-reloc-diff"):
                    print(f"{r['verdict'].upper()} {r['unit']} "
                          f"{'/'.join(r.get('classes') or []) or r.get('extra') or ''}",
                          flush=True)
                    for line in (r.get("evidence") or [])[:4]:
                        print(f"    {line}", flush=True)
    verdicts = Counter(r["verdict"] for r in results)
    classes: Counter[str] = Counter()
    for r in results:
        for c in r.get("classes") or []:
            classes[c] += 1
    print(json.dumps({"verdicts": verdicts, "classes": classes}, indent=1, default=str))
    if args.out:
        Path(args.out).write_text(json.dumps(results, indent=1) + "\n")
        print(f"wrote {args.out}")
    if args.record:
        record(results)
    return 0


def installed_units() -> list[tuple[str, str, Path]]:
    base = ROOT / "src" / "GF7E01"
    out = [("main", f.stem, f) for f in sorted(base.glob("*.c")) + sorted(base.glob("*.cp"))]
    for sub in sorted(p for p in base.iterdir() if p.is_dir()):
        if sub.name in ("sdk", "include", "__pycache__"):
            continue
        if not (CONF / sub.name / "splits.txt").is_file():
            continue
        out += [(sub.name, f.stem, f)
                for f in sorted(sub.glob("*.c")) + sorted(sub.glob("*.cp"))]
    return out


def check_installed(item) -> dict:
    """Score an installed source with and without the post chain.

    This is the class measured where it actually lives: the tree. Without the
    chain a unit can be byte-exact in `.text` and still name its relocations
    differently; with the chain the build closes them. The difference between the
    two counts is what the chain contributes, and whatever survives both is the
    real residual.
    """
    module, stem, src = item
    mw = json.loads((CONF / "unit_mw.json").read_text())
    flags = json.loads((CONF / "unit_flags.json").read_text())
    compiler = mw.get(stem) or mw.get(f"{module}:{stem}") or "GC/2.6"
    opts = list(flags.get(stem) or flags.get(f"{module}:{stem}") or ["-O4,p"])
    retail = M.unit_paths(module, stem)["retail"]
    obj = OUT / f"installed__{module}__{stem}.o"
    OUT.mkdir(parents=True, exist_ok=True)
    ok, log, used = M.build_like_install(src, obj, compiler, opts, retail)
    base = {"unit": f"{module}:{stem}", "src": str(src), "compiler": compiler,
            "flags": used}
    if not ok:
        return {**base, "verdict": "compile", "log": log[-200:]}
    before = M.score(module, stem, obj)
    row = {**base, "pct": before.get("pct"),
           "text": before.get("sections", {}).get(".text"),
           "reloc": before.get("reloc_equal"),
           "extra": before.get("extra_sections") or []}
    if before.get("ok") and before.get("reloc_equal") and not row["extra"]:
        row["verdict"] = "already-clean"
        return row
    if row["text"] == "ok":
        classes, evidence = classify(obj, retail)
        row.update({"classes": classes, "evidence": evidence[:4]})
    chain(obj, retail, module, stem)
    after = M.score(module, stem, obj)
    closed = bool(after.get("ok")) and bool(after.get("reloc_equal")) \
        and not after.get("extra_sections")
    row["verdict"] = ("chain-closes" if closed else
                      "residual-reloc" if row["text"] == "ok" else "text-diff")
    return row


def scan_installed(args) -> int:
    work = installed_units()
    if args.detail:
        work = [w for w in work if f"{w[0]}:{w[1]}" == args.detail or w[1] == args.detail]
    if args.limit:
        work = work[: args.limit]
    from concurrent.futures import ProcessPoolExecutor, as_completed
    chunks = [work[i:i + max(1, args.chunk)] for i in range(0, len(work), max(1, args.chunk))]
    results = []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for f in as_completed([pool.submit(scan_chunk_installed, c) for c in chunks]):
            results.extend(f.result())
    verdicts = Counter(r["verdict"] for r in results)
    classes: Counter[str] = Counter()
    for r in results:
        for c in r.get("classes") or []:
            classes[c] += 1
    for r in results:
        if r["verdict"] == "residual-reloc":
            print(f"RESIDUAL {r['unit']} {'/'.join(r.get('classes') or [])}")
            for line in r.get("evidence") or []:
                print(f"    {line}")
    print(json.dumps({"verdicts": verdicts, "classes": classes}, indent=1, default=str))
    if args.out:
        Path(args.out).write_text(json.dumps(results, indent=1) + "\n")
        print(f"wrote {args.out}")
    if args.record:
        record(results)
    return 0


def scan_chunk_installed(chunk) -> list[dict]:
    return [check_installed(item) for item in chunk]


def record(results: list[dict]) -> None:
    """Persist the measurement so the next wave reads it instead of re-measuring."""
    import sqlite3
    import time
    conn = sqlite3.connect(ROOT / "scratch/data/project.db", timeout=120)
    conn.execute("PRAGMA busy_timeout=120000")
    now = time.time()
    for r in results:
        module, _, stem = r["unit"].rpartition(":")
        conn.execute(
            "INSERT OR REPLACE INTO reloclass(ts,unit,module,src,compiler,flags,pct,"
            "text_ok,reloc_ok,extra,classes,verdict) VALUES(?,?,?,?,?,?,?,?,?,?,?,?)",
            (now, r["unit"], module or "main", r.get("src") or "", r.get("compiler"),
             json.dumps(r.get("flags") or []), float(r.get("pct") or 0.0),
             int(r.get("text") == "ok"), int(bool(r.get("reloc"))),
             json.dumps(r.get("extra") or []), json.dumps(r.get("classes") or []),
             r["verdict"]))
    conn.commit()
    print(f"recorded {len(results)} row(s) in reloclass")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", default="")
    ap.add_argument("--scan", action="store_true",
                    help="census: score every prior candidate body for every unmatched unit")
    ap.add_argument("--installed", action="store_true",
                    help="score the installed tree with and without the post chain")
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--chunk", type=int, default=8,
                    help="units per worker process in --scan mode")
    ap.add_argument("--wide", action="store_true",
                    help="--scan: five compilers x four flag sets per source")
    ap.add_argument("--min-pct", type=int, default=0,
                    help="--scan: only units whose recorded best text %% is at least this")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--detail", default="")
    ap.add_argument("--out", default="")
    ap.add_argument("--record", action="store_true",
                    help="write the measurement into the project database")
    args = ap.parse_args(argv)
    if args.scan:
        return scan(args)
    if args.installed:
        return scan_installed(args)
    if not args.manifest:
        ap.error("--manifest or --scan")
    rows = json.loads(Path(args.manifest).read_text())
    if args.detail:
        rows = [r for r in rows if r["unit"] == args.detail]
    from concurrent.futures import ThreadPoolExecutor
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results = list(pool.map(check, rows))
    verdicts = Counter(r["verdict"] for r in results)
    classes: Counter[str] = Counter()
    for r in results:
        for c in r.get("classes") or []:
            classes[c] += 1
    for r in results:
        if r["verdict"] == "text-exact-reloc-diff":
            print(f"CLASS {r['unit']} {'/'.join(r['classes'])}")
            for line in r.get("evidence", []):
                print(f"    {line}")
    print(json.dumps({"verdicts": verdicts, "classes": classes}, indent=1, default=str))
    if args.out:
        Path(args.out).write_text(json.dumps(results, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
