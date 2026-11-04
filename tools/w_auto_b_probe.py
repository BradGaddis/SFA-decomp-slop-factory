#!/usr/bin/env python3
"""w_auto_b: measure one candidate under many recipes, report the exact residual.

The wave this exists for owns 33 `auto_*_text` units that could not install until the
per-unit `-Cpp_exceptions on` flag landed in config/GF7E01/unit_flags.json. Every prior
recorded percentage for those units was measured WITHOUT that flag, so the first job of
this tool is to re-measure the stored scaffolds under the recipe the installer will use.

Per recipe it reports the four acceptance facts in one place: `.text` percentage,
allocatable-section equality, relocation equality, and the defined text symbols, plus
a difflib alignment over the instruction streams so a placement wall is visible as
"moved N slots" instead of a raw offset.

    python3 tools/w_auto_b_probe.py main:auto_fn_80046ABC_text /path/cand.c --matrix
    python3 tools/w_auto_b_probe.py unit src --recipe 'GC/1.3|-O4,p|-Cpp_exceptions|on'
    python3 tools/w_auto_b_probe.py unit src --matrix --json /var/tmp/w_auto_b/x.json

Read-only against the tree; it writes rows only to its own `w_auto_b_probe` table.
"""
from __future__ import annotations

import argparse
import difflib
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

BIN = ROOT / "build" / "tools" / "binutils"
WORK = Path("/var/tmp/w_auto_b")
DB = ROOT / "scratch" / "data" / "project.db"

# The compilers worth spending a build on for main-module auto units: the three the
# project's measured hints actually settle on, plus the two adjacent 2.x builds that
# differ in register allocation.
MATRIX_COMPILERS = ["GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.0", "GC/2.6"]
# Flag axes with measured effect in this project (see the wave brief's 13 levers).
# `-opt nopropagation` preserves a parameter-to-local copy; `-opt nocse` keeps a rodata
# reload after a call; `-O3,p` is what one prior scaffold recorded as its best.
MATRIX_FLAGSETS = [
    ["-O4,p"],
    ["-O4,p", "-opt", "nopropagation"],
    ["-O4,p", "-opt", "nocse"],
]


def _nm_defined(obj: Path) -> list[str]:
    nm = BIN / "powerpc-eabi-nm"
    out = subprocess.run([str(nm), "--defined-only", str(obj)],
                         capture_output=True, text=True).stdout
    names = [ln.split()[2] for ln in out.splitlines()
             if len(ln.split()) >= 3 and ln.split()[1] in ("T", "W")]
    return sorted(names)


_RSHAPE = re.compile(r"\b(r\d+|f\d+|cr\d|vs\d+)\b")


def _shape(insn: str) -> str:
    """Instruction with its register operands erased, keeping mnemonics and memory
    displacements/immediates.

    Positional `.text` equality collapses to ~5 % the moment one instruction is
    inserted, so it cannot tell "the reconstruction is wrong" from "the reconstruction
    is right and the allocator chose f1 where retail chose f0". The shape stream
    separates those two, and the gap between them is the allocation residual.
    """
    return _RSHAPE.sub("R", insn)


_INSN = re.compile(r"^\s*[0-9a-f]+:\s+(?:[0-9a-f]{2} )+\s*(.*)$")
_INSN_RAW = re.compile(r"^\s*[0-9a-f]+:\s+(.*)$")


def _insns(obj: Path, section: str = ".text") -> list[str]:
    out = subprocess.run([str(BIN / "powerpc-eabi-objdump"), "-d", "-j", section,
                          "--no-show-raw-insn", str(obj)],
                         capture_output=True, text=True).stdout
    res = []
    for ln in out.splitlines():
        m = _INSN.match(ln) or _INSN_RAW.match(ln)
        if m:
            body = " ".join(m.group(1).split())
            if not body or body.startswith("."):
                continue
            res.append(body)
    return res


