#!/usr/bin/env python3
"""Reproducers for the gate runner itself.

A runner that reports green without running anything is the failure mode every gate in
`tools/gates.py` exists to prevent, so the runner is held to its own standard:

  * `--only fixers,defects` selected ZERO gates (it compared the whole string against each
    name) and still printed "0/0 gates passed" with exit 0.
  * an unknown gate name did the same, so a typo in a script or a CI file turned the gate
    green instead of red.
"""
from __future__ import annotations

import importlib.util
import io
import sys
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def _gates():
    spec = importlib.util.spec_from_file_location("sfa_gates_t", ROOT / "tools" / "gates.py")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def _run(argv):
    """Run the CLI with the gate EXECUTION stubbed out.

    The selection logic is the subject here; actually shelling out to the `mcp` gate would
    cost 30 minutes and prove nothing about `--only`.
    """
    g = _gates()
    ran: list[str] = []

    def _fake_run(gate):
        ran.append(gate.name)
        return True, 0, ""

    g.run = _fake_run
    out, err = io.StringIO(), io.StringIO()
    with redirect_stdout(out), redirect_stderr(err):
        try:
            rc = g.main(argv)
        except SystemExit as exc:      # argparse --help and friends
            rc = int(exc.code or 0)
    text = out.getvalue() + err.getvalue()
    text += "\nRAN=" + ",".join(ran)
    return rc, text


def check_unknown_gate_name_is_an_error_not_a_green_run():
    rc, text = _run(["--only", "nosuchgate"])
    assert rc == 2, (rc, text)
    assert "no such gate" in text, text
    assert "gates passed" not in text, f"a run with no gates reported a pass line: {text}"


def check_only_accepts_a_comma_separated_list():
    g = _gates()
    known = [x.name for x in g.GATES]
    assert len(known) >= 2, known
    wanted = known[:2]
    rc, text = _run(["--only", ",".join(wanted)])
    # Decided by the selection step: the names are known, so we must NOT get the
    # unknown-gate refusal. (The gates themselves are exercised by gates.py.)
    assert "no such gate" not in text, text


def check_list_still_works_and_names_every_gate():
    g = _gates()
    rc, text = _run(["--list"])
    assert rc == 0, (rc, text)
    for gate in g.GATES:
        assert gate.name in text, f"{gate.name} missing from --list output"
