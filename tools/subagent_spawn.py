#!/usr/bin/env python3
"""Spawn/resume a decomp sub-subagent through the opencode CLI.

Usage:
  subagent_spawn.py --key g3a --prompt-file P.json [--session SES] [--agent bob-the-builder]

Prompt file is JSON: {"title": str, "prompt": str}. The child runs in the background;
its transcript is written to scratch/work/<workkey>/logs/<key>.log.
"""
import argparse
import json
import os
import subprocess
import sys
import time

ROOT = "/var/home/brad/Projects/starfox-decomp-v5"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--key", required=True)
    ap.add_argument("--prompt-file", required=True)
    ap.add_argument("--session")
    ap.add_argument("--agent", default="bob-the-builder")
    ap.add_argument("--model", default=None)
    ap.add_argument("--logdir", default="scratch/work/w2_laneC/g3/logs")
    args = ap.parse_args()

    with open(args.prompt_file) as fh:
        spec = json.load(fh)
    prompt = spec["prompt"]
    title = spec.get("title", args.key)

    os.makedirs(os.path.join(ROOT, args.logdir), exist_ok=True)
    log = os.path.join(ROOT, args.logdir, args.key + ".log")
    cmd = [
        "opencode", "run",
        "--agent", args.agent,
        "--auto",
        "--title", title,
        "--print-logs",
        prompt,
    ]
    if args.session:
        cmd[2:2] = ["--session", args.session]
    if args.model:
        cmd[2:2] = ["--model", args.model]
    env = dict(os.environ)
    env.setdefault("OPENCODE_SESSION_ID", "")
    with open(log, "ab") as out:
        out.write(("\n===== spawn %s at %s session=%s =====\n" % (
            args.key, time.strftime("%Y-%m-%d %H:%M:%S"), args.session)).encode())
        out.flush()
        p = subprocess.Popen(cmd, cwd=ROOT, stdout=out, stderr=subprocess.STDOUT,
                             stdin=subprocess.DEVNULL, env=env,
                             start_new_session=True)
    print(json.dumps({"key": args.key, "pid": p.pid, "log": log}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
