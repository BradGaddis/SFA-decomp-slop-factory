#!/usr/bin/env python3
"""Score every installed source against its retail object.

The hash gate proves the *linked image* matches, which is not the same thing as every source being
a faithful reconstruction: a source that adds a section retail does not have, or defines symbols
that belong to another unit, can still link to the right bytes (or fail to link at all) while being
a wrong reconstruction. This audits the tree the way `install_units` scores a unit — same compiler,
same flags, same post steps — and reports anything that is not exactly 100%.

    python3 tools/audit_tree.py                # every source
    python3 tools/audit_tree.py --module m4
    python3 tools/audit_tree.py --unit main:fn_8014F628
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

CONF = ROOT / "config" / "GF7E01"
OUT = ROOT / "build" / "scratch" / "audit"

# The post steps every unit's build chain runs. `--skip` removes one so a lane can
# measure what that step alone contributes instead of guessing from a green tree.
CHAIN = ("link_alias.py", "reloc_offset_alias.py", "autopost.py")
SKIP: set[str] = set()


def load(name: str) -> dict:
    try:
        return json.loads((CONF / name).read_text())
    except Exception:
        return {}


def entries(module: str) -> list[tuple[str, str, Path]]:
    base = ROOT / "src" / "GF7E01"
    out: list[tuple[str, str, Path]] = []
    if module in ("", "main"):
        for f in sorted(base.glob("*.c")) + sorted(base.glob("*.cp")):
            out.append(("main", f.stem, f))
    if not module or module not in ("", "main"):
        mods = [module] if module else [d.name for d in base.iterdir() if d.is_dir()]
        for mod in mods:
            d = base / mod
            if not d.is_dir():
                continue
            for f in sorted(d.glob("*.c")) + sorted(d.glob("*.cp")):
                out.append((mod, f.stem, f))
    return out


def check(item, mw, flags, post) -> dict:
    module, stem, path = item
    compiler = mw.get(stem) or mw.get(f"{module}:{stem}") or "GC/2.6"
    opts = list(flags.get(stem) or flags.get(f"{module}:{stem}") or ["-O4,p"])
    obj = OUT / f"{module}__{stem}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(path, obj, compiler, opts)
    if not ok:
        return {"unit": stem, "module": module, "ok": False, "why": "does not compile"}
    post_cmd = post.get(f"{module}:{stem}") or post.get(stem)
    if post_cmd:
        cmd = post_cmd.replace("$python", sys.executable)
        for prefix in (f"build/GF7E01/src/", f"build/GF7E01/{module}/src/"):
            cmd = cmd.replace(f"{prefix}{stem}.o", str(obj))
        subprocess.run(cmd, shell=True, capture_output=True, cwd=ROOT, check=False)
    # install_units.verify always runs the build's own chain (link_alias, then
    # reloc_offset_alias, then autopost); an audit that skips it reports a relocation
    # difference the build would have fixed — the split's names for the SDK's own helpers,
    # a reference to `label+4` where retail names the label at that address, and the
    # private jump table / pool constant retargets. Same chain, same verdict.
    retail = M.unit_paths(module, stem)["retail"]
    for tool in CHAIN:
        if tool in SKIP:
            continue
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, cwd=ROOT, check=False)
    r = M.score(module, stem, obj)
    good = bool(r.get("ok")) and bool(r.get("reloc_equal")) and not r.get("extra_sections")
    return {"unit": stem, "module": module, "ok": good, "pct": r.get("pct"),
            "sections": r.get("sections"), "extra": r.get("extra_sections"),
            "reloc_equal": r.get("reloc_equal")}


def check_post_paths(item, post) -> list[str]:
    """A registered post step must operate on the unit's own object.

    A command left over from a renamed unit (``.../fn_8013ED84.o`` for unit
    DVDCancelAsync) still runs successfully as long as that stale object is lying in
    build/, so the real object is never patched and no score changes - the linked
    image is the only thing that notices. Fail here instead.
    """
    module, stem, _path = item
    cmd = post.get(f"{module}:{stem}") or post.get(stem)
    if not cmd:
        return []
    expected = f"build/GF7E01/src/{stem}.o"
    if module != "main":
        expected = f"build/GF7E01/{module}/src/{stem}.o"
    seen = re.findall(r"build/GF7E01/(?:[\w]+/)?src/[\w.]+\.o", cmd)
    return [f"post step names {p}, expected {expected}" for p in seen if p != expected]


def install_in_progress() -> bool:
    """True while another process holds the install lock.

    An install stages sources and removes them again on rollback, so an audit run concurrently with
    one measures a half-staged tree and reports units "does not compile" that do not exist. That
    happened: 33 phantom failures in one pass.
    """
    import fcntl

    lock_path = ROOT / "build" / "scratch" / "install.lock"
    if not lock_path.is_file():
        return False
    with open(lock_path, "a+") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            return True
        fcntl.flock(lock, fcntl.LOCK_UN)
    return False


def main(argv: list[str]) -> int:
    if install_in_progress():
        print("an install is in progress; an audit now would measure a half-staged tree",
              file=sys.stderr)
        return 3
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="")
    ap.add_argument("--unit", default="")
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--skip", action="append", default=[], metavar="TOOL",
                    help="skip one post step (repeatable) to measure its contribution")
    args = ap.parse_args(argv)
    for name in args.skip:
        if name not in CHAIN:
            ap.error(f"--skip {name}: not one of {', '.join(CHAIN)}")
        SKIP.add(name)
    mw, flags, post = load("unit_mw.json"), load("unit_flags.json"), load("unit_post.json")
    work = entries(args.module)
    if args.unit:
        mod, _, stem = args.unit.rpartition(":")
        work = [w for w in work if w[1] == (stem or args.unit)]
    if args.limit:
        work = work[: args.limit]
    print(f"auditing {len(work)} source(s)", file=sys.stderr)
    results = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = [pool.submit(check, w, mw, flags, post) for w in work]
        for f in futures:
            results.append(f.result())
    for w in work:
        for why in check_post_paths(w, post):
            results.append({"unit": w[1], "module": w[0], "ok": False, "why": why})
    bad = [r for r in results if not r["ok"]]
    for r in sorted(bad, key=lambda r: r["unit"]):
        detail = r.get("why") or (f"{r.get('pct')}% extra={r.get('extra')} "
                                 f"relocs={r.get('reloc_equal')} secs={r.get('sections')}")
        print(f"BAD {r['module']}:{r['unit']}  {detail}")
    print(json.dumps({"audited": len(results), "bad": len(bad)}, indent=1))
    return 0 if not bad else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
