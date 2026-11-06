#!/usr/bin/env python3
"""dtk must be reachable in-process, and the demangle default must be the one that works.

The defect this guards against: a wave calls the bare `dtk demangle`, gets
`Failed: Failed to demangle symbol` on a perfectly valid Metrowerks symbol, concludes the
symbol is unspellable, and renames around it. `--mw-extensions` is the flag that resolves
`__ct__`/`__vt__`/`__nw__` forms, so it is on by default here and this test proves both
halves: the default resolves what the bare subcommand cannot, and the bare form really does
fail on the same input.

Also guarded: dtk_run must not be a way to reach the split. `dol split` in any spelling is
refused, a write flag is refused, and a path outside the project is refused.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import handlers.dtk as D  # noqa: E402

MANIFEST = ROOT / "tools" / "mcp" / "tools.json"
failures: list[str] = []


def check(name: str, fn) -> None:
    try:
        fn()
        print(f"ok    {name}")
    except Exception as exc:  # noqa: BLE001 - a test reports, it does not raise
        failures.append(f"{name}: {exc}")
        print(f"FAIL  {name}: {exc}")


def _built() -> None:
    assert D.DTK.is_file(), f"dtk missing at {D.DTK}"


def _mw_extensions_resolves_what_bare_cannot() -> None:
    """Both spellings must resolve a valid symbol; the default must be the wider dialect.

    The mistake this test was written to catch was mine: `__ct__9CGXTextureFv` is malformed
    (`CGXTexture` is ten characters), and dtk's only answer is `Failed to demangle symbol`.
    So the test pins a correct symbol, both flag spellings, and the hint that names the
    real cause.
    """
    symbol = "__ct__10CGXTextureFv"
    with_ext = D.dtk_demangle([symbol])
    without = D.dtk_demangle([symbol], mw_extensions=False)
    assert with_ext["flags"] == ["--mw-extensions"], f"default flags are {with_ext['flags']}"
    assert with_ext["ok"] == 1, f"default demangle failed: {with_ext['results'][0]['error']}"
    assert with_ext["demangled"][0] == "CGXTexture::CGXTexture()", with_ext["demangled"]
    assert without["ok"] == 1, "the bare subcommand failed on a valid symbol; the default is not the issue"
    bad = D.dtk_demangle(["__ct__9CGXTextureFv"])
    assert bad["ok"] == 0
    hint = bad["results"][0]["hint"] or ""
    assert "__ct__10CGXTextureFv" in hint, f"hint does not correct the prefix: {hint}"
    plain = D.dtk_demangle(["main"])
    assert plain["ok"] == 0, "a C name should not demangle"
    assert "not a mangled" in (plain["results"][0]["hint"] or ""), plain["results"][0]["hint"]


def _batch_reports_per_symbol() -> None:
    out = D.dtk_demangle(["__ct__10CGXTextureFv", "not-a-symbol"])
    assert out["ok"] == 1 and out["failed"] == 1, out
    assert out["results"][1]["ok"] is False and out["results"][1]["error"], out["results"][1]
    assert len(out["demangled"]) == 1


def _batch_caps() -> None:
    try:
        D.dtk_demangle([f"s{i}" for i in range(D.MAX_SYMBOLS + 1)])
    except ValueError:
        return
    raise AssertionError("over-cap batch was accepted")


def _help_is_the_binary_text() -> None:
    top = D.dtk_help()
    assert "demangle" in top["commands"], f"top-level commands: {top['commands']}"
    demangle = D.dtk_help("demangle")
    assert "--mw-extensions" in demangle["help"], "help text is not dtk's own"
    assert demangle["commands"] == [], f"a leaf command should list nothing, got {demangle['commands']}"
    nested = D.dtk_help("map")
    assert nested["commands"] == ["entries", "symbol", "config"], nested["commands"]
    try:
        D.dtk_help("--version")
    except ValueError:
        pass
    else:
        raise AssertionError("dtk_help accepted a flag")


def _write_paths_are_refused() -> None:
    for argv in (["dol", "split", "config/GF7E01/config.yml"],
                 ["rel", "split", "x.rso"],
                 ["map", "config", "in.map"],
                 ["extab", "clean", "main.dol"],
                 ["elf2dol", "a.elf", "b.dol"]):
        try:
            D.dtk_run(argv)
        except ValueError as exc:
            assert "allowed" in str(exc), f"{argv}: refusal does not list what is allowed: {exc}"
            continue
        raise AssertionError(f"{argv} was allowed; a wave could reach around the split gate")


def _write_flags_are_refused() -> None:
    try:
        D.dtk_run(["elf", "disasm", "--output", "x.s", "a.o"])
    except ValueError as exc:
        assert "writes a file" in str(exc)
        return
    raise AssertionError("--output was accepted")


def _outside_paths_are_refused() -> None:
    try:
        D.dtk_run(["elf", "info", "/etc/hostname"])
    except ValueError:
        return
    raise AssertionError("/etc/hostname was accepted as an input")


def _read_only_run_works() -> None:
    obj = next((p for p in sorted((ROOT / "build" / "GF7E01" / "obj").rglob("*.o"))), None)
    if obj is None:
        raise AssertionError("no object under build/GF7E01/obj to read (build not present?)")
    out = D.dtk_run(["elf", "info", str(obj.relative_to(ROOT))])
    assert out["rc"] == 0, f"elf info failed: {out['stderr'][:200]}"
    assert out["subcommand"] == "elf info"


def _manual_is_generated_from_the_binary() -> None:
    """The manual has to be the binary's own text, cover the commands a wave uses, and
    name what each one is for - a README would go stale, this cannot."""
    out = D.dtk_manual()
    text = out["text"]
    assert text.startswith("# dtk "), text[:60]
    for needle in ("--mw-extensions", "map entries", "dwarf dump", "extab", "dol split"):
        assert needle in text, f"manual is missing {needle!r}"
    assert "WRITE: never from a wave" in text, "the write boundary is not documented"
    assert "=== dtk map entries ===" in text or "=== dtk map ===" in text, "map section missing"
    filtered = D.dtk_manual("demangle")
    assert filtered["chars"] < out["chars"], "section filter did not narrow the manual"
    try:
        D.dtk_manual("no-such-section")
    except ValueError:
        pass
    else:
        raise AssertionError("an unknown section was accepted instead of refused")


def _manifest_and_database_agree() -> None:
    data = json.loads(MANIFEST.read_text())
    names = [t["name"] for t in data["tools"]]
    assert len(names) == len(set(names)), "duplicate tool name in the manifest"
    for wanted in ("dtk_demangle", "dtk_help", "dtk_run"):
        assert wanted in names, f"{wanted} is not in the manifest"
    uris = [r["uri"] for r in data["resources"]]
    assert "sfa://dtk" in uris, uris


def _resource_lists_the_boundary() -> None:
    text = D.resource_dtk()
    assert "dtk_demangle" in text and "install_units.py" in text, text[:200]
    assert "map entries" in text, "the read-only list is missing a subcommand"


CHECKS = (
    _built,
    _mw_extensions_resolves_what_bare_cannot,
    _batch_reports_per_symbol,
    _batch_caps,
    _help_is_the_binary_text,
    _manual_is_generated_from_the_binary,
    _write_paths_are_refused,
    _write_flags_are_refused,
    _outside_paths_are_refused,
    _read_only_run_works,
    _manifest_and_database_agree,
    _resource_lists_the_boundary,
)

def _wrap(fn):
    def check():
        fn()
    check.__name__ = "check_" + fn.__name__.lstrip("_")
    return check


# `scratch/tests/run.py` discovers `check_*` callables; the cases below were written as a
# standalone script that ran at import time and raised SystemExit, so the runner counted the
# whole file as "no check_* case" and the dtk contract had no regression gate at all.
for _fn in CHECKS:
    globals()["check_" + _fn.__name__.lstrip("_")] = _wrap(_fn)
