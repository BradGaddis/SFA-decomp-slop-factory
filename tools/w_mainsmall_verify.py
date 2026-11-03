#!/usr/bin/env python3
"""Gate candidates for the main <1 KB band exactly the way the installer will.

`w_mainsmall_batch` scores fast (one compile per compiler/flag pair, no post chain).
This is the slow, authoritative pass before a submission: it rebuilds the candidate the
way `install_units.verify` does (build recipe, `link_alias`, `reloc_offset_alias`,
`autopost`, `jumptable_sym`, `pool_sym`), then applies the installer's hard rules:

  * `match.score`: ok, pct == 100, reloc_equal, no extra sections;
  * section map: every section retail owns present, same size, same bytes, and no
    non-empty section retail does not have;
  * symbol binding of the unit's own symbol matches retail's;
  * no reference the tree cannot resolve (`missing_referenced_symbols`).

    python3 tools/w_mainsmall_verify.py /var/tmp/w_mainsmall/manifest_raw.json \
        --out /var/tmp/w_mainsmall/manifest.json --jobs 4

A manifest entry is {unit, src, compiler, flags}. Exit 0 always; the JSON is only the
entries that passed.
"""
from __future__ import annotations

import argparse
import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402


def duplicate_symbol(module: str, stem: str, obj: Path) -> str:
    """'' or the first symbol this object defines that another split unit already owns.

    `install_units` drops such a unit by name (`defines lbl_8038AA78, which tu_gxframebuf
    owns`) before the gate runs; a wave that cannot see that check submits it anyway and the
    drain rejects it. Owners come from the split config, which is what the tree links.
    """
    import sqlite3 as _sq
    import json as _json                        # noqa: PLC0415
    cfg = ROOT / "build" / "GF7E01" / "config.json"
    if not cfg.is_file():
        return ""
    cache = ROOT / "build" / "scratch" / "split_symbols.json"
    owners: dict[str, str] = {}
    own: set[str] = set()
    try:
        data = _json.loads(cfg.read_text())
        for unit in data.get("units", []):
            name = unit.get("name", "")
            mod = unit.get("module") or "main"
            if mod != module:
                continue
            syms = {s.get("name", "") for s in unit.get("symbols", [])} - {""}
            if name == stem:
                own |= syms
            for s in syms:
                owners.setdefault(s, name)
    except Exception:                            # noqa: BLE001
        return ""
    del cache, _sq
    nm = M.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", str(obj)]).stdout
    defined = set()
    for ln in nm.splitlines():
        p = ln.split()
        if len(p) >= 3 and p[1] not in ("U", "u", "w", "v"):
            defined.add(p[2])
    for sym in sorted(defined - own - {stem}):
        other = owners.get(sym)
        if other and other != stem:
            return f"{sym} owned by {other}"
    return ""


def check(entry: dict) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    unit = entry["unit"]
    module, _, stem = unit.partition(":")
    if not stem:
        module, stem = "main", unit
    out = prepare_candidate(unit, entry["src"], entry.get("compiler"),
                            entry.get("flags"), entry.get("post", ""))
    e = dict(entry)
    e["verdict"] = "pass"
    if not out.get("built"):
        e["verdict"] = "no-build"
        e["why"] = (out.get("error") or "")[-200:]
        return e
    obj = Path(out["obj"])
    schk = out.get("score") or {}
    retail = M.unit_paths(module, stem)["retail"]
    if not schk.get("ok") or schk.get("pct") != 100.0 or not schk.get("reloc_equal") \
            or schk.get("extra_sections"):
        e["verdict"] = "score"
        e["why"] = (f"pct={schk.get('pct')} reloc={schk.get('reloc_equal')} "
                    f"extra={schk.get('extra_sections')}")
        return e
    rs, cs = M.section_map(retail), M.section_map(obj)
    hard = []
    for name in sorted(rs):
        if name not in cs:
            hard.append(f"{name} missing")
        elif cs[name][1] != rs[name][1]:
            hard.append(f"{name} size")
        elif cs[name][2] != rs[name][2]:
            hard.append(f"{name} bytes")
    for name in sorted(set(cs) - set(rs)):
        if cs[name][1]:
            hard.append(f"{name} extra")
    if hard:
        e["verdict"] = "sections"
        e["why"] = "; ".join(hard[:4])
        return e
    miss = M.missing_referenced_symbols(module, stem, obj)
    if miss:
        e["verdict"] = "undefined"
        e["why"] = ",".join(sorted(miss)[:4])
        return e
    dup = duplicate_symbol(module, stem, obj)
    if dup:
        e["verdict"] = "duplicate"
        e["why"] = dup
        return e
    try:
        nm = M.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", str(obj)]).stdout
        got = [ln.split()[1] for ln in nm.splitlines()
               if len(ln.split()) >= 3 and ln.split()[2] == stem]
        nmr = M.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", str(retail)]).stdout
        want = [ln.split()[1] for ln in nmr.splitlines()
                if len(ln.split()) >= 3 and ln.split()[2] == stem]
        if want and got and want[0].isupper() != got[0].isupper():
            e["verdict"] = "binding"
            e["why"] = f"{got[0]} vs {want[0]}"
            return e
    except Exception as exc:                     # noqa: BLE001
        e["verdict"] = "nm"
        e["why"] = str(exc)[:120]
        return e
    e["compiler"] = out.get("compiler")
    e["flags"] = out.get("flags")
    e["bytes"] = rs.get(".text", ("", 0, b""))[1]
    return e


def already_pending() -> set[str]:
    """Units another wave already submitted and the drain has not resolved yet."""
    out: set[str] = set()
    pending = ROOT / "build" / "scratch" / "queue" / "pending"
    for f in pending.glob("*.json"):
        if f.name.endswith("-w_mainsmall.json"):
            continue
        try:
            data = json.loads(f.read_text())
        except Exception:                        # noqa: BLE001
            continue
        if isinstance(data, list):
            for e in data:
                if isinstance(e, dict) and e.get("unit"):
                    out.add(e["unit"])
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    ap.add_argument("--out")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--skip-pending", action="store_true")
    a = ap.parse_args(argv)
    entries = json.loads(Path(a.manifest).read_text())
    if a.skip_pending:
        busy = already_pending()
        n0 = len(entries)
        entries = [e for e in entries if e["unit"] not in busy]
        print(f"# {n0 - len(entries)} entries already pending in another wave")
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows = list(ex.map(check, entries))
    keep = [r for r in rows if r["verdict"] == "pass"]
    for r in rows:
        if r["verdict"] != "pass":
            print(f"DROP {r['unit']:<24} {r['verdict']:<10} {r['why'][:120]}")
    for r in keep:
        print(f"PASS {r['unit']:<24} {r.get('bytes', 0):>5} B  {r['compiler']} "
              f"{' '.join(r['flags'])}")
    total = sum(r.get("bytes", 0) for r in keep)
    print(f"# pass {len(keep)} / {len(rows)}, {total} B")
    if a.out:
        out = [{k: r[k] for k in ("unit", "src", "compiler", "flags") if k in r}
               | ({"post": r["post"]} if r.get("post") else {}) for r in keep]
        Path(a.out).write_text(json.dumps(out, indent=1))
        print(f"# wrote {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
