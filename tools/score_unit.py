#!/usr/bin/env python3
"""Score one or many candidate sources against a retail unit object, in one command.

`tools/insn_diff.py` already prints the blame for one candidate, but its
`--flags` parser cannot carry mwcc options (every one of them starts with `-`),
so a wave that needs `-Cpp_exceptions on` (the extab members of the scene
family) had to hand-roll a compile+diff loop. This tool owns that loop:

    python3 tools/score_unit.py --unit main:fn_8016F5D4 --source /var/tmp/w/x.c
    python3 tools/score_unit.py --unit main:fn_8016F5D4 --dir /var/tmp/w/cands
    python3 tools/score_unit.py --unit main:fn_8016F5D4 --source a.c --flag -O4,p \
        --flag -Cpp_exceptions --flag on --compiler GC/1.2.5n

Every candidate is compiled to build/scratch/score/<stem>.o and compared word by
word with the retail `.text`. The compact line is

    <stem>  pct=<text pct>  diff=<n>/<words>  size=<cand>/<retail>  reloc=<ok|N>

`--blame` prints the per-word divergence for the best candidate, `--json` the
raw result. Exit status is 0 when some candidate is byte-exact.
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402

OUT = ROOT / "build" / "scratch" / "score"


def default_flags() -> list[str]:
    # The scene family ships extab/extabindex, which only `-Cpp_exceptions on`
    # reproduces; it is free for the members that own no extab.
    return ["-O4,p", "-Cpp_exceptions", "on"]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="module:unit (retail reference)")
    ap.add_argument("--source", action="append", default=[])
    ap.add_argument("--dir", help="score every .c/.cp/.cpp/.cc in this directory")
    # A bare `--unit` used to score at GC/1.3 whatever the unit's registered recipe was, so
    # the same body read 26.15% here and 44.62% from the recipe (lane95, defect #159). The
    # default is now the registered recipe; --compiler still overrides it.
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flag", action="append", default=[])
    ap.add_argument("--limit", type=int, default=12)
    ap.add_argument("--blame", action="store_true")
    ap.add_argument("--json", action="store_true")
    from argvutil import parse as _parse  # --flag -O4,p: mwcc flags start with a dash
    args = _parse(ap, argv, names=("--flag", "--compiler"))
    # `--flag "-O4,p -sdata 0"` is how a lane naturally pastes a flag LINE; mwcc needs it as
    # separate argv tokens, and passing it as one token made the compiler abort with no
    # diagnostic (lane42). Split on whitespace, keeping `-opt a,b` as two correct tokens.
    _expanded: list[str] = []
    for f in args.flag or []:
        _expanded.extend(f.split())
    args.flag = _expanded
    if args.compiler is None or not args.flag:
        try:
            import sys as _s
            _s.path.insert(0, str(__import__("pathlib").Path(__file__).resolve().parents[1]
                                  / "tools" / "mcp"))
            from handlers.lanes import resolve_recipe as _resolve  # noqa: PLC0415
            _mod, _, _name = args.unit.partition(":")
            if not _name:
                _mod, _name = "main", _mod
            _comp, _flags = _resolve(_mod, _name, args.compiler, args.flag or None)
            args.compiler = args.compiler or _comp
            if not args.flag:
                args.flag = list(_flags)
        except Exception as _exc:  # noqa: BLE001 - a missing recipe must not stop a score
            if args.compiler is None:
                print(f"score_unit: no registered recipe for {args.unit} ({_exc}); "
                      f"pass --compiler", file=sys.stderr)
                return 2
    # A compiler id that does not exist under build/tools made single-run mode print nothing
    # and exit non-zero (lane41); say which compilers exist instead of failing silently.
    from pathlib import Path as _P
    _root = _P(__file__).resolve().parents[1]
    _comp_root = _root / "build" / "tools" / "compilers"
    if _comp_root.is_dir():
        import sys as _sys
        _family, _, _ver = args.compiler.partition("/")
        _fam_dir = _comp_root / _family
        if _fam_dir.is_dir():
            _have = sorted(p.name for p in _fam_dir.iterdir() if p.is_dir())
            _label = f"{_family}/{_ver}"
            if _ver and _ver not in _have:
                print(f"score_unit: no compiler {args.compiler!r}; installed {_family} "
                      f"versions: {', '.join(_have)}", file=_sys.stderr)
                return 2
        else:
            _have = sorted(p.name for p in _comp_root.iterdir() if p.is_dir())
            print(f"score_unit: no compiler family {_family!r}; installed families: "
                  f"{', '.join(_have)}", file=_sys.stderr)
            return 2

    module, _, stem = args.unit.rpartition(":")
    if not stem:
        module, stem = "main", args.unit
    retail = M.unit_paths(module, stem)["retail"]
    flags = args.flag or default_flags()
    # DEFECT #1776: this check used to live inside the `if args.compiler is None or not
    # args.flag` block, so a lane that passed --flag explicitly (the common case when
    # replaying a registered recipe) suppressed it and got a confident-looking pct with
    # no warning. Run it unconditionally, AFTER flags are final, so both a placeholder
    # registry row and an explicit --flag line are caught. A placeholder ("-opt off", or
    # no -O level at all) prints a normal-looking pct unrelated to the optimiser retail
    # used: lane115 measured 11.52% and believed it (defect #270).
    _flat = " ".join(str(f) for f in flags)
    if not any(t in _flat for t in ("-O1", "-O2", "-O3", "-O4")) or "-opt off" in _flat:
        print(f"score_unit: WARNING the recipe for {args.unit} has no real -O level "
              f"({_flat or 'no flags'}); this pct is not the unit's best-case score - "
              f"pass --flag with a real -O level", file=sys.stderr)

    sources = [Path(p) for p in args.source]
    if args.dir:
        # A C++ lane keeps its bodies as .cp; globbing only *.c answered "need --source or
        # --dir" for a directory holding twelve .cp bodies (lane47).
        for pat in ("*.c", "*.cp", "*.cpp", "*.cc"):
            sources += sorted(Path(args.dir).glob(pat))
    if not sources:
        raise SystemExit("need --source or --dir")

    OUT.mkdir(parents=True, exist_ok=True)
    results = []
    for src in sources:
        obj = OUT / f"{stem}_{src.stem}_{args.compiler.replace('/', '_')}.o"
        # The suffix is the only thing that selects -lang=c vs c++ (match.build). A C++ body
        # saved as .c failed here with an `extern "C"` C syntax error while the same text
        # built through `experiment` (which stages a .cp copy) - lane61 had to rename by hand.
        effective = src
        if src.suffix.lower() == ".c":
            try:
                sys.path.insert(0, str(Path(__file__).resolve().parent / "mcp"))
                from handlers.lanes import _looks_cpp  # noqa: PLC0415
                text = src.read_text(errors="replace")
                if _looks_cpp(text):
                    effective = OUT / f"{src.stem}.cp"
                    effective.write_text(text)
            except Exception:  # noqa: BLE001 - detection must never stop a score
                effective = src
        ok, log = M.build(effective, obj, args.compiler, flags)
        if not ok:
            # The last line is often "User break, cancelled" - the useful diagnostic is the
            # last line that actually names an error (lane46 saw a bare COMPILE-FAIL).
            lines = [ln.strip() for ln in (log or "").splitlines() if ln.strip()]
            err = next((ln for ln in reversed(lines) if "rror" in ln), "") or \
                (lines[-1] if lines else "no compiler output")
            if not args.json:
                print(f"{src.stem}  COMPILE-FAIL  {err[:200]}")
            results.append({"source": str(src), "compile": False, "error": err[:400]})
            continue
        d = D.diff(obj, retail, args.limit)
        d["source"] = str(src)
        d["compile"] = True
        results.append(d)
        if not args.json:   # `--json` must emit JSON ONLY (lane46 had to slice at the first '[')
            print(f"{src.stem}  pct={d['text_pct']:<6} diff={d['difference_count']:<3} "
                  f"size={d['candidate_bytes']}/{d['retail_bytes']} "
                  f"reloc={'ok' if d['relocations_equal'] else len(d['relocation_deltas'])}")
        if args.blame:
            best = d
            for r in best["first_differences"]:
                print(f"   {r['offset']}  R {r['retail']:<28} C {r['candidate']}")
            for x in best["relocation_deltas"]:
                print(f"   reloc {x}")
            # `diff` compares word k with word k, which is the scoring rule but a terrible
            # debugging rule: one missing instruction makes every later word "wrong" (lane91
            # saw 49 diffs / 20.97% for a body one +1 shift aligns 54/54). Print the
            # shift-corrected alignment too, so a blame run says WHICH instruction moved.
            if best["difference_count"]:
                print("   align:")
                for line in D.align(obj, retail).splitlines()[:60]:
                    print("   " + line)

    if args.json:
        print(json.dumps(results, indent=1))
    return 0 if any(r.get("difference_count") == 0 and r.get("relocations_equal") for r in results) else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
