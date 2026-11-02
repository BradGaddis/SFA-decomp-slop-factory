#!/usr/bin/env python3
"""Measure the callee-saved GPR demand of retail against a candidate body.

A body whose retail prologue saves N callee-saved registers but whose candidate
saves N+1/N+2 is often a strength-reduction artefact: mwcc materialises loop row
pointers and `i<<17` temporaries as extra induction variables that occupy the
callee-saved set. The prologue is the cheapest observable for that, because it is
the first eight instructions of the function and costs nothing to count.

Both sides are measured from machine code, not from a listing:

  retail   `build/<ver>[/<module>]/asm/<unit>.s` - raw `stw rN, off(r1)` and
           `stmw rN, off(r1)` in each `.fn` block, expanded by dtk.
  candidate the compiled object - `objdump -d --section=.text`, split by
           symbol, counting the same stores in the prologue.

The prologue is the run of instructions before the first branch (`bl` included:
MWCC never emits a call before the frame is set up).

    python3 tools/savereg_census.py build           # measure the population
    python3 tools/savereg_census.py build --limit 8 # smoke test
    python3 tools/savereg_census.py rescore         # the flag recipes on deltas 1-3
    python3 tools/savereg_census.py report          # distribution + what closed
"""
from __future__ import annotations

import argparse
import ast
import json
import os
import re
import shlex
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "savereg"
TMP = Path("/var/tmp/w_savereg/tmp")
PROFILE = {
    "base": None,
    "nostrength": ["-opt", "nostrength"],
    "O4s_lmw_off": ["-O4,s", "-use_lmw_stmw", "off"],
    "O4s_lmw_off_nostrength": ["-O4,s", "-use_lmw_stmw", "off", "-opt", "nostrength"],
    "nostrength_nocse": ["-opt", "nostrength,nocse"],
    "nostrength_noprop": ["-opt", "nostrength,nopropagation"],
}

SCHEMA = """
CREATE TABLE IF NOT EXISTS savereg_pop (
    unit TEXT NOT NULL, module TEXT NOT NULL, src TEXT NOT NULL,
    compiler TEXT NOT NULL, flags TEXT NOT NULL, pop_table TEXT NOT NULL,
    compile INTEGER NOT NULL DEFAULT 0,
    retail_saves INTEGER, cand_saves INTEGER, delta INTEGER,
    retail_fns INTEGER, cand_fns INTEGER, extra_fns INTEGER,
    matched_delta INTEGER,
    retail_detail TEXT, cand_detail TEXT, err TEXT, ts REAL NOT NULL,
    pct REAL, diff_words INTEGER, bytes INTEGER, retail_bytes INTEGER, reloc INTEGER,
    prologue_eq INTEGER, prologue_fns INTEGER, prologue_fns_eq INTEGER,
    PRIMARY KEY (unit, src, compiler, flags)
);
CREATE TABLE IF NOT EXISTS savereg_rescore (
    unit TEXT NOT NULL, src TEXT NOT NULL, compiler TEXT NOT NULL,
    profile TEXT NOT NULL, flags TEXT NOT NULL,
    pct REAL NOT NULL DEFAULT 0, diff INTEGER NOT NULL DEFAULT 0,
    bytes INTEGER NOT NULL DEFAULT 0, retail_bytes INTEGER NOT NULL DEFAULT 0,
    reloc INTEGER NOT NULL DEFAULT 0, exact INTEGER NOT NULL DEFAULT 0,
    retail_saves INTEGER, cand_saves INTEGER, delta INTEGER,
    prologue_eq INTEGER, ts REAL NOT NULL,
    PRIMARY KEY (unit, src, compiler, profile)
);
"""

INSN_RE = re.compile(r"\*/\s*([A-Za-z0-9_.]+)\s*(.*)$")
HEX_RE = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f ]+?)\s*\*/")
STW_RE = re.compile(r"^r(\d+),\s*[^,]*\(r1\)")
STMW_RE = re.compile(r"^r(\d+),\s*[^,]*\(r1\)")
SAVEGPR_RE = re.compile(r"^_savegpr_(\d+)")
# Any mnemonic starting with 'b' is a branch; none can appear before the frame saves.
def is_branch(mn: str) -> bool:
    return mn.startswith("b")


