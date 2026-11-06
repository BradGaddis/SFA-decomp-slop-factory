#!/usr/bin/env python3
"""Unit-level work: what a unit is, whether it can be attempted, how it scores."""
from __future__ import annotations

import sys
from pathlib import Path

import db
import knowledge
import match as M
import paths
import unit as U


def _module_flags(module: str, flags: list[str] | None) -> list[str]:
    """See handlers.lanes._module_flags: the server caches `match` across edits."""
    from handlers.lanes import _module_flags as impl  # noqa: PLC0415
    return impl(module, flags)


def _extab(retail) -> bool | None:
    if not retail.is_file():
        return None
    out = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(retail)]).stdout
    return " extab " in out


def unit_brief(unit: str) -> dict:
    """Screen one unit, with the measured hint and any blocker that rules it out."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    screened = knowledge.screen(name, module)
    row = resolved["row"] or {}
    # A unit the split already counts as matched is not a candidate for a rebuild: the
    # screening only asks whether a blocker rules it out, so an installed unit came back
    # `candidate: true` next to a hint from a 9 % attempt, and a wave would redo it.
    open_unit = row.get("status") != "matched"
    return {
        "unit": name,
        "module": module,
        "blocked": [{"kind": k, "why": w} for k, w in screened["blocked"]],
        "notes": [{"kind": k, "why": w} for k, w in screened["notes"]],
        "candidate": bool(open_unit and not screened["blocked"]),
        "open": open_unit,
        "hint": knowledge.hint_get(name),
        "row": resolved["row"],
    }


def unit_info(unit: str) -> dict:
    """Artifact paths, the unit's measured size, extab ownership and data references."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    p = M.unit_paths(module, name)
    retail = p["retail"]
    row = resolved["row"] or {}
    info = {
        "unit": name,
        "module": module,
        "row": resolved["row"],
        "asm": paths.relative(p["asm"]),
        "asm_exists": p["asm"].is_file(),
        "retail": paths.relative(retail),
        # The .o on disk is an ELF container (24 header bytes + sections), so its file size
        # is not the unit's size: a 4-byte function's object is 724 bytes. The measured
        # sizes are the database's, which is what the split and the queue count.
        "retail_bytes": retail.stat().st_size if retail.is_file() else 0,
        "text_bytes": row.get("text_size"),
        "data_bytes": row.get("data_size"),
        "extab": _extab(retail),
        "data_refs": {},
        "data_refs_note": "",
    }
    if module != "main":
        info["data_refs_note"] = (
            "symbol table is config/GF7E01; REL data references are not resolved here"
        )
        return info
    import split_data as SD  # noqa: PLC0415 - heavy module, only needed for data refs

    refs = SD.referenced_data(retail, SD.load_symbols()) if retail.is_file() else {}
    info["data_refs"] = {
        f"{sym}": {"section": sec, "address": f"0x{addr:08X}", "size": size}
        for sym, (sec, addr, size) in refs.items()
    }
    return info


def _installed_object(module: str, name: str):
    """The object the build produced for a unit (what the gate hashes)."""
    sub = Path("build/GF7E01") / ("src" if module == "main" else f"{module}/src")
    return paths.ROOT / sub / f"{name}.o"


