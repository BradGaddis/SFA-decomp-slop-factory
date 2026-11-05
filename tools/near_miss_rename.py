#!/usr/bin/env python3
"""Apply the symbol renames `near_miss_triage` found, and emit an install manifest.

Some units measure `100.00 %` of `.text` and still cannot install because the object defines a
different *name* than retail: the SDK source spells a routine `DCStoreRange` where retail's
split calls the same bytes `fn_8012F134`, or `OSGetResetButtonState` where retail has
`fn_80134B8C`. Every section is byte-identical; only the symbol differs. That is a rename, not a
residual, and it has already paid once (`OSReset`, `__OSDoHotReset` -> `fn_80134818`, 1,156 B).

This reads the `rename` rows from `near_miss_triage`, rewrites the mapping into a copy of the
source under /var/tmp, re-measures it, and writes a manifest for `install_units.py`. It refuses
to touch anything that is not in the triage table, so the mapping is always the measured one.

    python3 tools/near_miss_rename.py --check        # measure the rewritten sources, write a manifest
    python3 tools/near_miss_rename.py --apply        # ... then install_units --apply

The rewrite is whole-word only. A rename that collides with a live external reference in the same
unit would change behaviour, so a name that occurs as a call target to a *different* symbol is
left alone and the unit is reported instead of guessed at.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJ = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_rename2")


def rows() -> list[dict]:
    con = sqlite3.connect(f"file:{PROJ}?mode=ro", uri=True)
    out = []
    for unit, size, verdict, detail, src, compiler in con.execute(
            "select unit, size, verdict, detail, src, compiler from near_miss_triage"
            " where verdict='rename' order by size desc"):
        try:
            mapping = json.loads(detail)
        except ValueError:
            continue
        if not src or not Path(src).is_file() or not mapping:
            continue
        out.append({"unit": unit, "size": size, "mapping": mapping,
                    "src": Path(src), "compiler": compiler or "GC/2.6"})
    con.close()
    return out


def rewrite(src: Path, mapping: list[list[str]], out: Path) -> tuple[bool, list[str]]:
    text = src.read_text(errors="replace")
    notes = []
    for old, new in mapping:
        # Refuse an ambiguous rename: `old` must not already be referenced as a target of a
        # branch/call unless it is the definition we are renaming. A blind replace would silently
        # redirect a call, which is the one failure mode a rename can have.
        calls = len(re.findall(rf"\b(?:bl|b|beq|bne|bge|ble)\s+{re.escape(old)}\b", text))
        defs = len(re.findall(rf"^(?:[A-Za-z_][\w \*]*\s+)?\**{re.escape(old)}\s*\(", text, re.M))
        if calls and defs != 1:
            notes.append(f"refused {old}->{new}: {defs} definitions, {calls} call sites")
            return False, notes
        new_text = re.sub(rf"\b{re.escape(old)}\b", new, text)
        if new_text == text:
            notes.append(f"no occurrence of {old}")
            return False, notes
        text = new_text
        notes.append(f"{old}->{new} ({defs} definition(s))")
    out.write_text(text)
    return True, notes


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args(argv)
    WORK.mkdir(parents=True, exist_ok=True)

    todo = rows()
    if not todo:
        print("no rename rows in near_miss_triage - run tools/near_miss_triage.py first")
        return 0
    print(f"{len(todo)} rename candidate(s)")

    ready = []
    for r in todo:
        module, _, stem = r["unit"].rpartition(":")
        out = WORK / f"{stem}.c"
        ok, notes = rewrite(r["src"], r["mapping"], out)
        print(f"  {r['unit']:32s} {r['size']:5d} B  " + "; ".join(notes))
        if not ok:
            continue
        m = subprocess.run(
            [sys.executable, str(ROOT / "tools" / "unit_sections.py"), r["unit"], str(out),
             "--compiler", r["compiler"], "--flags=-O4,p"],
            capture_output=True, text=True, cwd=str(ROOT),
            env=dict(os.environ, SFA_NO_RECORD="1"))
        last = ((m.stdout or "") + (m.stderr or "")).strip().splitlines()
        last = last[-1] if last else ""
        if m.returncode == 0:
            print(f"      installable: {last[:100]}")
            ready.append({"unit": r["unit"], "module": module or "main", "src": str(out),
                          "compiler": r["compiler"], "flags": ["-O4,p"],
                          "bytes": r["size"]})
        else:
            print(f"      still fails: {last[:110]}")

    man = Path("/tmp/opencode/rename_fixed.json")
    man.write_text(json.dumps(ready, indent=1))
    print(f"wrote {man} ({len(ready)} installable, {sum(x['bytes'] for x in ready):,} B)")
    if not ready or not a.apply:
        return 0
    tok = os.urandom(12).hex()
    (ROOT / "build" / "scratch" / "queue" / "token").write_text(tok)
    return subprocess.run([sys.executable, str(ROOT / "tools" / "install_units.py"),
                           "--manifest", str(man), "--apply", "--token", tok],
                          cwd=str(ROOT)).returncode


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