def flags_of(text: str | None) -> list[str]:
    if not text:
        return []
    text = text.strip()
    if text.startswith("["):
        try:
            return [str(x) for x in ast.literal_eval(text)]
        except Exception:
            pass
    return shlex.split(text)


def norm_module(unit_key: str) -> tuple[str, str]:
    module, _, stem = unit_key.rpartition(":")
    if not stem:
        module, stem = "main", unit_key
    return module, stem


def save_count(insns: list[tuple]) -> tuple[int, list[int]]:
    regs: set[int] = set()
    for insn in insns:
        mn, ops = insn[0], insn[1]
        if mn == "stmw":
            m = STMW_RE.match(ops)
            if m:
                first = int(m.group(1))
                regs.update(range(first, 32))
        elif mn == "stw":
            m = STW_RE.match(ops)
            if m:
                n = int(m.group(1))
                if 14 <= n <= 31:
                    regs.add(n)
        elif SAVEGPR_RE.match(mn):
            first = int(SAVEGPR_RE.match(mn).group(1))
            regs.update(range(first, 32))
    return len(regs), sorted(regs)


def prologue(insns: list[tuple[str, str, str]], cap: int = 40) -> list[tuple[str, str, str]]:
    out = []
    for insn in insns[:cap]:
        if is_branch(insn[0]):
            break
        out.append(insn)
    return out


def _masked_hex(hexs: list[str], offs: list[int], rel: set[int]) -> str:
    """Concatenate instruction bytes with relocation-bearing words zeroed.

    The split asm shows linked bytes (`lis r3, lbl@ha` carries the real address);
    an unlinked candidate object carries zero in that slot. Comparing those bytes
    verbatim calls an exact prologue different, so both sides are masked at the
    retail relocation offsets.
    """
    out = []
    for h, off in zip(hexs, offs):
        words = [h[i:i + 8] for i in range(0, len(h), 8)]
        for i in range(len(words)):
            if (off + i * 4) in rel:
                words[i] = "00000000"
        out.append("".join(words))
    return "".join(out)


def retail_functions(module: str, stem: str) -> dict[str, tuple[int, list[int], str]]:
    paths = M.unit_paths(module, stem)
    asm = paths["asm"]
    if not asm.is_file():
        return {}
    funcs: dict[str, list[tuple[str, str, str, int]]] = {}
    cur = None
    addrs: list[int] = []
    for line in asm.read_text(errors="replace").splitlines():
        s = line.strip()
        if s.startswith(".fn "):
            cur = s[4:].split(",")[0].strip()
            funcs[cur] = []
            continue
        if s.startswith(".endfn"):
            cur = None
            continue
        if cur is None:
            continue
        m = INSN_RE.search(line)
        if m:
            hexm = HEX_RE.search(line)
            hexs = hexm.group(1).replace(" ", "").lower() if hexm else ""
            addr = 0
            am = re.search(r"/\*\s*([0-9A-Fa-f]+)", line)
            if am:
                addr = int(am.group(1), 16)
                addrs.append(addr)
            funcs[cur].append((m.group(1), m.group(2).strip(), hexs, addr))
            continue
        tok = s.split()
        if tok and SAVEGPR_RE.match(tok[0]):
            funcs[cur].append((tok[0], "", "", 0))
    rel = {int(x.split()[0], 16) for x in
           M.relocations(paths["retail"]).get(".text", [])}
    base = min(addrs) if addrs else 0
    out: dict[str, tuple[int, list[int], str]] = {}
    for name, body in funcs.items():
        pl = prologue(body)
        n, regs = save_count(pl)
        out[name] = (n, regs,
                     _masked_hex([i[2] for i in pl],
                                 [i[3] - base if i[3] else 0 for i in pl], rel))
    return out


