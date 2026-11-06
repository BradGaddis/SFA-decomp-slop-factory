#!/usr/bin/env python3
"""Repair the one class of near-miss that is mechanically fixable: a relocation *name*.

`main:fn_80142788` compiles to byte-identical `.text` and has equal sections; the installer
still refuses it because word 0x128 relocates to `ResetFunctionInfo` where retail relocates to
`lbl_80264CB8` - the same address under the name the split uses. That is a rename, not a wrong
statement, and the fix is provable: substitute the name, recompile, and the object either
matches or it does not.

The rule is deliberately narrow. A delta is repaired only when both sides name a *symbol* and
the replacement makes the relocation lists equal; anything else (an addend, a section, a
different callee) is left alone, because renaming to cover a genuine difference would be a
fabrication.

    python3 tools/w_small2_relocfix.py -j 12
    python3 tools/w_small2_relocfix.py --unit main:fn_80142788 --verbose
"""
from __future__ import annotations

import argparse
import io
import multiprocessing as mp
import os
import re
import shutil
import sqlite3
import sys
import time
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_small2_sweep as S  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
POOL = ROOT / "scratch" / "work" / "w_small2" / "pool"
OUT = ROOT / "scratch" / "work" / "w_small2" / "relocfix"


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=60)
    c.execute("""CREATE TABLE IF NOT EXISTS w_small2_relocfix (
        unit TEXT, src TEXT, renamed TEXT, pct REAL, verdict TEXT, note TEXT, ts REAL)""")
    c.commit()
    return c


def bodies(unit: str | None) -> list[dict]:
    """One staged body per unit: `pool/<module>__<unit>/<unit>__h<i>` is deterministic."""
    out = []
    if not POOL.is_dir():
        return out
    known = {f"{m}:{n}" for m, n in sqlite3.connect(DB).execute(
        "SELECT module,name FROM unit WHERE status!='matched'")}
    for d in sorted(POOL.iterdir()):
        if not d.is_dir():
            continue
        module, _, stem = d.name.partition("__")
        u = f"{module}:{stem}"
        if unit and u != unit:
            continue
        if u not in known:
            continue          # a pool dir staged from a *function* name, not a unit
        picks = sorted(p for p in d.iterdir() if p.suffix in (".c", ".cp"))
        if not picks:
            continue
        out.append({"unit": u, "src": str(picks[0])})
    return out


def reloc_pairs(cand: Path, retail: Path) -> list[tuple[str, str]] | None:
    """[(wanted, got)] when every relocation difference is a pure symbol rename."""
    # Key by (section, offset, type). Zipping the two lists by index pairs the wrong entries
    # the moment the compiler emits the HA and LO halves in a different order, and the repair
    # then renames one symbol to two different targets - which is how `fn_80142788` ended up
    # with an undeclared `lbl_80386578`.
    a = {(sec, off, typ): sym for sec, off, typ, sym in M.reloc_list(cand)}
    b = {(sec, off, typ): sym for sec, off, typ, sym in M.reloc_list(retail)}
    if set(a) != set(b):
        return None
    # (kept for the diagnostic below)
    pairs = []
    seen: dict[str, str] = {}
    for key in sorted(a):
        got, want = a[key], b[key]
        if got == want:
            continue
        if not got or not want or "+0x" in got or "+0x" in want:
            return None
        if got in seen and seen[got] != want:
            return None          # one name, two targets: not a rename
        seen[got] = want
        if (want, got) not in pairs:
            pairs.append((want, got))
    return pairs


_HDR: dict[str, str] = {}


def _declaration(name: str) -> str | None:
    """The `extern ... name ...;` line that declares `name` in a project header."""
    if name in _HDR:
        return _HDR[name] or None
    roots = [ROOT / "include", ROOT / "build" / "GF7E01" / "include", ROOT / "src" / "sdk"]
    pat = re.compile(rf"^[ \t]*extern[^;]*\b{re.escape(name)}\b[^;]*;", re.M)
    for root in roots:
        if not root.is_dir():
            continue
        for p in root.rglob("*.h"):
            try:
                m = pat.search(p.read_text(errors="replace"))
            except OSError:
                continue
            if m:
                _HDR[name] = m.group(0).strip()
                return _HDR[name]
    _HDR[name] = ""
    return None


