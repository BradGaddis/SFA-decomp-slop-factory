#!/usr/bin/env python3
"""Find extab-class units whose body is a clone of an already-matched unit.

The extab class was measured as unsolved body-by-body, but a *clone* needs no new body at
all: two functions can differ only in which symbol a relocation resolves to (a different
callee, a different global), in which case their `.text` is identical except for the words
that the relocations patch. Masking exactly those words and hashing what remains turns a
matched unit into a template for a target unit.

    python3 tools/w_extab_clones.py --blocker extab
    python3 tools/w_extab_clones.py --blocker extab --emit /var/tmp/w_extab/clones.json

`--emit` writes one candidate per (target, template) pair with the template's source, the
target's symbol renamed in, and a report of which relocation targets differ - the places a
hand-finished clone still has to be edited.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"


def masked_text(obj: Path) -> tuple[str, bytes, dict[int, str], list[str]]:
    """(hash, masked .text, reloc offset -> type, symbol names in order)."""
    secs = M.section_bytes(obj)
    text = bytearray(secs.get(".text") or b"")
    rel = M.reloc_types(obj).get(".text", [])
    for off, _kind in rel:
        for i in range(off, min(off + 4, len(text))):
            text[i] = 0
    relocs = M.relocations(obj).get(".text", [])
    names = [line.split(" ", 2)[2] for line in relocs]
    by_off: dict[int, str] = {}
    for line in relocs:
        parts = line.split(" ")
        by_off[int(parts[0], 16)] = parts[1]
    return hashlib.sha1(bytes(text)).hexdigest(), bytes(text), by_off, names


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--blocker", default="extab")
    ap.add_argument("--module", default="main")
    ap.add_argument("--min-words", type=int, default=2,
                    help="a one-word body is a clone of everything; require some content")
    ap.add_argument("--emit", default="")
    a = ap.parse_args(argv)

    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    targets = [(m, u) for m, u in conn.execute(
        "select module, unit from queue where module=? and blocker=?", (a.module, a.blocker))]
    matched = [(m, u) for m, u in conn.execute(
        "select module, name from unit where module=? and status='matched' and kind='code'",
        (a.module,))]

    templates: dict[str, list[tuple[str, str]]] = {}
    for mod, u in matched:
        try:
            h, _t, _o, _n = masked_text(M.unit_paths(mod, u)["retail"])
        except Exception:  # noqa: BLE001
            continue
        templates.setdefault(h, []).append((mod, u))

    hits = []
    for mod, u in targets:
        try:
            h, text, by_off, names = masked_text(M.unit_paths(mod, u)["retail"])
        except Exception:  # noqa: BLE001
            continue
        if len(text) < 4 * a.min_words:
            continue
        for tmod, tu in templates.get(h, []):
            hits.append({"target": f"{mod}:{u}", "template": f"{tmod}:{tu}",
                         "bytes": len(text)})
    hits.sort(key=lambda x: -x["bytes"])
    print(f"targets={len(targets)} templates={sum(len(v) for v in templates.values())} "
          f"distinct_shapes={len(templates)} clones={len(hits)}")
    for h in hits[:60]:
        print(f"  {h['bytes']:6}  {h['target']:34} <- {h['template']}")

    if a.emit:
        out = []
        for h in hits:
            tmod, _, tname = h["template"].partition(":")
            src = M.unit_paths(tmod, tname)["src"]
            tgt = h["target"].split(":")[-1]
            out.append({**h, "template_src": str(src), "template_src_exists": src.is_file(),
                        "target_symbol": tgt})
        Path(a.emit).write_text(json.dumps(out, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
