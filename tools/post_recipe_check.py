#!/usr/bin/env python3
"""Judge a registered post recipe against the object it will run on, before a build does.

Why this exists
---------------
`config/GF7E01/unit_post.json` is written by install manifests and nothing ever re-reads it
with an opinion. Two entries registered for the `w_small2` wave
(`auto_fn_8003BF68_text`, `auto_fn_80124E20_text`) invoke

    $python tools/data_extern.py build/GF7E01/src/<unit>.o --sym NAME=NAME

which `data_extern.py` has refused with exit 2 since 4e2bb24 (`no --section given`). Both
objects are part of main's DOL, so *every* rebuild of the image failed on them. The drain
staged 11 verified units, the gate died on an object none of them owned, `install_recursive`
bisected the batch down to one unit, and the survivor was reported as

    skipped main:fn_801A48D4: breaks the build

Nine drain rounds and a full session of diagnosis were spent on that line, which named the
one unit that was *not* at fault. A recipe is configuration: if it cannot run, it has to say
so at registration, not four thousand edges later.

What it checks
--------------
The declarative post tools, where an argument names something in the object. Today that is
`data_extern.py` (`--section`, `--sym`), which resolves every target against the object's own
symbol and section tables and therefore can be asked "would you succeed?" without writing:
`data_extern.py --dry-run` does exactly the resolution and stops before `write_bytes`.

A recipe whose object does not exist yet is not judged here - it is judged at the install
that creates it, against the object `verify()` just built (pass `--proxy`). That is why this
is safe to run on a tree that has not been built.

    python3 tools/post_recipe_check.py --all
    python3 tools/post_recipe_check.py --all --json
    python3 tools/post_recipe_check.py --unit m7:fn_7_6150 --post '<recipe>' \
        --proxy build/scratch/verify/m7__fn_7_6150.o
"""
from __future__ import annotations

import argparse
import contextlib
import io
import json
import shlex
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONF = ROOT / "config" / "GF7E01"
sys.path.insert(0, str(ROOT / "tools"))

import data_extern  # noqa: E402

DATA_EXTERN = "tools/data_extern.py"


def _rel(path: Path) -> str:
    try:
        return str(path.relative_to(ROOT))
    except ValueError:
        return str(path)


def data_extern_plans(command: str) -> list[tuple[Path, list[str]]]:
    """(object path, argv) for every data_extern call in one `&&`-chained recipe.

    The recipe is a shell line assembled by configure.py, so it can carry quoted tokens
    (`$`-mangled symbol names are single-quoted) and the `$python` placeholder. shlex is
    the same tokenizer the shell applies, minus expansion - and expansion is not needed to
    answer "does this recipe name a target the object has?".
    """
    out: list[tuple[Path, list[str]]] = []
    for segment in command.split(" && "):
        try:
            tokens = shlex.split(segment)
        except ValueError:
            continue
        for i, token in enumerate(tokens):
            if not token.replace("\\", "/").endswith(DATA_EXTERN):
                continue
            if i + 1 >= len(tokens):
                break
            obj = Path(tokens[i + 1])
            if not obj.is_absolute():
                obj = ROOT / obj
            out.append((obj, tokens[i + 2:]))
            break
    return out


def check_recipe(unit: str, command: str, proxy: Path | None = None,
                 prefer_proxy: bool = False) -> list[str]:
    """Problems with one recipe, judged on the object it names (or `proxy`).

    `prefer_proxy` is for a unit that is being (re)installed: the object path in the recipe
    may still hold the previous build, while `proxy` is the object verify() just produced from
    the source being staged - the one the recipe will actually run on.
    """
    problems: list[str] = []
    for obj, argv in data_extern_plans(command):
        if prefer_proxy and proxy is not None and proxy.is_file():
            target = proxy
        else:
            target = obj if obj.is_file() else proxy
        if target is None or not target.is_file():
            # Nothing to judge yet: the install that creates this object runs this check
            # against the object verify() just produced.
            continue
        buf = io.StringIO()
        try:
            with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(buf):
                rc = data_extern.main([str(target), *argv, "--dry-run"])
        except SystemExit as exc:  # argparse exits inside main()
            rc = int(exc.code or 0)
        except OSError as exc:
            problems.append(f"{unit}: cannot read {_rel(target)} ({exc})")
            continue
        if rc != 0:
            said = [l for l in buf.getvalue().splitlines() if l.strip()]
            problems.append(
                f"{unit}: post recipe cannot run on {_rel(target)}: "
                f"{(said[-1] if said else f'data_extern exit {rc}').strip()}")
    return problems


def check_units(units: list[dict]) -> list[str]:
    """Check the manifest recipes of a batch that has just been verified."""
    problems: list[str] = []
    for u in units:
        module, _, stem = (u.get("unit") or "").rpartition(":")
        if not stem:
            module, stem = "main", u.get("unit") or ""
        proxy = ROOT / "build" / "scratch" / "verify" / f"{module or 'main'}__{stem}.o"
        for field in ("post", "post_after"):
            command = u.get(field)
            if command:
                problems += check_recipe(u.get("unit") or stem, command, proxy,
                                         prefer_proxy=True)
    return problems


def registered() -> list[tuple[str, str, str]]:
    """(unit, source file, recipe) for every registered post recipe."""
    out: list[tuple[str, str, str]] = []
    for name in ("unit_post.json", "unit_post_after.json"):
        path = CONF / name
        if not path.is_file():
            continue
        for unit, command in json.loads(path.read_text()).items():
            out.append((unit, name, command))
    return out


def check_all() -> list[str]:
    problems: list[str] = []
    for unit, _name, command in registered():
        problems += check_recipe(unit, command)
    return problems


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--all", action="store_true",
                    help="every recipe registered in config/<ver>/unit_post*.json")
    ap.add_argument("--unit", default="", help="unit name for a single recipe")
    ap.add_argument("--post", default="", help="one recipe to check")
    ap.add_argument("--proxy", type=Path, default=None,
                    help="object to judge when the recipe's own object does not exist yet")
    ap.add_argument("--json", action="store_true", help="machine-readable result")
    a = ap.parse_args(argv)
    if a.post:
        problems = check_recipe(a.unit or "<manifest>", a.post,
                                (ROOT / a.proxy) if a.proxy else None)
    elif a.all:
        problems = check_all()
    else:
        ap.error("nothing to check: pass --all or --post")
    if a.json:
        print(json.dumps({"recipes": len(registered()), "problems": problems}, indent=1))
    else:
        for p in problems:
            print(p)
        if not problems:
            print(f"post recipes: {len(registered())} registered, all runnable")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
