#!/usr/bin/env python3
"""Score one hand-written candidate source for the interpreter family.

`interp_regs.py` runs a fixed set of transforms it knows about; this is the
free-form probe for everything else. Given a source file and a unit it builds
through the real mwcc, then reports the three numbers that actually decide this
family -- per-body exact size, operand-shape agreement, and the register homes
the bit reader landed in -- instead of the aligned word diff, which moves
whenever a body's offset shifts and therefore rewards garbage.

    python3 tools/interp_probe.py --unit main:fn_801BE2FC --src x.c
    python3 tools/interp_probe.py --unit main:fn_801BE2FC --src x.c --store
    python3 tools/interp_probe.py --unit main:fn_801BE2FC --src x.c --residual

`--residual` prints only the bodies that are not at retail size, which is the
working view: 85/86 exact means one line, not 86.

Exit status is 0 when the candidate is byte-exact *and* relocation-equal, 1
otherwise, so a shell loop can gate on it (`... && echo sealed`).
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import insn_diff as D  # noqa: E402
import interp_cases as IC  # noqa: E402
import interp_regs as IR  # noqa: E402
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "interp_probe"
FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0"]


def probe(unit: str, src_path: Path, compiler: str, flags: list[str],
          outdir: Path | None = None) -> dict:
    """Compile `src_path` and measure it as the interpreter family is measured."""
    stem = unit.rpartition(":")[2]
    mod = unit.rpartition(":")[0] or "main"
    outdir = outdir or OUT / stem
    outdir.mkdir(parents=True, exist_ok=True)
    obj = outdir / f"{stem}.o"
    ok, log = M.build(src_path, obj, compiler, flags)
    if not ok:
        return {"unit": stem, "compile": False,
                "log": (log.strip().splitlines() or ["?"])[-1][:400]}
    retail = M.unit_paths(mod, stem)["retail"]
    res: dict = {"unit": stem, "compile": True, "obj": str(obj),
                 "cand_bytes": obj.stat().st_size, "retail_bytes": retail.stat().st_size}
    res.update(IR.body_score(obj, retail))
    res["homes"] = IR.homes(obj)
    res["bodies"] = IR.IC.compare(stem, IC.base_addr(stem), obj, quiet=True)
    res.update(analyse(obj, retail))
    d = D.diff(obj, retail, 4)
    res["difference_count"] = d.get("difference_count")
    res["text_pct"] = d.get("text_pct")
    return res


def case_diff(obj: Path, retail: Path, ops: list[int]) -> None:
    """Side-by-side retail-vs-candidate listing for the bodies owning `ops`.

    The aligned word diff over a whole function moves every time one body's
    length changes, so it cannot say whether a *body* is right; this prints the
    body alone, with the registers kept, and marks the lines that differ.
    """
    import difflib

    stem = retail.stem
    g, words = IC.table(stem, IC.base_addr(stem))
    cb = IC.cand_bodies(obj)
    if cb is None:
        print("candidate has no 256-entry switch table")
        return
    ctab, cspans = cb
    for _t, b in g.items():
        if not (set(ops) & set(b["ops"])):
            continue
        R = [x["mn"] + " " + x["ops"] for x in b["ins"]]
        C = [x["mn"] + " " + x["ops"]
             for x in cspans.get(ctab[b["ops"][0]], [])]

        def shown(s):
            """Fold the branch destination: it moves with the body, nothing else."""
            mn, _, ops = s.partition(" ")
            if mn in BRANCH:
                return mn + " *"
            return s

        R = [shown(x) for x in R]
        C = [shown(x) for x in C]
        print("=" * 78)
        print("op %-24s retail 0x%08X  retail %d  cand %d  %s" % (
            ",".join(str(o) for o in b["ops"]), words[b["ops"][0]],
            len(R), len(C), "SIZE-OK" if len(R) == len(C) else "SIZE-OFF"))
        sm = difflib.SequenceMatcher(None, R, C, autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                lo, hi = (i1, i2) if i2 - i1 <= 4 else (i1, i1 + 2)
                for k in range(lo, hi):
                    print("   %-38s | %s" % (R[k], C[k]))
                if hi < i2:
                    print("   %-38s | ..." % ("... %d same" % (i2 - i1 - 4)))
                continue
            for k in range(max(i2 - i1, j2 - j1)):
                l = R[i1 + k] if i1 + k < i2 else ""
                r = C[j1 + k] if j1 + k < j2 else ""
                print("!! %-38s | %s" % (l, r))


def residual_rows(res: dict) -> list[tuple[str, int, int, int]]:
    return [(r[0], r[1], r[2], r[3]) for r in (res.get("bodies") or []) if r[3] != 0]


BRANCH = {"b", "bc", "blt", "bgt", "beq", "bne", "bge", "ble", "bso", "bns",
          "bdnz", "bdz", "bctrl", "blr"}
FPREG = re.compile(r"\bf\d+\b")


def analyse(obj: Path, retail: Path) -> dict:
    """Body-level agreement that separates real differences from address noise.

    `shape_pct` (interp_regs) counts a relative branch whose destination moved
    as a mismatch, which inflates the residual as soon as one body's size is
    off -- here the branch destination is folded out.  The FP column counts
    instructions whose *only* difference is which f-register holds what; that
    is the systemic defect the NOTE macros create, and it shows up in every
    body at once, so it gets its own number.
    """
    import difflib

    stem = retail.stem
    g, _words = IC.table(stem, IC.base_addr(stem))
    cb = IC.cand_bodies(obj)
    if cb is None:
        return {"shape_nobranch": 0.0, "fp_mismatch": -1, "body_exact_nb": 0}
    ctab, cspans = cb
    tot = same_nb = fp_bad = exact_nb = full = 0
    per_body: dict[int, tuple[int, int]] = {}
    for t, b in g.items():
        R = [x["mn"] + " " + re.sub(r"r\d+", "r", x["ops"]) for x in b["ins"]]
        C = [x["mn"] + " " + re.sub(r"r\d+", "r", x["ops"])
             for x in cspans.get(ctab[b["ops"][0]], [])]

        def nb(s):
            mn, _, ops = s.partition(" ")
            if mn in BRANCH:
                return mn
            return s

        tot += len(R)
        sm = difflib.SequenceMatcher(None, [nb(x) for x in R], [nb(x) for x in C],
                                     autojunk=False)
        got = sum(bl.size for bl in sm.get_matching_blocks())
        same_nb += got
        if got == len(R) == len(C):
            exact_nb += 1
        # same alignment, but registers kept: the only measure that says the
        # allocation matches retail rather than merely the instruction mix.
        Rf = [nb(x) for x in (x["mn"] + " " + x["ops"] for x in b["ins"])]
        Cf = [nb(x) for x in (x["mn"] + " " + x["ops"]
                              for x in cspans.get(ctab[b["ops"][0]], []))]
        full += sum(bl.size for bl in
                    difflib.SequenceMatcher(None, Rf, Cf, autojunk=False)
                    .get_matching_blocks())
        per_body[b["ops"][0]] = (
            sum(bl.size for bl in
                difflib.SequenceMatcher(None, Rf, Cf, autojunk=False)
                .get_matching_blocks()), len(Rf))
        for x, y in zip(R, C):
            if x == y:
                continue
            if x.split(" ")[0] == y.split(" ")[0]:
                xo = FPREG.sub("f", x)
                yo = FPREG.sub("f", y)
                if xo == yo and xo != x:
                    fp_bad += 1
    return {"shape_nobranch": 100.0 * same_nb / max(tot, 1),
            "full_match": 100.0 * full / max(tot, 1),
            "fp_mismatch": fp_bad, "body_exact_nb": exact_nb,
            "per_body": per_body}


def store(res: dict, src_path: Path, compiler: str, flags: list[str]) -> None:
    con = sqlite3.connect(DB)
    con.execute("""CREATE TABLE IF NOT EXISTS interp_probe (
        ts REAL, unit TEXT, src TEXT, compiler TEXT, flags TEXT,
        body_exact INTEGER, body_same_size INTEGER, body_count INTEGER,
        shape_pct REAL, diff_words INTEGER, cand_bytes INTEGER, retail_bytes INTEGER,
        homes TEXT, residual TEXT, PRIMARY KEY (unit, src, ts))""")
    have = {r[1] for r in con.execute("PRAGMA table_info(interp_probe)")}
    for col, typ in (("full_match", "REAL"), ("shape_nobranch", "REAL"),
                     ("fp_mismatch", "REAL"), ("per_body", "TEXT")):
        if col not in have:
            con.execute(f"ALTER TABLE interp_probe ADD COLUMN {col} {typ}")
    con.execute("INSERT INTO interp_probe (ts, unit, src, compiler, flags, body_exact,"
                " body_same_size, body_count, shape_pct, diff_words, cand_bytes,"
                " retail_bytes, homes, residual, full_match, shape_nobranch, fp_mismatch,"
                " per_body)"
                " VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)", (
        time.time(), res["unit"], str(src_path), compiler, " ".join(flags),
        res.get("body_exact", -1), res.get("body_same_size", -1),
        len(res.get("bodies") or []), res.get("shape_pct", 0.0),
        res.get("difference_count", -1), res.get("cand_bytes", 0),
        res.get("retail_bytes", 0), json.dumps(res.get("homes") or {}),
        json.dumps(residual_rows(res)), res.get("full_match", 0.0),
        res.get("shape_nobranch", 0.0), res.get("fp_mismatch", -1),
        json.dumps(res.get("per_body") or {})))
    con.commit()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", help="extra mwcc flag; defaults are the unit's")
    ap.add_argument("--store", action="store_true")
    ap.add_argument("--residual", action="store_true", help="print only non-zero bodies")
    ap.add_argument("--case", action="append", type=int, default=None,
                    help="print the aligned listing of the body owning this opcode")
    ap.add_argument("--perbody", action="store_true",
                    help="print operand agreement for every body below 100%%")
    ap.add_argument("--outdir", default=None,
                    help="private build directory, so variants can run in parallel")
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv)

    flags = list(FLAGS) + (a.flag or [])
    src = Path(a.src)
    if not src.is_file():
        raise SystemExit(f"no such source: {src}")
    res = probe(a.unit, src, a.compiler, flags,
                Path(a.outdir) if a.outdir else None)
    if not res.get("compile"):
        print(f"COMPILE-FAIL {res['log']}")
        return 2
    rows = residual_rows(res)
    if not a.quiet:
        print("%-22s bodies=%d/%d exact  same-size=%d/%d  shape=%.1f  "
              "nobr=%.1f  full=%.1f  fp=%d  diff=%d" % (
                  a.unit.rpartition(":")[2], res["body_exact"],
                  len(res["bodies"]), res["body_same_size"], len(res["bodies"]),
                  res["shape_pct"], res["shape_nobranch"], res["full_match"],
                  res["fp_mismatch"], res["difference_count"]))
        print("  homes %s" % (res.get("homes") or {}))
    if a.residual or (rows and not a.quiet):
        for op, rn, cn, d in rows:
            print("  op %-16s retail %3d cand %3d  d=%+d" % (op, rn, cn, d))
    if a.perbody:
        for op, (got, n) in sorted((res.get("per_body") or {}).items()):
            if got != n:
                print("  case %-3d operands %d/%d" % (op, got, n))
    if a.case:
        case_diff(Path(res["obj"]), M.unit_paths(a.unit.rpartition(":")[0] or "main",
                                                a.unit.rpartition(":")[2])["retail"],
                  a.case)
    if a.store:
        store(res, src, a.compiler, flags)
        if not a.quiet:
            print("  stored in interp_probe")
    return 0 if (res["difference_count"] == 0 and res.get("shape_pct") == 100.0) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
