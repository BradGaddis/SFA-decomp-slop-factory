#!/usr/bin/env python3
"""Keep the install queue drained without an operator watching it.

`integrate.py --drain` installs one pass and exits. The project generates submissions faster than a
person restarts it, so work sits in `pending/` while nothing is running - which is exactly what
happened for most of a session. This supervisor runs passes back to back, and stops for one of two
reasons only:

  * nothing is left that is installable (a pass installs 0 and the queue's unmatched bytes stop
    falling), or
  * a pass fails hard (a gate/build failure that installs nothing twice in a row).

Every pass is a gated chunked drain, so a failure is bounded to a chunk and never discards earlier
work. State is written to the same status file the MCP `drain_status` tool reads.

    python3 tools/drain_loop.py --chunk 40 --max-passes 20
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
QUEUE = ROOT / "build" / "scratch" / "queue"


def queued_unmatched() -> tuple[int, int]:
    """(units, bytes) in pending/ that the database does not already call matched."""
    import sqlite3
    try:
        conn = sqlite3.connect(f"file:{ROOT / 'scratch/data/project.db'}?mode=ro", uri=True)
        matched = {(m, n) for m, n in conn.execute(
            "SELECT module, name FROM unit WHERE status='matched'")}
        size = {(m, n): b for m, n, b in conn.execute(
            "SELECT module, name, text_size FROM unit")}
    except sqlite3.Error:
        return (0, 0)
    seen: set[tuple[str, str]] = set()
    for path in QUEUE.glob("pending/*.json"):
        try:
            entries = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        for e in entries:
            unit = e.get("unit", "")
            module, _, name = unit.rpartition(":")
            if not name:
                module, name = e.get("module", "main"), unit
            key = (module or "main", name)
            if key not in matched:
                seen.add(key)
    return (len(seen), sum(size.get(k, 0) for k in seen))


def run_pass(chunk: int) -> tuple[int, str]:
    """One gated drain. Returns (units installed, the last chunk line)."""
    before = queued_unmatched()[0]
    # Streamed, not captured. A pass that buffers its output is the exact quiet failure this
    # project forbids: the supervisor says "pass 1" and then nothing for twenty minutes, and there
    # is no way to tell a slow bisect from a hang or a stuck build. The integrator's own lines go
    # straight to the supervisor's stdout and to a per-pass log.
    log = QUEUE / f"loop-pass-{time.strftime('%H%M%S')}.log"
    lines: list[str] = []
    with open(log, "w") as fh, subprocess.Popen(
            [sys.executable, "tools/integrate.py", "--drain", "--chunk", str(chunk),
             "--gate-each"],
            cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
            bufsize=1) as proc:
        assert proc.stdout is not None
        for line in proc.stdout:
            fh.write(line)
            fh.flush()
            lines.append(line.rstrip("\n"))
            if line.startswith(("--- chunk", "drain:", "installing ")) or "FAILED" in line:
                print("  " + line.rstrip("\n")[:110], flush=True)
        proc.wait()
    out = "\n".join(lines)
    installed = 0
    last = ""
    for line in out.splitlines():
        if line.startswith("--- chunk"):
            last = line.strip()
            try:
                installed += int(line.split("installed=")[1].split()[0])
            except (IndexError, ValueError):
                pass
        elif line.startswith("  installed ") and "unit(s)" not in line:
            installed += 1
    after = queued_unmatched()[0]
    return (before - after if after < before else 0, last or out.strip().splitlines()[-1][:120])


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--chunk", type=int, default=40)
    ap.add_argument("--max-passes", type=int, default=20)
    ap.add_argument("--pause", type=int, default=5)
    a = ap.parse_args(argv)
    idle = 0
    for n in range(1, a.max_passes + 1):
        units, b = queued_unmatched()
        print(f"pass {n}: {units} unmatched unit(s) / {b} B queued", flush=True)
        if units == 0:
            print("nothing installable left in the queue", flush=True)
            return 0
        installed, last = run_pass(a.chunk)
        after_units, after_bytes = queued_unmatched()
        print(f"pass {n}: installed {installed} unit(s); queue now "
              f"{after_units} unit(s) / {after_bytes} B  [{last}]", flush=True)
        # A pass works from the manifest set it sees at its start; work submitted while it runs is
        # picked up by the NEXT pass, which is why this loops. So an idle pass is only a reason to
        # stop when the queue did not grow: two idle passes while a wave keeps submitting would
        # otherwise quit with fresh work sitting in pending/.
        if installed == 0 and after_units <= units:
            idle += 1
        else:
            idle = 0
        if idle >= 2:
            print("two passes installed nothing and the queue did not grow: stopping so the "
                  "operator can look", flush=True)
            return 1
        time.sleep(a.pause)
    print(f"reached {a.max_passes} pass(es); rerun to continue", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
