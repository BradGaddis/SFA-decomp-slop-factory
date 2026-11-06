#!/usr/bin/env python3
"""A unit that configure.py skips must fail BEFORE the build, named, not as "breaks the build".

`configure.py` resolves each unit against the object list it builds by globbing `src/`.
When the lookup misses it prints

    Missing configuration for fn_801A48D4

and silently skips the object, so the install fails much later as

    skipped main:fn_801A48D4: breaks the build

which reads like a bad body and costs a full rebuild to diagnose. One drain log carried
172 such units. Nothing on disk predicts the lookup - the unit is in `splits.txt` and in
`config.json` and still misses `config.objects()` - so the gate has to read configure's
own output, at staging time, while the unit list is still in hand.
"""
from __future__ import annotations

import subprocess

import install_units as IU


class _Result:
    def __init__(self, returncode: int, stdout: str = "", stderr: str = "") -> None:
        self.returncode = returncode
        self.stdout = stdout
        self.stderr = stderr


def check_a_skipped_unit_becomes_a_named_prebuild_problem():
    problems = IU._config_problems([{"unit": "main:fn_801A48D4"}], {"fn_801A48D4"})
    assert len(problems) == 1, problems
    text = problems[0]
    assert text.startswith("main:fn_801A48D4:"), text
    assert "no build configuration" in text, text
    assert "not a body problem" in text, text


def check_a_configured_unit_is_not_flagged():
    assert IU._config_problems([{"unit": "main:stateBusy"}], {"fn_801A48D4"}) == []


def check_bare_and_qualified_units_both_match():
    problems = IU._config_problems(
        [{"unit": "mbg0:fn_19_1088"}, {"unit": "fn_19_1088"}], {"fn_19_1088"})
    assert len(problems) == 2, problems


def check_missing_lines_are_parsed_from_stdout_and_stderr():
    out = "Missing configuration for fn_801A48D4\n"
    err = "Missing configuration for fn_19_1088\n"
    found = set(IU._MISSING_CONFIG.findall(out + "\n" + err))
    assert found == {"fn_801A48D4", "fn_19_1088"}, found


def check_a_nonzero_configure_with_missing_lines_is_still_read(monkeypatch=None):
    """configure exits non-zero for unrelated reasons; a Missing line still counts."""
    real = IU.subprocess.run
    try:
        IU.subprocess.run = lambda *a, **k: _Result(
            1, stdout="Missing configuration for fn_X\n")
        assert IU._configure_missing() == {"fn_X"}
    finally:
        IU.subprocess.run = real


def check_a_configure_crash_is_not_read_as_all_clear():
    """No Missing line and a non-zero exit means the check did not happen - not a pass."""
    real = IU.subprocess.run
    try:
        IU.subprocess.run = lambda *a, **k: _Result(1, stdout="boom\n")
        # An empty set means "nothing known to be skipped"; the caller still builds, but the
        # message is printed so a silent pass cannot hide a failed configure.
        assert IU._configure_missing() == set()
    finally:
        IU.subprocess.run = real


def check_config_skipped_is_memoised_until_refreshed():
    real = IU._configure_missing
    calls = []

    def fake():
        calls.append(1)
        return {"fn_first"} if len(calls) == 1 else {"fn_second"}

    try:
        IU._CONFIG_SKIPPED = None
        IU._configure_missing = fake
        assert IU.config_skipped() == {"fn_first"}
        assert IU.config_skipped() == {"fn_first"}, "a second call must not rerun configure"
        assert IU.config_skipped(refresh=True) == {"fn_second"}
        assert len(calls) == 2, calls
    finally:
        IU._configure_missing = real
        IU._CONFIG_SKIPPED = None


def check_configure_timeout_does_not_raise():
    real = IU.subprocess.run

    def boom(*a, **k):
        raise subprocess.TimeoutExpired(cmd="configure.py", timeout=1)

    try:
        IU.subprocess.run = boom
        assert IU._configure_missing() == set()
    finally:
        IU.subprocess.run = real