def match_score(unit: str, source: str | None = None, compiler: str | None = None,
                flags: list[str] | None = None, post: str = "") -> dict:
    """Byte-score a unit: the built object, or a source compiled with known flags.

    Without a source the candidate is the object build.ninja produced
    (build/GF7E01/[<module>/]src/<unit>.o), which is what the hash gate hashes. It used to
    be build/scratch/match/<module>__<unit>.o - a path only a previous sweep writes - so an
    installed, gate-accepted unit measured 0.0% with `why: no candidate object`.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    if source is None:
        installed = _installed_object(module, name)
        scratch = M.unit_paths(module, name)["obj"]
        candidate = installed if installed.is_file() else scratch
        score = M.score(module, name, candidate)
        return {"unit": name, "module": module, "compiled": False,
                "candidate": paths.relative(candidate), "score": score}
    # A wave's source lives in its own working directory (/var/tmp/w_*), which is an approved
    # exchange path: reading one is fine, writing stays inside the project.
    src = paths.input_path(source)
    if not src.is_file():
        raise ValueError(f"source does not exist: {paths.relative(src)}")
    # Score the way an install would: the exceptions retry, the build's registered
    # compiler/flags and the post chain all change the answer. Measured: 74 units were once
    # recorded as "text-exact, relocations differ" only because the candidate was built
    # without `-Cpp_exceptions on`, and a private pool symbol is retargeted by autopost.
    # `prepare_candidate` resolves the recipe once for every scoring tool, so match_score and
    # unit_score can no longer disagree about one candidate.
    from handlers.lanes import prepare_candidate  # noqa: PLC0415 - shares one chain
    out = prepare_candidate(f"{module}:{name}", str(src), compiler, flags, post)
    if not out.get("built"):
        return {"unit": name, "module": module, "compiled": False, "ok": False,
                "compiler": out.get("compiler"), "flags": out.get("flags"),
                "log": out.get("error", "")}
    score = out["score"]
    return {
        "unit": name,
        "module": module,
        "compiled": True,
        "ok": bool(score["ok"]) and bool(out.get("post_ok", True)),
        "compiler": out["compiler"],
        "flags": out["flags"],
        "post": out["post"],
        "post_ok": out.get("post_ok"),
        "score": score,
    }


def match_sweep(
    unit: str,
    source: str,
    fast: bool = False,
    jobs: int = 6,
    limit: int = 30,
) -> dict:
    """Compiler x optimisation matrix for one source; the winner is cached as a hint."""
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    # A wave's source lives in its own working directory (/var/tmp/w_*), which is an approved
    # exchange path: reading one is fine, writing stays inside the project.
    src = paths.input_path(source)
    if not src.is_file():
        raise ValueError(f"source does not exist: {paths.relative(src)}")
    if jobs < 1 or jobs > 32:
        raise ValueError("jobs must be between 1 and 32")
    out = M.WORK / "mcp-sweep" / name
    previous, U.MODULE = U.MODULE, module
    try:
        results = U.sweep(name, src, out, jobs=jobs, fast=fast)
    finally:
        U.MODULE = previous
    best = results[0] if results else None
    return {
        "unit": name,
        "module": module,
        "source": paths.relative(src),
        "combinations": len(results),
        "best": best,
        "results": results[:limit],
        "truncated": len(results) > limit,
    }


def unit_functions(unit: str) -> dict:
    """Function rows for one unit, in address order.

    The `function` table is the split's index and is never updated by a measurement or an
    install, so its status/match_pct stay 'asm'/0.0 even for a unit the gate accepted. This
    answered 0.0% for 4,383 function rows of 4,163 matched units. The unit's measured
    values are reported instead; the project does not measure functions separately.
    """
    resolved = paths.resolve_unit(unit)
    conn = db.connect()
    db.init(conn)
    row = resolved["row"] or {}
    status, pct = row.get("status"), row.get("match_pct")
    rows = [
        dict(r)
        for r in conn.execute(
            "SELECT name, address, size, kind FROM function "
            "WHERE module=? AND unit=? ORDER BY address",
            (resolved["module"], resolved["unit"]),
        )
    ]
    for r in rows:
        r["address_hex"] = f"0x{r['address']:08X}" if r["address"] is not None else None
        r["status"] = status
        r["match_pct"] = pct
    return {"unit": resolved["unit"], "module": resolved["module"],
            "count": len(rows), "status": status, "match_pct": pct,
            "functions": rows,
            "note": "status and match_pct are the unit's measured values; "
                    "functions are not measured separately"}


def unit_build_flags(unit: str) -> dict:
    """The compiler and flags the build actually uses for a unit.

    build.ninja already records the per-unit mwcc line. Reading it here removes a step every
    wave was repeating by hand (and getting wrong when the unit's registered flags differ from
    the project defaults).
    """
    import json as _json
    import re as _re

    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    conf = paths.ROOT / "config" / "GF7E01"
    try:
        mw = _json.loads((conf / "unit_mw.json").read_text())
        uf = _json.loads((conf / "unit_flags.json").read_text())
    except (OSError, ValueError):
        mw, uf = {}, {}
    ninja = paths.ROOT / "build.ninja"
    if not ninja.is_file():
        raise ValueError("build.ninja is missing; run configure.py first")
    text = ninja.read_text(errors="replace")
    sub = "src" if module == "main" else f"{module}/src"
    marker = f"build build/GF7E01/{sub}/{name}.o: mwcc "
    start = text.find(marker)
    if start < 0:
        return {"unit": name, "module": module, "found": False,
                "reason": "no compile rule: the unit has no source"}
    # A rule block ends at the first blank line; its variables are "  name = value" with Ninja's
    # trailing-$ line continuation.
    block = text[start:text.find("\n\n", start)].splitlines()
    variables: dict[str, list[str]] = {}
    current = None
    for line in block[1:]:
        m = _re.match(r"^  (\w+) = (.*)$", line)
        if m:
            current = m.group(1)
            variables[current] = [m.group(2).rstrip("$").strip()]
        elif current and line.startswith("    "):
            variables[current].append(line.strip().rstrip("$").strip())
        else:
            current = None
    cflags = " ".join(x for x in variables.get("cflags", []) if x)
    bare, qualified = mw.get(name), mw.get(f"{module}:{name}")
    # Two spellings are legal, and a unit can carry both with different values (48 do).
    # The qualified key is the more specific fact, and configure.py reads the bare stem for
    # a main unit - so a conflict is reported instead of silently preferring one.
    registered = qualified or bare
    conflict = None
    if bare is not None and qualified is not None and bare != qualified:
        conflict = {"bare": bare, "qualified": qualified}
    return {
        "unit": name,
        "module": module,
        "found": True,
        "compiler": " ".join(variables.get("mw_version", [])),
        "cflags": cflags,
        # The per-unit recipe as registered, not a token-prefix guess over the build line:
        # the old filter emitted `-inline` and `-fp_contract` without their values and
        # `-O4,p` twice, so a wave that re-used it compiled a different command.
        "registered_compiler": registered,
        "registration_conflict": conflict,
        "registered_flags": (uf.get(name) or uf.get(f"{module}:{name}") or None),
        "extra_flags_from_config": list(uf.get(name) or uf.get(f"{module}:{name}") or []),
        "postprocess": " ".join(variables.get("postprocess", [])),
    }


def joined_score(units: list[str], source: str, compiler: str = "",
                 flags: list[str] | None = None, limit: int = 20) -> dict:
    """Score one source against the concatenation of a contiguous run of retail units.

    A TU join replaces several per-function split units with ONE object that owns all of their
    ranges, so no single unit's object is the reference: the reference is the run's `.text` laid
    end to end, with each member's relocations shifted by the bytes before it. Without this check
    a joined source looks "almost right" against the first unit and wrong against the rest.
    """
    import tempfile
    from pathlib import Path as _Path

    names = [n for n in units if n]
    if not names:
        raise ValueError("units must list at least one unit")
    resolved = [paths.resolve_unit(n) for n in names]
    module = resolved[0]["module"]
    if any(r["module"] != module for r in resolved):
        raise ValueError("all units of a joined run must be in the same module")
    src = paths.input_path(source)
    if not src.is_file():
        raise ValueError(f"source does not exist: {paths.relative(src)}")
    comp = compiler
    fl = list(flags or [])
    if not comp or not fl:
        conf = paths.ROOT / "config" / "GF7E01"
        try:
            import json as _json
            wj = _json.loads((conf / "unit_mw.json").read_text())
            fj = _json.loads((conf / "unit_flags.json").read_text())
            key = f"{module}:{resolved[0]['unit']}"
            # The build's default is GC/2.6 (configure.py), and install_units' verify uses
            # the same default. GC/1.3 here measured a joined run at a compiler the link
            # would not use.
            comp = comp or wj.get(key) or wj.get(resolved[0]["unit"]) or "GC/2.6"
            fl = fl or list(fj.get(key) or fj.get(resolved[0]["unit"]) or ["-O4,p"])
        except Exception:
            comp = comp or "GC/2.6"
            fl = fl or ["-O4,p"]
    obj = _Path(tempfile.mkdtemp(prefix="joined-")) / "joined.o"
    ok, log = M.build(src, obj, comp, fl)
    if not ok:
        return {"ok": False, "compiler": comp, "flags": fl, "error": log[-800:]}
    # reference: the run's retail .text concatenated in order, relocations shifted per member
    ref_text = b""
    ref_rels: list[str] = []
    per_unit: list[dict] = []
    for r in resolved:
        retail = M.unit_paths(module, r["unit"])["retail"]
        if not retail.is_file():
            raise ValueError(f"missing retail object for {r['unit']}")
        blob = M.section_bytes(retail).get(".text", b"")
        shift = len(ref_text)
        for line in M.relocations(retail).get(".text", []):
            off, rest = line.split(" ", 1)
            ref_rels.append(f"{int(off, 16) + shift:08X} {rest}")
        ref_text += blob
        per_unit.append({"unit": r["unit"], "bytes": len(blob)})
    cand_text = M.section_bytes(obj).get(".text", b"")
    words = min(len(ref_text), len(cand_text)) // 4
    same = sum(1 for i in range(words)
               if ref_text[i * 4:i * 4 + 4] == cand_text[i * 4:i * 4 + 4])
    cand_rels = M.relocations(obj).get(".text", [])
    bad_rels = [f"want {a} got {b}" for a, b in zip(sorted(ref_rels), sorted(cand_rels)) if a != b]
    reloc_equal = not bad_rels and len(ref_rels) == len(cand_rels)
    size_match = len(ref_text) == len(cand_text)
    # `ok` is the joined run's acceptance bar. It used to be the literal True for any source
    # that compiled, so a 12-byte stub scored `ok: true` at text_pct 0 against a 2272-byte
    # run - the one field a join wave checks before submitting.
    ok = bool(size_match and words and same == words and reloc_equal)
    return {
        "ok": ok,
        "module": module,
        "run": per_unit,
        "reference_bytes": len(ref_text),
        "candidate_bytes": len(cand_text),
        "size_match": size_match,
        "words_equal": same,
        "words": words,
        "text_pct": round(100.0 * same / words, 2) if words else 0.0,
        "relocations_equal": reloc_equal,
        "relocation_deltas": bad_rels[:limit],
        "candidate": paths.relative(obj) if str(obj).startswith(str(paths.ROOT)) else str(obj),
    }


def unit_diff(unit: str, source: str, compiler: str | None = None,
              flags: list[str] | None = None, limit: int = 25,
              post: str = "") -> dict:
    """Where the candidate and retail instructions diverge, with both sides side by side.

    A percentage says how much is wrong; this says which instruction. The unit's registered
    post steps are applied first, so a relocation delta is a real target difference and not the
    private pool symbol the build would have retargeted.
    """
    from pathlib import Path as _Path  # noqa: PLC0415

    import insn_diff  # noqa: PLC0415 - only needed when a diff is asked for
    from handlers.lanes import prepare_candidate  # noqa: PLC0415 - one shared chain

    out = prepare_candidate(unit, source, compiler, flags, post)
    if not out.get("built"):
        return {"built": False, "compiler": out.get("compiler"),
                "flags": out.get("flags"), "error": out.get("error", "")}
    obj = out["obj"]
    retail = out["retail"]
    result = insn_diff.diff(_Path(obj), _Path(retail), limit)
    result["built"] = True
    result["compiler"] = out["compiler"]
    result["flags"] = out["flags"]
    result["post"] = out["post"]
    result["post_ok"] = out.get("post_ok")
    result["pct"] = out["score"].get("pct")
    result["reloc_equal"] = out["score"].get("reloc_equal")
    # `installable` is the verdict, so it has to include the chain that was supposed to make
    # the object exact. A failed manifest post left `installable: true` beside a body the
    # post was meant to repair, which is a green light for the wrong object.
    if not out.get("post_ok", True):
        result["installable"] = False
        result["post_log"] = out.get("post_log", "")
    return result


def dead_code(unit: str) -> dict:
    """Instruction ranges in the retail object that no branch reaches.

    A unit with a large unreachable range carries an inlined helper whose argument was constant
    folded; every reconstruction loses it to dead-code elimination, so the unit cannot reach 100%
    until that body is reproduced deliberately. Knowing the size decides whether to try.
    """
    import reachability

    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    retail = M.unit_paths(module, name)["retail"]
    if not retail.is_file():
        raise ValueError(f"missing retail object for {name}")
    result = reachability.analyse(retail)
    result["unit"] = name
    result["module"] = module
    return result


def unit_sections(unit: str, source: str, compiler: str | None = None,
                  flags: list[str] | None = None, post: str = "") -> dict:
    """The acceptance check: does the candidate match its split object in EVERY section?

    `unit_score` compares .text and relocations and says nothing about the other allocatable
    sections. 115 units passed it while differing in .text length, extab, .sdata2 or .bss, and one
    .bss difference moved every symbol after it and failed all 23 hash targets at once. This is the
    check that predicts the gate, so a wave should run it before every submit.
    """
    import tempfile  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    out = prepare_candidate(unit, source, compiler, flags, post)
    if not out.get("built"):
        return {"unit": name, "module": module, "built": False,
                "error": (out.get("error") or "")[-800:]}
    retail = M.unit_paths(module, name)["retail"]
    cand = Path(out["obj"])
    a, b = M.section_map(cand), M.section_map(retail)
    diff = []
    for key in sorted(set(a) | set(b)):
        av, bv = a.get(key), b.get(key)
        if av is None:
            diff.append(f"{key} not in candidate (retail {bv[1]} B)")
        elif bv is None:
            if av[1]:
                diff.append(f"{key} not in retail ({av[1]} B)")
        elif av[1] != bv[1]:
            diff.append(f"{key} {av[1]} B vs retail {bv[1]} B")
        elif av[2] != bv[2]:
            diff.append(f"{key} contents differ")
    score = out.get("score") or {}
    post_ok = bool(out.get("post_ok", True))
    # `ok` is the acceptance bar, so a failed manifest post cannot leave it green: the post
    # is the step that makes some units exact, and scoring the object without it measured a
    # different object than an install would build (match_score already folded post_ok in).
    verdict = "sections match" if not diff else "; ".join(diff[:4])
    if not post_ok:
        verdict = "post chain failed: " + (out.get("post_log") or "").strip()[-300:]
    return {"unit": name, "module": module, "built": True,
            "pct": score.get("pct"), "ok": bool(score.get("ok")) and post_ok,
            "post_ok": post_ok,
            "reloc_equal": score.get("reloc_equal"),
            "sections_match": not diff, "section_diff": diff,
            "verdict": verdict}
