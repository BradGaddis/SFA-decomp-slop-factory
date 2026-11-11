#!/usr/bin/env python3
"""Side-by-side .text disassembly of a candidate against the retail object.

`unit_score` reports percentages and the first N diverging words; when a body is
within a few instructions the useful view is both streams aligned word by word
with the differing words marked, so the next edit is chosen from the real
instruction sequence instead of a re-compile-per-guess loop.

Usage:
    python3 tools/asm_side.py m0:fn_4_1A70 scratch/work/w/cand.c [--compiler GC/1.3]
                                    [--flags "-O4,p -sdata 0 -sdata2 0"] [--context 2]

Exit status: 0 when the .text streams are identical, 1 when they differ, 2 on a
build failure. Cheap to run and safe to run in a loop.
"""
from __future__ import annotations

import argparse
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import match as M  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]


def apply_post(obj: Path, retail: Path, spec: str) -> None:
    """Run a canonical post chain on the built object before disassembling it.

    Without this, the only fast word-by-word view of a body could not show the object the post
    chain produces, so a body whose result depends on a fixer (dead_induction_insert,
    savereg_fold, reg_copy, ...) forced a detour through post_chain's job + unit_diff, which
    truncates at 400 rows (lane188 #570).
    """
    import re  # noqa: PLC0415
    import sys as _sys  # noqa: PLC0415
    _sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.protofast import CANONICAL_ORDER, FIXERS  # noqa: PLC0415
    _segs = [x.strip() for x in re.split(r"[,+]|&&", spec) if x.strip()]
    # `--post all` is the spelling every sibling tool accepts; here it fell through to the
    # "not a registered fixer" message because `all` is not a fixer NAME (lane217 #658).
    if any(x.lower() == "all" for x in _segs):
        _segs = list(CANONICAL_ORDER)
    for seg in _segs:
        toks = seg.split()
        if not toks:
            continue
        fixer = toks[0]
        if fixer not in FIXERS:
            print(f"asm_side: --post names {fixer!r}, which is not a registered fixer",
                  file=sys.stderr)
            continue
        script, takes, *extra = FIXERS[fixer]
        cmd = [_sys.executable, str(ROOT / "tools" / script), str(obj)]
        if takes == "cr":
            cmd.append(str(retail))
        cmd += [*(extra[0] if extra else []), *toks[1:]]
        r = subprocess.run(cmd, capture_output=True, text=True)
        tail = (r.stdout or "").strip().splitlines()[-1:] or [""]
        print(f"asm_side: post {fixer}: rc {r.returncode} {tail[0][:120]}", file=sys.stderr)


def resolve(name: str) -> tuple[str, str]:
    module, _, unit = name.partition(":") if ":" in name else ("main", "", name)
    return module, unit


def input_path(value: str) -> Path:
    q = Path(value)
    return (q if q.is_absolute() else ROOT / q).resolve()


def disasm(obj: Path) -> list[tuple[int, str]]:
    text = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                  "-j", ".text", str(obj)]).stdout
    out: list[tuple[int, str]] = []
    for line in text.splitlines():
        parts = line.split("\t")
        if len(parts) < 2:
            continue
        head = parts[0].strip()
        if not head or ":" not in head:
            continue
        try:
            addr = int(head.split(":")[0], 16)
        except ValueError:
            continue
        insn = " ".join(parts[1].split())
        out.append((addr, insn))
    # A relocated displacement disassembles as `0`, so `lis r3,lbl@ha` and `li r3,0` printed
    # identically and a lane misdiagnosed a unit on it (lane208 #627). Annotate operand 0 with
    # a relocation placeholder, the same way insn_diff does.
    try:
        from w_del_word_fix import symtab  # noqa: PLC0415
        from w_jt5_reg_alias import Elf  # noqa: PLC0415
        import re as _re  # noqa: PLC0415
        elf = Elf(obj)
        names = symtab(elf)
        for r in elf.relocs():
            rel = r["offset"] // 4
            if not 0 <= rel < len(out):
                continue
            nm = names[r["sym"]] if r["sym"] < len(names) else ""
            tag = "@reloc" + (f"({nm})" if nm else "")
            _mn = out[rel][1].split()[0] if out[rel][1].split() else ""
            if _mn in ("bl", "b", "ba", "bla"):
                out[rel] = (out[rel][0], f"{_mn} {tag}")
                continue
            # objdump prints `lfs f1,0(0)` with no space after the comma, so the placeholder
            # substitution must not require one.
            out[rel] = (out[rel][0],
                        _re.sub(r"(?<=,)0(?=\(|$|\s)", tag, out[rel][1], count=1))
    except Exception:  # noqa: BLE001 - the annotation is advisory
        pass
    return out



