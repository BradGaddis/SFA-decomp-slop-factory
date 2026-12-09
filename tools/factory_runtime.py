#!/usr/bin/env python3
"""Record what a function ACTUALLY receives, into the DB, for the factory to consult.

WHY THIS EXISTS
---------------
The closes this factory cannot reach are interface guesses: an argument is the address of a
struct's first field where we pass the pointer, a pointer is a format string in .rodata, a
buffer is on the stack. No permutation of our declarations settles that, because the bytes say
"addi r4,r31,0" and the source says "mr r4,r31" and both are the same value. The running game
does settle it: break at the entry, read r3..r6, dump the memory they point at.

`dolphin-debugger-mcp` holds the GDB session; in an interactive run the harness MCP owns the
stub and this CLI cannot also connect (Dolphin accepts ONE client per boot). Use this tool when
the stub is free - a batch run, or after disconnecting the MCP.

    python3 tools/factory_runtime.py --unit main:TRKInitializeSerialHandler
    python3 tools/factory_runtime.py --unit m4:fn_8_D61C --dump r3:64 --dump r4:64

It writes `unit_runtime` (unit, ts, hit, regs, r3_mem, r4_mem, note) and never installs,
never writes memory, never resumes into the game after the probe.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "third_party" / "dolphin_debugger_mcp"))

import rsp as R  # noqa: E402
import symbols as S  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
CREATE TABLE IF NOT EXISTS unit_runtime(
  unit TEXT, ts REAL, hit INTEGER, regs TEXT, r3_mem TEXT, r4_mem TEXT, note TEXT,
  PRIMARY KEY(unit, ts))
"""


def listening(port: int = 2159) -> bool:
    want = f"{port:04X}"
    for path in ("/proc/net/tcp", "/proc/net/tcp6"):
        try:
            lines = Path(path).read_text().splitlines()[1:]
        except OSError:
            continue
        for line in lines:
            parts = line.split()
            if len(parts) > 3 and parts[3] == "0A" and \
                    parts[1].rsplit(":", 1)[-1].upper() == want:
                return True
    return False


def _ascii(raw: bytes) -> str:
    return "".join(chr(b) if 32 <= b < 127 else "." for b in raw)


def probe(unit: str, seconds: float = 20.0, dumps: list[str] | None = None,
          host: str = "127.0.0.1", port: int = 2159) -> dict:
    syms = S.SymbolDB()
    addr = syms.addr_of(unit.split(":")[-1]) if hasattr(syms, "addr_of") else None
    if addr is None:
        return {"unit": unit, "hit": 0, "note": "unknown symbol"}
    if not listening(port):
        return {"unit": unit, "hit": 0,
                "note": "no GDB stub listening (boot Dolphin with [General] GDBPort, or the "
                        "harness MCP already holds the single client slot)"}
    client = R.RSPClient(host, port, timeout=max(5.0, seconds))
    regs, r3_mem, r4_mem, note = {}, "", "", ""
    hit = 0
    try:
        client.connect()
        client.halt()
        client.add_breakpoint(addr)
        client.wait_stop(timeout=seconds)
        g = client.read_gprs()
        pc = g.get("pc", 0)
        # A hit means we are AT the function (or its first instruction); anything else is a
        # timeout with the game still elsewhere.
        hit = int(abs(pc - addr) <= 8)
        regs = {k: f"{v:#010x}" for k, v in g.items() if k.startswith("r") or k in
                ("pc", "lr", "ctr", "cr", "xer", "msr")}
        if hit:
            for spec in (dumps or ["r3:64", "r4:64"]):
                reg, _, size = spec.partition(":")
                regaddr = g.get(reg.strip())
                if regaddr is None:
                    continue
                length = int(size or "64", 0)
                raw = client.read_memory(regaddr, length)
                text = f"{regaddr:#010x} {raw.hex()} |{_ascii(raw)}|"
                if reg.strip() == "r3":
                    r3_mem = text
                elif reg.strip() == "r4":
                    r4_mem = text
    except Exception as exc:  # noqa: BLE001 - report, never pretend
        note = f"{type(exc).__name__}: {exc}"
    finally:
        client.close()
    import factory_db as FDB  # noqa: PLC0415
    con = FDB.connect()
    try:
        con.execute(
            "INSERT OR REPLACE INTO unit_runtime(unit, ts, hit, regs, r3_mem, r4_mem, note) "
            "VALUES (?,?,?,?,?,?,?)",
            (unit, time.time(), hit, json.dumps(regs), r3_mem, r4_mem, note[:300]))
        con.commit()
    finally:
        con.close()
    return {"unit": unit, "hit": hit, "regs": regs, "r3_mem": r3_mem, "r4_mem": r4_mem,
            "note": note}


def evidence(unit: str) -> dict | None:
    """The newest runtime row for a unit, if any."""
    try:
        import factory_db as FDB  # noqa: PLC0415
        con = FDB.connect()
        con.row_factory = sqlite3.Row
        row = con.execute("SELECT * FROM unit_runtime WHERE unit=? ORDER BY ts DESC LIMIT 1",
                          (unit,)).fetchone()
        con.close()
        return dict(row) if row else None
    except sqlite3.Error:
        return None


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--seconds", type=float, default=20.0)
    ap.add_argument("--dump", action="append", default=[])
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--port", type=int, default=2159)
    a = ap.parse_args(argv)
    out = probe(a.unit, a.seconds, a.dump or None, a.host, a.port)
    print(json.dumps(out, indent=1)[:4000])
    return 0 if out.get("hit") else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
