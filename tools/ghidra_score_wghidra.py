#!/usr/bin/env python3
"""Score Ghidra bodies against retail, repairing in one batch and sweeping recipes.

Two things this does that `ghidra_lift.py` does not, both learned from running it:

  * `ghidra_lift` calls `lift_scaffold.py --repair <src>`, and lift_scaffold has no
    `--repair` flag -- argparse exits 2, `check=False` swallows it, and every body is
    compiled raw, so `undefined identifier 'DAT_802a2c9d'` kills all of them and the wave
    reads as "Ghidra cannot build anything". The repair is a batch tool: `--src/--out` or
    `--dir/--out`;
  * compiler choice is per-region in this game and has decided four consecutive waves, so a
    body one instruction off under 1.3 is worth trying under 1.0, 1.2.5n, 2.6 and 3.0a3
    before it is called a wall.

Every try is a row in `w_ghidra_try`, so the distribution is a query, not a scroll-back.

    python3 tools/ghidra_score_wghidra.py --c /var/tmp/w_ghidra/ghidra_dol.c \\
        --out /var/tmp/w_ghidra/lift --module main --phase a --jobs 8
    python3 tools/ghidra_score_wghidra.py ... --phase b --min-pct 60 --jobs 8
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import lift_scaffold as LS  # noqa: E402
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
BLOCK = re.compile(r"/\* ==== (\S+) @ (0x[0-9a-fA-F]+) ==== \*/")

SCHEMA = """
create table if not exists w_ghidra_try (
  unit text, module text, recipe text, compiler text, flags text,
  built int, pct real, ok int, reloc int, extra text, err text, ts real);