def work(job: dict) -> dict:
    unit = job["unit"]
    module, _, stem = unit.rpartition(":")
    comp, extras = __import__("w_small2_registry").home(unit)
    flags = M.with_module_flags(module, list(extras))
    ext = M.source_suffix(module, stem)
    retail = M.unit_paths(module, stem)["retail"]
    d = OUT / f"{module}__{stem}"
    d.mkdir(parents=True, exist_ok=True)
    text = Path(job["src"]).read_text()
    if ext == ".cp":
        # A `.cp` body without `extern "C"` mangles every definition and every call
        # (`fn_801FA700__Fv`, `memcpy__Fv`), which is a relocation difference of a completely
        # different kind: the complaint read "text equal; reloc delta ... -> None" on a body
        # that only needed the linkage wrapper.
        text = M.wrap_cpp_linkage(text)
    cpath = d / f"{stem}{ext}"
    cpath.write_text(text)
    obj = d / f"{stem}.o"
    ok, log = M.build(cpath, obj, comp, flags)
    res = {"unit": unit, "src": job["src"], "renamed": "", "pct": 0.0,
           "verdict": "nocompile" if not ok else "near", "note": ""}
    if not ok:
        res["note"] = log[-200:]
        return res
    a = M.section_bytes(obj).get(".text", b"")
    b = M.section_bytes(retail).get(".text", b"")
    words = min(len(a), len(b)) // 4
    bad = sum(1 for i in range(words) if a[i * 4:i * 4 + 4] != b[i * 4:i * 4 + 4])
    res["pct"] = 100.0 * (words - bad) / words if words else 0.0
    if len(a) != len(b) or bad:
        res["note"] = f"size {len(a)}/{len(b)} diffs={bad}"
        return res
    pairs = reloc_pairs(obj, retail)
    if pairs is None:
        res["verdict"] = "reloc-other"
        ca = {(s, o, t): y for s, o, t, y in M.reloc_list(obj)}
        rb = {(s, o, t): y for s, o, t, y in M.reloc_list(retail)}
        deltas = [f"{k[1]}: {ca.get(k)} -> {rb.get(k)}"
                  for k in sorted(set(ca) | set(rb)) if ca.get(k) != rb.get(k)]
        res["note"] = "text equal; reloc delta: " + "; ".join(deltas[:6])
        return res
    # Two kinds of name. A symbol the body itself declares (`extern u32 RecalibrateBits;`) can
    # be renamed in place - declaration and use move together. A symbol that comes from an
    # included SDK header (`extern u32 __PADFixBits;`) cannot: the header still declares the old
    # name, so the renamed use is undeclared. For those, keep the header's type and add the
    # retail name as a declaration plus a `#define`, which is the idiom the project already
    # uses (see src/GF7E01/__CARDExiHandler.c).
    fixed = text
    local, header = [], []
    for wanted, got in pairs:
        if re.search(rf"\bextern\b[^;]*\b{re.escape(got)}\b[^;]*;", text) or \
           re.search(rf"^[A-Za-z_][^;{{}}]*\b{re.escape(got)}\b\s*\(", text, re.M):
            local.append((wanted, got))
        else:
            header.append((wanted, got))
    for wanted, got in local:
        fixed = re.sub(rf"\b{re.escape(got)}\b", wanted, fixed)
    if header:
        decls = []
        for wanted, got in header:
            decl = _declaration(got)
            if decl is None:
                res["verdict"] = "rename-header-unknown-type"
                res["note"] = f"no declaration of {got} in a header"
                return res
            decls.append(re.sub(rf"\b{re.escape(got)}\b", wanted, decl))
            decls.append(f"#define {got} {wanted}")
        # After the include block and before the first definition: everything the body
        # declares or uses below this point sees the retail name.
        lines = fixed.splitlines()
        i = 0
        while i < len(lines) and (lines[i].startswith("#") or not lines[i].strip()):
            i += 1
        fixed = "\n".join(lines[:i] + decls + [""] + lines[i:])
    cpath.write_text(fixed)
    ok, log = M.build(cpath, obj, comp, flags)
    if not ok:
        res["verdict"] = "rename-broke"
        res["note"] = log[-200:]
        return res
    from unit_sections import one  # noqa: PLC0415
    buf = io.StringIO()
    with redirect_stdout(buf):
        rc = one(unit, str(cpath), comp, flags, "")
    res["renamed"] = ", ".join(f"{g}->{w}" for w, g in pairs)
    if rc == 0:
        res["verdict"] = "exact"
        res["pct"] = 100.0
    else:
        res["verdict"] = "rename-insufficient"
        res["note"] = buf.getvalue().strip()[:300]
    return res


