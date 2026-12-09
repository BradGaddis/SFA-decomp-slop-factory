#!/usr/bin/env python3
"""Start Dolphin with the GDB stub enabled, on a throwaway user directory.

WHY THIS EXISTS
---------------
`dolphin-debugger-mcp` (vendored under tools/third_party/dolphin_debugger_mcp) drives
Dolphin's GDB stub, but the stub is only enabled by `[General] GDBPort` in Dolphin.ini, and
Dolphin rewrites that file on exit - editing the real user config is both fragile and rude to
whatever else the machine runs. A dedicated `-u <dir>` gives us:

  * `[General] GDBPort = <port>` (the key is under General; under Core it is silently ignored),
  * `[Interface] DebugModeEnabled = True`,
  * no interference with the normal Dolphin profile.

The stub FREEZES the CPU at boot until a client connects, so "ready" means the port accepts a
TCP connection - which this script checks, then closes. That connect/close consumes the stub's
single client slot, so the next real client needs a fresh boot; callers should treat the
listener check as part of startup, before the probe connects.

    python3 tools/dolphin_stub.py --port 2159            # boot the game, stub listening
    python3 tools/dolphin_stub.py --port 2159 --check    # just report whether it listens

Never probes with nc/telnet (same reason); it uses a plain socket and closes immediately.
"""
from __future__ import annotations

import argparse
import os
import shutil
import socket
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_GAME = ROOT / "Star Fox - Assault (USA).rvz"
USER_DIR = ROOT / "build" / "scratch" / "dolphin-user"


def write_config(user_dir: Path, port: int) -> None:
    cfg = user_dir / "Config"
    cfg.mkdir(parents=True, exist_ok=True)
    ini = cfg / "Dolphin.ini"
    text = ""
    if ini.is_file():
        text = ini.read_text()
    # Keep any existing keys, replace only what we own. Dolphin is not running against this
    # directory while we write it, so no clobber race.
    lines = [ln for ln in text.splitlines()
             if not ln.strip().startswith(("GDBPort", "DebugModeEnabled"))]
    def section(name: str) -> None:
        nonlocal lines
        if f"[{name}]" not in lines:
            lines += ["", f"[{name}]"]
    out = []
    added_general = added_interface = False
    for ln in lines:
        out.append(ln)
        if ln.strip() == "[General]" and not added_general:
            out.append(f"GDBPort = {port}")
            added_general = True
        if ln.strip() == "[Interface]" and not added_interface:
            out.append("DebugModeEnabled = True")
            added_interface = True
    if not added_general:
        out += ["", "[General]", f"GDBPort = {port}"]
    if not added_interface:
        out += ["", "[Interface]", "DebugModeEnabled = True"]
    ini.write_text("\n".join(out) + "\n")


def listening(host: str, port: int, timeout: float = 0.5) -> bool:
    """Is something LISTENING on the port, WITHOUT connecting.

    Dolphin's stub accepts exactly one client per boot and tears itself down when that client
    disconnects, so a `create_connection()` probe consumes the slot and kills the stub before
    the real client can attach. Read the kernel's socket table instead (state 0A = LISTEN).
    """
    want = f"{port:04X}"
    for path in ("/proc/net/tcp", "/proc/net/tcp6"):
        try:
            lines = Path(path).read_text().splitlines()[1:]
        except OSError:
            continue
        for line in lines:
            parts = line.split()
            if len(parts) < 4:
                continue
            local, state = parts[1], parts[3]
            if state == "0A" and local.rsplit(":", 1)[-1].upper() == want:
                return True
    return False


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", type=int, default=int(os.environ.get("DOLPHIN_GDB_PORT", "2159")))
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--game", default=str(DEFAULT_GAME))
    ap.add_argument("--user-dir", default=str(USER_DIR))
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--kill", action="store_true",
                    help="stop the emulator started against --user-dir (a boot that parked on "
                         "a dialog leaves a process that holds the port)")
    ap.add_argument("--wait", type=float, default=30.0)
    ap.add_argument("--headless", action="store_true", default=True)
    a = ap.parse_args(argv)
    game = Path(a.game)
    if a.kill:
        user = str(Path(a.user_dir))
        got = subprocess.run(["pgrep", "-f", user], capture_output=True, text=True)
        pids = [p for p in got.stdout.split() if p.isdigit()]
        for pid in pids:
            try:
                exe = os.readlink(f"/proc/{pid}/exe")
            except OSError:
                continue
            if "dolphin" in exe.lower():
                subprocess.run(["kill", "-9", pid], capture_output=True)
        print(f"dolphin_stub: stopped {len(pids)} process(es) for {user}")
        return 0
    if a.check:
        ok = listening(a.host, a.port)
        print(f"stub {'listening' if ok else 'not listening'} on {a.host}:{a.port}")
        return 0 if ok else 1
    if not game.is_file():
        print(f"dolphin_stub: game not found: {game}", file=sys.stderr)
        return 2
    # `dolphin` on PATH is KDE's file manager on Fedora; the emulator is `dolphin-emu` or the
    # Flatpak org.DolphinEmu.dolphin-emu.
    exe = shutil.which("dolphin-emu")
    launcher: list[str] = []
    if not exe:
        flatpak = shutil.which("flatpak")
        if flatpak and subprocess.run(
                [flatpak, "info", "org.DolphinEmu.dolphin-emu"],
                capture_output=True).returncode == 0:
            launcher = [flatpak, "run", "--filesystem=host", "org.DolphinEmu.dolphin-emu"]
            exe = flatpak
        else:
            print("dolphin_stub: dolphin-emu is not installed (rpm dolphin-emu or flatpak "
                  "org.DolphinEmu.dolphin-emu)", file=sys.stderr)
            return 2
    user_dir = Path(a.user_dir)
    user_dir.mkdir(parents=True, exist_ok=True)
    write_config(user_dir, a.port)
    cmd = launcher + [exe] if launcher else []
    # No `-b`: batch mode makes Dolphin try to exit when the stub freezes the CPU at boot, and
    # the shutdown path puts a modal "Cancel emulation" dialog on screen that never resolves.
    # A normal window that boots the game and freezes in __start is exactly what the stub wants.
    cmd = (launcher if launcher else [exe]) + ["-u", str(user_dir), "-e", str(game)]
    log = ROOT / "build" / "scratch" / "dolphin_stub.log"
    log.parent.mkdir(parents=True, exist_ok=True)
    sink = log.open("w")
    proc = subprocess.Popen(cmd, stdout=sink, stderr=subprocess.STDOUT,
                            start_new_session=True)
    end = time.time() + a.wait
    while time.time() < end:
        if proc.poll() is not None:
            print(f"dolphin_stub: dolphin exited rc={proc.returncode}; see {log}",
                  file=sys.stderr)
            return 3
        if listening(a.host, a.port):
            print(f"dolphin_stub: pid {proc.pid}, stub listening on {a.host}:{a.port}")
            return 0
        time.sleep(0.5)
    print(f"dolphin_stub: no listener after {a.wait}s; see {log}", file=sys.stderr)
    return 4


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
