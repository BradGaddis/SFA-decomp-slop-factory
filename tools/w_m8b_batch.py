#!/usr/bin/env python3
"""Score a whole directory of candidate sources against their retail units.

A wave closes volume, not units: writing one source and measuring it costs two round
trips per unit, so this measures a batch in one pass and writes the green ones straight
into an integrate manifest.

    python3 tools/w_m8b_batch.py /var/tmp/w_m8b/b/u --jobs 3
    python3 tools/w_m8b_batch.py /var/tmp/w_m8b/b/u --unit fn_11_4028 --diff
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

MOD = "m8"
BASE_FLAGS = ["-O4,p", "-sdata", "0", "-sdata2", "0"]


def disasm(obj: Path) -> list[str]:
    import subprocess

    import match as M  # noqa: PLC0415
    out = subprocess.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--section=.text",
                          str(obj)], capture_output=True, text=True).stdout
    lines = []
    for ln in out.splitlines():
        if ":\t" in ln:
            parts = ln.strip().split("\t")
            if len(parts) >= 3:
                lines.append(f"{parts[1].strip():26s} {parts[2].strip()}")
    return lines


def one(job: tuple[str, str, str]) -> dict:
    stem, src, compiler = job
    tag = Path(src).stem.partition("__")[2]
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    unit = f"{MOD}:{stem}"
    try:
        out = prepare_candidate(unit, src, compiler, list(BASE_FLAGS))
    except Exception as exc:  # noqa: BLE001
        return {"stem": stem, "built": False, "err": f"{type(exc).__name__}: {exc}"[:300]}
    if not out.get("built"):
        return {"stem": stem, "built": False,
                "err": (out.get("error") or "").strip().splitlines()[-1][:200]}
    a = M.section_bytes(Path(out["retail"]))
    b = M.section_bytes(Path(out["obj"]))
    diff = [k for k in sorted(set(a) | set(b)) if a.get(k) != b.get(k)]
    ra = a.get(".text", b"")
    rb = b.get(".text", b"")
    n = max(len(ra), len(rb)) // 4
    bad = [i for i in range(n) if ra[i * 4:i * 4 + 4] != rb[i * 4:i * 4 + 4]]
    return {"stem": stem, "tag": tag, "src": src, "built": True, "green": not diff,
            "pct": out["score"].get("pct"), "reloc": out["score"].get("reloc_equal"),
            "sections": diff, "nbad": len(bad), "nwords": n, "bad": bad[:40],
            "obj": out["obj"], "retail": out["retail"], "compiler": out["compiler"],
            "flags": out["flags"]}


def show_diff(r: dict, window: int = 2) -> None:
    a = disasm(Path(r["retail"]))
    b = disasm(Path(r["obj"]))
    bad = set(r["bad"])
    runs: list[list[int]] = []
    for i in r["bad"]:
        if runs and i - runs[-1][-1] <= 4:
            runs[-1].append(i)
        else:
            runs.append([i])
    for run in runs:
        lo = max(0, run[0] - window)
        hi = min(r["nwords"], run[-1] + 1 + window)
        print(f"    --- {r['stem']} words {lo}..{hi - 1}")
        for i in range(lo, hi):
            mark = "!!" if i in bad else "  "
            ra_i = a[i] if i < len(a) else ""
            rb_i = b[i] if i < len(b) else ""
            print(f"    {mark}{i:4d} R {ra_i:50s} | C {rb_i}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("dir")
    ap.add_argument("--unit", nargs="*")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--diff", action="store_true")
    ap.add_argument("--outer", action="store_true",
                    help="accept stages in subdirectories (one per variant)")
    ap.add_argument("--manifest", default="/var/tmp/w_m8b/b/green.json")
    args = ap.parse_args(argv)
    os.environ["SFA_NO_RECORD"] = "1"
    # prepare_candidate stages each object in tempfile.mkdtemp(); leaving that on the
    # 16 GB tmpfs filled /tmp with 260k lane dirs and every later compile failed with
    # ENOSPC. Stage on the big disk instead.
    os.environ.setdefault("TMPDIR", "/var/tmp/w_m8b/tmp")
    d = Path(args.dir)
    srcs = sorted(d.glob("**/*.c" if args.outer else "*.c"))
    jobs = []
    for p in srcs:
        stem, _, tag = p.stem.partition("__")
        if args.unit and stem not in set(args.unit):
            continue
        if not (ROOT / "build" / "GF7E01" / MOD / "obj" / f"{stem}.o").is_file():
            print(f"  skip {stem}: not in {MOD}")
            continue
        jobs.append((stem, str(p), args.compiler))
    if not jobs:
        print("nothing to score")
        return 0
    green, red = [], []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for r in pool.map(one, jobs, chunksize=1):
            if r.get("green"):
                green.append(r)
                print(f"  GREEN {r['stem']} [{r.get('tag','')}] {r['pct']:.2f} {r['compiler']}")
                Path("/var/tmp/w_m8b/b/winners").mkdir(parents=True, exist_ok=True)
            elif r.get("built"):
                red.append(r)
                print(f"  red   {r['stem']:14s} [{r.get('tag',''):8s}] {r['pct']:6.2f} bad={r['nbad']:3d}/{r['nwords']:3d}"
                      f" reloc={r['reloc']} sec={r['sections']}")
                if args.diff and args.unit and r["nbad"] <= 40:
                    show_diff(r)
            else:
                print(f"  XXX   {r['stem']:14s} {r['err']}")
    man = [{"unit": f"{MOD}:{r['stem']}", "src": r["obj"].replace(".o", "")} for r in []]
    old = []
    mp = Path(args.manifest)
    if mp.is_file():
        old = json.loads(mp.read_text())
    keep = [e for e in old if e["unit"].split(":")[1] not in {r["stem"] for r in green}]
    entries = [{"unit": f"{MOD}:{r['stem']}", "src": r["src"],
                "compiler": r["compiler"], "flags": list(BASE_FLAGS)} for r in green]
    mp.write_text(json.dumps(keep + entries, indent=1) + "\n")
    print(f"{len(green)} green of {len(jobs)}; manifest {mp} ({len(keep + entries)} entries)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
