#!/usr/bin/env python3
"""Drain the pending queue the way the project needs: measure each entry both ways, then install.

Two defects cost real units this session and both are queue-shaped:

  * a registered post step that no longer fits its source silently degrades a byte-exact
    candidate - four m8 units measured 20-54 % with their post and are `sections match
    (100.00 %)` without it, and the installer reports the post-applied score, so it dropped
    them as if the body were wrong;
  * an entry with no `compiler`/`flags` is recompiled at the installer's default instead of
    the recipe the wave measured, and then fails for a reason the wave never saw.

So this collects every unmatched queued entry, scores it with its registered post and without,
keeps whichever passes the four-fact bar, and hands the survivors to `install_units` in one
manifest. Everything it cannot make pass is reported with the reason, and the units the deny
list already covers are skipped instead of retried.

    python3 tools/drain_pending.py --check          # measure and report, install nothing
    python3 tools/drain_pending.py --apply          # measure, then install_units --apply
    python3 tools/drain_pending.py --apply --jobs 2
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from install_lock import wait_for_install  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
QUEUE = ROOT / "build" / "scratch" / "queue" / "pending"
PROJ = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"
DENY = CONF / "unit_deny.json"


def load(name: str) -> dict:
    p = CONF / name
    try:
        return json.loads(p.read_text())
    except (OSError, ValueError):
        return {}


def queue_entries() -> dict[tuple[str, str], dict]:
    con = sqlite3.connect(f"file:{PROJ}?mode=ro", uri=True)
    matched = {(m, n) for m, n in con.execute(
        "select module, name from unit where status='matched'")}
    known = {(m, n) for m, n in con.execute("select module, name from unit")}
    mw, fl = load("unit_mw.json"), load("unit_flags.json")
    deny = load("unit_deny.json")
    best: dict[tuple[str, str], dict] = {}
    for p in sorted(QUEUE.glob("*.json"), key=lambda x: (x.stat().st_mtime, x.name)):
        try:
            ents = json.loads(p.read_text())
        except (OSError, ValueError):
            continue
        if not isinstance(ents, list):
            continue
        for e in ents:
            if not isinstance(e, dict) or "unit" not in e:
                continue
            u = e["unit"]
            m, _, n = u.rpartition(":")
            if not n:
                m, n = e.get("module", "main"), u
            k = (m or "main", n)
            if k in matched or k not in known or n in deny:
                continue
            e = dict(e)
            e.setdefault("compiler", mw.get(f"{k[0]}:{k[1]}") or mw.get(k[1]) or "GC/2.6")
            e.setdefault("flags", fl.get(f"{k[0]}:{k[1]}") or fl.get(k[1]) or ["-O4,p"])
            best[k] = e
    return best


def measure(entry: dict, use_post: bool) -> tuple[bool, str]:
    src = Path(entry.get("src", ""))
    if not src.is_file():
        return False, "src missing"
    unit = entry["unit"]
    if ":" not in unit:
        unit = f"{entry.get('module', 'main')}:{unit}"
    cmd = [sys.executable, str(ROOT / "tools" / "unit_sections.py"), unit, str(src),
           "--compiler", entry["compiler"], "--flags=" + ",".join(entry["flags"])]
    post = entry.get("post")
    if use_post and post:
        cmd += ["--post", post]
    with wait_for_install():
        r = subprocess.run(cmd, capture_output=True, text=True, cwd=str(ROOT),
                           env=dict(os.environ, SFA_NO_RECORD="1"), timeout=900)
    out = ((r.stdout or "") + (r.stderr or "")).strip().splitlines()
    # The verdict is the exit status, not a phrase in the last line: a post or a concurrent
    # build can print after the verdict, and a phrase match on one line also hid the asm
    # allow-list refusal that unit_sections now reports as a failure.
    verdict = r.returncode == 0 and any("sections match" in line for line in out[-3:])
    why = out[-1] if out else ""
    if verdict:
        return True, why
    # A refusal has to carry the reason the *tool* exited non-zero, not just its last line: a
    # success line with a failing exit status means the two disagree and that is the defect.
    return False, f"rc={r.returncode} {why}"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--jobs", type=int, default=1)
    args = ap.parse_args(argv)

    entries = queue_entries()
    print(f"{len(entries)} queued entr(ies) still unmatched and not denied")
    ready, refused, post_repaired, post_registered_bad = [], [], [], []
    registered_post = load("unit_post.json")
    for entry in entries.values():
        stem = entry["unit"].rpartition(":")[2]
        has_manifest_post = bool(entry.get("post"))
        has_registered_post = bool(registered_post.get(stem)
                                    or registered_post.get(entry["unit"]))
        ok_post = measure(entry, True)[0] if has_manifest_post else False
        ok_plain, why = measure(entry, False) if not ok_post else (True, "ok")
        if ok_post:
            ready.append(entry)
        elif ok_plain and has_manifest_post:
            # The entry's own post is stale and dropping it is enough, because install_units
            # takes the manifest's post in preference to the registered one.
            fixed = dict(entry)
            fixed.pop("post", None)
            ready.append(fixed)
            post_repaired.append(entry["unit"])
        elif ok_plain and has_registered_post:
            # Dropping it is NOT enough here: the build reads config/unit_post.json, so even a
            # post-free manifest compiles with the stale chain and the hash gate fails. This is
            # an operator edit, not something a drain can fix.
            post_registered_bad.append(entry["unit"])
            refused.append((entry["unit"], "exact without its registered post - remove the "
                                          "entry from config/GF7E01/unit_post.json"))
        else:
            refused.append((entry["unit"], why))

    print(f"  installable {len(ready)}   refused {len(refused)}"
          + (f"   post-removed repairs {len(post_repaired)}" if post_repaired else ""))
    for u in post_repaired:
        print(f"    repaired by dropping the manifest post: {u}")
    for u in post_registered_bad:
        print(f"    NEEDS OPERATOR: {u} is exact without its registered post - edit "
              f"config/GF7E01/unit_post.json")
    for u, why in refused[:12]:
        print(f"    refused {u}: {why[:100]}")
    if not ready:
        return 0
    man = Path("/tmp/opencode/drain_pending.json")
    man.parent.mkdir(parents=True, exist_ok=True)
    man.write_text(json.dumps(ready, indent=1))
    if not args.apply:
        print(f"wrote {man} (--apply to install)")
        return 0
    tok = os.urandom(12).hex()
    (ROOT / "build" / "scratch" / "queue" / "token").write_text(tok)
    r = subprocess.run([sys.executable, str(ROOT / "tools" / "install_units.py"),
                        "--manifest", str(man), "--apply", "--token", tok,
                        "--wave", "drain_pending"], cwd=str(ROOT))
    return r.returncode


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
