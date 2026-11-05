#!/usr/bin/env python3
"""Close an unmatched unit by copying the source of a matched twin in the same clone group.

`tools/clone_index.py` proves which units share one normalised instruction stream (immediates,
branch displacements and symbol names masked; opcodes and registers kept). A member that is
already matched and has a source on disk is a template: the k-th `.text` relocation slot of the
template and of the target name the same source-level object, so donor symbol -> target symbol
is a positional mapping and the source transfers with a rename.

The compile and the score go through `handlers.lanes.prepare_candidate`, which is the same code
the build's install path uses: `build_like_install` (with the `-Cpp_exceptions on` retry) and the
`link_alias -> reloc_offset_alias -> autopost` post chain. A body that differs only in a private
pool literal therefore scores 100% here exactly as it would after install, and a score this tool
reports is never better than the one `integrate.py` re-measures at drain.

    python3 tools/clone_convert.py --all
    python3 tools/clone_convert.py --all --merge --manifest scratch/work/w_clone/manifest.json
    python3 tools/clone_convert.py --group <skel> --limit 4 --dry-run

Every attempt is recorded in `clone_try`, so the census can say *why* a group did not convert
instead of re-running the compile to find out.

Never writes into src/: sources land in the output directory and only `install_units` stages
them, through the queue.
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import twin_harvest as TH  # noqa: E402  (relocation pairing: one definition, unmodified)

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "scratch" / "work" / "w_clone" / "gen"
MANIFEST = ROOT / "scratch" / "work" / "w_clone" / "manifest.json"
TUNED = ROOT / "scratch" / "work" / "w_clone" / "tuned"

# The compiler ladder is deliberately short: a clone carries the *same body*, so the recipe
# that built the template is almost always the recipe that builds the target. Everything after
# the first two entries is a fallback for the case where the module changed build settings.
COMPILERS = ["GC/1.3", "GC/1.2.5n", "GC/2.6", "GC/1.3.2", "GC/3.0a3", "GC/2.0"]
FLAGSETS = (["-O4,p"], ["-O4,s"], ["-O3,p"], ["-O2,p"],
            ["-O4,p", "-use_lmw_stmw", "off"], ["-O3,p", "-use_lmw_stmw", "off"])


def record(conn, module, unit, template, src, compiler, flags, score, residual) -> None:
    conn.execute(
        "INSERT OR REPLACE INTO clone_try (ts,module,unit,template,src,compiler,flags,pct,ok,"
        "reloc_equal,extra,first_diff,residual) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
        (time.time(), module, unit, template, str(src), compiler, json.dumps(flags),
         float(score.get("pct") or 0.0), 1 if score.get("ok") else 0,
         1 if score.get("reloc_equal") else 0,
         json.dumps(score.get("extra_sections") or []),
         int(score.get("first_diff", -1)), residual))


def blueprint(donor_obj: Path, tgt_obj: Path) -> dict[str, str]:
    """Donor symbol name -> target symbol name for one clone pair."""
    ddef = TH.defined_symbols(donor_obj)
    tdef = TH.defined_symbols(tgt_obj)
    ren: dict[str, str] = {}
    if len(ddef) == 1 and len(tdef) == 1:
        ren[ddef[0]] = tdef[0]
    ren.update(TH.rename_map(donor_obj, tgt_obj, set(ddef) | set(M.referenced_symbols(donor_obj))))
    # A pair with different relocation counts still has a usable mapping when the counts
    # differ only in the number of repeats: pair by (type, symbol) order, not by index.
    if not ren:
        tr = [TH.split_reloc(r) for r in M.relocations(donor_obj).get(".text", [])]
        ur = [TH.split_reloc(r) for r in M.relocations(tgt_obj).get(".text", [])]
        if len(tr) == len(ur):
            ren = {a[0]: b[0] for a, b in zip(tr, ur) if a[0] and b[0]}
    return {a: b for a, b in ren.items() if a and b and a != b}


def apply_renames(body: str, ren: dict[str, str]) -> str:
    for a in sorted(ren, key=len, reverse=True):
        body = re.sub(r"\b%s\b" % re.escape(a), ren[a], body)
    return body


def residual_of(score: dict, cand: Path, retail: Path) -> str:
    if score.get("ok"):
        return "exact"
    if score.get("extra_sections"):
        return "extra-sections:" + ",".join(score["extra_sections"])
    if not score.get("reloc_equal"):
        tt, ct = M.relocations(retail), M.relocations(cand)
        if any(".text" in k for k in (tt, ct)):
            n_t = len(tt.get(".text", []))
            n_c = len(ct.get(".text", []))
            if n_t != n_c:
                return f"reloc-count {n_c}!={n_t}"
            return "reloc-targets"
    pct = float(score.get("pct") or 0.0)
    if pct == 100.0:
        return "text-exact"
    return f"body {pct:.2f}%"


def try_pair(module: str, unit: str, tm: str, tu: str, out_dir: Path,
             conn, dry: bool, tuned_dir: Path | None = None) -> dict | None:
    tsrc = TH.src_of(tm, tu)
    if not tsrc:
        return None
    src_path = Path(tsrc)
    donor_obj = M.unit_paths(tm, tu)["retail"]
    tgt_obj = M.unit_paths(module, unit)["retail"]
    ren = blueprint(donor_obj, tgt_obj)
    body = apply_renames(src_path.read_text(), ren)
    # A target whose residual is one constant (a struct field offset, a table stride) is not a
    # body difference; a hand-tuned copy of the renamed source lives next to the generated one
    # and is preferred, so the repair is recorded as a file and stays reproducible.
    tuned = tuned_dir / f"{module}__{unit}{src_path.suffix}" if tuned_dir else None
    if tuned and tuned.is_file():
        body = tuned.read_text()
    out_dir.mkdir(parents=True, exist_ok=True)
    cand_src = out_dir / f"{module}__{unit}{src_path.suffix}"
    cand_src.write_text(body)
    if dry:
        return {"unit": unit, "module": module, "template": f"{tm}:{tu}",
                "src": str(cand_src), "renames": len(ren), "dry": True}

    recipes: list[tuple[str, list[str]]] = []
    # The template is matched, so its recipe *provably* builds this body: try it first, then
    # the target's own recipe, then a short fallback ladder.
    for mod_, u_ in ((tm, tu), (module, unit)):
        r = conn.execute("SELECT compiler, flags FROM clone_member WHERE module=? AND unit=?",
                         (mod_, u_)).fetchone()
        if r:
            recipes.append((r[0], json.loads(r[1])))
    recipes += [("GC/1.3", ["-O4,p"]), ("GC/1.3", ["-O4,s"]), ("GC/1.2.5n", ["-O4,p"]),
                ("GC/2.6", ["-O4,p"]), ("GC/1.3.2", ["-O4,p"]), ("GC/3.0a3", ["-O4,p"]),
                ("GC/1.3", ["-O4,p", "-use_lmw_stmw", "off"]),
                ("GC/1.3.2", ["-O4,s", "-use_lmw_stmw", "off"])]
    seen = set()
    best = None
    prev = conn.execute("SELECT status, match_pct FROM unit WHERE module=? AND name=?",
                        (module, unit)).fetchone()
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    for comp, flags in recipes:
        key = (comp, tuple(flags))
        if key in seen:
            continue
        seen.add(key)
        try:
            out = prepare_candidate(f"{module}:{unit}", str(cand_src), comp, flags)
        except Exception as exc:  # noqa: BLE001 - a bad entry is data, not a crash
            record(conn, module, unit, f"{tm}:{tu}", cand_src, comp, flags,
                   {"pct": 0.0}, f"error:{type(exc).__name__}")
            continue
        if not out.get("built"):
            record(conn, module, unit, f"{tm}:{tu}", cand_src, comp, flags,
                   {"pct": 0.0}, "no-compile")
            continue
        sc = out["score"]
        resid = residual_of(sc, Path(out["obj"]), Path(out["retail"]))
        record(conn, module, unit, f"{tm}:{tu}", cand_src, comp, flags, sc, resid)
        conn.commit()
        cand = {"unit": unit, "module": module, "template": f"{tm}:{tu}",
                "src": str(cand_src), "compiler": comp, "flags": flags,
                "obj": out["obj"], "retail": out["retail"],
                "pct": sc.get("pct"), "ok": bool(sc.get("ok")), "residual": resid}
        if best is None or (cand["pct"] or 0) > (best["pct"] or 0):
            best = cand
        if sc.get("ok"):
            return cand
    # `prepare_candidate` records its measurement into the unit row, which is how this project
    # says "closed". A *miss* is not a closure: put the unit's own record back so a clone
    # experiment cannot overwrite another lane's measured percentage.
    if prev and best and not best["ok"]:
        conn.execute("UPDATE unit SET status=?, match_pct=? WHERE module=? AND name=?",
                     (prev[0], prev[1], module, unit))
        conn.commit()
    return best


def write_manifest(wins: list[dict], path: Path, merge_existing: bool = False) -> tuple[int, int]:
    """Write this run's wins to `path`; only read a previous manifest when asked.

    The default must not re-read a manifest another run (or another wave) wrote: an entry
    there is a unit this run never measured, and shipping it is accidental. `--merge` is
    the explicit opt-in, deduplicated by (module, unit).
    """
    man = Path(path)
    kept: list[dict] = []
    if merge_existing and man.is_file():
        try:
            kept = json.loads(man.read_text())
        except json.JSONDecodeError:
            kept = []
    uniq: dict[tuple[str, str], dict] = {}
    order: list[tuple[str, str]] = []
    for e in kept:
        key = (e.get("module", "main"), e.get("unit"))
        if key not in uniq:
            uniq[key] = e
            order.append(key)
    for w in wins:
        key = (w["module"], w["unit"])
        if key not in uniq:
            uniq[key] = w
            order.append(key)
    merged = [uniq[k] for k in order]
    man.parent.mkdir(parents=True, exist_ok=True)
    man.write_text(json.dumps(merged, indent=1) + "\n")
    return len(wins), len(merged)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--group", default="")
    ap.add_argument("--limit", type=int, default=0, help="max targets")
    ap.add_argument("--out", default=str(OUT))
    ap.add_argument("--manifest", default=str(MANIFEST))
    ap.add_argument("--merge", action="store_true",
                    help="merge targets a previous manifest proved instead of overwriting")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--blame", action="store_true", help="print the instruction diff of misses")
    ap.add_argument("--level", default="", choices=("", "regs", "shape"),
                    help="clone level; empty means the trusted register-preserving level only")
    ap.add_argument("--tuned", default=str(TUNED),
                    help="directory of hand-tuned <module>__<unit>.c that overrides the rename")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    sql = ("SELECT cg.skel, cg.template, cg.targets, cg.bytes, cg.level "
           "FROM clone_group cg WHERE cg.template != '' AND cg.n_targets > 0")
    args: tuple = ()
    if a.group:
        sql += " AND cg.skel LIKE ?"
        args = (a.group + "%",)
    if not a.level:
        # The register-preserving level is the trusted one; the shape level only widens it.
        sql += " AND cg.level = 'regs'"
    else:
        sql += " AND cg.level = ?"
        args = args + (a.level,)
    sql += " ORDER BY cg.bytes_cover DESC"
    groups = conn.execute(sql, args).fetchall()
    wins: list[dict] = []
    tried = 0
    for skel, template, targets, byts, nmod in groups:
        tm, _, tu = template.partition(":")
        for full in json.loads(targets):
            module, _, unit = full.partition(":")
            if a.limit and tried >= a.limit:
                break
            tried += 1
            got = try_pair(module, unit, tm, tu, Path(a.out), conn, a.dry_run,
                           Path(a.tuned) if a.tuned else None)
            if got:
                if not got.get("dry"):
                    print(f"  {got['pct']:7.2f}%  {'HIT ' if got['ok'] else 'miss'} "
                          f"{module}:{unit} <- {got['template']} ({got['residual']})",
                          flush=True)
                    if a.blame and not got["ok"]:
                        import insn_diff  # noqa: PLC0415
                        print(insn_diff.align(Path(got["obj"]), Path(got["retail"]),
                                              context=1), flush=True)
                if got.get("ok"):
                    wins.append({k: got[k] for k in ("unit", "module", "src", "compiler",
                                                     "flags")})
        if a.limit and tried >= a.limit:
            break
    if wins and not a.dry_run:
        n_new, n_total = write_manifest(wins, Path(a.manifest), a.merge)
        print(f"{n_new} exact clone(s) -> {a.manifest} ({n_total} in manifest)")
    else:
        print(f"{len(wins)} exact clone(s) of {tried} target(s)")
    conn.commit()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
