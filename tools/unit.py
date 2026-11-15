#!/usr/bin/env python3
"""One workbench for reconstructing a single split unit.

Every matching wave used to rebuild its own lift/compile/score harness, rediscover
which compiler version the unit wants, and re-parse the same assembly. This tool is
that harness, once, for all waves:

    python3 tools/unit.py brief fn_8013FE14          # everything a wave needs, first
    python3 tools/unit.py info  fn_8013FE14          # asm, data refs, jump table
    python3 tools/unit.py sweep fn_8013FE14 src.c    # compiler x -O matrix (parallel)
    python3 tools/unit.py score fn_8013FE14 src.c    # project flags only
    python3 tools/unit.py finish fn_8013FE14 src.c   # sweep, keep the best, record it

`finish` writes <out>/<unit>.c|.cp and appends the measured record to
<out>/results.json, which is the format `tools/stage_finals.py` consumes.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import knowledge  # noqa: E402
import match as M  # noqa: E402

# The small-data thresholds are per-unit in the retail build and they change the emitted
# addressing mode, so a sweep that omits them scores an exact source far below 100%: m9's
# fn_12_1FE2C is 37% under every -O-only combination and 100% at -O4,p -sdata 0 -sdata2 0.
SMALLDATA = [["-sdata", "0", "-sdata2", "0"], ["-sdata", "0"], ["-sdata2", "0"]]
OPTS = [["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O1,p"], ["-O4,s"],
        ["-O4,p", "-opt", "nopeephole"], ["-O4,p", "-schedule", "off"],
        ["-O4,p", "-fp_contract", "off"],
        ["-O4,p", "-opt", "nopropagation"]]
OPTS += [["-O4,p"] + x for x in SMALLDATA]
OPTS += [["-O4,p", "-opt", "nopeephole"] + x for x in SMALLDATA]
EXTAB_FLAGS = ["-Cpp_exceptions", "on"]


MODULE = "main"


def retail_extab(unit: str) -> bool:
    retail = M.unit_paths(MODULE, unit)["retail"]
    out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(retail)]).stdout
    return " extab " in out


def base_flags(unit: str, src: Path) -> list[str]:
    flags: list[str] = []
    if retail_extab(unit) and src.suffix.lower() == ".c":
        flags += EXTAB_FLAGS
    return flags


def compilers() -> list[str]:
    """Every installed compiler as family/version (GC/1.3, ProDG/..., Wii/...)."""
    rooted = M.COMPILERS
    out = []
    for exe in rooted.rglob("mwcceppc.exe"):
        rel = exe.parent.relative_to(rooted)
        out.append(str(rel))
    return sorted(out)


def try_one(unit: str, src: Path, version: str, opt: list[str], out: Path) -> dict:  # noqa: PLR0913
    # wibo aborts on long object paths for the GC/1.0-1.2.5n family, which would
    # silently drop those compilers from the sweep: keep the name short.
    # The tag includes the source CONTENT hash: the same source+recipe re-swept is a
    # cache hit (identical object on disk), and two different sources can no longer
    # collide onto one cached object the way `unit|version|opt` alone allowed.
    tag = hashlib.md5(f"{unit}|{version}|{' '.join(opt)}|{hashlib.md5(src.read_bytes()).hexdigest()}".encode()).hexdigest()[:10]
    obj = out / f"{tag}.o"
    if obj.is_file():
        # cache hit: the object on disk was built+post-staged from exactly this source
        r = M.score(MODULE, unit, obj)
        return {"compiler": version, "opt": " ".join(opt), "pct": r["pct"],
                "sections": r["sections"], "promotable": r.get("promotable", False),
                "obj": str(obj), "cached": True}
    ok, log = M.build(src, obj, version, base_flags(unit, src) + opt)
    if not ok:
        obj.unlink(missing_ok=True)
        return {"compiler": version, "opt": " ".join(opt), "pct": 0.0, "error": log[-300:]}
    # Mirror the build's post steps: a private jump table or compiler pool constant is
    # retargeted at the retail symbol after compiling. Without this, every unit that
    # converts an int to float scores a flat low number no matter how exact its code is,
    # because the private .sdata2 counts as an extra section.
    retail = M.unit_paths(MODULE, unit)["retail"]
    import subprocess as _sp
    for tool in ("jumptable_sym.py", "pool_sym.py"):
        path = ROOT / "tools" / tool
        if path.is_file():
            _sp.run([sys.executable, str(path), str(obj), str(retail)],
                    capture_output=True, check=False)
    r = M.score(MODULE, unit, obj)
    _m = _metrics(obj, retail)
    return {"compiler": version, "opt": " ".join(opt), "pct": r["pct"],
            "sections": r["sections"], "promotable": r.get("promotable", False),
            "obj": str(obj), **_m}


def _metrics(obj: Path, retail: Path) -> dict:
    """The aligned progress tuple for one swept object (no compile: body_report reads objects).

    DEFECT #1126: the sweep ranked by positional pct, which reports ~45 % for a body that
    body_report measures at 96 % folded_exact with equal size - so the compiler the sweep
    recommended was the wrong one.
    """
    try:
        import body_report as _BR  # noqa: PLC0415
        m = _BR.metrics(Path(obj), Path(retail))
        return {"size_equal": bool(m.get("size_equal")),
                "seq_exact": m.get("seq_exact"), "folded_exact": m.get("folded_exact")}
    except Exception:  # noqa: BLE001 - the sweep still has pct
        return {}


def _rank(r: dict) -> tuple:
    def num(v):
        return -1.0 if v is None else float(v)
    return (1 if r.get("size_equal") else 0, num(r.get("seq_exact")),
            num(r.get("folded_exact")), num(r.get("pct")))


def sweep(unit: str, src: Path, out: Path, jobs: int = 6, fast: bool = False) -> list[dict]:
    out.mkdir(parents=True, exist_ok=True)
    # match.build defaults a C++ source to -Cpp_exceptions on, which emits exception
    # tables nobody asked for. Whether the shipped object had them is a property of the
    # retail object, so try both: a .cp unit with no extab only matches with off, and the
    # extra sections otherwise cap it below 100% no matter how good the code is.
    optsets = list(OPTS)
    if src.suffix.lower() in (".cp", ".cpp", ".cc"):
        optsets += [list(o) + ["-Cpp_exceptions", "off"] for o in OPTS]
    combos = [(v, list(o)) for v in compilers() for o in optsets]
    # The retail build already knows this unit's compiler and flags (config/<ver>/unit_mw.json
    # and unit_flags.json). Trying them first turns the sweep from a 300-compile search into a
    # hit on the first try for every unit that was previously solved.
    try:
        conf = ROOT / "config" / M.VERSION if hasattr(M, "VERSION") else ROOT / "config" / "GF7E01"
        wj = json.loads((conf / "unit_mw.json").read_text())
        fj = json.loads((conf / "unit_flags.json").read_text())
        reg = [(wj.get(unit) or wj.get(f"{MODULE}:{unit}"),
                fj.get(unit) or fj.get(f"{MODULE}:{unit}"))]
        reg = [(c, list(f)) for c, f in reg if c and f]
        combos = reg + [c for c in combos if c not in reg]
    except Exception:
        pass
    if fast:
        hint = knowledge.hint_get(unit)
        if hint:
            # A previous wave already measured this unit: try the known winner first.
            known = [(hint["compiler"], hint["flags"] or ["-O4,p"])]
            combos = known + [c for c in combos if c[1] != known[0][1]]
    results: list[dict] = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        futures = [pool.submit(try_one, unit, src, v, o, out) for v, o in combos]
        for f in concurrent.futures.as_completed(futures):
            results.append(f.result())
    # DEFECT #1126: rank on (size_equal, seq_exact, folded_exact, pct) - the same tuple
    # body_report/body_sweep/candidate_body use - not on positional pct.
    results.sort(key=_rank, reverse=True)
    if not results or not results[0]["pct"]:
        first = next((r.get("error") for r in results if r.get("error")), "")
        print(f"NO MATCH: {unit} scored 0 with every compiler/flag combination")
        if first:
            print(first.strip().splitlines()[-1])
        return results
    if results and results[0]["pct"]:
        best = results[0]
        knowledge.hint_put(unit, best["compiler"], best["opt"].split(), best["pct"], str(src))
    return results


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("command", choices=["brief", "info", "sweep", "score", "finish"])
    ap.add_argument("unit")
    ap.add_argument("src", nargs="?")
    ap.add_argument("--out", default=str(ROOT / "build" / "scratch" / "unit"))
    ap.add_argument("--results", help="results.json to append to (finish)")
    ap.add_argument("--fast", action="store_true", help="try the cached compiler/flags first")
    args = ap.parse_args(argv)
    out = Path(args.out)
    global MODULE
    unit = args.unit
    if ":" in unit:
        MODULE, unit = unit.split(":", 1)
    if args.command == "brief":
        print(knowledge.playbook())
        print()
        s = knowledge.screen(unit)
        print(f"UNIT {unit}: {'BLOCKED - do not spend time on it' if s['blocked'] else 'candidate'}")
        for kind, why in s["blocked"]:
            print(f"  blocked [{kind}] {why}")
        for kind, why in s["notes"]:
            print(f"  note    [{kind}] {why}")
        h = knowledge.hint_get(unit)
        if h:
            print(f"  hint    {h['compiler']} {' '.join(h['flags'])} -> {h['pct']:.2f}%")
        return 0
    if args.command == "info":
        paths = M.unit_paths(MODULE, unit)
        print(f"unit {unit}")
        print(f"  asm    {paths['asm']}")
        size = paths["retail"].stat().st_size if paths["retail"].is_file() else 0
        print(f"  retail {paths['retail']} ({size} bytes)")
        print(f"  extab  {retail_extab(unit)}")
        import split_data
        syms = split_data.load_symbols()
        want = split_data.referenced_data(paths["retail"], syms) if paths["retail"].is_file() else {}
        for name, (sec, addr, sz) in sorted(want.items()):
            print(f"  data   {name:32s} {sec:8s} 0x{addr:08X}+0x{sz:X}")
        return 0
    if not args.src:
        print("analysis needs a source file")
        return 2
    src = Path(args.src)
    if args.command == "score":
        obj = out / f"{unit}__score.o"
        out.mkdir(parents=True, exist_ok=True)
        ok, log = M.build(src, obj, "GC/2.6", base_flags(unit, src))
        if not ok:
            print(log[-1000:])
            return 1
        r = M.score(MODULE, unit, obj)
        print(json.dumps({"pct": r["pct"], "sections": r["sections"],
                          "promotable": r.get("promotable")}, indent=1))
        return 0
    results = sweep(unit, src, out, fast=args.fast)
    for r in results[:8]:
        print(f"{r['pct']:7.2f}  {r['compiler']:10s} {r['opt']:8s} "
              f"{r.get('sections', {}).get('.text', '')} " +
              ("promotable" if r.get("promotable") else ""))
    best = results[0]
    if args.command == "finish" and best["pct"]:
        target = Path(args.results or out)
        target.mkdir(parents=True, exist_ok=True)
        ext = ".cp" if src.suffix.lower() in (".cp", ".cpp") else ".c"
        (target / f"{unit}{ext}").write_text(src.read_text())
        rec_path = target / "results.json"
        recs = json.loads(rec_path.read_text()) if rec_path.is_file() else {}
        recs[unit] = {"unit": unit, "pct": best["pct"], "promotable": best.get("promotable", False),
                      "compiler": best["compiler"], "flags": best["opt"].split(),
                      "sections": best.get("sections")}
        rec_path.write_text(json.dumps(recs, indent=1, sort_keys=True) + "\n")
        print(f"finished {unit}: {best['pct']:.2f}% with {best['compiler']} {best['opt']}")
    elif args.command == "finish":
        print(f"NOT RECORDED: {unit} did not reach 100%")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
