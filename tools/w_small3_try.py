#!/usr/bin/env python3
"""One candidate, one install-grade verdict, one residual - without storing the attempt.

`w_small2_try` reaches the verdict through `unit_sections.one()`, which runs the MCP lane,
which persists the body into `w_cand_src`. That is right for a lane's product and wrong
for a hand-edit loop: a body at 0 % would then be the wave's last word on the unit and a
later wave's `w_cand_src IS NULL` query would skip it. This compiles the way an install
does (`build_like_install` + the build's post chain), reports `M.score`'s section verdict
and `insn_diff`'s per-word residual, and writes nothing outside its own work directory.

    python3 tools/w_small3_try.py main:auto_fn_800E33E0_text scratch/work/w_small3/a.c
    python3 tools/w_small3_try.py m4:fn_8_2BD4 a.c --flags "-O4,p -proc 604" --limit 20
    python3 tools/w_small3_try.py main:foo a.c --ladder      # sweep recipes for this body
"""
from __future__ import annotations

import argparse
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
os.environ.setdefault("SFA_NO_CAND", "1")
os.environ.setdefault("SFA_NO_RECORD", "1")

import insn_diff  # noqa: E402
import match as M  # noqa: E402


def judge(unit: str, src: Path, compiler: str, flags: list[str], limit: int) -> tuple[bool, str]:
    module, _, stem = unit.rpartition(":")
    retail = Path(M.unit_paths(module, stem)["retail"])
    obj = Path(os.environ.get("MWCC_TMP", "/tmp/opencode")) / f"{stem}.try.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    # The extension is the language switch: a unit that owns extab/extabindex needs
    # `-lang=c++` with exceptions on, and `-Cpp_exceptions on` on a `.c` file still emits
    # no table because `-lang=c` wins. `M.source_suffix` reads that from retail's sections.
    want = M.source_suffix(module, stem, retail)
    if src.suffix.lower() != want:
        alt = obj.with_suffix(want)
        alt.write_text(src.read_text())
        src = alt
    ok, log, used = M.build_like_install(src, obj, compiler, flags, retail)
    if not ok:
        return False, "does not compile: " + " ".join(log.split())[-300:]
    from handlers.lanes import _apply_post  # noqa: PLC0415
    _apply_post(obj, retail, stem, module)
    score = M.score(module, stem, obj)
    d = insn_diff.diff(obj, retail, limit)
    head = (f"{'INSTALLABLE' if score.get('ok') else 'differs':11s} "
            f"text {d['text_pct']:6.2f}%  size {d['candidate_bytes']}/{d['retail_bytes']}  "
            f"words {d['difference_count']}  recipe {compiler} {' '.join(used)}")
    if score.get("ok"):
        return True, head
    body = [head]
    for name, state in sorted((score.get("sections") or {}).items()):
        if state != "ok":
            body.append(f"  section {name}: {state}")
    if score.get("reloc_equal") is False:
        body.append("  relocations differ")
    for row in d["first_differences"]:
        body.append(f"  {row['offset']:>6}  retail: {row['retail']:<30} cand: {row['candidate']}")
    return False, "\n".join(body)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default="")
    ap.add_argument("--limit", type=int, default=14)
    ap.add_argument("--ladder", action="store_true", help="sweep recipes for this body")
    a = ap.parse_args(argv)
    from unit_sections import parse_flags  # noqa: PLC0415
    import w_small3_sweep as W  # noqa: PLC0415
    comp = a.compiler
    flags = parse_flags(a.flags) or []
    if not comp:
        import w_small2_registry as R  # noqa: PLC0415
        comp = R.home(a.unit)[0]
        if not flags:
            flags = M.with_module_flags(a.unit.split(":", 1)[0], R.home(a.unit)[1])
    src = Path(a.source)
    if not a.ladder:
        ok, text = judge(a.unit, src, comp, flags, a.limit)
        print(text)
        return 0 if ok else 1
    best = None
    for c, f in W.recipe_ladder(a.unit, True):
        ok, text = judge(a.unit, src, c, f, a.limit)
        line = text.splitlines()[0]
        print(f"  {line}")
        if ok:
            print(f"EXACT recipe: {c} {' '.join(f)}")
            return 0
        try:
            pct = float(line.split("text")[1].split("%")[0])
        except (IndexError, ValueError):
            pct = 0.0
        if best is None or pct > best[0]:
            best = (pct, c, f, text)
    if best:
        print(f"\nbest {best[0]:.2f}% {best[1]} {' '.join(best[2])}\n{best[3]}")
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