create index if not exists w_ghidra_try_unit on w_ghidra_try(unit);
"""

BASE = "-O4,p"
MATRIX = [
    ("GC/1.3", [BASE]),
    ("GC/1.2.5n", [BASE]),
    ("GC/1.0", [BASE]),
    ("GC/2.6", [BASE]),
    ("GC/3.0a3", [BASE]),
    ("GC/1.3", [BASE, "-opt", "nocse"]),
    ("GC/1.3", [BASE, "-opt", "nopeephole"]),
    ("GC/1.2.5n", [BASE, "-opt", "nocse"]),
    ("GC/1.0", [BASE, "-opt", "nopeephole"]),
]

PRELUDE = """typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef int int3;
typedef unsigned int uint3;
typedef unsigned char undefined;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef int size_t;
typedef int ssize_t;
typedef unsigned char bool;
typedef unsigned char byte;
typedef int BOOL;
typedef int M2C_UNK;
typedef signed char M2C_UNK8;
typedef short M2C_UNK16;
typedef int M2C_UNK32;
typedef long long M2C_UNK64;
typedef void code;
#define true 1
#define false 0
#define NULL ((void *)0)
"""

# Ghidra's synthetic names. `DAT_802a2c9d` is defined data at that address, `uRam`/`iRam`
# unsized data, `func_0x...` a call through an address it could not resolve to a symbol,
# `PTR_lbl_A_B` a table pointer. lift_scaffold would declare all of them `M2C_UNK` (s32),
# which is right for three quarters of them and silently wrong for a byte: a byte global
# declared s32 compiles to `lwz` where retail has `lbz`, and the body can then never match.
# The width is recoverable from the address itself -- Ghidra names a data symbol after the
# address of the *access*, so an unaligned name is a sub-word access.
SYNTH = re.compile(r"\b(_?DAT_[0-9a-fA-F]{6,8}|_?(?:u|i)?[Rr]am[0-9a-fA-F]{6,8}"
                   r"|PTR_[A-Za-z0-9]+|func_0x[0-9a-fA-F]+"
                   r"|lbl_[0-9A-Fa-f]{6,8}|LAB_[0-9A-Fa-f]{6,8})\b")
ADDR = re.compile(r"([0-9a-fA-F]{6,8})\s*$")


# The two small-data base registers, recovered from the image rather than guessed. Ghidra
# never models them for a raw import, so every SDA access comes out as
# `*(u32 *)(unaff_r13 + -0x6b00)`. Solving `base + offset = symbol` over the whole export
# against the split's symbol table gives one answer that fits almost every access:
#   r13 (SDA)  0x8038D120 -- 13,308 of 13,524 accesses land on an exact symbol
#   r2  (SDA2) 0x8038EC20 -- 15,679 of 15,688
# A raw access at the resolved address is the same instruction retail emits (an SDA21
# relocation against that symbol), so substituting the address back in restores both the
# code and the relocation.
SDA_LO = {"unaff_r13": 0x8038D120, "unaff_r2": 0x8038EC20}
SDA_RE = re.compile(r"\(\s*(unaff_r13|unaff_r2)\s*\+\s*(-?(?:0x[0-9a-fA-F]+|\d+))\s*\)")
IDENT = re.compile(r"^[A-Za-z_]\w*$")


def load_symbols() -> dict[int, str]:
    out: dict[int, str] = {}
    p = ROOT / "config" / "GF7E01" / "symbols.txt"
    if not p.is_file():
        return out
    for line in p.read_text(errors="replace").splitlines():
        m = re.match(r"^(\S+)\s*=\s*\.[\w.]+:(0x[0-9A-Fa-f]+);", line.strip())
        if not m:
            continue
        name = m.group(1)
        if IDENT.match(name):
            out.setdefault(int(m.group(2), 16), name)
    return out


_SYMS: dict[int, str] = {}


def data_width(name: str) -> str:
    if name.startswith("PTR_"):
        return "u8 *"
    m = ADDR.search(name)
    if not m:
        return "u32"
    a = int(m.group(1), 16)
    return "u8" if a % 4 else ("u16" if a % 2 else "u32")


def normalize(body: str) -> str:
    """Declare Ghidra's synthetic identifiers, and put the small-data accesses back.

    Order matters: the SDA substitution first, so the symbol it resolves is declared once
    and the leftover `unaff_r13` uses are the only ones left to fail on.
    """
    if not _SYMS:
        _SYMS.update(load_symbols())
    seen: dict[str, str] = {}

    def sda(m: re.Match) -> str:
        base = SDA_LO[m.group(1)]
        addr = base + int(m.group(2), 0)
        name = _SYMS.get(addr) or f"DAT_{addr:08x}"
        seen.setdefault(name, f"extern u8 {name};")
        return f"(&{name})"

    body = SDA_RE.sub(sda, body)
    for m in SYNTH.finditer(body):
        name = m.group(1)
        if name in seen:
            continue
        if name.startswith("PTR_"):
            seen[name] = f"extern u8 *{name}[];"
        elif name.startswith(("lbl_", "LAB_")):
            # A labelled address: code or data, always used as an address. `s32` is the
            # signedness that matters: a global compared against a constant compiles to
            # `cmpwi` for int and `cmplwi` for unsigned, and two independent units were
            # held at 94-96 % by exactly that one instruction until this was s32.
            seen[name] = f"extern s32 {name};"
        elif name.startswith("func_0x"):
            seen[name] = f"extern int {name}();"
        else:
            w = data_width(name)
            seen[name] = f"extern {w} {name};" if not w.endswith("*") else \
                f"extern {w}{name}[];"
    # A register Ghidra could not resolve and that nothing uses any more is a dead
    # declaration; leaving it makes the body compile as if it were a live local.
    unused = [v for v in ("unaff_r13", "unaff_r2") if not re.search(rf"\b{v}\b", re.sub(
        r"^\s*(?:int|uint|u32)\s+" + v + r";$", "", body, flags=re.M))]
    body = re.sub(rf"^\s*(?:int|uint|u32)\s+(?:{'|'.join(unused)});\n", "", body,
                  flags=re.M) if unused else body
    return PRELUDE + "".join(seen[k] + "\n" for k in sorted(seen)) + body + "\n"
    return PRELUDE + "".join(seen[k] + "\n" for k in sorted(seen)) + body + "\n"


def split_functions(text: str) -> list[dict]:
    out, marks = [], list(BLOCK.finditer(text))
    for i, m in enumerate(marks):
        end = marks[i + 1].start() if i + 1 < len(marks) else len(text)
        body = text[m.end():end].strip()
        if body:
            out.append({"name": m.group(1), "addr": int(m.group(2), 16), "body": body})
    return out


def unmatched_by_address(module: str) -> dict[int, str]:
    conn = sqlite3.connect(DB)
    return {int(a): u for u, a in conn.execute(
        "select f.unit, min(f.address) from function f join unit u"
        " on u.module=f.module and u.name=f.unit"
        " where f.module=? and u.status!='matched' and f.address>0 group by f.unit", (module,))}


def post_chain(obj: Path, retail: Path) -> None:
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
        script = ROOT / "tools" / tool
        if not script.is_file():
            continue
        argv = [sys.executable, str(script), str(obj)]
        if tool != "autopost.py":
            argv.append(str(retail))
        subprocess.run(argv, cwd=ROOT, capture_output=True, check=False)


_SDA_CACHE: dict[str, bool] = {}


def uses_small_data(retail: Path) -> bool:
    """Did the shipped object address small data through r13?

    A retail object with zero `R_PPC_EMB_SDA21` relocations was compiled with
    `-sdata 0 -sdata2 0`, and then every global access is a lis/addi pair instead of an
    r13-relative load. Scoring it under the default memory model changes the instruction
    for *every* global reference, which is enough to hold a correct body at 0 %: one
    unit measured 0 % with a byte-for-byte equal `.text` length because of this alone.
    """
    key = str(retail)
    if key in _SDA_CACHE:
        return _SDA_CACHE[key]
    out = subprocess.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(retail)],
                         capture_output=True, text=True).stdout
    ok = "R_PPC_EMB_SDA21" in out or "R_PPC_EMB_SDA2" in out
    _SDA_CACHE[key] = ok
    return ok


def try_recipe(module, unit, src, obj, retail, compiler, flags) -> dict:
    fl = M.with_module_flags(module, flags)
    if not uses_small_data(retail):
        fl = fl + ["-sdata", "0", "-sdata2", "0"]
    ok, log, used = M.build_like_install(src, obj, compiler, fl, retail)
    row = dict(unit=unit, module=module, recipe=f"{compiler} {' '.join(flags)}",
               compiler=compiler, flags=" ".join(used), built=0, pct=0.0, ok=0,
               reloc=0, extra="", err="")
    if not ok:
        # The last line of an mwcc log is wibo's "User break, cancelled..." on every
        # failure, so reporting it tells the caller nothing about a thousand units. The
        # diagnostic class is the useful answer, and it is the same classifier the repair
        # rules are written against.
        errs = LS.parse_errors(log)
        row["err"] = (LS.classify(errs[0]["msg"]) + ": " + errs[0]["msg"][:120]) \
            if errs else (log.strip().splitlines() or ["?"])[-1][:160]
        return row
    post_chain(obj, retail)
    sc = M.score(module, unit.split(":")[-1], obj, retail)
    row.update(built=1, pct=sc.get("pct") or 0.0, ok=int(bool(sc.get("ok"))),
               reloc=int(bool(sc.get("reloc_equal"))),
               extra=",".join(sc.get("extra_sections") or []))
    return row


def job_worker(args):
    module, unit, src, outdir, retail, matrix = args
    obj = Path(outdir) / unit.split(":")[-1] / "cand.o"
    rows = []
    for compiler, flags in matrix:
        row = try_recipe(module, unit, src, obj, retail, compiler, flags)
        rows.append(row)
        if row["ok"]:
            break
        if not row["built"] and (compiler, flags) == matrix[0]:
            # a compile failure is a repair problem; every arm fails the same way
            break
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--c", required=True)
    ap.add_argument("--module", default="main")
    ap.add_argument("--out", required=True)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--rounds", type=int, default=8)
    ap.add_argument("--phase", default="a", choices=["a", "b"])
    ap.add_argument("--min-pct", type=float, default=0.0)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--skip-unaff", action="store_true")
    ap.add_argument("--manifest", default="")
    ap.add_argument("--reuse-repair", action="store_true",
                    help="do not re-run lift_scaffold; score what is on disk")
    a = ap.parse_args(argv)
    outdir = Path(a.out)
    raw, repaired = outdir / "raw", outdir / "repaired"
    raw.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    funcs = {f["addr"]: f for f in split_functions(Path(a.c).read_text(errors="replace"))}
    idx = unmatched_by_address(a.module)
    todo = []
    for addr, unit in idx.items():
        f = funcs.get(addr)
        if not f:
            continue
        if a.skip_unaff and re.search(r"\bunaff_", f["body"]):
            continue
        retail = M.unit_paths(a.module, unit)["retail"]
        if not retail.is_file():
            continue
        todo.append((unit, f))
    todo.sort(key=lambda t: t[0])
    if a.phase == "b":
        want = {u for u, p in conn.execute(
            "select unit, max(pct) from w_ghidra_try where built=1 group by unit")
            if p is not None and p >= a.min_pct}
        todo = [(u, f) for u, f in todo if u in want]
    if a.limit:
        todo = todo[:a.limit]
    print(f"ghidra_score: {len(funcs)} exported, {len(idx)} unmatched units by address, "
          f"{len(todo)} to score (phase {a.phase})", flush=True)
    for unit, f in todo:
        (raw / f"{unit}.c").write_text(normalize(f["body"]))
    if not a.reuse_repair:
        t0 = time.time()
        repaired.mkdir(parents=True, exist_ok=True)
        proc = subprocess.run(
            [sys.executable, str(ROOT / "tools" / "lift_scaffold.py"),
             "--dir", str(raw), "--out", str(repaired), "--jobs", str(a.jobs),
             "--rounds", str(a.rounds), "--quiet"],
            cwd=ROOT, capture_output=True, text=True,
            env=dict(os.environ, MWCC_TMP=os.environ.get("MWCC_TMP", str(outdir / "tmp"))))
        tail = [ln for ln in proc.stdout.splitlines() if ln.strip()][-4:]
        print(f"  repair: {time.time()-t0:.0f}s " + " | ".join(tail), flush=True)
    # Compiling from the repaired text: a body lift_scaffold could not fix is compiled
    # anyway, because the score is the measurement and "does not compile" is a score of 0
    # with a reason, not an absence of data.
    matrix = MATRIX[:1] if a.phase == "a" else MATRIX
    jobs = []
    for unit, f in todo:
        src = repaired / f"{unit}.c"
        if not src.is_file():
            src = raw / f"{unit}.c"
        jobs.append((a.module, f"{a.module}:{unit}", src, outdir,
                     M.unit_paths(a.module, unit)["retail"], matrix))
    t0 = time.time()
    rows_all, hits, done = [], [], 0
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for rows in pool.map(job_worker, jobs):
            rows_all.extend(rows)
            done += 1
            if any(r["ok"] for r in rows):
                hits.append(max(rows, key=lambda r: (r["ok"], r["pct"])))
            if done % 200 == 0:
                print(f"  {done}/{len(jobs)} scored, {len(hits)} exact, "
                      f"{time.time()-t0:.0f}s", flush=True)
    now = time.time()
    conn.executemany(
        "insert into w_ghidra_try values (?,?,?,?,?,?,?,?,?,?,?,?)",
        [(r["unit"].split(":")[-1], r["module"], r["recipe"], r["compiler"], r["flags"],
          r["built"], r["pct"], r["ok"], r["reloc"], r["extra"], r["err"], now)
         for r in rows_all])
    conn.commit()
    best = {}
    for r in rows_all:
        cur = best.get(r["unit"])
        if cur is None or (r["ok"], r["pct"]) > (cur["ok"], cur["pct"]):
            best[r["unit"]] = r
    buckets: dict[str, int] = {}
    for r in best.values():
        if not r["built"]:
            b = "nobuild"
        elif r["ok"]:
            b = "exact"
        else:
            p = r["pct"] or 0
            b = ">=99" if p >= 99 else ">=90" if p >= 90 else ">=75" if p >= 75 \
                else ">=50" if p >= 50 else "<50"
        buckets[b] = buckets.get(b, 0) + 1
    built = sum(1 for r in best.values() if r["built"])
    print(f"ghidra_score: {len(jobs)} units, {built} built, {len(hits)} exact "
          f"({100.0*len(hits)/max(1,len(jobs)):.1f}%) in {time.time()-t0:.0f}s")
    print("  distribution " + json.dumps(buckets), flush=True)
    if a.manifest and hits:
        entries = [{"unit": h["unit"], "src": str(repaired / (h["unit"].split(":")[-1] + ".c")),
                    "compiler": h["compiler"], "flags": h["flags"]} for h in hits]
        Path(a.manifest).write_text(json.dumps(entries, indent=1) + "\n")
        print(f"ghidra_score: manifest -> {a.manifest} ({len(entries)} units)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
