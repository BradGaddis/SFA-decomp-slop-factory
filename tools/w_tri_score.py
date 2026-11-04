#!/usr/bin/env python3
"""w_tri_score.py - in-process candidate scorer for the mbg triplet lane.

    python3 tools/w_tri_score.py --unit mbg0:fn_19_51A4 --source cand.c [--flags ...] [--blame]
    python3 tools/w_tri_score.py --unit mbg0:fn_19_51A4 --dir /var/tmp/w_tri/cands --jobs 3

Reports, per candidate:
    name  pct=.. edit=<word-edit distance> n=<cand words>/<retail words> reloc=<ok|N>
`edit` is the aligned word distance (SequenceMatcher), which unlike a positional
diff count does not explode when one instruction is missing, so a body that is
one word short still ranks by how close it really is.

`--blame` prints the aligned divergence: retail word, candidate word, offset.
Env: MWCC_TMP selects the per-thread temp root (parallel builds are safe there).
"""
from __future__ import annotations

import argparse
import difflib
import json
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DEFAULT_FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0"]
TMP = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_tri/tmp"))
_seq = [0]


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def desym(path: Path) -> list[str]:
    """Readable operand text per word, from objdump, for blame output."""
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text", str(path)])
    out = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            out.append(" ".join(p[2].split()))
    return out


def score(unit: str, text: str, flags: list[str] | None = None,
          compiler: str = "GC/1.3", tag: str = "") -> dict:
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    rb = M.section_bytes(retail)
    rw = words(rb.get(".text", b""))
    flags = list(DEFAULT_FLAGS if flags is None else flags)
    # Keep candidates out of TMP itself: MWCC_TMP is handed to wibo as TMPDIR and a
    # source or object living inside it intermittently aborts the compile.
    cand = TMP / "cand"
    cand.mkdir(parents=True, exist_ok=True)
    _seq[0] += 1
    src = cand / f"cand_{_seq[0]}{tag}.c"
    src.write_text(text)
    obj = cand / f"cand_{_seq[0]}{tag}.o"
    ok, log, used = M.build_like_install(src, obj, compiler, flags, retail)
    if not ok:
        return {"edits": 9999, "words": 0, "rwords": len(rw), "reloc": False,
                "err": (log.strip().splitlines() or ["?"])[-1][:200], "src": str(src),
                "flags": used}
    cb = M.section_bytes(obj)
    cw = words(cb.get(".text", b"") or b"")
    sm = difflib.SequenceMatcher(a=rw, b=cw, autojunk=False)
    edits = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal")
    eq = sum(1 for a, b in zip(rw, cw) if a == b)
    return {"edits": edits, "words": len(cw), "rwords": len(rw), "eq": eq,
            "obj": str(obj), "src": str(src), "flags": used,
            "reloc": cb.get(".rela.text") == rb.get(".rela.text")}


def blame(unit: str, text: str, flags: list[str] | None = None,
          compiler: str = "GC/1.3", limit: int = 40) -> list[str]:
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    r = score(unit, text, flags, compiler, tag="_blame")
    if "err" in r:
        return [f"COMPILE-FAIL {r['err']}"]
    rw = words(M.section_bytes(retail).get(".text", b""))
    cw = words(M.section_bytes(Path(r["obj"])).get(".text", b"") or b"")
    rd, cd = desym(retail), desym(Path(r["obj"]))
    sm = difflib.SequenceMatcher(a=rw, b=cw, autojunk=False)
    out = []
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == "equal":
            continue
        for k in range(max(i2 - i1, j2 - j1)):
            i, j = i1 + k, j1 + k
            rv = rd[i] if i < len(rd) else "--"
            cv = cd[j] if j < len(cd) else "--"
            out.append(f"  w{i:<5} R {rv:<34} C {cv}")
        out.append("  .")
        if len(out) > limit * 3:
            out.append("  ...")
            break
    return out


def _one(job: tuple[str, Path, list[str], str]) -> dict:
    unit, path, flags, compiler = job
    try:
        text = path.read_text()
    except Exception as e:  # noqa: BLE001
        return {"source": str(path), "err": f"read {e}"}
    r = score(unit, text, flags, compiler)
    r["source"] = str(path)
    r["name"] = path.stem
    return r


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source")
    ap.add_argument("--dir")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default=",".join(DEFAULT_FLAGS))
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--blame", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--record", help="sqlite db to append results to")
    a = ap.parse_args(argv)
    # `-O4,p` legally contains a comma; `-sdata,0` is a joined list. Split at a `,-`
    # boundary so both survive as separate argv tokens.
    import re as _re
    flags: list[str] = []
    for chunk in _re.split(r",(?=-)", a.flags):
        for token in chunk.split():
            if "," in token and not _re.fullmatch(r"-O\d+,[a-z]", token):
                flags.extend(part for part in token.split(",") if part)
            else:
                flags.append(token)
    paths = []
    if a.source:
        paths.append(Path(a.source))
    if a.dir:
        paths += sorted(Path(a.dir).glob("*.c"))
    if not paths:
        ap.error("need --source or --dir")
    jobs = [(a.unit, p, flags, a.compiler) for p in paths]
    with ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        results = list(ex.map(_one, jobs))
    for r in results:
        if "err" in r:
            print(f"{r['name']:<28} FAIL {r['err'][:120]}")
            continue
        n = r["name"]
        print(f"{n:<28} edit={r['edits']:<4} n={r['words']}/{r['rwords']} "
              f"eq={r['eq']:<4} reloc={'ok' if r['reloc'] else 'NO'}")
    if a.blame and a.source:
        for line in blame(a.unit, Path(a.source).read_text(), flags, a.compiler):
            print(line)
    if a.record:
        import sqlite3
        con = sqlite3.connect(a.record)
        con.execute("""CREATE TABLE IF NOT EXISTS score(name TEXT, unit TEXT, edits INT,
                       words INT, rwords INT, eq INT, reloc INT, src TEXT, ts TEXT,
                       PRIMARY KEY(name, unit, src))""")
        for r in results:
            if "err" in r:
                continue
            con.execute("INSERT OR REPLACE INTO score VALUES(?,?,?,?,?,?,?,?,datetime('now'))",
                        (r["name"], a.unit, r["edits"], r["words"], r["rwords"], r["eq"],
                         int(r["reloc"]), r["source"]))
        con.commit()
    if a.json:
        print(json.dumps(results, indent=1))
    exact = [r for r in results if r.get("edits") == 0 and r.get("reloc")]
    return 0 if exact else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
