#!/usr/bin/env python3
"""Measure whether each unit's SOURCE reproduces retail, with no post processing.

WHY THIS EXISTS
---------------
`matched` means the linked image equals retail. It does NOT mean the source produced that
image: a unit's registered post chain can rewrite the instruction stream wholesale
(`insdel_to_fixpoint`, `w_c_land`, `order_adopt`, and the 84-step canonical chain all do exactly
that). So a unit can be byte-exact while its source is hundreds of words wrong.

The only honest test is: compile the installed source with the unit's registered recipe and a
TRUE NO-OP post, then compare `.text` word by word against retail.

    post=''      runs the REGISTERED chain (defect #1824) - not a no-op
    post='true'  replaces the chain with `true`  - the only post-free form

Measured on `m0:fn_4_1FC0`: `post='true'` gives 2.26 % (346 of 354 words differ) while `post=''`
gives 100 %, because its 5-step chain contains `insdel_to_fixpoint`.

WHAT IT WRITES
--------------
One JSON line per unit to --out (default scratch/work/provenance_audit.jsonl), appended, so an
interrupted run resumes instead of restarting:

    {"unit": ..., "src": ..., "src_sha1": ..., "compiler": ..., "flags": [...],
     "words": <retail words>, "differing": <n>, "exact": <bool>,
     "first_diff": <word index or null>, "error": <str|null>, "ts": <epoch>}

Then a summary: exact / differs / error, the differing-word histogram, and a ranked list.

    python3 tools/provenance_audit.py --klass adoption            # the whole class
    python3 tools/provenance_audit.py --units m0:fn_4_1FC0        # one unit
    python3 tools/provenance_audit.py --klass adoption --limit 50  # a sample
    python3 tools/provenance_audit.py --summary                    # no compiles, read the ledger

REQUIREMENTS: run on a quiet tree. If another process compiles into build/GF7E01/** the objects
this reads are the wrong ones, which is exactly how earlier audits produced false numbers.
The caller is responsible for freezing the lanes (raise build/scratch/queue/CAMPAIGN).
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import struct
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "scratch" / "work" / "provenance_audit.jsonl"
CONF = ROOT / "config" / "GF7E01"


def _sections(path: Path) -> dict[str, bytes]:
    d = path.read_bytes()
    if d[:4] != b"\x7fELF" or d[4] != 1 or d[5] != 2:
        return {}
    shoff = struct.unpack_from(">I", d, 0x20)[0]
    entsize = struct.unpack_from(">H", d, 0x2E)[0]
    count = struct.unpack_from(">H", d, 0x30)[0]
    strndx = struct.unpack_from(">H", d, 0x32)[0]
    headers = [struct.unpack_from(">10I", d, shoff + i * entsize) for i in range(count)]
    strhdr = headers[strndx]
    strtab = d[strhdr[4]:strhdr[4] + strhdr[5]]

    def name(off: int) -> str:
        end = strtab.find(b"\0", off)
        return strtab[off:end].decode("latin-1")

    out: dict[str, bytes] = {}
    for h in headers:
        out[name(h[0])] = d[h[4]:h[4] + h[5]]
    return out


def _words(b: bytes) -> list[int]:
    return [struct.unpack_from(">I", b, i)[0] for i in range(0, len(b) - 3, 4)]


def _diff(a: bytes, b: bytes) -> tuple[int, int | None]:
    wa, wb = _words(a), _words(b)
    n = 0
    first = None
    for i, (x, y) in enumerate(zip(wa, wb)):
        if x != y:
            n += 1
            if first is None:
                first = i
    n += abs(len(wa) - len(wb))
    return n, first


def _src_for(module: str, name: str) -> Path | None:
    for cand in (f"src/GF7E01/{module}/{name}.c", f"src/GF7E01/{name}.c",
                 f"src/GF7E01/{module}/{name}.cp", f"src/GF7E01/{name}.cp"):
        p = ROOT / cand
        if p.is_file():
            return p
    return None


def load_ledger(path: Path) -> dict[str, dict]:
    done: dict[str, dict] = {}
    if path.is_file():
        for line in path.read_text().splitlines():
            try:
                row = json.loads(line)
            except Exception:  # noqa: BLE001
                continue
            if row.get("unit"):
                done[row["unit"]] = row
    return done


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--klass", default="adoption", help="provenance class to audit (or 'all')")
    ap.add_argument("--units", default="", help="comma-separated module:name list")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--out", default=str(OUT))
    ap.add_argument("--summary", action="store_true", help="read the ledger only")
    ap.add_argument("--restart", action="store_true", help="ignore existing ledger rows")
    args = ap.parse_args(argv)

    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    done = {} if args.restart else load_ledger(out)

    if args.summary:
        rows = list(load_ledger(out).values())
        return _summary(rows)

    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    mw = json.loads((CONF / "unit_mw.json").read_text())
    fl = json.loads((CONF / "unit_flags.json").read_text())
    con = sqlite3.connect(f"file:{ROOT/'scratch'/'data'/'project.db'}?mode=ro", uri=True)

    if args.units:
        units = [u.strip() for u in args.units.split(",") if u.strip()]
    else:
        q = ("select p.unit from unit_provenance p join unit u "
             "on u.module||':'||u.name = p.unit where u.status='matched'")
        if args.klass != "all":
            q += f" and p.klass='{args.klass}'"
        units = [u for (u,) in con.execute(q)]
    units = [u for u in units if u not in done]
    if args.limit:
        units = units[:args.limit]

    quiet = not (ROOT / "build" / "scratch" / "queue" / "CAMPAIGN").exists()
    print(f"provenance_audit: {len(units)} unit(s) to measure "
          f"({len(done)} already in ledger){'' if quiet else ' - WARNING: CAMPAIGN is up'}")
    started = time.time()
    with out.open("a") as fh:
        for i, u in enumerate(units, 1):
            module, name = u.split(":", 1)
            row: dict = {"unit": u, "ts": time.time(), "src": None, "src_sha1": None,
                         "compiler": mw.get(u) or mw.get(name),
                         "flags": fl.get(u) or fl.get(name),
                         "words": None, "differing": None, "exact": None,
                         "first_diff": None, "error": None}
            src = _src_for(module, name)
            if src is None:
                row["error"] = "no installed source"
            else:
                row["src"] = str(src.relative_to(ROOT))
                row["src_sha1"] = hashlib.sha1(src.read_bytes()).hexdigest()
                d = "" if module == "main" else f"{module}/"
                retail = ROOT / f"build/GF7E01/{d}obj/{name}.o"
                if not retail.is_file():
                    row["error"] = "no retail object"
                else:
                    try:
                        got = prepare_candidate(u, str(src.relative_to(ROOT)),
                                                row["compiler"], row["flags"], "true")
                        obj = Path(got.get("obj") or "")
                        if not got.get("built"):
                            row["error"] = "does not compile"
                        elif not obj.is_file():
                            row["error"] = "no candidate object"
                        else:
                            mine, theirs = _sections(obj), _sections(retail)
                            a, b = mine.get(".text", b""), theirs.get(".text", b"")
                            if not b:
                                row["error"] = "retail has no .text"
                            else:
                                n, first = _diff(a, b)
                                row.update(words=len(_words(b)), differing=n,
                                           exact=(n == 0), first_diff=first)
                    except Exception as exc:  # noqa: BLE001
                        row["error"] = f"{type(exc).__name__}: {exc}"[:160]
            fh.write(json.dumps(row) + "\n")
            fh.flush()
            if i % 25 == 0 or i == len(units):
                el = time.time() - started
                rate = i / el if el else 0
                eta = (len(units) - i) / rate if rate else 0
                print(f"  {i}/{len(units)}  {rate*60:.1f} units/min  eta {eta/60:.0f} min",
                      flush=True)
    return _summary(list(load_ledger(out).values()))


def _summary(rows: list[dict]) -> int:
    ok = [r for r in rows if r.get("exact") is True]
    bad = [r for r in rows if r.get("exact") is False]
    err = [r for r in rows if r.get("exact") is None]
    print(f"\nmeasured {len(rows)}: EXACT {len(ok)}, DIFFERS {len(bad)}, ERROR {len(err)}")
    if bad:
        buckets = {"1-5": 0, "6-25": 0, "26-100": 0, "101-400": 0, "400+": 0}
        for r in bad:
            n = r.get("differing") or 0
            key = ("1-5" if n <= 5 else "6-25" if n <= 25 else "26-100" if n <= 100
                   else "101-400" if n <= 400 else "400+")
            buckets[key] += 1
        print("differing-word distribution:", buckets)
        cheap = sorted((r for r in bad if (r.get("differing") or 0) <= 25),
                       key=lambda r: r.get("differing") or 0)
        print(f"closest {len(cheap)} (<=25 words), best first:")
        for r in cheap[:20]:
            print(f"   {r['unit']:38s} {r['differing']:3d}/{r['words']} words")
    if err:
        from collections import Counter  # noqa: PLC0415
        print("errors:", Counter((r.get("error") or "?")[:40] for r in err).most_common(5))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
