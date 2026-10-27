#!/usr/bin/env python3
"""Generate config/GF7E01/config.yml and build.sha1 from the shipped objects.

Both files are derived, not hand-maintained: hashes are recomputed from
orig/GF7E01, module link lists come from the REL import tables (tools/rel_links.py
logic), and module order follows the REL module IDs so dtk resolves the same
link order the loader does.

Usage:
    python3 tools/gen_config.py          # rewrite config.yml + build.sha1
    python3 tools/gen_config.py --check  # fail if the files are out of date
"""
from __future__ import annotations

import hashlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GF7E01"
ORIG = ROOT / "orig" / VERSION
CONFIG = ROOT / "config" / VERSION

# Explicit link lists, derived from each REL's import table (tools/rel_links.py)
# plus dtk's rule that a module cannot link itself. A module whose imports are
# only its own module ID gets an empty list (it links against the DOL alone).
#
# m009 is excluded: every relocation it contains against module 0 resolves to
# 0x803C1908, which lies past the end of the shipped DOL's last section
# (0x8038B710). It is the only module with this property, and it also duplicates
# module ID 11 with m7/m8. The bytes are preserved in orig/; see
# tools/gen_config.py's exclude list if a resolver model for it is established.
EXCLUDED_MODULES = {"m009"}

LINKS = {
    "m2": ["m4"],
    "m3": ["m4"],
    "m5": ["m4"],
    "mb02": ["m8"],
    "mb10a": ["m8"],
}


def sha1(path: Path) -> str:
    h = hashlib.sha1()
    with path.open("rb") as fh:
        for chunk in iter(lambda: fh.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def rel_info(path: Path) -> dict:
    data = path.read_bytes()
    module_id = struct.unpack_from(">I", data, 0)[0]
    imp_offset, imp_size = struct.unpack_from(">II", data, 0x28)
    imports: list[int] = []
    for off in range(imp_offset, imp_offset + imp_size, 8):
        mid = struct.unpack_from(">I", data, off)[0]
        if mid and mid not in imports:
            imports.append(mid)
    return {"name": path.stem, "module_id": module_id, "imports": imports}


def modules() -> list[dict]:
    infos = [
        rel_info(p)
        for p in sorted((ORIG / "files").glob("*.rel"))
        if p.stem not in EXCLUDED_MODULES
    ]
    infos.sort(key=lambda i: (i["module_id"], i["name"]))
    return infos


def links_for(info: dict, by_id: dict[int, list[str]]) -> list[str]:
    return LINKS.get(info["name"], [])


def render() -> tuple[str, str]:
    base_hash = sha1(ORIG / "sys" / "main.dol")
    lines = [
        f"object_base: orig/{VERSION}",
        "object: sys/main.dol",
        f"hash: {base_hash}",
        f"symbols: config/{VERSION}/symbols.txt",
        f"splits: config/{VERSION}/splits.txt",
        "mw_comment_version: 8",
        "",
        "modules:",
    ]
    sha_lines = [f"{base_hash}  build/{VERSION}/main.dol"]

    infos = modules()
    by_id: dict[int, list[str]] = {}
    for info in infos:
        by_id.setdefault(info["module_id"], []).append(info["name"])

    for info in infos:
        name = info["name"]
        path = ORIG / "files" / f"{name}.rel"
        lines += [
            f"- object: files/{name}.rel",
            f"  hash: {sha1(path)}",
            f"  name: {name}",
            f"  symbols: config/{VERSION}/{name}/symbols.txt",
            f"  splits: config/{VERSION}/{name}/splits.txt",
        ]
        links = links_for(info, by_id)
        # Always explicit: dtk links every module when the key is absent, which
        # makes the duplicate module IDs unresolvable.
        lines.append(f"  links: [{', '.join(links)}]")
        sha_lines.append(f"{sha1(path)}  build/{VERSION}/{name}/{name}.rel")

    return "\n".join(lines) + "\n", "\n".join(sha_lines) + "\n"


def main(argv: list[str]) -> int:
    text, sha_text = render()
    config_path = CONFIG / "config.yml"
    sha_path = CONFIG / "build.sha1"
    if "--check" in argv:
        problems = []
        if config_path.read_text() != text:
            problems.append(str(config_path))
        if sha_path.read_text() != sha_text:
            problems.append(str(sha_path))
        for p in problems:
            print(f"out of date: {p}", file=sys.stderr)
        if problems:
            print("run: python3 tools/gen_config.py", file=sys.stderr)
            return 1
        print("config generation OK")
        return 0

    config_path.write_text(text)
    sha_path.write_text(sha_text)
    for info in modules():
        for leaf in ("symbols.txt", "splits.txt"):
            p = CONFIG / info["name"] / leaf
            p.parent.mkdir(parents=True, exist_ok=True)
            p.touch()
    print(f"wrote {config_path} ({len(modules())} modules)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