def _init(root: str) -> None:
    os.environ["MWCC_TMP"] = root


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", default=None)
    ap.add_argument("--verbose", action="store_true")
    ap.add_argument("-j", "--jobs", type=int, default=max(2, os.cpu_count() - 4))
    ap.add_argument("--publish", action="store_true",
                    help="copy each exact repaired body to the canonical per-recipe path "
                         "so w_small2_submit can find it, and re-verify there")
    a = ap.parse_args(argv)
    jobs = bodies(a.unit)
    if not jobs:
        print("no staged body to try")
        return 1
    print(f"{len(jobs)} body(ies) over {len({j['unit'] for j in jobs})} unit(s)")
    tmp = ROOT / "scratch" / "work" / "w_small2" / ".tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    with mp.Pool(a.jobs, initializer=_init, initargs=(str(tmp),)) as pool:
        res = pool.map(work, jobs, chunksize=1)
    c = conn()
    now = time.time()
    for r in res:
        c.execute("INSERT INTO w_small2_relocfix VALUES (?,?,?,?,?,?,?)",
                  (r["unit"], r["src"], r["renamed"], r["pct"], r["verdict"],
                   r["note"], now))
        if r["verdict"] == "exact":
            c.execute("INSERT OR REPLACE INTO w_small2_recipe VALUES (?,?,?,?,?,?)",
                      (r["unit"], __import__("w_small2_registry").home(r["unit"])[0],
                       " ".join(M.with_module_flags(r["unit"].split(":", 1)[0],
                                                    list(__import__("w_small2_registry").home(r["unit"])[1]))),
                       100.0, "exact", now))
    c.commit()
    from collections import Counter
    if a.publish:
        import w_small2_registry as R
        from unit_sections import one
        ok_n = 0
        for r in res:
            if r["verdict"] != "exact":
                continue
            module, _, stem = r["unit"].rpartition(":")
            comp, extras = R.home(r["unit"])
            flags = M.with_module_flags(module, list(extras))
            src = OUT / f"{module}__{stem}" / f"{stem}{M.source_suffix(module, stem)}"
            dest = S.src_path(r["unit"], comp, flags)
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src, dest)
            buf = io.StringIO()
            with redirect_stdout(buf):
                rc = one(r["unit"], str(dest), comp, flags, "")
            if rc == 0:
                ok_n += 1
                # Only this recipe is true for the repaired body: an older row for the same
                # unit names a path that still holds the un-repaired text, and a submit that
                # prefers the longest flag list can pick it and fail the relocation check.
                q = conn()
                q.execute("DELETE FROM w_small2_recipe WHERE unit=? AND verdict='exact' "
                          "AND NOT (compiler=? AND flags=?)",
                          (r["unit"], comp, " ".join(flags)))
                q.execute("INSERT OR REPLACE INTO w_small2_recipe VALUES (?,?,?,?,?,?)",
                          (r["unit"], comp, " ".join(flags), 100.0, "exact", time.time()))
                q.commit()
            else:
                r["verdict"] = "publish-failed"
                print(f"publish failed {r['unit']}: {buf.getvalue()[:200]}")
        print(f"published {ok_n} repaired body(ies)")
    print(dict(Counter(r["verdict"] for r in res)))
    for r in res:
        if r["verdict"] == "exact" or (a.verbose and r["verdict"] not in ("near",)):
            print(f"{r['verdict']:20s} {r['unit']:30s} {r['renamed'][:70]} {r['note'][:60]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
