#!/usr/bin/env python3
"""Batch-verify candidate sources against retail's whole object, in parallel.

`tools/unit_sections.py` is the check that predicts the gate, but it takes one unit on one
command line and re-derives the recipe from config. A wave that measured 80 hits with its own
compiler/flags tuple has to verify the *same* tuple, or the check proves nothing about what it
will submit. This tool takes that list, replays it through the installer's own preflight
(`handlers.lanes.prepare_candidate`), then compares every allocatable section's bytes against
the retail object (the `unit_sections.compare` rule) and writes a manifest containing only the
entries that pass both.

    python3 tools/w_main6_verify.py --in cands.json --out verified.json --jobs 4

Exit 0 when at least one unit verified; the report always names every rejection and why.
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def _section_layout(obj: Path) -> dict[str, tuple[str, int]]:
    """name -> (type, size) for every allocatable section.

    `match.section_bytes` reports a NOBITS section as empty, so a `.bss`/`.sbss` that is *larger*
    than retail's compares equal there while the install refuses it (one over-sized .bss moves
    every later symbol). The size is the part that matters, so it is read from the header.
    """
    import re  # noqa: PLC0415
    import subprocess  # noqa: PLC0415
    rw = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"
    out = subprocess.run([str(rw), "-SW", str(obj)], capture_output=True, text=True).stdout
    res: dict[str, tuple[str, int]] = {}
    for line in out.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9A-Fa-f]+)\s+"
                     r"([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+[0-9A-Fa-f]+\s+(\S*)", line)
        if not m:
            continue
        name, typ, _addr, _off, size, flags = m.groups()
        if "A" not in flags:
            continue
        res[name] = (typ, int(size, 16))
    return res


def _partial_defs(nm: Path, obj: Path) -> set[str]:
    """Symbols install_units insists a replacement still defines (project fn_/sub_/name_<hex>)."""
    import re  # noqa: PLC0415
    import subprocess  # noqa: PLC0415
    pat = re.compile(r"^(?:(?:fn|sub)_[0-9A-Fa-f]+|[A-Za-z_]\w*_[0-9A-Fa-f]{8})$")
    out = subprocess.run([str(nm), "--defined-only", str(obj)],
                         capture_output=True, text=True).stdout
    return {line.split()[-1] for line in out.splitlines()
            if line.split() and pat.match(line.split()[-1])}


def _binding(nm: Path, obj: Path, name: str) -> str:
    import subprocess  # noqa: PLC0415
    out = subprocess.run([str(nm), "--defined-only", str(obj)],
                         capture_output=True, text=True).stdout
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[2] == name:
            return parts[1]
    return ""


def _relign(obj: str, retail: str) -> int:
    import subprocess  # noqa: PLC0415
    tool = ROOT / "tools" / "w_main6_relign.py"
    p = subprocess.run([sys.executable, str(tool), str(obj), str(retail)],
                       capture_output=True, text=True)
    return p.returncode


def _worker(entry: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import re  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    src = Path(entry["src"])
    strip = os.environ.get("W_MAIN6_STRIP") == "1"
    try:
        text = src.read_text(errors="replace")
    except OSError:
        return {**entry, "verdict": "nosrc", "note": "unreadable"}
    # The installer rejects a translation unit whose body is an inline-assembly block, so a
    # source that scores 100 % that way is not installable however good its object is. This
    # guard is the difference between a manifest the drain keeps and one it bisects.
    if re.search(r"\b(__)?asm\s+(static\s+)?(void|u8|u16|u32|s8|s16|s32|f32|f64|int|"
                 r"char|unsigned|signed|long|short)\b", text):
        return {**entry, "verdict": "asmblock", "note": "inline asm body"}
    unit = entry["unit"] if ":" in entry["unit"] else f"{entry.get('module', 'main')}:{entry['unit']}"
    module, _, stem = unit.partition(":")
    try:
        out = prepare_candidate(unit, entry["src"], entry.get("compiler"),
                                entry.get("flags"), entry.get("post") or "")
    except Exception as exc:  # noqa: BLE001 - a bad entry is data, not a crash
        return {**entry, "unit": unit, "verdict": "exception", "note": f"{type(exc).__name__}: {exc}"}
    if not out.get("built"):
        tail = (out.get("error") or "").strip().splitlines()[-1:]
        return {**entry, "unit": unit, "verdict": "nobuild", "note": " ".join(tail)[:300]}
    score = out.get("score") or {}
    if not out.get("post_ok", True):
        return {**entry, "unit": unit, "verdict": "postfail",
                "note": (out.get("post_log") or "")[-300:]}
    retail = Path(out["retail"])
    a = M.section_bytes(Path(out["obj"]))
    b = M.section_bytes(retail)
    diff = []
    for key in sorted(set(a) | set(b)):
        if a.get(key) != b.get(key):
            diff.append(f"{key}: cand {len(a.get(key) or b'')}B retail {len(b.get(key) or b'')}B")
    la, lb = _section_layout(Path(out["obj"])), _section_layout(retail)
    for key in sorted(set(la) | set(lb)):
        ca, ra = la.get(key), lb.get(key)
        if ca == ra:
            continue
        # An extra section that carries no bytes (a zero-size NOBITS an objcopy left behind) is
        # what install_units tolerates; anything with size is a layout change and is refused.
        if ra is None and (ca[1] == 0 or ca[0] == "NOBITS" and ca[1] == 0):
            continue
        diff.append(f"{key}: layout cand {ca} retail {ra}")
    base = {"unit": unit, "module": module, "src": entry["src"],
            "compiler": out.get("compiler") or entry.get("compiler"),
            "flags": out.get("flags") or entry.get("flags"),
            "pct": score.get("pct"), "reloc_equal": score.get("reloc_equal"),
            "how": entry.get("how", ""), "from": entry.get("from", "")}
    if entry.get("post"):
        base["post"] = entry["post"]
    if diff:
        # text-equal but a section differs: not installable, and the reason is recorded so the
        # operator never has to bisect for it. When the only differences are private data
        # sections retail does not own and nothing references, the strip post makes the unit
        # exact without touching a byte of code - try it here and prove it before offering it.
        if strip and score.get("pct") == 100.0:
            # The relign repair is the one that closes the name/section class: rename relocation
            # targets, externise private data to retail's symbols, drop what is left. It proves
            # itself, so accept only after a re-measure.
            rc = _relign(out["obj"], out["retail"])
            s2 = M.score(module, stem, Path(out["obj"]))
            if s2.get("ok") and s2.get("reloc_equal"):
                post = (f"$python tools/w_main6_relign.py build/GF7E01/src/{stem}.o "
                        f"build/GF7E01/obj/{stem}.o")
                return {**base, "verdict": "exact", "pct": 100.0, "reloc_equal": True,
                        "post": post, "note": "relign " + "; ".join(diff[:3])}
        return {**base, "verdict": "section", "note": "; ".join(diff[:5])}
    # install_units refuses a unit whose own symbol has a different binding from retail's
    # (`t` where retail has `T`), and match.score cannot see it. Check it here or the drain
    # drops the unit after a full compile.
    nm = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
    if nm.is_file():
        want = _binding(nm, Path(retail), stem)
        got = _binding(nm, Path(out["obj"]), stem)
        if want and got and want.isupper() != got.isupper():
            return {**base, "verdict": "binding",
                    "note": f"symbol binding {got!r} but retail has {want!r}"}
        lost = _partial_defs(nm, Path(retail)) - _partial_defs(nm, Path(out["obj"]))
        if lost:
            return {**base, "verdict": "lost-def",
                    "note": "does not define " + ", ".join(sorted(lost)[:4])}
    if not (score.get("ok") and score.get("reloc_equal")):
        secs = score.get("sections") or {}
        bad = [f"{k}={v}" for k, v in secs.items() if v != "ok"]
        return {**base, "verdict": "score",
                "note": (f"pct={score.get('pct')} reloc={score.get('reloc_equal')} "
                         f"secs={','.join(bad) or 'extra'}")[:300]}
    return {**base, "verdict": "exact", "note": ""}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--in", dest="inp", required=True)
    ap.add_argument("--out", default="")
    ap.add_argument("--report", default="")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--strip", action="store_true")
    a = ap.parse_args(argv)
    entries = json.loads(Path(a.inp).read_text())
    if a.limit:
        entries = entries[:a.limit]
    if a.strip:
        os.environ["W_MAIN6_STRIP"] = "1"
    os.environ.setdefault("MWCC_TMP", str(Path("/var/tmp/w_main6/mwcctmp")))
    Path(os.environ["MWCC_TMP"]).mkdir(parents=True, exist_ok=True)
    results = []
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for r in pool.map(_worker, entries, chunksize=1):
            results.append(r)
            if r["verdict"] == "exact":
                print(f"  EXACT {r['unit']} {r['pct']:.2f}% {r['compiler']} "
                      f"{' '.join(r.get('flags') or [])}", flush=True)
    exact = [r for r in results if r["verdict"] == "exact"]
    seen, manifest = set(), []
    for r in exact:
        if r["unit"] in seen:
            continue
        seen.add(r["unit"])
        e = {"unit": r["unit"], "src": r["src"]}
        if r.get("compiler"):
            e["compiler"] = r["compiler"]
        if r.get("flags"):
            e["flags"] = r["flags"]
        if r.get("post"):
            e["post"] = r["post"]
        manifest.append(e)
    if a.out:
        Path(a.out).write_text(json.dumps(manifest, indent=1) + "\n")
    if a.report:
        Path(a.report).write_text(json.dumps(results, indent=1) + "\n")
    by = {}
    for r in results:
        by[r["verdict"]] = by.get(r["verdict"], 0) + 1
    print(f"w_main6_verify: {len(manifest)} exact / {len(results)} entries {by}")
    for r in results:
        if r["verdict"] != "exact":
            print(f"  drop {r['unit']}: {r['verdict']} {r['note']}")
    return 0 if manifest else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
