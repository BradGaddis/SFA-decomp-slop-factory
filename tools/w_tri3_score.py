#!/usr/bin/env python3
"""w_tri3_score.py - score a candidate body from a string, in-process, fast.

    from w_tri3_score import score
    score("mbg0:fn_19_1A0", c_text)   -> dict(edits, words, rwords, eq, obj)

The candidate is written to MWCC_TMP/cand_<n>.c, compiled like an install and
diffed against retail with SequenceMatcher.  Keeps the iterate loop to one
python process per experiment set instead of one process per compile.
"""
from __future__ import annotations

import difflib
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]
TMP = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_tri3/tmp"))
N = [0]
import itertools as _it
_U = _it.count()


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


_MN = {}


def mnemonics(path: Path) -> list[str]:
    """Mnemonic-only instruction stream: the source *shape*, free of registers."""
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(path)])
    out = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            ops = p[2].strip().split()
            if ops:
                out.append(ops[0])
    return out


def shape_edits(rw_path: Path, cw_path: Path) -> tuple[int, int]:
    a = mnemonics(rw_path)
    b = mnemonics(cw_path)
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    return (sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal"),
            len(a) - len(b))


def score(unit: str, text: str, compiler: str = "GC/1.3", tag: str = "") -> dict:
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    rw = words(M.section_bytes(retail).get(".text", b""))
    n = next(_U)
    src = TMP / f"cand_{n}{tag}.c"
    src.parent.mkdir(parents=True, exist_ok=True)
    src.write_text(text)
    obj = TMP / f"cand_{n}{tag}.o"
    ok, log, used = M.build_like_install(src, obj, compiler, FLAGS, retail)
    if not ok:
        return {"edits": 9999, "words": 0, "rwords": len(rw), "eq": 0,
                "err": (log.strip().splitlines() or ["?"])[-1][:140], "src": str(src)}
    cw = words(M.section_bytes(obj).get(".text", b"") or b"")
    sm = difflib.SequenceMatcher(a=rw, b=cw, autojunk=False)
    edits = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal")
    eq = sum(1 for a, b in zip(rw, cw) if a == b)
    sedits, sdelta = shape_edits(retail, obj)
    return {"edits": edits, "medits": sedits, "mdelta": sdelta,
            "words": len(cw), "rwords": len(rw), "eq": eq,
            "obj": str(obj), "src": str(src)}


if __name__ == "__main__":
    a = sys.argv
    r = score(a[1], Path(a[2]).read_text())
    print(r)
