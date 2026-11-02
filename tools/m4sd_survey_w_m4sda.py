#!/usr/bin/env python3
"""Read every m4 retail object's relocation table and record which addressing mode
the MATCHING original unit must have been compiled with.

The whole point: mwcc's default `-sdata 8` turns any extern the TU does not define
into an `sda21` access. A retail object that carries `ADDR16_HA/LO` pairs and no
`SDA21` was therefore compiled with small data disabled (`-sdata 0 -sdata2 0`), and
that is a per-unit fact readable with readelf, without compiling anything.

    python3 tools/m4sd_survey_w_m4sda.py                 # whole module, default m4
    python3 tools/m4sd_survey_w_m4sda.py --module m8 --reach /var/tmp/w_x/reach.json

Writes the per-unit row into `scratch/data/project.db:.m4sd_reloc` (no text ledger)
and prints the module distribution. `--reach` additionally emits a reach.json with
every unmatched unit of that module, for prior_harvest/lever_sweep.
"""
from __future__ import annotations

import argparse
import os
import json
import re
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SCHEMA = """
create table if not exists m4sd_reloc (
  module text not null,
  unit text not null,
  text_bytes int not null default 0,
  nrel int not null default 0,
  sda21 int not null default 0,
  addr16_ha int not null default 0,
  addr16_lo int not null default 0,
  rela16_ha int not null default 0,
  rela16_lo int not null default 0,
  defs int not null default 0,          -- symbols the object DEFINES (sda21-able locally)
  raddr text not null default '',       -- the r_addend-visible targets, compact
  mode text not null default 'none',    -- sd0 | mixed | default | none
  ts real,
  primary key (module, unit)
)
"""
REL = re.compile(r"\b(R_PPC_[A-Z0-9_]+|EMB_SDA21|SDA21[A-Z0-9_]*)\b")


def relocs(obj: Path) -> tuple[dict, list[str]]:
    out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-r", str(obj)]).stdout
    count: dict[str, int] = {}
    targets: list[str] = []
    for line in out.splitlines():
        m = REL.search(line)
        if not m:
            continue
        t = m.group(1)
        if t.startswith("R_PPC_"):
            t = t[len("R_PPC_"):]
        count[t] = count.get(t, 0) + 1
        parts = line.split()
        # "... 00000010 0000041a R_PPC_SDA21 00000000 sym + 0"
        if len(parts) >= 8:
            targets.append(parts[-3])
    return count, targets


def defines(obj: Path) -> int:
    out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout
    n = 0
    for line in out.splitlines():
        f = line.split()
        if len(f) >= 8 and f[3] in ("FUNC", "OBJECT", "NOTYPE") and f[6] != "UND":
            n += 1
    return n


def one(module: str, unit: str) -> tuple | None:
    paths = M.unit_paths(module, unit)
    retail = Path(paths["retail"])
    if not retail.is_file():
        return None
    text = len(M.section_bytes(retail).get(".text", b""))
    c, targets = relocs(retail)
    # binutils 2.42 prints mwcc's small-data relocation as EMB_SDA21, not SDA21;
    # counting the bare name measured zero on bodies that provably carry it.
    sda = sum(v for k, v in c.items() if "SDA21" in k)
    ha = c.get("ADDR16_HA", 0)
    lo = c.get("ADDR16_LO", 0)
    rha = c.get("REL16_HA", 0)
    rlo = c.get("REL16_LO", 0)
    if sda == 0 and (ha or lo or rha or rlo):
        mode = "sd0"
    elif sda and (ha or lo):
        mode = "mixed"
    elif sda:
        mode = "default"
    else:
        mode = "none"
    tally = " ".join(f"{k}={v}" for k, v in sorted(c.items()))
    return (module, unit, text, sum(c.values()), sda, ha, lo, rha, rlo,
            defines(retail), tally, mode, time.time())


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="m4")
    ap.add_argument("--db", default=str(DB))
    ap.add_argument("--reach", default="")
    ap.add_argument("--corpus", default="",
                    help="measure the addressing delta on the best on-disk candidate of "
                         "every queued unit (2 compiles per unit) and write m4sd_cand_reloc")
    ap.add_argument("--jobs", type=int, default=16)
    a = ap.parse_args(argv)

    con = sqlite3.connect(a.db)
    con.executescript(SCHEMA)
    units = [r[0] for r in con.execute(
        "select unit from queue where module=? order by bytes desc", (a.module,))]
    total = [r[0] for r in con.execute(
        "select name from unit where module=? and kind='code'", (a.module,))]
    print(f"{a.module}: {len(units)} queued units, {len(total)} code units total", flush=True)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows = [r for r in ex.map(lambda u: one(a.module, u), units) if r]
    con.executemany("insert or replace into m4sd_reloc values "
                    "(?,?,?,?,?,?,?,?,?,?,?,?,?)", rows)
    con.commit()

    dist = con.execute(
        "select mode, count(*), sum(text_bytes), sum(sda21), sum(addr16_ha+addr16_lo)"
        f" from m4sd_reloc where module=? group by mode order by 2 desc", (a.module,)
    ).fetchall()
    print(f"{'mode':<9}{'units':>6}{'text_bytes':>12}{'sda21':>8}{'addr16':>8}")
    for mode, n, tb, sda, addr in dist:
        print(f"{mode:<9}{n:>6}{tb:>12}{sda or 0:>8}{addr or 0:>8}")
    zero = con.execute(
        "select count(*) from m4sd_reloc where module=? and nrel>0 and sda21=0",
        (a.module,)).fetchone()[0]
    anyrel = con.execute(
        "select count(*) from m4sd_reloc where module=? and nrel>0",
        (a.module,)).fetchone()[0]
    print(f"units with relocations: {anyrel}; of those zero-SDA21 (small data off): {zero}")

    # which queued units are addressable at all under DEFAULT flags
    q = {r for r in units}
    blocked = con.execute(
        "select count(*) from m4sd_reloc where module=? and mode='sd0'", (a.module,)
    ).fetchone()[0]
    qblocked = con.execute(
        "select count(*) from m4sd_reloc r join queue qq on qq.module=r.module "
        "and qq.unit=r.unit where r.module=? and r.mode='sd0'", (a.module,)
    ).fetchone()[0]
    print(f"units whose retail object demands sd0 addressing: {blocked} "
          f"(whole module) / {qblocked} (queued)")

    if a.reach:
        reach = []
        for module, unit, tb in con.execute(
                "select module, unit, text_bytes from m4sd_reloc where module=? "
                "and unit in (select unit from m4sd_reloc where module=?) "
                "order by text_bytes desc", (a.module, a.module)):
            reach.append({"unit": f"{module}:{unit}", "module": module, "name": unit,
                          "text_size": tb, "data_size": 0, "magic": False})
        Path(a.reach).parent.mkdir(parents=True, exist_ok=True)
        Path(a.reach).write_text(json.dumps({"reachable": reach, "blocked": [],
                                             "missing": []}, indent=1))
        print(f"wrote {a.reach} ({len(reach)} units)")

    if a.corpus:
        corpus(con, a.module, a.corpus, a.jobs)
    return 0


