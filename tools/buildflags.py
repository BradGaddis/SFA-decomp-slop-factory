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


def _looks_like_character_list(tokens: list[str]) -> bool:
    """True for the `['-','O','4',',','p']` artefact written as one spaced string.

    A real flag list has multi-character tokens (`-O4,p`, `-Cpp_exceptions`); this shape
    is almost entirely single characters.  Joining it back cannot recover the boundaries,
    so refuse it here instead of handing mwcc a usage error that looks like a bad body.
    """
    return len(tokens) >= 8 and sum(1 for t in tokens if len(t) == 1) >= len(tokens) * 0.8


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
        tokens = shlex.split(text)
        if _looks_like_character_list(tokens):
            raise ValueError(
                "flags is a character list, not tokens (e.g. '- O 4 , p'); the writer "
                "iterated the string instead of keeping it whole")
        return tokens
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
    try:
        normalize("- O 4 , p - s d a t a 0 - s d a t a 2 0")
    except ValueError:
        pass
    else:
        failures.append("a character-list flags string was accepted instead of refused")
    print({"self_test": "fail" if failures else "ok", "failures": failures})
    return 1 if failures else 0


if __name__ == "__main__":
    import sys
    sys.exit(self_test())
