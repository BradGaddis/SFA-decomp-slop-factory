#!/usr/bin/env python3
"""Verify an install manifest before it reaches the queue, and drop everything stale.

A manifest is a claim: "these units are still open and these sources are byte-exact". Two
kinds of claim go bad in practice, and both waste a drain:

  * the unit was already matched by an earlier wave (the agent picked its target from a
    database snapshot that a concurrent install had already made obsolete);
  * the source scored 100 under the agent's recipe but does not under the build the
    installer actually uses, or now emits an extra section.

This re-measures every row against the live tree and writes a cleaned manifest containing
only rows that are (a) not matched now, (b) `ok`, (c) relocation-equal, (d) no extra
sections. The drop reasons are printed and written next to the output, because a wave that
loses nine of nine rows has a process problem, not a formatting one.

    python3 tools/manifest_gate.py scratch/work/w_maingrind/manifest.json \\
        --out scratch/work/w_maingrind/manifest.verified.json
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch/data/project.db"


def _named_chain_command(spec: str, module: str, name: str) -> str | None:
    """Expand the NAMED canonical chain a manifest row is required to carry.

    The lane contract says a row's `post` is `"all"`, `"addr_form_pre --allow-reorder"` or a
    comma list of fixer names - and then this gate ran that string through /bin/sh, so every row
    of a correct manifest was dropped with `all: command not found` while manifest_lint resolved
    it fine (lane240 #724). A genuine shell command (it names a path or $python) is left alone.
    """
    text = (spec or "").strip()
    if not text or "$python" in text or "/" in text or text.startswith(("build/", "objcopy")):
        return None
    try:
        sys.path.insert(0, str(ROOT / "tools" / "mcp"))
        from handlers.protofast import (  # noqa: PLC0415
            CANONICAL_ORDER, FIXERS, _post_command, canonical_fixer_names)
    except Exception:  # noqa: BLE001 - the registry is optional for a standalone run
        return None
    names = [x.strip() for x in text.replace("&&", ",").split(",") if x.strip()]
    if names == ["all"] or not names:
        names = list(CANONICAL_ORDER)
    names = canonical_fixer_names(names)
    # Names a lane brief recommends but the registry does not hold: `retarget_sym` IS
    # `pool_sym` in registry spelling. Left untranslated, the chain fell through to /bin/sh and
    # reported "command not found" on the wrong fixer (lane244 #737).
    _ALIAS = {"retarget_sym": "pool_sym", "rename_sym": "pool_sym",
              "reg_split_alias": "reg_split", "reg_copy_alias": "reg_copy",
              "addr_form": "addr_form_pre", "addr_fold": "addr_fold_pre"}
    names = [" ".join([_ALIAS.get(x.split()[0], x.split()[0]), *x.split()[1:]])
             for x in names]
    unknown = [x.split()[0] for x in names if x.split()[0] not in FIXERS]
    if unknown:
        raise ValueError("post names fixer(s) the registry does not hold: "
                         + ", ".join(unknown) + " - accepted: "
                         + ", ".join(sorted(FIXERS)))
    return _post_command(module, name, names)


def _defined_symbols(obj: Path) -> set[str]:
    """Text/data symbols an object defines (pool locals `@NN` excluded)."""
    nm = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
    if not nm.is_file() or not Path(obj).is_file():
        return set()
    import subprocess as _sp  # noqa: PLC0415
    out = _sp.run([str(nm), "--defined-only", "--format=posix", str(obj)],
                  capture_output=True, text=True).stdout
    names = set()
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 2 and parts[1] in "TDBRWV" and not parts[0].startswith("@"):
            names.add(parts[0])
    return names


def missing_split_symbols(obj: Path, retail: Path) -> list[str]:
    """Retail symbols this object fails to define at all.

    A body can reproduce retail's bytes exactly while defining a DIFFERENT name - lane296's
    `main:fn_801E9BFC` was written as `TRKTestForPacket`, measured 100 %, and was refused by the
    drain with "does not define ['fn_801E9BFC'], which the split gives this unit". The gate must
    not pass a row the installer will drop: this is the cheapest possible check and it sits
    upstream of the link.
    """
    want = _defined_symbols(retail)
    if not want:
        return []
    have = _defined_symbols(obj)
    if want & have:
        return []
    return sorted(want)[:4]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    ap.add_argument("--out", default="")
    ap.add_argument("--keep-path", action="store_true",
                    help="keep the manifest's src path as-is instead of resolving")
    a = ap.parse_args(argv)
    rows = json.loads(Path(a.manifest).read_text())
    # A manifest may be a bare list OR `{"rows": [...]}` - manifest_lint accepts both, so a
    # correct dict-shaped manifest crashed the gate with "string indices must be integers"
    # (lane251 #756).
    if isinstance(rows, dict):
        rows = rows.get("rows") or rows.get("clean_rows") or []
    if not isinstance(rows, list):
        print(f"manifest_gate: {a.manifest}: expected a list of rows or {{'rows': [...]}}",
              file=sys.stderr)
        return 2
    conn = sqlite3.connect(DB)
    kept, dropped = [], []
    for r in rows:
        unit = r["unit"]
        module, name = (unit.split(":", 1) + [""])[:2] if ":" in unit else ("main", unit)
        if not name:
            name = module
            module = "main"
        st = conn.execute("SELECT status FROM unit WHERE module=? AND name=?",
                          (module, name)).fetchone()
        if st is None:
            dropped.append((unit, "no such unit"))
            continue
        if st[0] == "matched":
            dropped.append((unit, "already matched"))
            continue
        src = Path(r["src"])
        if not src.is_absolute():
            src = ROOT / src
        if not src.is_file():
            dropped.append((unit, f"missing src {src}"))
            continue
        retail = M.unit_paths(module, name)["retail"]
        obj = ROOT / "build" / "scratch" / "gate" / f"{module}__{name}.o"
        obj.parent.mkdir(parents=True, exist_ok=True)
        compiler = r.get("compiler") or "GC/1.3"
        # A row's `flags` is a LIST by contract, but the natural shell spelling
        # ("-O4,p -Cpp_exceptions on") reached here as a string and `list()` made a list of
        # CHARACTERS, so mwcc aborted and the row was dropped as "compile: Errors caused tool
        # to abort" (lane244 #736). Split a string instead, and say so.
        _fl = r.get("flags") or ["-O4,p"]
        if isinstance(_fl, str):
            import shlex as _shlex  # noqa: PLC0415
            _fl = _shlex.split(_fl)
        flags = M.with_module_flags(module, list(_fl))
        ok, log, used = M.build_like_install(src, obj, compiler, flags, retail)
        if not ok:
            dropped.append((unit, "compile: " + (log.strip().splitlines() or ["?"])[-1][:80]))
            continue
        # The cheapest install check there is, and it belongs upstream of the link: a body that
        # defines a different symbol than the split's object cannot be installed however exact
        # its bytes are (lane296 handed over fn_801E9BFC as TRKTestForPacket).
        missing = missing_split_symbols(obj, retail)
        if missing:
            dropped.append((unit, f"does not define the split symbol(s) {missing}"))
            continue
        # A manifest row can carry its own post (objcopy redefine + reloc_addend, data_extern,
        # ...). Dropping such a unit here while the installer accepts it is the gate being
        # stricter than the thing it predicts: mb05:fn_17_91D8 was reported "reloc=False"
        # and refused by `fix_cpp_linkage --gate` even though install_manifest called it ready.
        if r.get("post"):
            try:
                sys.path.insert(0, str(ROOT / "tools" / "mcp"))
                from handlers.lanes import _retarget_post  # noqa: PLC0415
                cmd = _named_chain_command(r["post"], module, name) or r["post"]
                cmd = _retarget_post(cmd, module, name, obj, retail)
            except ValueError as exc:      # an unregistered fixer is a ROW problem, not a build
                dropped.append((unit, f"post not resolvable: {exc}"))
                continue
            except Exception:  # noqa: BLE001 - a CLI without the MCP path still gets the rule
                cmd = r["post"]
            import subprocess as _sp
            proc = _sp.run(cmd, shell=True, cwd=ROOT, capture_output=True, text=True)
            if proc.returncode != 0:
                tail = ((proc.stdout or "") + (proc.stderr or "")).strip().splitlines()
                dropped.append((unit, "post failed: " + (tail[-1][:80] if tail else "?")))
                continue
        # Same post chain the installer and `unit_score` run. Without it a source whose
        # relocation addends are legal-but-not-identical is dropped here while the
        # installer would have accepted it — the gate must not be stricter than the gate
        # it is predicting.
        for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
            script = ROOT / "tools" / tool
            if script.is_file():
                argv = [sys.executable, str(script), str(obj), str(retail)]
                import subprocess as _sp
                _sp.run(argv, cwd=ROOT, capture_output=True, check=False)
        sc = M.score(module, name, obj, retail)
        if not (sc.get("ok") and sc.get("reloc_equal")):
            dropped.append((unit, f"score {sc.get('pct'):.2f} reloc={sc.get('reloc_equal')}"))
            continue
        if sc.get("extra_sections"):
            dropped.append((unit, "extra " + ",".join(sc["extra_sections"])))
            continue
        kept.append({**r, "src": str(src), "flags": used})
    out = Path(a.out) if a.out else Path(a.manifest).with_suffix(".verified.json")
    out.write_text(json.dumps(kept, indent=1) + "\n")
    print(f"manifest_gate: {len(rows)} rows -> {len(kept)} kept, {len(dropped)} dropped")
    for unit, why in dropped:
        print(f"  DROP {unit}: {why}")
    print(f"manifest_gate: verified manifest -> {out}")
    return 0 if kept else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