def obj_functions(obj: Path) -> dict[str, tuple[int, list[int], str]]:
    proc = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)])
    if proc.returncode != 0:
        return {}
    funcs: dict[str, list[tuple[str, str, str, int]]] = {}
    cur = None
    for line in proc.stdout.splitlines():
        if ":\t" not in line and "<" in line and line.rstrip().endswith(">:"):
            cur = line.split("<", 1)[1].rstrip(">:")
            funcs[cur] = []
            continue
        if cur is None or ":\t" not in line:
            continue
        cols = line.split("\t")
        body = cols[-1].strip()
        parts = body.split(None, 1)
        if not parts:
            continue
        raw = cols[1].replace(" ", "").lower() if len(cols) > 2 else ""
        raw = re.sub(r"[^0-9a-f]", "", raw)
        am = re.match(r"\s*([0-9a-f]+):", line)
        off = int(am.group(1), 16) if am else 0
        funcs[cur].append((parts[0], parts[1] if len(parts) > 1 else "", raw, off))
    rel = {int(x.split()[0], 16) for x in M.relocations(obj).get(".text", [])}
    out: dict[str, tuple[int, list[int], str]] = {}
    for name, body in funcs.items():
        pl = prologue(body)
        n, regs = save_count(pl)
        out[name] = (n, regs, _masked_hex([i[2] for i in pl],
                                          [i[3] for i in pl], rel))
    return out


def population() -> list[dict]:
    """Every unmatched unit with a candidate source that still exists on disk."""
    con = sqlite3.connect(DB)
    rows: dict[tuple[str, str], dict] = {}

    def add(unit_key: str, src: str, compiler: str, flags: str, table: str, prio: int):
        module, stem = norm_module(unit_key)
        if not src or not Path(src).is_file():
            return
        key = (module, stem)
        old = rows.get(key)
        if old and old["prio"] >= prio:
            return
        rows[key] = {"unit": f"{module}:{stem}", "module": module, "stem": stem,
                     "src": src, "compiler": compiler or "GC/1.3",
                     "flags": flags or "", "pop_table": table, "prio": prio}

    unit_status = {f"{m}:{n}": s for m, n, s in
                   con.execute("select module,name,status from unit")}
    for unit, src, compiler, flags in con.execute(
            "select unit, best_src, best_compiler, best_flags from wide_unit"):
        if unit_status.get(unit) != "matched":
            add(unit, src, compiler or "", flags or "", "wide_unit", 1)
    for module, unit, src, compiler, flags in con.execute(
            "select module, unit, src, compiler, flags from shortpath order by pct desc"):
        if unit_status.get(f"{module}:{unit}") != "matched":
            add(f"{module}:{unit}", src, compiler or "", flags or "", "shortpath", 2)
    for unit, src, compiler, flags in con.execute(
            "select unit, src, compiler, winning_flags from lever_attr"):
        if unit_status.get(unit) != "matched":
            add(unit, src, compiler or "", flags or "", "lever_attr", 3)
    # Two more body stores predate the four named tables and still hold live
    # sources for units no later wave touched.
    for unit, src, compiler, flags in con.execute(
            "select unit, source, compiler, flags from convnode_unit where source!=''"):
        if unit_status.get(unit) != "matched":
            add(unit, src, compiler or "", flags or "", "convnode_unit", 2)
    for unit, src, compiler, flags in con.execute(
            "select o.unit, o.source, o.compiler, o.flags from optlattice o "
            "join (select unit, min(diff) d from optlattice where compile=1 group by unit) b "
            "on b.unit=o.unit and b.d=o.diff where o.compile=1"):
        if unit_status.get(unit) != "matched":
            add(unit, src, compiler or "", flags or "", "optlattice", 1)

    # The lift store is the largest body store: one source per unit, named
    # `<module>__<stem>.c`. It is not a table, so it was invisible to the four
    # candidate-table joins; a unit whose only body is here is still measurable.
    lift = ROOT / "build" / "scratch" / "lift"
    if lift.is_dir():
        for f in sorted(lift.glob("*__*.c")):
            module, _, stem = f.stem.partition("__")
            if unit_status.get(f"{module}:{stem}") != "matched":
                add(f"{module}:{stem}", str(f), "GC/1.3", "-O4,p", "lift", 0)

    # Explicit hand-built candidates (today's measured lever units live here).
    cand = ROOT / "scratch" / "cand"
    unit_modules: dict[str, list[str]] = {}
    for u in unit_status:
        m, _, n = u.rpartition(":")
        unit_modules.setdefault(n, []).append(m)
    if cand.is_dir():
        for f in sorted(cand.rglob("*.c")):
            stem = f.stem
            for suffix in ("_best", "_convnode", "_v2", "_v3"):
                if stem.endswith(suffix):
                    stem = stem[: -len(suffix)]
            for module in unit_modules.get(stem, []):
                if unit_status.get(f"{module}:{stem}") != "matched":
                    add(f"{module}:{stem}", str(f), "GC/1.3", "-O4,p", "cand", 0)
    con.close()
    return sorted(rows.values(), key=lambda r: r["unit"])