def _sections_equal(retail: Path, cand: Path) -> tuple[bool, list[str]]:
    a = M.section_map(retail)
    b = M.section_map(cand)
    diff = []
    for key in sorted(set(a) | set(b)):
        ta = a.get(key)
        tb = b.get(key)
        if ta is None:
            diff.append(f"+{key}:{tb[1]}")
        elif tb is None:
            diff.append(f"-{key}:{ta[1]}")
        elif ta[1] != tb[1]:
            diff.append(f"~{key}:{ta[1]}!={tb[1]}")
        elif ta[2] != tb[2]:
            diff.append(f"!{key}")
    return (not diff), diff


def _relocs(obj: Path, section: str = ".text") -> list[tuple[str, str, str]]:
    out = []
    for sec, off, typ, sym in M.reloc_list(obj):
        if sec == section:
            out.append((off, typ, sym))
    return out


def measure(unit: str, src: Path, compiler: str, flags: list[str],
            post: str = "") -> dict:
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    retail = M.unit_paths(module, stem)["retail"]
    import hashlib  # noqa: PLC0415
    # The object name must depend on the SOURCE too: a variant sweep writes many
    # candidates under one unit and one recipe, and a shared name made six parallel
    # compiles overwrite each other (all six reported the same score, and the last
    # writer's object was then read five times).
    src_digest = hashlib.sha1(Path(src).read_bytes()).hexdigest()[:10]
    key = re.sub(r"[^A-Za-z0-9]+", "_", compiler + "|" + " ".join(flags)) + "_" + src_digest
    out = WORK / stem / f"{key}.o"
    out.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(src, out, compiler, list(flags))
    row = {"unit": stem, "module": module, "compiler": compiler, "flags": flags,
           "built": ok, "error": "" if ok else log[-600:]}
    if not ok:
        return row
    # Same post chain the installer runs, so a relocation delta is a real target delta.
    try:
        from handlers.lanes import _apply_post, _retarget_post  # noqa: PLC0415
        if post:
            cmd = _retarget_post(post, module, stem, out, retail)
            subprocess.run(cmd, shell=True, capture_output=True, text=True,
                           check=False, cwd=ROOT)
        _apply_post(out, retail, stem, module)
    except Exception as exc:  # noqa: BLE001
        row["post_error"] = str(exc)[:200]
    sc = M.score(module, stem, out)
    row["pct"] = sc.get("pct", 0.0)
    row["reloc_equal"] = bool(sc.get("reloc_equal"))
    row["sections"] = sc.get("sections", {})
    sec_ok, sec_diff = _sections_equal(retail, out)
    row["sections_ok"] = sec_ok
    row["section_diff"] = sec_diff
    rt = M.section_map(retail).get(".text", ("", 0, b""))[2]
    ct = M.section_map(out).get(".text", ("", 0, b""))[2]
    row["retail_len"] = len(rt)
    row["cand_len"] = len(ct)
    ri, ci = _insns(retail), _insns(out)
    row["retail_words"] = len(ri)
    row["cand_words"] = len(ci)
    row["words_off"] = sum(1 for x, y in zip(ri, ci) if x != y) + abs(len(ri) - len(ci))
    sm = difflib.SequenceMatcher(None, ri, ci, autojunk=False)
    row["sim"] = round(sm.ratio(), 4)
    rshape = [_shape(x) for x in ri]
    cshape = [_shape(x) for x in ci]
    shape_sm = difflib.SequenceMatcher(None, rshape, cshape, autojunk=False)
    row["shape"] = round(shape_sm.ratio(), 4)
    row["moved"] = sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes()
                       if tag == "equal")
    row["defined_ok"] = _nm_defined(out) == _nm_defined(retail)
    row["defined"] = _nm_defined(out)
    row["want_defined"] = _nm_defined(retail)
    row["relocs_ok"] = _relocs(out) == _relocs(retail)
    row["obj"] = str(out)
    if not sc.get("reloc_equal"):
        row["reloc_delta"] = [list(x) for x in _reloc_delta(_relocs(out), _relocs(retail))][:12]
    return row


