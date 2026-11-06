#!/usr/bin/env python3
"""extab units and worker temp dirs in the bulk lift path (journal 3 and 4).

Two defects, one reproducer each:

* `lift_batch` wrote every source as `.c` and measured it with plain `match.build`, so a unit
  whose retail object owns `.extab`/`.extabindex` could never produce those tables. The
  fix is not "always .cp": MWCC mangles every definition in a `.cp` file, so the body must be
  wrapped in `extern "C"` and a `.c` spelling (C mode + `-Cpp_exceptions on`, which does emit
  the tables on this compiler set) is measured as a fallback.
* `ProcessPoolExecutor` workers never set `MWCC_TMP`, so they serialised on
  `tools/.wibo.lock`. `lift_batch._init` is the initializer that gives each worker its own.
"""
from __future__ import annotations

import os
import subprocess
import tempfile
from pathlib import Path

import lift_batch as LB
import match as M

BODY = 'extern void g(int);\nvoid f(int x) { if (x) { g(x); } }\n'


def _work() -> Path:
    return Path(tempfile.mkdtemp(prefix="lbext-"))


def _fake_compile(module, unit):
    root = _work()

    def fake_lift(mod, name, out=None):
        out = Path(out)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(BODY)
        return out

    def fake_build(src, obj, comp, flags, retail):
        Path(obj).parent.mkdir(parents=True, exist_ok=True)
        Path(obj).write_bytes(b"")
        return True, "", list(flags)

    def fake_score(_module, _unit, _obj, _retail=None):
        return {"pct": 50.0, "ok": False, "reloc_equal": False,
                "extra_sections": [], "first_diff": 0}

    return root, fake_lift, fake_build, fake_score


def _run(module: str, unit: str):
    root, fake_lift, fake_build, fake_score = _fake_compile(module, unit)
    saved = (LB.OUT, M.lift, M.build_like_install, M.score, LB._retarget)
    old_cand = os.environ.get("SFA_NO_CAND")
    os.environ["SFA_NO_CAND"] = "1"
    LB.OUT = root
    M.lift = fake_lift
    M.build_like_install = fake_build
    M.score = fake_score
    LB._retarget = lambda obj, retail: None
    try:
        return root, LB.one((module, unit))
    finally:
        LB.OUT, M.lift, M.build_like_install, M.score, LB._retarget = saved
        if old_cand is None:
            os.environ.pop("SFA_NO_CAND", None)
        else:
            os.environ["SFA_NO_CAND"] = old_cand


def check_extab_unit_is_written_as_cp_with_c_linkage():
    root, res = _run("main", "auto_fn_80012900_text")
    cp = root / "main__auto_fn_80012900_text.cp"
    c = root / "main__auto_fn_80012900_text.c"
    assert cp.is_file(), f"extab unit was not written as .cp: {sorted(p.name for p in root.iterdir())}"
    assert 'extern "C" {' in cp.read_text(), "`.cp` body would mangle the retail symbol"
    assert c.is_file(), "the C fallback spelling was not written"
    assert res and res["src"].endswith(".cp"), res


def check_plain_unit_stays_c():
    root, res = _run("main", "fn_801D87CC")
    assert not (root / "main__fn_801D87CC.cp").exists(), "a non-extab unit was written as .cp"
    assert (root / "main__fn_801D87CC.c").is_file()
    assert res and res["src"].endswith(".c"), res


def check_w_small_lift_falls_back_to_c_when_cp_does_not_compile():
    """The wave's own tool needs the same fallback, not just lift_batch."""
    import w_small_lift as W

    root = _work()
    saved = (W.OUT, M.lift, M.build_like_install, M.score)
    old_cand = os.environ.get("SFA_NO_CAND")
    os.environ["SFA_NO_CAND"] = "1"

    def fake_lift(mod, name, out=None):
        out = Path(out)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(BODY)
        return out

    def fake_build(src, obj, comp, flags, retail):
        if Path(src).suffix == ".cp":
            return False, "C++ rejects the lift", list(flags)
        Path(obj).parent.mkdir(parents=True, exist_ok=True)
        Path(obj).write_bytes(b"")
        return True, "", list(flags)

    M.lift = fake_lift
    M.build_like_install = fake_build
    M.score = lambda *a, **k: {"pct": 90.0, "ok": False, "reloc_equal": False,
                               "extra_sections": [], "first_diff": 0}
    try:
        row = W.one({"module": "main", "unit": "auto_fn_80012900_text",
                     "bytes": 92, "out": str(root)})
        assert row["verdict"] == "near:90.0", row
        assert row["note"].endswith(".c"), row["note"]
        assert (root / "main__auto_fn_80012900_text" / "auto_fn_80012900_text.c").is_file()
    finally:
        W.OUT, M.lift, M.build_like_install, M.score = saved
        if old_cand is None:
            os.environ.pop("SFA_NO_CAND", None)
        else:
            os.environ["SFA_NO_CAND"] = old_cand


def check_worker_initializer_sets_its_own_mwcc_tmp():
    tmp = _work() / "tmp"
    old = os.environ.get("MWCC_TMP")
    try:
        LB._init(str(tmp))
        assert os.environ["MWCC_TMP"] == str(tmp), os.environ.get("MWCC_TMP")
    finally:
        if old is None:
            os.environ.pop("MWCC_TMP", None)
        else:
            os.environ["MWCC_TMP"] = old


def _compile(ext: str, flags: list[str]) -> tuple[Path, list[str], bool, str]:
    root = _work()
    os.environ.setdefault("MWCC_TMP", str(root / "tmp"))
    src = root / f"body{ext}"
    src.write_text(M.wrap_cpp_linkage(BODY) if ext == ".cp" else BODY)
    obj = root / "body.o"
    ok, log, used = M.build_like_install(
        src, obj, "GC/2.6", flags, M.unit_paths("main", "auto_fn_80012900_text")["retail"])
    nm = subprocess.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", str(obj)],
                        capture_output=True, text=True).stdout
    return obj, used, ok, nm


def check_build_like_install_overrides_exceptions_off():
    """The registered recipe can say `off`; the retail object still needs its tables."""
    obj, used, ok, nm = _compile(".c", ["-O4,p", "-Cpp_exceptions", "off"])
    assert ok, "the retry compile failed"
    assert used[-2:] == ["-Cpp_exceptions", "on"], used
    secs = M.section_bytes(obj)
    assert "extab" in secs and "extabindex" in secs, sorted(secs)
    assert " T f" in nm, f"symbol contract lost: {nm}"


def check_cp_with_extern_c_keeps_symbol_and_adds_extab():
    obj, used, ok, nm = _compile(".cp", ["-O4,p"])
    assert ok, "the .cp compile failed"
    secs = M.section_bytes(obj)
    assert "extab" in secs and "extabindex" in secs, sorted(secs)
    assert " T f" in nm and "f__Fi" not in nm, f"MWCC mangled the definition: {nm}"