def compile_candidate(row: dict, profile: str, tag: str) -> tuple[Path | None, str]:
    flags = flags_of(row["flags"])
    extra = PROFILE[profile]
    if extra is not None:
        # Variants that pin the level replace any -O level already in the recipe.
        if profile.startswith("O4s"):
            flags = strip_level(flags)
        flags = flags + extra
    OUT.mkdir(parents=True, exist_ok=True)
    obj = OUT / f"{tag}.o"
    if obj.is_file():
        obj.unlink()
    ok, log = M.build(Path(row["src"]), obj, row["compiler"], flags)
    return (obj if ok else None), ("" if ok else log.strip().splitlines()[-1][:200] if log.strip() else "compile failed")


def strip_level(flags: list[str]) -> list[str]:
    out = []
    i = 0
    while i < len(flags):
        f = flags[i]
        if f in ("-O0", "-O1", "-O2", "-O3", "-O4") or f.startswith("-O") and f[2:3].isdigit():
            i += 1
            continue
        out.append(f)
        i += 1
    return out


def measure_retail(row: dict) -> dict[str, tuple[int, list[int]]]:
    return retail_functions(row["module"], row["stem"])


def compare(retail: dict, cand: dict) -> dict:
    """Compare only the functions this unit owns.

    A candidate source may be a whole SDK translation unit (__OSInterruptInit.c
    defines a dozen functions) or carry statics that the split names elsewhere.
    Summing every symbol in the object double-counts the function the unit is
    about, so the candidate side is restricted to the retail symbol names; the
    symbol set is reported so a candidate that defines nothing in common is
    visible instead of silently scoring 0.
    """
    rs = sum(v[0] for v in retail.values())
    common = sorted(set(retail) & set(cand))
    if common:
        cs = sum(cand[k][0] for k in common)
    else:
        cs = sum(v[0] for v in cand.values())
    # Prologue bytes, not just the saved set: the lever's claim is that the
    # whole prologue (stwu/mflr/stw/mr order) becomes byte-identical.
    with_bytes = [k for k in common if retail[k][2]]
    peq = sum(1 for k in with_bytes if retail[k][2] == cand[k][2])
    return {"retail_saves": rs, "cand_saves": cs, "delta": cs - rs,
            "retail_fns": len(retail), "cand_fns": len(common) or len(cand),
            "extra_fns": len(set(cand) - set(retail)),
            "prologue_eq": int(bool(with_bytes) and peq == len(with_bytes)),
            "prologue_fns": len(with_bytes), "prologue_fns_eq": peq,
            "retail_detail": json.dumps({k: v[0] for k, v in retail.items()}),
            "cand_detail": json.dumps({k: cand[k][0] for k in common} if common
                                      else {k: v[0] for k, v in cand.items()})}


