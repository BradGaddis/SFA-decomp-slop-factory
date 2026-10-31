#!/usr/bin/env python3
"""Project root, path containment and unit-name validation.

Every argument that reaches a handler is resolved through here first. The MCP
server is a long-lived process with write access to src/ and config/, so a typo
or a `../` in a tool argument has to fail at the boundary instead of inside a
handler that then writes to the wrong file.
"""
from __future__ import annotations

import os
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get("SFA_PROJECT_ROOT") or HERE.parents[1]).resolve()
TOOLS = ROOT / "tools"
SCRATCH = ROOT / "scratch" / "data"
STATE = SCRATCH / "mcp"


def contained(path: Path | str) -> Path:
    """Resolve `path` and refuse anything outside the project root."""
    p = Path(path)
    p = (p if p.is_absolute() else ROOT / p).resolve()
    if p != ROOT and ROOT not in p.parents:
        raise ValueError(f"path escapes the project root: {path}")
    return p


# Waves work outside the repo and hand back manifests and sources from the agreed exchange
# directories. Those are inputs, never destinations: nothing is written there by the server.
EXCHANGE = (Path("/var/tmp"), Path("/tmp/opencode"))


def input_path(path: Path | str) -> Path:
    """Resolve a read-only input, allowing the wave exchange directories."""
    p = Path(path)
    p = (p if p.is_absolute() else ROOT / p).resolve()
    if p == ROOT or ROOT in p.parents:
        return p
    for base in EXCHANGE:
        if p == base or base in p.parents:
            return p
    raise ValueError(f"path is neither in the project nor in an exchange directory: {path}")


def relative(path: Path | str) -> str:
    try:
        return str(contained(path).relative_to(ROOT))
    except ValueError:
        return str(path)


def split_unit(name: str) -> tuple[str, str]:
    """'m4:fn_8_16C' -> ('m4', 'fn_8_16C'); 'fn_8013FE14' -> ('main', ...)."""
    if not name or not isinstance(name, str):
        raise ValueError("unit name is required")
    if ":" in name:
        module, unit = name.split(":", 1)
    else:
        module, unit = "main", name
    if not module or not unit or "/" in unit or ".." in unit or "\\" in unit:
        raise ValueError(f"not a unit name: {name!r}")
    return module, unit


def resolve_unit(name: str) -> dict:
    """Validate a unit against the `unit` table; returns {module, unit, row}."""
    import db  # noqa: PLC0415  (import at call time: db opens sqlite, not at boot)

    module, unit = split_unit(name)
    conn = db.connect()
    db.init(conn)
    total = conn.execute("SELECT COUNT(*) FROM unit").fetchone()[0]
    row = conn.execute(
        "SELECT module, name, kind, text_size, data_size, functions, status, "
        "match_pct, c_path FROM unit WHERE module=? AND name=?",
        (module, unit),
    ).fetchone()
    if row is None:
        if not total:
            return {"module": module, "unit": unit, "row": None}
        near = [r[0] for r in conn.execute(
            "SELECT name FROM unit WHERE module=? AND name LIKE ? LIMIT 5",
            (module, f"%{unit[:6]}%"))]
        hint = f"; similar: {', '.join(near)}" if near else ""
        raise ValueError(f"unknown unit {name!r} (module {module}){hint}")
    return {"module": module, "unit": unit, "row": dict(row)}
