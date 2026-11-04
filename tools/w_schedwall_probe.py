#!/usr/bin/env python3
"""Fast compile/compare loop for the scheduler walls (w_schedwall wave).

The scoring path (tools/unit_sections.py -> prepare_candidate) runs the whole
install post-chain and records to the DB; that costs ~5-8 s per candidate and a
scheduling probe needs ~1 s.  This tool compiles with `match.build`, compares
`.text` word by word against the retail object, caches objects by content hash so
re-running an unchanged probe is free, and prints an aligned edit list instead of
a bare percentage.

    python3 tools/w_schedwall_probe.py check  main:fn_8017530C --src /path/f.c \
        --compiler GC/1.3 --flags=-O4,p
    python3 tools/w_schedwall_probe.py dis    --src /path/f.c --compiler GC/1.3 --flags=-O4,p
    python3 tools/w_schedwall_probe.py sweep  main:fn_8017530C --variants v.json
    python3 tools/w_schedwall_probe.py retail main:fn_8017530C [--lo 0x10 --hi 0x40]

`sweep` takes a JSON file: {"base": "<source path, optional>", "variants": [
{"name": "...", "src": "<path>"} | {"name": "...", "code": "<full C text>"}]}
and prints one ranked row per variant (pct, differing words, object path).
No .txt files anywhere; JSON in, JSON rows out.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import shutil
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

os.environ.setdefault("SFA_NO_RECORD", "1")
os.makedirs("/var/tmp/w_schedwall/tmp", exist_ok=True)
os.environ.setdefault("MWCC_TMP", "/var/tmp/w_schedwall/tmp")

import match as M  # noqa: E402

CACHE = Path("/var/tmp/w_schedwall/objcache")

try:
    from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs

    _MD = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    _MD.detail = False
    _MD.skipdata = True
except Exception:  # pragma: no cover
    Cs = None


def text(obj: Path) -> bytes:
    return M.section_bytes(obj).get(".text", b"")


def insns(obj: Path) -> list[str]:
    code = text(obj)
    if Cs is not None:
        return [f"{i.mnemonic} {i.op_str}".strip() for i in _MD.disasm(code, 0)]
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(obj)]).stdout
    return [ln.split("\t", 1)[1].strip() for ln in out.splitlines() if ":\t" in ln]


def compile_text(code: str, compiler: str, flags: list[str], tag: str = "probe",
                 suffix: str = ".c") -> tuple[Path | None, str]:
    """Compile a C text from a content-addressed cache; returns (obj, log).

    `suffix` matters: a `.cp` source is what the project builds as C++ (with extab and
    exceptions on), so a C++ unit scored from a `.c` copy measures the wrong language.
    """
    h = hashlib.sha1(("\x00".join([compiler, *flags, suffix, code])).encode()).hexdigest()[:16]
    out = CACHE / f"{tag}_{h}.o"
    if out.is_file():
        return out, ""
    CACHE.mkdir(parents=True, exist_ok=True)
    srcdir = Path("/var/tmp/w_schedwall/src")
    srcdir.mkdir(parents=True, exist_ok=True)
    src = srcdir / f"{tag}_{h}{suffix}"
    src.write_text(code)
    tmp = Path(tempfile.mkdtemp(prefix="sw-", dir="/var/tmp/w_schedwall/tmp")) / "o.o"
    ok, log = M.build(src, tmp, compiler, flags)
    if not ok:
        return None, log
    shutil.move(str(tmp), out)
    return out, ""


def words_diff(cand: Path, retail: Path, limit: int = 0) -> dict:
    a, b = text(cand), text(retail)
    n = min(len(a), len(b)) // 4
    bad = [i for i in range(n) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4]]
    ia, ib = insns(cand), insns(retail)
    rows = []
    for i in (bad[:limit] if limit else bad):
        rows.append({"w": i, "off": f"0x{i * 4:03X}",
                     "retail": ib[i] if i < len(ib) else "",
                     "cand": ia[i] if i < len(ia) else ""})
    rel_a = M.relocations(cand).get(".text", [])
    rel_b = M.relocations(retail).get(".text", [])
    return {"pct": round(100.0 * (n - len(bad)) / n, 2) if n else 0.0,
            "diff_words": len(bad), "bad": bad,
            "size": (len(a), len(b)), "rows": rows,
            "reloc_equal": rel_a == rel_b, "nwords": n}


def align_rows(cand: Path, retail: Path, context: int = 2) -> str:
    import difflib

    ia, ib = insns(cand), insns(retail)
    out = []
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(a=ia, b=ib, autojunk=False).get_opcodes():
        if tag == "equal":
            continue
        lo = max(0, j1 - context)
        hi = min(len(ib), j2 + context)
        out.append(f"@@ retail[{j1}:{j2}] cand[{i1}:{i2}] {tag}")
        for k in range(lo, j1):
            out.append(f"   {k * 4:04X}  R {ib[k]}")
        for k in range(j1, j2):
            out.append(f"   {k * 4:04X}  R {ib[k]}")
        for k in range(i1, i2):
            out.append(f"   {k * 4:04X}  C {ia[k]}")
        for k in range(j2, hi):
            out.append(f"   {k * 4:04X}  R {ib[k]}")
    return "\n".join(out) or "identical instruction streams"


VALUE_FLAGS = ("-opt", "-sdata", "-sdata2", "-proc", "-align", "-enum", "-fp",
               "-lang", "-pragma", "-i", "-I", "-D", "-ignore", "-maxerrors")


def fmt_flags(s: str | None) -> list[str]:
    """`"-O4,p -sdata 0 -opt nopropagation"` -> argv tokens.

    Commas are MWCC's list separator but only for switches that take a list
    (`-O4,p`), while `-opt`/`-sdata` take their value as a *separate argv entry*.
    Getting this wrong is silent: `-O4` alone still compiles, just at another level.
    """
    if not s:
        return []
    toks: list[str] = []
    for part in s.split(","):
        toks.extend(part.split())
    out: list[str] = []
    for tok in toks:
        if tok.startswith("-") or not out:
            out.append(tok)
        elif out[-1] in VALUE_FLAGS:
            out.append(tok)
        else:
            out[-1] += "," + tok
    return out


def parse_unit(unit: str) -> tuple[str, str]:
    m, _, s = unit.rpartition(":")
    if not s:
        return "main", unit
    return m, s


def retail_obj(unit: str) -> Path:
    m, s = parse_unit(unit)
    return M.unit_paths(m, s)["retail"]


def module_flags(unit: str, flags: list[str]) -> list[str]:
    """Default module flags plus the recorded ones, without duplicate options.

    A REL unit's record already carries `-sdata 0 -sdata2 0`; `default_flags` adds
    the same pair, and mwcc rejects the duplicate outright, which reads as
    "does not compile" for a source that compiles fine.
    """
    m, _ = parse_unit(unit)
    out = list(M.default_flags(m))
    i = 0
    while i < len(flags):
        tok = flags[i]
        takes_value = tok in ("-opt", "-sdata", "-sdata2", "-proc", "-align", "-enum",
                              "-fp", "-lang", "-pragma", "-i", "-I", "-D")
        pair = [tok, flags[i + 1]] if takes_value and i + 1 < len(flags) else [tok]
        if not any(tok in o for o in out):
            out.extend(pair)
        i += len(pair)
    return out


def cmd_check(a) -> int:
    code = Path(a.src).read_text()
    flags = module_flags(a.unit, fmt_flags(a.flags))
    obj, log = compile_text(code, a.compiler or "GC/1.3", flags, tag=parse_unit(a.unit)[1],
                            suffix=Path(a.src).suffix or ".c")
    if obj is None:
        print("COMPILE FAIL\n" + log[-1500:])
        return 1
    r = words_diff(obj, retail_obj(a.unit), a.limit)
    print(f"{a.unit}: pct {r['pct']} diff_words {r['diff_words']}/{r['nwords']} "
          f"sizes {r['size'][0]}/{r['size'][1]} reloc_equal {r['reloc_equal']}  obj={obj}")
    for row in r["rows"]:
        print(f"  {row['off']}  R {row['retail']:<32} C {row['cand']}")
    if a.align:
        print(align_rows(obj, retail_obj(a.unit)))
    return 0


def cmd_dis(a) -> int:
    code = Path(a.src).read_text()
    flags = module_flags(a.unit, fmt_flags(a.flags)) if a.unit else fmt_flags(a.flags)
    obj, log = compile_text(code, a.compiler or "GC/1.3", flags, tag="dis",
                            suffix=Path(a.src).suffix or ".c")
    if obj is None:
        print("COMPILE FAIL\n" + log[-1500:])
        return 1
    for i, s in enumerate(insns(obj)):
        print(f"{i * 4:04X}  {s}")
    return 0


def cmd_retail(a) -> int:
    obj = retail_obj(a.unit)
    lo = int(a.lo, 0) // 4 if a.lo else 0
    hi = int(a.hi, 0) // 4 if a.hi else None
    ins = insns(obj)
    for i in range(lo, hi if hi else len(ins)):
        print(f"{i * 4:04X}  {ins[i]}")
    return 0


def run_variant(unit: str, v: dict, compiler: str, flags: list[str]) -> dict:
    compiler = v.get("compiler") or compiler
    if v.get("flags"):
        flags = flags + fmt_flags(v["flags"])
    if "code" in v:
        code = v["code"]
        suffix = v.get("suffix", ".c")
    else:
        code = Path(v["src"]).read_text()
        suffix = Path(v["src"]).suffix or ".c"
    obj, log = compile_text(code, compiler, flags, tag=parse_unit(unit)[1], suffix=suffix)
    if obj is None:
        return {"name": v.get("name", "?"), "pct": -1.0, "why": "compile fail",
                "log": log[-400:]}
    r = words_diff(obj, retail_obj(unit), 0)
    return {"name": v.get("name", "?"), "pct": r["pct"], "diff_words": r["diff_words"],
            "nwords": r["nwords"], "reloc_equal": r["reloc_equal"], "obj": str(obj)}


def cmd_sweep(a) -> int:
    spec = json.loads(Path(a.variants).read_text())
    variants = spec["variants"] if isinstance(spec, dict) else spec
    unit = a.unit or (spec.get("unit") if isinstance(spec, dict) else "")
    m, _ = parse_unit(unit)
    flags = module_flags(unit, fmt_flags(a.flags) or fmt_flags(spec.get("flags")))
    compiler = a.compiler or (spec.get("compiler") if isinstance(spec, dict) else "") or "GC/1.3"
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows = list(ex.map(lambda v: run_variant(unit, v, compiler, flags), variants))
    rows.sort(key=lambda r: (-r["pct"], r["name"]))
    for r in rows:
        extra = f"diff {r.get('diff_words')}/{r.get('nwords')} reloc {r.get('reloc_equal')}" if r["pct"] >= 0 else r.get("why", "")
        print(f"{r['pct']:7.2f}  {r['name']:<44} {extra}")
    if a.out:
        Path(a.out).write_text(json.dumps(rows, indent=1))
    return 0


def cmd_survey(a) -> int:
    """Compile every recorded source in a class file and rank by differing words."""
    rows = json.loads(Path(a.list).read_text())
    if a.wall:
        rows = [r for r in rows if r["wall"] == a.wall]

    def one(r: dict) -> dict:
        src = Path(r["src"])
        if not src.is_file():
            return {**r, "pct": -1.0, "why": "missing source"}
        fl = module_flags(r["unit"], fmt_flags(r.get("flags")))
        obj, log = compile_text(src.read_text(), r.get("compiler") or "GC/1.3", fl,
                                tag=parse_unit(r["unit"])[1], suffix=src.suffix or ".c")
        if obj is None:
            return {**r, "pct": -1.0, "why": "compile fail"}
        d = words_diff(obj, retail_obj(r["unit"]), 6)
        return {**r, "pct_now": d["pct"], "diff_words": d["diff_words"],
                "nwords": d["nwords"], "reloc_equal": d["reloc_equal"],
                "rows": d["rows"], "obj": str(obj)}

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        out = list(ex.map(one, rows))
    out.sort(key=lambda r: (r.get("diff_words", 999), -r.get("pct_now", 0)))
    for r in out:
        print(f"{r['unit']:<34} pct {r.get('pct_now', -1):6.2f} diff {r.get('diff_words', '?'):>3}/"
              f"{r.get('nwords', '?')} {r['bytes']:>5}B {r['wall'][:22]:<22}"
              f"{'' if r.get('reloc_equal', True) else ' RELOC'} {r.get('why', '')}")
        for row in r.get("rows", [])[:a.show]:
            print(f"      {row['off']}  R {row['retail']:<34} C {row['cand']}")
    if a.out:
        Path(a.out).write_text(json.dumps(out, indent=1))
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)

    def common(p):
        p.add_argument("--src")
        p.add_argument("--compiler", default="")
        p.add_argument("--flags", default="")
        p.add_argument("--unit", default="")

    c = sub.add_parser("check")
    c.add_argument("unit")
    common(c)
    c.add_argument("--limit", type=int, default=12)
    c.add_argument("--align", action="store_true")
    c.set_defaults(fn=cmd_check)

    d = sub.add_parser("dis")
    common(d)
    d.set_defaults(fn=cmd_dis)

    r = sub.add_parser("retail")
    r.add_argument("unit")
    r.add_argument("--lo", default="")
    r.add_argument("--hi", default="")
    r.set_defaults(fn=cmd_retail)

    s = sub.add_parser("sweep")
    s.add_argument("unit", nargs="?")
    common(s)
    s.add_argument("--variants", required=True)
    s.add_argument("--jobs", type=int, default=3)
    s.add_argument("--out", default="")
    s.set_defaults(fn=cmd_sweep)

    v = sub.add_parser("survey")
    v.add_argument("list")
    v.add_argument("--wall", default="")
    v.add_argument("--jobs", type=int, default=3)
    v.add_argument("--show", type=int, default=2)
    v.add_argument("--out", default="")
    v.set_defaults(fn=cmd_survey)

    a = ap.parse_args(argv)
    return a.fn(a)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
