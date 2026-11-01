#!/usr/bin/env python3
"""Give the split's generated `fn_XXXXXXXX` symbols the names the original image used.

A decompilation is faithful when the trees says what the shipped source said. Our split names
everything it could not identify `fn_<addr>`; the CodeWarrior map imported by
`tools/import_map.py` carries the real names at those addresses. Applying them here is a pure
rename: the split boundaries are byte-driven, so nothing moves in the image, and the gate
(`dtk shasum -c config/<ver>/build.sha1`) proves it.

Three classes of rename:

  free   - nothing in `src/` refers to the old name; the rename is a text edit in symbols.txt.
  traced - some source refers to it; those references are rewritten too.
  unsafe - the map's name is not a plain C identifier (`cPlayer::PostUpdate(void)`,
           `Player_Render&OtherThings`), or the name collides with one already in the tree.
           These are reported and left alone: a wrong name is worse than `fn_`.

    python3 tools/apply_map_names.py --dry-run
    python3 tools/apply_map_names.py --apply --limit 200
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"
SRC = ROOT / "src" / "GF7E01"
SYMBOLS = CONF / "symbols.txt"
IDENT = re.compile(r"^[A-Za-z_]\w*$")
SYM_LINE = re.compile(r"^(\S+)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);(.*)$")


def load_symbols() -> list[tuple[str, str, int, str]]:
    rows = []
    for line in SYMBOLS.read_text().splitlines():
        m = SYM_LINE.match(line)
        if m:
            rows.append((m.group(1), m.group(2), int(m.group(3), 16), line))
    return rows


def config_json(name: str) -> dict:
    p = CONF / name
    try:
        return json.loads(p.read_text())
    except Exception:
        return {}


def source_files() -> list[Path]:
    return sorted(SRC.rglob("*.c")) + sorted(SRC.rglob("*.cp"))


def plan(conn: sqlite3.Connection) -> dict[str, list]:
    """Classify every generic symbol the map can name."""
    taken = {name for name, _s, _a, _l in load_symbols()}
    src_text = {p: p.read_text(errors="replace") for p in source_files()}
    names = {}
    for addr, name, section in conn.execute(
            "SELECT address, name, section FROM map_symbol WHERE is_dup=0 AND valid_ident=1"):
        # keep the first at an address; a second row at the same address is a duplicate
        names.setdefault(addr, (name, section))
    out = {"free": [], "traced": [], "unsafe": [], "collision": [], "none": []}
    for sym, section, addr, line in load_symbols():
        if not re.match(r"^(auto_)?fn_[0-9A-Fa-f]{8}$", sym):
            continue
        hit = names.get(addr)
        if not hit:
            out["none"].append((sym, addr, ""))
            continue
        name, msection = hit
        if section != msection.lstrip("."):
            out["unsafe"].append((sym, addr, f"{name} (map says .{msection}, split says .{section})"))
            continue
        if not IDENT.match(name):
            out["unsafe"].append((sym, addr, name))
            continue
        if name in taken:
            out["collision"].append((sym, addr, name))
            continue
        users = [str(p) for p, t in src_text.items() if re.search(r"\b%s\b" % re.escape(sym), t)]
        (out["traced"] if users else out["free"]).append((sym, addr, name))
    return out


def apply(conn: sqlite3.Connection, renames: dict[str, str]) -> None:
    """Rename in symbols.txt, in every source that used the old name, and in the config."""
    text = SYMBOLS.read_text()
    for old, new in renames.items():
        text = re.sub(r"(?m)^%s(?=\s*=)" % re.escape(old), new, text)
    SYMBOLS.write_text(text)
    for p in source_files():
        body = p.read_text(errors="replace")
        orig = body
        for old, new in renames.items():
            body = re.sub(r"\b%s\b" % re.escape(old), new, body)
        if body != orig:
            p.write_text(body)
    # the unit key of every per-unit config moves with the symbol
    for name in ("unit_flags.json", "unit_mw.json", "unit_post.json", "extab_rename.json"):
        p = CONF / name
        if not p.is_file():
            continue
        data = config_json(name)
        changed = False
        for old, new in renames.items():
            for k in list(data):
                if k == old or k.endswith(f":{old}") or k.endswith(f"/{old}"):
                    data[k.replace(old, new)] = data.pop(k)
                    changed = True
                    # A post command names the unit's object and often the unit itself as an
                    # argument. Renaming only the key leaves the build patching a stale object
                    # that still sits in build/ (it succeeds, and the real object is never
                    # touched) - that is how DVDCancelAsync kept sh_addralign 8 and pushed
                    # every .data symbol after it 8 bytes late.
                    value = data[k.replace(old, new)]
                    fixed = re.sub(rf"(?<![\w.]){re.escape(old)}(?![\w])", new, value)
                    if fixed != value:
                        data[k.replace(old, new)] = fixed
        if changed:
            p.write_text(json.dumps(data, indent=1, sort_keys=True) + "\n")
    # a unit's source file is named after its symbol, so the file moves with the rename
    for p in source_files():
        if re.match(r"^(auto_)?fn_[0-9A-Fa-f]{8}$", p.stem):
            if p.stem in renames:
                p.rename(p.with_name(renames[p.stem] + p.suffix))
    allowed = CONF / "asm_allowed.json"
    if allowed.is_file():
        data = json.loads(allowed.read_text())
        body = json.dumps(data)
        for old, new in renames.items():
            body = re.sub(r"\b%s\b" % re.escape(old), new, body)
        allowed.write_text(json.dumps(json.loads(body), indent=1) + "\n")
    # and the database records
    for old, new in renames.items():
        conn.execute("UPDATE unit SET name=? WHERE name=?", (new, old))
        conn.execute("UPDATE queue SET unit=? WHERE unit=?", (new, old))
    conn.commit()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--include-traced", action="store_true")
    ap.add_argument("--matched-only", action="store_true",
                    help="only rename symbols whose unit already has a source (no wave can be "
                         "mid-flight on them)")
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    p = plan(conn)
    for k in ("free", "traced", "collision", "unsafe"):
        print(f"{k:10s} {len(p[k]):5d}")
    for k in ("collision", "unsafe"):
        for r in p[k][:6]:
            print(f"  {k}: {r[0]} @ 0x{r[1]:08X} -> {r[2]}")
    pick = dict((s, n) for s, _a, n in p["free"])
    if args.include_traced:
        pick.update((s, n) for s, _a, n in p["traced"])
    if args.matched_only:
        matched = {n for (n,) in conn.execute("SELECT name FROM unit WHERE status='matched'")}
        pick = {k: v for k, v in pick.items() if k in matched}
    if args.limit:
        pick = dict(list(pick.items())[: args.limit])
    print(f"to rename: {len(pick)}")
    if not args.apply or not pick:
        return 0
    apply(conn, pick)
    print("renamed")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