CORPUS_SCHEMA = """
create table if not exists m4sd_cand_reloc (
  module text not null, unit text not null, src text not null,
  def_sda21 int not null default 0, def_addr16 int not null default 0,
  sd0_sda21 int not null default 0, sd0_addr16 int not null default 0,
  def_bytes int not null default -1, sd0_bytes int not null default -1,
  retail_bytes int not null default 0, ts real,
  primary key (module, unit, src))
"""


def corpus(con: sqlite3.Connection, module: str, roots: str,
           jobs: int) -> None:
    """How many SDA21 relocations does the default arm inject on real bodies?

    Body-independent: the count does not depend on the body being correct, only on
    which externs it names. One compile per arm per unit.
    """
    sys.path.insert(0, str(ROOT / "tools"))
    import prior_harvest as P  # noqa: PLC0415
    con.executescript(CORPUS_SCHEMA)
    units = [r[0] for r in con.execute(
        "select unit from queue where module=?", (module,))]
    found = P.collect([r.strip() for r in roots.split(",") if r.strip()],
                      {u: u for u in units})
    work = []
    for u in units:
        cands = P.dedupe(found.get(u, []))
        if cands:
            work.append((u, str(cands[0])))
    outd = Path("/var/tmp/w_m4sda/corpus")
    outd.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(outd / "tmp"))

    def build(args: tuple) -> tuple | None:
        unit, src, arm = args
        obj = outd / f"{unit}.{arm}.o"
        flags = ["-O4,p"] + (["-sdata", "0", "-sdata2", "0"] if arm == "sd0" else [])
        ok, _ = M.build(Path(src), obj, "GC/1.3", flags)
        if not ok:
            return None
        c, _t = relocs(obj)
        return (unit, arm, len(M.section_bytes(obj).get(".text", b"")),
                sum(v for k, v in c.items() if "SDA21" in k),
                c.get("ADDR16_HA", 0) + c.get("ADDR16_LO", 0))

    tasks = [(u, s, arm) for u, s in work for arm in ("def", "sd0")]
    with ThreadPoolExecutor(max_workers=max(1, jobs)) as ex:
        res = [r for r in ex.map(build, tasks) if r]
    got: dict[tuple[str, str], dict] = {}
    for unit, arm, size, sda, addr in res:
        got.setdefault(unit, {})[arm] = (size, sda, addr)
    rows = []
    for unit, src in work:
        d, s = got.get(unit, {}).get("def"), got.get(unit, {}).get("sd0")
        if not d or not s:
            continue
        rt = con.execute("select text_bytes from m4sd_reloc where module=? and unit=?",
                         (module, unit)).fetchone()
        rows.append((module, unit, src, d[1], d[2], s[1], s[2], d[0], s[0],
                     rt[0] if rt else 0, time.time()))
    con.executemany("insert or replace into m4sd_cand_reloc values "
                    "(?,?,?,?,?,?,?,?,?,?,?)", rows)
    con.commit()
    tot_d = sum(r[3] for r in rows)
    tot_a = sum(r[4] for r in rows)
    zero_d = sum(1 for r in rows if r[3] == 0)
    print(f"corpus: {len(rows)} units measured on their best on-disk body")
    print(f"  default arm: {tot_d} SDA21 relocations over {len(rows) - zero_d} units "
          f"(retail has 0 everywhere); {tot_a} ADDR16 pairs")
    print(f"  sd0 arm:     {sum(r[5] for r in rows)} SDA21; "
          f"{sum(r[6] for r in rows)} ADDR16 pairs")
    moved = sum(1 for r in rows if r[7] != r[8])
    print(f"  body text size changes on {moved}/{len(rows)} units")


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
