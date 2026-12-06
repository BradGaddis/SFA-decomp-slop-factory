#!/usr/bin/env python3
"""Write and COMMIT a unit's recipe before it is submitted.

WHY THIS EXISTS
---------------
The drain restores config/GF7E01/unit_{mw,flags,post}.json from git at the start of every
run (a killed drain once left another unit's compiler on a matched unit and broke the
image). That is correct, but it means a lane's recipe registration is *reverted* unless it
was committed - and the install then compiles with defaults and fails. It cost two drains
on m4:fn_8_2B138 before the registration was committed by hand.

This tool makes the registration atomic: validate the flags the way install_units will
split them, write the three maps, and optionally commit them with a message naming the unit.

    python3 tools/register_recipe.py m4:fn_8_2B138 \
        --compiler GC/1.3 --flags "-O4,p -lang=c++" --post "cmd ..." --commit
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONF = ROOT / "config" / "GF7E01"
FILES = ("unit_mw.json", "unit_flags.json", "unit_post.json")


def _load(name: str) -> dict:
    p = CONF / name
    return json.loads(p.read_text()) if p.is_file() else {}


def _save(name: str, data: dict) -> None:
    (CONF / name).write_text(json.dumps(data, indent=1, sort_keys=False) + "\n")


def _normalise(flags: list[str]) -> list[str]:
    """Tokenise and re-glue pragma values the way install_units builds them.

    `-pragma "cats off"` is TWO argv elements: `-pragma` and `cats off`. A manifest that
    stored the pragma as one string ("cats off") or three tokens must end up in that shape,
    or the build reads `off` as an input file.
    """
    out: list[str] = []
    for f in flags:
        out.extend(str(f).split())
    glued: list[str] = []
    k = 0
    while k < len(out):
        if out[k] == "-pragma" and k + 2 < len(out) and out[k + 2] in ("on", "off"):
            glued += ["-pragma", f"{out[k + 1]} {out[k + 2]}"]
            k += 3
            continue
        glued.append(out[k])
        k += 1
    return glued


def _matched_recipe_keys() -> set[str]:
    """Keys whose unit participates in the build (every unit in the table).

    DEFECT #1412: a recipe is part of the build. `_write_scoped` rebuilt the map as HEAD + the
    one unit being registered, so the act of landing wave N+1 silently deleted the recipes of
    units installed by wave N whenever those recipes were not yet committed. Those units then
    compiled with the module defaults, build/GF7E01/main.dol moved to 0xbb97be7a (retail is
    0xae7201e7), and every subsequent image proof died with "baseline image is red".

    DEFECT #1419: the protection was restricted to status='matched', and that is still not the
    set whose recipe is load-bearing. An ASM/split unit's object is generated from the split
    and linked even while the unit is open, so dropping its entry changes the module image:
    landing a manifest deleted `m9:fn_12_330` (open), m9.rel rebuilt to bd43d669 instead of
    7796a023 and every image proof refused with "the tree does not reproduce the retail image".
    The set is every unit in the table, both spellings.
    """
    out: set[str] = set()
    try:
        con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=30)
        try:
            for module, name in con.execute("SELECT module, name FROM unit"):
                out.add(name)
                out.add(f"{module}:{name}")
        finally:
            con.close()
    except Exception:  # noqa: BLE001 - no database means the old, narrower behaviour
        return set()
    return out


def _write_scoped(name: str, unit: str, stem: str) -> list[str]:
    """Rewrite one recipe map as HEAD + this unit's keys + matched units' keys.

    `git add` on the map stages every lane's in-flight registration, so committing after a
    plain write once committed another lane's experimental flags. Rebuilding from HEAD keeps
    the commit to this unit; the displaced keys are reported (the drain reverts uncommitted
    registrations anyway).

    Matched units are the exception (defect #1412): their recipe is load-bearing for the image,
    so their current entries are carried through even when HEAD does not have them yet.
    """
    head = subprocess.run(["git", "show", f"HEAD:config/GF7E01/{name}"],
                          cwd=ROOT, capture_output=True, text=True).stdout
    try:
        base = json.loads(head) if head.strip() else {}
    except ValueError:
        base = {}
    cur = _load(name)
    kept = _matched_recipe_keys()
    merged = dict(base)
    for key, value in cur.items():
        if key in kept:
            merged[key] = value
    for key in (unit, stem):
        if key in cur:
            merged[key] = cur[key]
    others = [k for k, v in cur.items() if merged.get(k) != v and k not in (unit, stem)]
    (CONF / name).write_text(json.dumps(merged, indent=1) + "\n")
    return sorted(others)[:10]


def expand_fixer(post: str | None, unit: str) -> str | None:
    """A manifest may name ONE fixer ("addr_form_pre"); the build needs the full command.

    A bare name in unit_post.json is run as a shell command and fails with "command not
    found", which the link screen reports as LINK-BAD (mid21's mb01a:fn_14_1434 verified at
    100% and could not be proved). Expand it here, where both the stager and the register
    path pass through.
    """
    if not post:
        return post
    if isinstance(post, (list, tuple)):
        # A manifest may carry "post": ["a","b"] (lane46). Rendering that list as a string runs
        # "[a, b]" as one command and the unit is dropped at submit.
        post = " && ".join(str(x) for x in post if str(x).strip())
    text = str(post).strip()
    # `post: "all"` is the canonical chain everywhere in the MCP tools, but the BUILD runs
    # unit_post.json as a shell command, so a staged row carrying "all" ran `/bin/sh: all:
    # command not found` and the link screen reported the unit LINK-BAD although its body was
    # byte-exact (lane65's auto_fn_80123D9C_text). Expand it to the chain.
    if text == "all":
        try:
            import sys
            sys.path.insert(0, str(Path(__file__).resolve().parent / "mcp"))
            from handlers.protofast import CANONICAL_ORDER  # noqa: PLC0415
            # Expand EVERY step, not just the list: returning the bare names made the build
            # run `/bin/sh: link_alias: command not found` and the link screen reported the
            # unit LINK-BAD (lane65).
            return expand_chain(" && ".join(CANONICAL_ORDER), unit)
        except Exception:  # noqa: BLE001 - leave the caller's text alone
            return post
    # A NAMED CHAIN, not a fixer (defect #2814). Every MCP tool accepts `fixpoint`,
    # `double_pass`, `insdel3`, ... as a chain spec, and a lane reads those names out of
    # chain_variant_sweep and writes them into a manifest. The installer only expanded FIXERS,
    # so the whole name ran as a shell command: `/bin/sh: insdel3: command not found` and the
    # row was dropped after verifying. Resolve the name to its spec HERE, before the fixer
    # paths, so a chain name works everywhere a fixer name does.
    try:
        # NOTE: `sys` is a LOCAL in this function (a later `import sys` binds it), so writing
        # `sys.path` here raised UnboundLocalError, the guard swallowed it, and the named chain
        # fell through to "not a registered fixer" - the exact defect the block exists to fix.
        import sys as _sys
        _sys.path.insert(0, str(Path(__file__).resolve().parent))
        import chain_variant_sweep as _CVS  # noqa: PLC0415
        _spec = _CVS.named_chains().get(text)
        if _spec and _spec != text:
            return expand_chain(_spec, unit)
    except Exception:  # noqa: BLE001 - an unknown name is simply not a chain
        pass
    if not text or "/" in text or "&&" in text:
        return post
    # A manifest may name SEVERAL fixers as a comma or space list (lane96 wrote
    # `"reg_split local_sym_alias"`), and the old path expanded the first name and appended
    # the rest as argv: `... w_reg_split_alias.py <obj> <retail> local_sym_alias`, ninja rc=127.
    # Split on commas and, when every whitespace token is a registered fixer, on spaces too.
    try:
        import sys as _sys
        _sys.path.insert(0, str(Path(__file__).resolve().parent / "mcp"))
        from handlers import protofast as _PF  # noqa: PLC0415
        _fixers = set(_PF.FIXERS)
    except Exception:  # noqa: BLE001 - no registry means no expansion
        _fixers = set()
    if _fixers and "," in text:
        _segs = [seg.strip() for seg in text.split(",") if seg.strip()]
        if _segs and all(seg.split()[0] in _fixers for seg in _segs):
            return " && ".join(expand_chain(seg, unit) or seg for seg in _segs)
    if _fixers:
        _toks = text.split()
        if len(_toks) > 1 and all(tok.split()[0] in _fixers for tok in _toks):
            return " && ".join(expand_chain(tok, unit) or tok for tok in _toks)
    # "name --flag" is a single fixer WITH a flag, not a shell command: `addr_form_pre
    # --allow-reorder` was left bare and step0 died with "not found" (lane16). A segment with
    # a space is only left alone when its head is not a registered fixer.
    head = text.split()[0]
    if " " in text:
        try:
            import sys
            sys.path.insert(0, str(Path(__file__).resolve().parent / "mcp"))
            from handlers import protofast as PF  # noqa: PLC0415
            if head in PF.FIXERS:
                module, _, name = unit.partition(":")
                return PF._post_command(module or "main", name or unit, [text])
        except Exception:  # noqa: BLE001 - leave an unknown string alone
            pass
        return post
    try:
        import sys
        sys.path.insert(0, str(Path(__file__).resolve().parent / "mcp"))
        from handlers import protofast as PF  # noqa: PLC0415
        if text in PF.FIXERS:
            module, _, name = unit.partition(":")
            return PF._post_command(module or "main", name or unit, [text])
        # DEFECT #1132: a bare identifier that is NOT a registered fixer was returned as-is
        # and run by the shell, so `post='addr_fold'` died with `/bin/sh: addr_fold: command
        # not found` (the real names are addr_fold_pre / addr_fold_adopt) while
        # `post='addr_fold_pre'` worked. A single identifier is never a shell command here;
        # refusing with the close matches is the one answer a lane can act on.
        import re as _re
        # `true`/`:` are deliberate shell no-ops (one unit's stored post is "true"), not a
        # mistyped fixer name.
        if text not in ("true", ":") and _re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", text):
            import difflib as _dl
            near = _dl.get_close_matches(text, list(PF.FIXERS), n=4, cutoff=0.5)
            raise ValueError(
                f"post: '{text}' is not a registered fixer"
                + (f"; did you mean {', '.join(near)}?" if near else "")
                + f" (registered: {', '.join(sorted(PF.FIXERS))})")
    except ValueError:
        raise
    except Exception:  # noqa: BLE001 - leave an unknown string alone
        pass
    return post


def expand_chain(post: str | None, unit: str) -> str | None:
    """Expand a bare fixer name in EVERY `&&` segment of a chain.

    `expand_fixer` only handled a single name, so a lane that wrote
    "dead_branch_insert && reg_split" (exactly how the registry lists them) had the whole
    string run as one shell command: `dead_branch_insert: not found`, post_ok false, and the
    unit was measured without its chain.
    """
    if not post:
        return post
    if isinstance(post, (list, tuple)):
        # A manifest row may carry "post": ["a","b"]. Joining must happen HERE: rendering the
        # list first produced "['reg_split']", which expand_fixer then treated as one command,
        # so the unit measured 97.96% and was refused at the install dry run.
        post = " && ".join(str(x) for x in post if str(x).strip())
    text = str(post).strip()
    if "," in text and "&&" not in text:
        # "fuse_split,local_sym_alias" is the spec form every MCP tool accepts; the INSTALLER
        # ran it as one shell command, so the unit verified at 100% in the tools and was
        # dropped at submit (lane44's auto_fn_800F5414_text).
        text = " && ".join(x.strip() for x in text.split(",") if x.strip())
    if "&&" not in text:
        return expand_fixer(text, unit)
    parts = [p.strip() for p in text.split("&&") if p.strip()]
    return " && ".join(expand_fixer(p, unit) or p for p in parts)


def register(unit: str, compiler: str | None = None, flags: list[str] | None = None,
             post: str | None = None, commit: bool = False) -> dict:
    if ":" not in unit:
        unit = f"main:{unit}"
    module, name = unit.split(":", 1)
    # The recipe for an OPEN unit is not a lane's to write: the lane manifest row carries
    # compiler/flags/post and tools/land_manifest.py registers them at land time. A lane that
    # called this script directly left uncommitted config entries the drain reverts
    # (wave_doctor calls it config-drift, and mid16 re-created them after the MCP guard landed).
    #
    # But "refusing" was not enough: two waves measured a winning recipe for an open unit and
    # it was thrown away, so the next lane re-derived it from the module default (defect #944:
    # main:fn_80130638 closes only at GC/1.2.5n; main:fn_80130638's successor wave started at
    # GC/2.6). The measured recipe is knowledge, not configuration, so an OPEN unit records it
    # as an advisory `hint` row - the same table recipe_get/lane_brief already read - and the
    # committed config is still written only by the orchestrator at land time.
    if os.environ.get("SFA_LAND") != "1":
        try:
            import sqlite3
            db = Path(__file__).resolve().parents[1] / "scratch" / "data" / "project.db"
            con = sqlite3.connect(db, timeout=30)
            row = con.execute("SELECT status FROM unit WHERE module=? AND name=?",
                              (module, name)).fetchone()
            con.close()
            if row and row[0] != "matched":
                if compiler or flags:
                    try:
                        import knowledge as _K  # noqa: PLC0415
                        _K.hint_put(name, compiler or "",
                                    [str(f) for f in (flags or [])], 100.0,
                                    "lane-pending")
                        kept = f"compiler/flags recorded as an advisory hint for {name}"
                    except Exception as exc:  # noqa: BLE001 - a hint must not fail a call
                        kept = f"hint not recorded ({exc})"
                else:
                    kept = "nothing to record"
                return {"unit": unit, "changed": [],
                        "pending": True,
                        "note": ("recipe for an OPEN unit: " + kept + "; the manifest row "
                                 "still carries compiler/flags/post and land_manifest "
                                 "registers them at land time (SFA_LAND=1 bypasses this as "
                                 "the orchestrator)")}
        except Exception:  # noqa: BLE001 - a missing DB must not block the orchestrator
            pass
    changed = []
    if compiler:
        mw = _load("unit_mw.json")
        mw[unit] = compiler
        # configure.py reads a main unit's recipe by *stem* and a module unit's by
        # `module:stem` (see install_units.stage). Writing only `main:fn_X` sets a key
        # nothing reads, so the verified recipe silently falls back to the default at
        # build time. Write both spellings for a main unit.
        if module == "main":
            mw[name] = compiler
        else:
            mw.setdefault(name, compiler)
        _save("unit_mw.json", mw)
        changed.append(f"mw={compiler}")
    if flags is not None:
        fl = _load("unit_flags.json")
        clean = _normalise([str(f) for f in flags])
        fl[unit] = clean
        if module == "main":
            fl[name] = clean
        else:
            fl.setdefault(name, clean)
        _save("unit_flags.json", fl)
        changed.append(f"flags={len(clean)} tokens")
    if post is not None:
        # expand_CHAIN, not expand_fixer: a post spelled "insdel_to_fixpoint,reg_copy,..."
        # is the spec form every MCP tool accepts, and expand_fixer leaves a comma list
        # untouched - the build then runs it as one shell command (rc=127) or, worse, a
        # non-command label reaches the ninja rule.
        try:
            post = expand_chain(post, unit)
        except Exception:  # noqa: BLE001 - expand_fixer is the old, narrower path
            post = expand_fixer(post, unit)
        # DEFECT #1375: a non-command value written here breaks EVERY rebuild of the unit,
        # because configure.py pastes unit_post.json verbatim into the ninja rule:
        #   postprocess =  && registered post (unit_post) && $python tools/link_alias.py ...
        # /bin/sh then dies with `syntax error near unexpected token '('`, the tree stops
        # reproducing the retail image, and link_screen blames the next candidate it screens
        # with attribution NONE - which blocks the whole install pipeline, not one unit.
        # The literal came from a knowledge row whose `post` was a human-readable label
        # ("registered post (unit_post)") rather than a command. Refuse it HERE, where the
        # unit name is known, instead of poisoning the build.
        _txt = str(post or "").strip()
        if _txt and "tools/" not in _txt and _txt not in ("true", ":"):
            raise ValueError(
                f"register_recipe: refusing to register a post for {unit} that is not a "
                f"shell command: {_txt[:120]!r}. A post must be a registered fixer chain "
                f"(expanded by expand_chain) or a command containing 'tools/'. "
                f"A label such as 'registered post (unit_post)' in a knowledge row is not "
                f"a recipe - fix the row, not the build (defect #1375).")
        po = _load("unit_post.json")
        # An EMPTY post is the absence of a post, and writing "" is not equivalent: the build
        # renders `<compile> -o ... && $post && link_alias ...`, so "" produced
        # `&&  &&` and broke the shell for main:auto_fn_8012706C_text (ninja rc=2, image hash
        # differs). Remove the key instead.
        if str(post).strip():
            po[unit] = post
            if module == "main":
                po[name] = post
            else:
                po.setdefault(name, post)
        else:
            po.pop(unit, None)
            if module == "main":
                po.pop(name, None)
        _save("unit_post.json", po)
        changed.append("post" if str(post).strip() else "post cleared")
    result = {"unit": unit, "changed": changed}
    if commit and changed:
        # Commit ONLY this unit's entries. `git add` on the three maps stages every other
        # lane's in-flight registration too, so a recipe_register for one unit once committed
        # another lane's experimental flags. Rebuild each file from HEAD plus our keys, keep
        # the displaced keys in the result so the caller knows what was dropped (the drain
        # reverts uncommitted registrations anyway).
        displaced: dict[str, list[str]] = {}
        stem = unit.rpartition(":")[2] or unit
        for name, mine in (("unit_mw.json", compiler), ("unit_flags.json", flags),
                           ("unit_post.json", post)):
            if mine is None:
                continue
            # `stem` is the unit's bare name, so a main unit keeps BOTH spellings the build
            # readers use (`fn_X` for configure.py, `main:fn_X` for the manifest/audit path).
            # Passing the file name here dropped the bare key and silently reverted a main
            # unit's registered post at commit time.
            held = _write_scoped(name, unit, stem)
            if held:
                displaced[name] = held
        msg = f"register recipe {unit}: {', '.join(changed)}"
        add = subprocess.run(["git", "add", *[f"config/GF7E01/{f}" for f in FILES]],
                             cwd=ROOT, capture_output=True, text=True)
        done = subprocess.run(["git", "-c", "user.name=decomp", "-c", "user.email=decomp@local",
                               "commit", "-q", "-m", msg],
                              cwd=ROOT, capture_output=True, text=True)
        result["displaced_other_entries"] = displaced
        result["committed"] = done.returncode == 0
        result["commit_msg"] = msg
        if done.returncode != 0:
            result["error"] = (done.stderr or done.stdout)[-400:]
            result["add_error"] = (add.stderr or "")[-200:]
    return result


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--compiler")
    ap.add_argument("--flags", default=None)
    ap.add_argument("--post", default=None)
    ap.add_argument("--commit", action="store_true")
    a = ap.parse_args(argv)
    flags = a.flags.split() if a.flags is not None else None
    print(json.dumps(register(a.unit, a.compiler, flags, a.post, a.commit), indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
