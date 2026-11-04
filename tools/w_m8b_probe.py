#!/usr/bin/env python3
"""Score candidate sources across the compiler matrix and keep the best recipe.

The per-unit compiler is not guessed: matched units in this module are registered against
GC/1.0 .. GC/3.0a3 (fn_11_4210 GC/2.0, fn_11_4DA0 GC/2.6, most GC/1.3), so the recipe is a
property of the original translation unit and must be searched per unit. One compile per
(compiler, flagset) is ~1 s, so a full matrix on a batch is cheaper than a wrong guess.

    python3 tools/w_m8b_probe.py /var/tmp/w_m8b/b/u --jobs 3
    python3 tools/w_m8b_probe.py /var/tmp/w_m8b/b/v --unit fn_11_4028 --diff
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
COMPILERS = ["GC/1.3", "GC/1.0", "GC/2.0", "GC/2.6", "GC/1.1p1", "GC/1.2.5n",
             "GC/1.3.2", "GC/3.0a3"]
FLAGSETS = [["-O4,p", "-sdata", "0", "-sdata2", "0"],
            ["-O3,p", "-sdata", "0", "-sdata2", "0"]]
WIDE = [["-O4,p", "-sdata", "0", "-sdata2", "0"],
        ["-O4,p", "-sdata", "0", "-sdata2", "0", "-opt", "nocse"],
        ["-O4,p", "-sdata", "0", "-sdata2", "0", "-opt", "nopropagation"],
        ["-O4,p", "-sdata", "0", "-sdata2", "0", "-schedule", "off"],
        ["-O3,p", "-sdata", "0", "-sdata2", "0"],
        ["-O2,p", "-sdata", "0", "-sdata2", "0"],
        ["-O1,p", "-sdata", "0", "-sdata2", "0"],
        ["-O4,p"], ["-O3,p"], ["-O2,p"],
        ["-O4,p", "-sdata2", "0"], ["-O4,p", "-sdata", "0"]]


def score_one(stem: str, src: str, compiler: str, flags: list[str]) -> dict:
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    unit = f"{MOD}:{stem}"
    try:
        out = prepare_candidate(unit, src, compiler, list(flags))
    except Exception as exc:  # noqa: BLE001
        return {"built": False, "err": f"{type(exc).__name__}: {exc}"[:200]}
    if not out.get("built"):
        return {"built": False,
                "err": (out.get("error") or "").strip().splitlines()[-1][:200]}
    a = M.section_bytes(Path(out["retail"]))
    b = M.section_bytes(Path(out["obj"]))
    diff = [k for k in sorted(set(a) | set(b)) if a.get(k) != b.get(k)]
    ra = a.get(".text", b"")
    rb = b.get(".text", b"")
    n = max(len(ra), len(rb)) // 4
    bad = [i for i in range(n) if ra[i * 4:i * 4 + 4] != rb[i * 4:i * 4 + 4]]
    return {"built": True, "green": not diff, "pct": out["score"].get("pct"),
            "reloc": out["score"].get("reloc_equal"), "sections": diff,
            "nbad": len(bad), "nwords": n, "bad": bad[:60], "obj": out["obj"],
            "retail": out["retail"], "compiler": compiler, "flags": list(flags),
            "src": src}


QUICK = False


def one(job: tuple[str, str, str]) -> dict:
    stem, src, tag = job
    best = None
    for comp in COMPILERS:
        for fs in (FLAGSETS[:1] if QUICK else WIDE):
            r = score_one(stem, src, comp, fs)
            if not r.get("built"):
                if best is None:
                    best = {"stem": stem, "tag": tag, "src": src, "built": False,
                            "err": r.get("err")}
                continue
            r.update(stem=stem, tag=tag, src=src)
            if best is None or not best.get("built") or r["nbad"] < best["nbad"]:
                best = r
            if r["green"]:
                return r
    return best or {"stem": stem, "tag": tag, "src": src, "built": False, "err": "?"}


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


def show_diff(r: dict, window: int = 2) -> None:
    a = disasm(Path(r["retail"]))
    b = disasm(Path(r["obj"]))
    bad = set(r["bad"])
    runs: list[list[int]] = []
    for i in r["bad"]:
        if runs and i - runs[-1][-1] <= 5:
            runs[-1].append(i)
        else:
            runs.append([i])
    for run in runs[:6]:
        lo = max(0, run[0] - window)
        hi = min(r["nwords"], run[-1] + 1 + window)
        print(f"    --- {r['stem']} [{r['tag']}] words {lo}..{hi - 1}")
        for i in range(lo, hi):
            mark = "!!" if i in bad else "  "
            ra_i = a[i] if i < len(a) else ""
            rb_i = b[i] if i < len(b) else ""
            print(f"    {mark}{i:4d} R {ra_i:50s} | C {rb_i}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("dir")
    ap.add_argument("--unit", nargs="*")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--diff", action="store_true")
    ap.add_argument("--manifest", default="/var/tmp/w_m8b/b/green.json")
    ap.add_argument("--show", type=int, default=12)
    ap.add_argument("--quick", action="store_true", help="only -O4,p")
    args = ap.parse_args(argv)
    os.environ["SFA_NO_RECORD"] = "1"
    # prepare_candidate stages each object in tempfile.mkdtemp(); leaving that on the
    # 16 GB tmpfs filled /tmp with 260k lane dirs and every later compile failed with
    # ENOSPC. Stage on the big disk instead.
    os.environ.setdefault("TMPDIR", "/var/tmp/w_m8b/tmp")
    global QUICK
    QUICK = args.quick
    srcs = sorted(Path(args.dir).glob("*.c"))
    jobs = []
    for p in srcs:
        stem, _, tag = p.stem.partition("__")
        if args.unit and stem not in set(args.unit):
            continue
        if not (ROOT / "build" / "GF7E01" / MOD / "obj" / f"{stem}.o").is_file():
            print(f"  skip {stem}: not in {MOD}")
            continue
        jobs.append((stem, str(p), tag))
    if not jobs:
        print("nothing to score")
        return 0
    green, red = [], []
    with ProcessPoolExecutor(max_workers=args.jobs) as pool:
        for r in pool.map(one, jobs, chunksize=1):
            if r.get("green"):
                green.append(r)
                print(f"  GREEN {r['stem']:14s} [{r['tag']:8s}] {r['compiler']:9s} "
                      f"{' '.join(r['flags'])}")
            elif r.get("built"):
                red.append(r)
                print(f"  red   {r['stem']:14s} [{r['tag']:8s}] {r['pct']:6.2f} "
                      f"bad={r['nbad']:3d}/{r['nwords']:3d} reloc={r['reloc']} "
                      f"{r['compiler']:9s} sec={r['sections']}")
            else:
                print(f"  XXX   {r['stem']:14s} [{r['tag']:8s}] {r['err']}")
    red.sort(key=lambda r: r["nbad"])
    if args.diff:
        for r in red[:args.show]:
            show_diff(r)
    mp = Path(args.manifest)
    old = json.loads(mp.read_text()) if mp.is_file() else []
    done = {r["stem"] for r in green}
    keep = [e for e in old if e["unit"].split(":")[1] not in done]
    entries = [{"unit": f"{MOD}:{r['stem']}", "src": r["src"],
                "compiler": r["compiler"], "flags": r["flags"]} for r in green]
    mp.write_text(json.dumps(keep + entries, indent=1) + "\n")
    print(f"{len(green)} green of {len(jobs)}; manifest {mp} ({len(keep + entries)})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