def cmd_build(args) -> int:
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    pop = population()
    if args.unit:
        pop = [r for r in pop if r["unit"] == args.unit]
    if args.limit:
        pop = pop[: args.limit]
    print(f"population: {len(pop)} unmatched unit(s) with a live candidate source", file=sys.stderr)
    TMP.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(TMP))

    def work(row):
        retail = measure_retail(row)
        if not retail:
            return {**row, "compile": 0, "err": "no retail asm", "ts": time.time()}
        tag = f"{row['module']}__{row['stem']}"
        obj, err = compile_candidate(row, "base", tag)
        if obj is None:
            return {**row, "compile": 0, "err": err,
                    "retail_saves": sum(v[0] for v in retail.values()),
                    "retail_fns": len(retail),
                    "retail_detail": json.dumps({k: v[0] for k, v in retail.items()}),
                    "ts": time.time()}
        cand = obj_functions(obj)
        c = compare(retail, cand)
        d = D.diff(obj, M.unit_paths(row["module"], row["stem"])["retail"], 5)
        c.update({"pct": d["text_pct"], "diff_words": d["difference_count"],
                  "bytes": d["candidate_bytes"], "retail_bytes": d["retail_bytes"],
                  "reloc": int(d["relocations_equal"])})
        return {**row, "compile": 1, "err": "", "ts": time.time(), **c}

    results = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(work, pop):
            results.append(res)
            if res["compile"]:
                print(f"{res['unit']:<34} retail={res['retail_saves']} cand={res['cand_saves']} "
                      f"delta={res['delta']:+d}  {res['pop_table']}", file=sys.stderr)
    con.executemany(
        "insert or replace into savereg_pop(unit,module,src,compiler,flags,pop_table,"
        "compile,retail_saves,cand_saves,delta,retail_fns,cand_fns,extra_fns,"
        "retail_detail,cand_detail,err,ts,pct,diff_words,bytes,retail_bytes,reloc,"
        "prologue_eq,prologue_fns,prologue_fns_eq) "
        "values(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"], r["module"], r["src"], r["compiler"], r["flags"], r["pop_table"],
          r["compile"], r.get("retail_saves"), r.get("cand_saves"), r.get("delta"),
          r.get("retail_fns"), r.get("cand_fns"), r.get("extra_fns"),
          r.get("retail_detail"), r.get("cand_detail"), r.get("err", ""), r["ts"],
          r.get("pct"), r.get("diff_words"), r.get("bytes"), r.get("retail_bytes"),
          r.get("reloc"), r.get("prologue_eq"), r.get("prologue_fns"),
          r.get("prologue_fns_eq"))
         for r in results])
    con.commit()
    con.close()
    print(json.dumps({"measured": len(results),
                      "compiled": sum(1 for r in results if r["compile"])}, indent=1))
    return 0


