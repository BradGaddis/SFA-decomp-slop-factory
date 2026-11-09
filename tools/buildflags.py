#!/usr/bin/env python3
"""One normalizer for compiler flags, because three encodings reached mwcc.

A recipe's flags have been stored as a JSON list, as one shell string, and - from an
earlier writer that decoded the string and then iterated it - as a character list.
Each reader grew its own workaround: `cand_search._flags` split a string and passed a
character list straight through, while `cpp_gen` learned to join and re-split.  A
character list is not a cosmetic problem: `['-','O','4',',','p']` becomes `-O4,p` in
one path and `-p` in another, and mwcc then reports a usage error instead of a score.

Every path that compiles should call `normalize`.
"""
from __future__ import annotations

import shlex


def normalize(flags) -> list[str]:
    """Return a clean argv list from a list, a shell string, or a character list."""
    if flags is None:
        return []
    if isinstance(flags, str):
        text = flags.strip()
        if not text:
            return []
        # A JSON array is still a string to this function's callers.
        if text.startswith("[") and text.endswith("]"):
            try:
                import json  # noqa: PLC0415
                decoded = json.loads(text)
            except (ValueError, TypeError):
                decoded = None
            if isinstance(decoded, list):
                return normalize(decoded)
        return shlex.split(text)
    items = [str(f) for f in flags]
    if not items:
        return []
    if all(len(item) <= 1 for item in items):
        return shlex.split("".join(items))
    if len(items) == 1 and any(ch.isspace() for ch in items[0]):
        return shlex.split(items[0])
    return items


def self_test() -> int:
    failures = []
    cases = [
        (None, []),
        ("", []),
        ("-O4,p -Cpp_exceptions off", ["-O4,p", "-Cpp_exceptions", "off"]),
        ('["-O4,p", "-opt", "nocse"]', ["-O4,p", "-opt", "nocse"]),
        (["-", "O", "4", ",", "p"], ["-O4,p"]),
        (["-Cpp_exceptions", "on"], ["-Cpp_exceptions", "on"]),
        (["-O4,p"], ["-O4,p"]),
        (["-O4,p -sdata 0"], ["-O4,p", "-sdata", "0"]),
    ]
    for given, want in cases:
        got = normalize(given)
        if got != want:
            failures.append(f"normalize({given!r}) = {got!r}, want {want!r}")
    print({"self_test": "fail" if failures else "ok", "failures": failures})
    return 1 if failures else 0


if __name__ == "__main__":
    import sys
    sys.exit(self_test())