def _join_dash_flags(argv: list[str], names=("--flags",)) -> list[str]:
    """Rewrite `--flags -O4,p` to `--flags=-O4,p` before argparse sees it.

    argparse reads a leading `-` as the next OPTION, so
    `asm_side.py <unit> body.c --flags -O4,p` died with "argument --flags: expected one
    argument" while every JSON-argument tool accepts the same text (lane163 #461). The value
    is unambiguous: the token after `--flags` belongs to it whatever it starts with.
    """
    out: list[str] = []
    i = 0
    while i < len(argv):
        tok = argv[i]
        if tok in names and i + 1 < len(argv):
            out.append(f"{tok}={argv[i + 1]}")
            i += 2
            continue
        out.append(tok)
        i += 1
    return out

def main(argv: list[str]) -> int:
    argv = _join_dash_flags(list(argv))
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None)
    ap.add_argument("--context", type=int, default=0,
                    help="also print N matching words around each difference")
    ap.add_argument("--max", type=int, default=400)
    ap.add_argument("--post", default=None,
                    help="canonical post chain to apply to the built object before "
                         "disassembling, e.g. 'dead_induction_insert,reg_split'")
    # A `.c` file holding C++ (an `extern "C"` block, the usual shape for a converted body) is
    # rejected by the C parser even though `unit_sections`/`measure_batch` accept it by
    # compiling a `.cp` copy - so the side-by-side view was lost for exactly those bodies
    # (lane257 #777). `--suffix cp` builds it as C++.
    ap.add_argument("--suffix", choices=("c", "cp"), default=None,
                    help="build the source under this extension (cp = C++)")
    args = ap.parse_args(argv)

    module, unit = resolve(args.unit)
    p = M.unit_paths(module, unit)
    src = input_path(args.source)
    if not src.is_file():
        print(f"no such source: {src}", file=sys.stderr)
        return 2
    compiler = args.compiler or "GC/1.3"
    flags = (args.flags.split() if args.flags
             else ["-O4,p", *M.default_flags(module)])
    tmp = Path(tempfile.mkdtemp(prefix="asm_side_"))
    obj = tmp / f"{unit}.o"
    build_src = src
    if args.suffix and src.suffix.lower() != f".{args.suffix}":
        build_src = tmp / f"{src.stem}.{args.suffix}"
        build_src.write_text(src.read_text(errors="replace"))
    ok, log = M.build(build_src, obj, compiler, flags)
    if not ok:
        print(log[-2000:])
        return 2
    if args.post:
        apply_post(obj, p["retail"], args.post)
    want = disasm(p["retail"])
    got = disasm(obj)
    diffs = 0
    rows = max(len(want), len(got))
    shown = set()
    for i in range(rows):
        same = (i < len(want) and i < len(got) and want[i][1] == got[i][1])
        if not same:
            diffs += 1
            for j in range(max(0, i - args.context), min(rows, i + args.context + 1)):
                shown.add(j)
    print(f"{unit}  retail {len(want)} insns / candidate {len(got)} insns / "
          f"{diffs} differing slots  ({compiler} {' '.join(flags)})")
    emitted = 0
    # `--max 0` means "header only" (the count line above is the answer). Without this guard a
    # caller had to remember `--max 1` (lane251 #757).
    if args.max <= 0 and not args.context:
        shutil.rmtree(tmp, ignore_errors=True)
        return 0
    for i in range(rows):
        if shown and i not in shown:
            continue
        if not shown and emitted >= args.max:
            break
        a = want[i] if i < len(want) else (0, "<none>")
        b = got[i] if i < len(got) else (0, "<none>")
        mark = " " if a[1] == b[1] else "!"
        print(f"{mark} {a[0]:04X}  {a[1]:<34} | {b[1]}")
        emitted += 1
    shutil.rmtree(tmp, ignore_errors=True)
    return 0 if diffs == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