def cmd_rescore(args) -> int:
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    rows = list(con.execute(
        "select unit,module,src,compiler,flags,delta,retail_saves,cand_saves "
        "from savereg_pop where compile=1 and abs(delta) between 1 and 3"
        + ("" if not args.unit else " and unit='%s'" % args.unit)).fetchall())
    if args.delta is not None:
        rows = [r for r in rows if abs(r[5]) == args.delta]
    if args.limit:
        rows = rows[: args.limit]
    print(f"rescoring {len(rows)} unit(s) across {len(PROFILE)} profile(s)", file=sys.stderr)
    TMP.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(TMP))

    def work(row):
        unit, module, src, compiler, flags, delta, rs, cs = row
        r = {"unit": unit, "module": module, "stem": norm_module(unit)[1],
             "src": src, "compiler": compiler, "flags": flags}
        retail = measure_retail(r)
        out = []
        for profile in ([args.profile] if args.profile else PROFILE):
            obj, err = compile_candidate(r, profile, f"{module}__{r['stem']}__{profile}")
            if obj is None:
                out.append((unit, src, compiler, profile, "", 0.0, 0, 0, 0, 0, 0,
                            rs, None, None, time.time(), err))
                continue
            d = D.diff(obj, M.unit_paths(module, r["stem"])["retail"], 5)
            cand = obj_functions(obj)
            c = compare(retail, cand)
            exact = int(d["difference_count"] == 0 and d["relocations_equal"]
                        and d["candidate_bytes"] == d["retail_bytes"])
            eff = " ".join(flags_of(flags) + (PROFILE[profile] or []))
            out.append((unit, src, compiler, profile, eff, d["text_pct"],
                        d["difference_count"], d["candidate_bytes"], d["retail_bytes"],
                        int(d["relocations_equal"]), exact, c["retail_saves"],
                        c["cand_saves"], c["delta"], c["prologue_eq"],
                        time.time()))
        return out

    results = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for outs in pool.map(work, rows):
            results.extend(outs)
    con.executemany(
        "insert or replace into savereg_rescore(unit,src,compiler,profile,flags,pct,diff,"
        "bytes,retail_bytes,reloc,exact,retail_saves,cand_saves,delta,prologue_eq,ts) "
        "values(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [r[:16] for r in results])
    con.commit()
    for r in sorted(results, key=lambda x: (x[0], -x[10], x[5])):
        print(f"{r[0]:<34} {r[3]:<24} pct={r[5]:<7} diff={r[6]:<3} "
              f"size={r[7]}/{r[8]} reloc={r[9]} saves={r[12]}")
    con.close()
    return 0


def cmd_report(args) -> int:
    con = sqlite3.connect(DB)
    print("# measured population")
    for row in con.execute(
            "select pop_table, count(*), sum(compile), "
            "sum(case when compile=1 and delta=0 then 1 else 0 end), "
            "sum(case when compile=1 and delta between 1 and 3 then 1 else 0 end) "
            "from savereg_pop group by 1"):
        print(f"  {row[0]:<10} units={row[1]:<4} compiled={row[2]:<4} "
              f"same={row[3]:<4} cand_high_1_3={row[4]}")
    print("# delta distribution (compiled candidates)")
    for row in con.execute(
            "select delta, count(*), round(avg(pct),1), max(pct) "
            "from savereg_pop where compile=1 group by 1 order by 1"):
        print(f"  delta={row[0]:+d}  n={row[1]:<4} avg_pct={row[2]:<6} best_pct={row[3]}")
    print("# candidates whose saved set is high by 1-3 (the lever's target)")
    for row in con.execute(
            "select unit, pop_table, delta, retail_saves, cand_saves, pct, diff_words, bytes, "
            "retail_bytes from savereg_pop where compile=1 and delta between 1 and 3 "
            "order by pct desc limit 20"):
        print(f"  {row[0]:<32} {row[1]:<12} +{row[2]} {row[4]}/{row[3]} pct={row[5]:<7} "
              f"diff={row[6]:<3} size={row[7]}/{row[8]}")
    print("# prologue closure by profile (base = the candidate's own recipe)")
    for row in con.execute(
            "with b as (select unit, pct base_pct, delta base_delta, "
            "prologue_eq base_peq from savereg_rescore where profile='base'), "
            "r as (select * from savereg_rescore where profile!='base') "
            "select r.profile, count(*), "
            "sum(case when r.prologue_eq=1 then 1 else 0 end), "
            "sum(case when r.delta=0 then 1 else 0 end), "
            "sum(case when b.base_peq=0 and r.prologue_eq=1 then 1 else 0 end), "
            "sum(case when r.pct>b.base_pct+0.001 then 1 else 0 end), "
            "round(avg(r.pct-b.base_pct),2), round(max(r.pct-b.base_pct),1), "
            "sum(r.exact) "
            "from r join b on b.unit=r.unit group by 1 "
            "order by 3 desc"):
        print(f"  {row[0]:<24} n={row[1]:<4} prologue_eq={row[2]:<4} "
              f"saves_eq={row[3]:<4} newly_eq={row[4]:<4} pct_up={row[5]:<4} "
              f"avg_gain={row[6]:<6} max_gain={row[7]:<6} exact={row[8]}")
    print("# units reaching exact, with the profile that did it")
    for row in con.execute(
            "select unit, profile, pct, retail_saves, cand_saves from savereg_rescore "
            "where exact=1 order by unit, pct desc"):
        print(f"  {row[0]:<34} {row[1]:<26} pct={row[2]} saves={row[4]}/{row[3]}")
    con.close()
    return 0



def _trip_counts(insns: list[tuple[str, str, str]]) -> list[int]:
    """Immediate trip counts reaching `mtctr` (`li rN,K` then `mtctr rN`)."""
    last: dict[str, int] = {}
    out: list[int] = []
    for mn, ops, _hex in insns:
        if mn == "li":
            m = re.match(r"r(\d+),\s*(-?(?:0x[0-9A-Fa-f]+|\d+))", ops)
            if m:
                try:
                    last[m.group(1)] = int(m.group(2), 0)
                except ValueError:
                    pass
        elif mn == "mtctr":
            m = re.match(r"r(\d+)", ops)
            if m and m.group(1) in last:
                out.append(last[m.group(1)])
        elif mn in ("bl", "b"):
            last.clear()
    return sorted(out)


def retail_insns(module: str, stem: str) -> dict[str, list[tuple[str, str, str]]]:
    paths = M.unit_paths(module, stem)
    asm = paths["asm"]
    if not asm.is_file():
        return {}
    funcs: dict[str, list[tuple[str, str, str]]] = {}
    cur = None
    for line in asm.read_text(errors="replace").splitlines():
        s = line.strip()
        if s.startswith(".fn "):
            cur = s[4:].split(",")[0].strip(); funcs[cur] = []; continue
        if s.startswith(".endfn"):
            cur = None; continue
        if cur is None:
            continue
        m = INSN_RE.search(line)
        if m:
            funcs[cur].append((m.group(1), m.group(2).strip(), ""))
    return funcs


def obj_insns(obj: Path) -> dict[str, list[tuple[str, str, str]]]:
    proc = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)])
    funcs: dict[str, list[tuple[str, str, str]]] = {}
    cur = None
    for line in proc.stdout.splitlines():
        if ":\t" not in line and "<" in line and line.rstrip().endswith(">:"):
            cur = line.split("<", 1)[1].rstrip(">:")
            funcs[cur] = []
            continue
        if cur is None or ":\t" not in line:
            continue
        body = line.split("\t")[-1].strip()
        parts = body.split(None, 1)
        if parts:
            funcs[cur].append((parts[0], parts[1] if len(parts) > 1 else "", ""))
    return funcs