def _reloc_delta(a, b):
    sa, sb = set(map(tuple, a)), set(map(tuple, b))
    return list(sa ^ sb)


def recipes(unit: str, extra: list[str] | None) -> list[tuple[str, list[str]]]:
    stem = unit.rpartition(":")[2] or unit
    unit_flags = []
    try:
        uf = json.loads((ROOT / "config" / "GF7E01" / "unit_flags.json").read_text())
        unit_flags = list(uf.get(stem) or [])
    except (OSError, ValueError):
        pass
    out = []
    for comp in MATRIX_COMPILERS:
        for fs in MATRIX_FLAGSETS:
            flags = list(fs) + unit_flags
            if extra:
                flags += extra
            out.append((comp, flags))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--matrix", action="store_true")
    ap.add_argument("--recipe", action="append", default=[])
    ap.add_argument("--extra", default="", help="extra flags appended to every recipe")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--post", default="")
    ap.add_argument("--json", default="")
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv)
    src = Path(a.source)
    if not src.is_file():
        print(f"no such source: {src}", file=sys.stderr)
        return 2
    extra = a.extra.split() if a.extra else None
    jobs = []
    if a.recipe:
        for spec in a.recipe:
            parts = [p for p in spec.split("|") if p]
            jobs.append((parts[0], parts[1:]))
    if a.matrix or not a.recipe:
        jobs += recipes(a.unit, extra)
    os.environ.setdefault("SFA_NO_RECORD", "1")
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        rows = list(ex.map(lambda r: measure(a.unit, src, r[0], r[1], a.post), jobs))
    rows.sort(key=lambda r: (-(r.get("pct") or 0), not r.get("sections_ok"),
                             not r.get("reloc_equal")))
    if not a.quiet:
        for r in rows[:8]:
            if not r.get("built"):
                print(f"{r['compiler']:10s} {' '.join(r['flags']):40s} COMPILE-FAIL")
                continue
            print(f"{r['compiler']:10s} {' '.join(r['flags']):44s} "
                  f"pct {r['pct']:6.2f} words {r['words_off']:4d}/{r['retail_words']:4d} "
                  f"len {r['cand_len']:5d}/{r['retail_len']:5d} sim {r['sim']:.3f} "
                  f"sec {'ok' if r['sections_ok'] else ','.join(r['section_diff'][:3])} "
                  f"reloc {'ok' if r['reloc_equal'] else 'DIFF'} "
                  f"sym {'ok' if r['defined_ok'] else 'DIFF'}")
    try:
        import sqlite3  # noqa: PLC0415
        conn = sqlite3.connect(DB)
        conn.execute("""create table if not exists w_auto_b_probe(
            ts real, unit text, module text, src text, compiler text, flags text,
            pct real, words_off int, retail_words int, cand_len int, retail_len int,
            sim real, sections_ok int, reloc_equal int, defined_ok int, residual text,
            shape real default 0,
            primary key (unit, src, compiler, flags))""")
        import time
        for r in rows:
            conn.execute("insert or replace into w_auto_b_probe"
                         "(ts,unit,module,src,compiler,flags,pct,words_off,retail_words,"
                         "cand_len,retail_len,sim,sections_ok,reloc_equal,defined_ok,residual,shape)"
                         " values(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                         (time.time(), r["unit"], r["module"], str(src), r["compiler"],
                          " ".join(r["flags"]), r.get("pct") or 0.0, r.get("words_off") or 0,
                          r.get("retail_words") or 0, r.get("cand_len") or 0,
                          r.get("retail_len") or 0, r.get("sim") or 0.0,
                          int(bool(r.get("sections_ok"))), int(bool(r.get("reloc_equal"))),
                          int(bool(r.get("defined_ok"))),
                          "; ".join(r.get("section_diff") or [])[:400],
                          r.get("shape") or 0.0))
        conn.commit()
    except Exception as exc:  # noqa: BLE001
        print(f"probe: not recorded ({exc})", file=sys.stderr)
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
