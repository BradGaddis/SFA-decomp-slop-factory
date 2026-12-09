#!/usr/bin/env python3
"""Ask the RUNNING game what a function actually receives.

WHY THIS EXISTS
---------------
Some residuals cannot be settled by reading bytes. A body can be one instruction from retail
because we guessed the wrong interface: an argument is a pointer to a struct where retail
passes a pointer to its first field, a flag is a bitfield, a local is spilled where retail kept
it in a register. The bytes say "addi r4,r31,0" and the source says "mr r4,r31"; no permutation
of our declarations changes that, because the difference is what the program passes, not how it
colours registers.

Dolphin's GDB stub answers the question directly: break at the function, read the registers,
dump the memory they point at. `dolphin-debugger-mcp` (vendored under
tools/third_party/dolphin_debugger_mcp) supplies the RSP client and the symbol map; this is the
project's thin CLI over it, with GF7E01 addresses (config/GF7E01/symbols.txt are live RAM
addresses because the build byte-matches retail).

    python3 tools/dolphin_probe.py --boot --break fn_801D11A8 --mem r3:64 --regs
    python3 tools/dolphin_probe.py --break fn_800AF724      # against an already-booted stub

One client per boot: the stub tears down when the client disconnects, so --boot is the normal
mode (it starts Dolphin, connects, acts, and leaves the emulator halted for inspection).

It never writes memory and never installs anything.
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "third_party" / "dolphin_debugger_mcp"))

import rsp as R  # noqa: E402
import symbols as S  # noqa: E402


def fmt_words(data: bytes, base: int) -> list[str]:
    out = []
    for i in range(0, len(data) - 3, 4):
        w = int.from_bytes(data[i:i + 4], "big")
        asc = "".join(chr(b) if 32 <= b < 127 else "." for b in data[i:i + 4])
        out.append(f"{base + i:#010x}  {w:#010x}  {asc!r}")
    return out


def addr_of(syms: S.SymbolDB, token: str) -> int | None:
    t = token.strip()
    if t.lower().startswith("0x"):
        return int(t, 16)
    if t.isdigit():
        return int(t)
    try:
        return syms.addr_of(t)
    except Exception:  # noqa: BLE001
        return None


def describe(syms: S.SymbolDB, value: int) -> str:
    try:
        got = syms.resolve(value)
    except Exception:  # noqa: BLE001
        return f"{value:#010x}"
    if isinstance(got, dict):
        return got.get("text") or got.get("symbol") or f"{value:#010x}"
    return str(got or f"{value:#010x}")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--port", type=int, default=2159)
    ap.add_argument("--boot", action="store_true",
                    help="start Dolphin with the stub before connecting")
    ap.add_argument("--break", dest="bp", action="append", default=[],
                    help="symbol or address to break at (repeatable)")
    ap.add_argument("--mem", action="append", default=[],
                    help="SPEC like r3:64 or 0x803839C0:32 - dump memory at connect/stop")
    ap.add_argument("--regs", action="store_true")
    ap.add_argument("--wait", type=float, default=30.0)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)

    if a.boot:
        cmd = [sys.executable, str(ROOT / "tools" / "dolphin_stub.py"),
               "--port", str(a.port), "--wait", str(a.wait)]
        got = subprocess.run(cmd, capture_output=True, text=True)
        if got.returncode != 0:
            print(got.stdout + got.stderr, file=sys.stderr)
            return 1
        print(got.stdout.strip())

    syms = S.SymbolDB()
    client = R.RSPClient(a.host, a.port, timeout=max(5.0, a.wait))
    out: dict = {"unit": None, "registers": {}, "memory": {}, "breaks": []}
    try:
        client.connect()
        state = client.halt()
        out["halt"] = state
        for spec in a.bp:
            addr = addr_of(syms, spec)
            if addr is None:
                out["breaks"].append({"bp": spec, "error": "unknown symbol"})
                continue
            client.add_breakpoint(addr)
            out["breaks"].append({"bp": spec, "addr": f"{addr:#010x}"})
        if out["breaks"] and all("addr" in b for b in out["breaks"]):
            time.sleep(1.0)
            reason = client.wait_stop(timeout=a.wait)
            out["stop"] = reason
        gprs = client.read_gprs()
        pc, lr = gprs.get("pc"), gprs.get("lr")
        out["registers"] = {k: f"{v:#010x}" for k, v in gprs.items()}
        out["pc_at"] = describe(syms, pc)
        out["lr_at"] = describe(syms, lr)
        for spec in a.mem:
            reg, _, size = spec.partition(":")
            length = int(size or "64", 0)
            addr = addr_of(syms, reg)
            if addr is None:
                out["memory"][spec] = "unknown address"
                continue
            data = client.read_memory(addr, length)
            out["memory"][spec] = fmt_words(data, addr)
    except Exception as exc:  # noqa: BLE001 - report, do not pretend
        out["error"] = f"{type(exc).__name__}: {exc}"
    finally:
        client.close()
    if a.json:
        print(json.dumps(out, indent=1))
    else:
        for k in ("halt", "pc_at", "lr_at", "stop", "error"):
            if out.get(k):
                print(f"{k}: {out[k]}")
        if out.get("registers") and a.regs:
            print("registers:", " ".join(f"{k}={v}" for k, v in out["registers"].items()
                                         if k in ("r3", "r4", "r5", "r6", "r7", "pc", "lr")))
        for spec, lines in (out.get("memory") or {}).items():
            print(f"memory {spec}:")
            for line in (lines if isinstance(lines, list) else [str(lines)]):
                print("  " + line)
        for b in out.get("breaks") or []:
            print("break:", json.dumps(b))
    return 0 if "error" not in out else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
