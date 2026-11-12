#!/usr/bin/env python3
"""One definition of "a unit this project will not pursue".

Three config surfaces said the same thing in different shapes, and each consumer read a
different subset:

  * ``config/GF7E01/unit_deny.json``       - units the factory must not search
  * ``config/GF7E01/blacklist.json``       - ``{"units": [...]}`` known-bad units
  * ``unit_sections.KNOWN_BUILD_BREAKING`` - units the gate can never install

``candidate_factory`` read the blacklist but compared bare names against ``module:name``
rows (a mismatch), ``lane_pick`` read only ``unit_deny``, and the monkey read
``blacklist.json`` as a dict of units, so the key ``units`` became a unit named
``main:units``.  A unit could therefore be blocked for one producer and open for another;
the monkey would improve a unit the factory refuses to re-measure, and the improvement
stayed pending forever.

Read the three surfaces once here and return both spellings (``name`` and
``module:name``), because callers hold one or the other.  The set is cached: these files
change at most per wave, and every selection loop asks for it.
"""
from __future__ import annotations

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / "config" / "GF7E01"

_CACHE: set[str] | None = None


def _read(name: str):
    path = CONFIG / name
    try:
        return json.loads(path.read_text()) if path.is_file() else None
    except (OSError, ValueError):
        return None


def _keys(value) -> list[str]:
    """Every unit key in a config file, in the shapes the files actually use."""
    out: list[str] = []
    if isinstance(value, dict):
        # unit_deny.json is {name: reason} and uses a false value to mean "not denied".
        for key, val in value.items():
            if isinstance(val, bool) and not val:
                continue
            if key == "units" and isinstance(val, list):
                out.extend(str(x) for x in val)
            else:
                out.append(str(key))
    elif isinstance(value, list):
        out.extend(str(x) for x in value)
    return out


def _variants(key: str) -> set[str]:
    key = key.strip()
    if not key:
        return set()
    full = key if ":" in key else f"main:{key}"
    return {key, full}


def blocked_units() -> set[str]:
    """Every unit key named by deny, blacklist or the build-breaking registry."""
    global _CACHE
    if _CACHE is not None:
        return _CACHE
    out: set[str] = set()
    for name in ("unit_deny.json", "blacklist.json", "parked.json"):
        for key in _keys(_read(name)):
            out |= _variants(key)
    try:
        import sys  # noqa: PLC0415
        if str(ROOT / "tools") not in sys.path:
            sys.path.insert(0, str(ROOT / "tools"))
        # Only a STRUCTURAL deny may block a producer. A deny whose reason is a body
        # measurement ("its object's sections differ ...") is a cache: it must not veto a
        # body before that body is measured, or a unit with a byte-exact body is refused at
        # prepare/preflight no matter what its source says (lane271 #815: fn_80148D18 was
        # blocked by "the body contains asm blocks" while the current C body has none).
        from unit_sections import KNOWN_BUILD_BREAKING, deny_class  # noqa: PLC0415
        for key, why in (KNOWN_BUILD_BREAKING or {}).items():
            if deny_class(str(why)) == "structural":
                out |= _variants(str(key))
    except Exception:  # noqa: BLE001 - a missing registry must not block every unit
        pass
    _CACHE = out
    return out


def parked_units() -> dict[str, str]:
    """Units deliberately parked, with the reason. Soft, unlike unit_deny.json.

    Parking means "no producer pursues this until something changes": the unit is excluded from
    the factory, lane_pick and the monkey, but it is NOT a deny - a C body that later verifies
    can land, and the entry is removed by hand. `parked.json` is written only when the reason is
    proven, e.g. retail uses paired-single arithmetic that MWCC C cannot emit and whose only
    route is inline asm the provenance gate cannot certify.
    """
    return {str(k): str(v) for k, v in (_read("parked.json") or {}).items()
            if not isinstance(v, bool)}


def reset_cache() -> None:
    """For tests that rewrite the config files."""
    global _CACHE
    _CACHE = None


if __name__ == "__main__":
    for unit in sorted(blocked_units()):
        print(unit)