def cmd_loopshape(args) -> int:
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    con.executescript("""
    CREATE TABLE IF NOT EXISTS savereg_loop (
      unit TEXT PRIMARY KEY, module TEXT, src TEXT, compiler TEXT, flags TEXT,
      pct REAL, prologue_eq INTEGER, retail_trips TEXT, cand_trips TEXT,
      mtctr_retail INTEGER, mtctr_cand INTEGER, doubled INTEGER, ts REAL);
    """)
    rows = list(con.execute(
        "select p.unit,p.module,p.src,p.compiler,p.flags,p.pct,p.prologue_eq "
        "from savereg_pop p where p.compile=1 and "
        "(p.prologue_eq=1 or p.unit in (select unit from savereg_rescore "
        "where prologue_eq=1)) and p.pct<99.9 and p.pct>=10 order by p.pct desc"))
    if args.limit:
        rows = rows[: args.limit]
    TMP.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(TMP))

    def work(row):
        unit, module, src, compiler, flags, pct, peq = row
        r = {"unit": unit, "module": module, "stem": norm_module(unit)[1],
             "src": src, "compiler": compiler, "flags": flags}
        retail = retail_insns(module, r["stem"])
        obj, err = compile_candidate(r, "base", f"{module}__{r['stem']}__loop")
        if obj is None:
            return None
        cand = obj_insns(obj)
        common = sorted(set(retail) & set(cand))
        rt = [t for k in common for t in _trip_counts(retail[k])]
        ct = [t for k in common for t in _trip_counts(cand[k])]
        doubled = int(any(c * 2 == x for c in ct for x in rt)
                      and sorted(rt) != sorted(ct))
        return (unit, module, src, compiler, flags, pct, peq,
                json.dumps(sorted(rt)), json.dumps(sorted(ct)),
                len(rt), len(ct), doubled, time.time())

    out = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(work, rows):
            if res:
                out.append(res)
    con.executemany("insert or replace into savereg_loop values(?,?,?,?,?,?,?,?,?,?,?,?,?)", out)
    con.commit()
    print(f"loop-shaped {len(out)} unit(s)")
    for r in sorted(out, key=lambda x: -x[5])[:args.limit or 20]:
        if r[7] != r[8]:
            print(f"  {r[0]:<32} pct={r[5]:<7} retail_mtctr={r[9]} cand_mtctr={r[10]} "
                  f"retail={r[7]} cand={r[8]}")
    print(json.dumps({"units": len(out), "trip_mismatch": sum(1 for r in out if r[7] != r[8])}))
    con.close()
    return 0

def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    b = sub.add_parser("build")
    b.add_argument("--unit", default="")
    b.add_argument("--limit", type=int, default=0)
    b.add_argument("--jobs", type=int, default=12)
    r = sub.add_parser("rescore")
    r.add_argument("--unit", default="")
    r.add_argument("--delta", type=int, default=None)
    r.add_argument("--profile", default="")
    r.add_argument("--limit", type=int, default=0)
    r.add_argument("--jobs", type=int, default=12)
    sub.add_parser("report")
    l = sub.add_parser("loopshape")
    l.add_argument("--limit", type=int, default=0)
    l.add_argument("--jobs", type=int, default=12)
    args = ap.parse_args(argv)
    return {"build": cmd_build, "rescore": cmd_rescore, "report": cmd_report,
                                   "loopshape": cmd_loopshape}[args.cmd](args)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
