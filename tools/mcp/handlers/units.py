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
    # DEFECTS #1129/#1142: a unit whose split entry is an ASM BLOCK can be authored to 100 %
    # and still be uninstallable until config/GF7E01/asm_allowed.json names it - and unit_brief
    # only said status='asm', so a lane spent a wave on fn_8016EE74 before discovering the
    # allow-list. Say it here, up front, with the exact file to edit.
    asm_origin = None
    try:
        from asm_provenance import asm_gate, provenance as _prov  # noqa: PLC0415
        src = M.unit_paths(module, name)["src"]
        text = src.read_text(errors="replace") if src.is_file() else ""
        gate = asm_gate(f"{module}:{name}", src) if text else {"has_asm": False}
        has_asm = bool(gate.get("has_asm")) or "__asm__" in text
        if row.get("status") == "asm" or has_asm:
            proof = _prov(f"{module}:{name}", src if text else None)
            asm_origin = {
                "asm_origin": True,
                "assembly_allowed": bool(proof["proven"]),
                "evidence": proof["why"],
                "means": ("this unit's original was ASSEMBLY when the evidence says so: an "
                          "assembled retail object, an assembler-only instruction, a shipped "
                          "SDK/MSL asm definition, or a vendor-asm tail. Then keep the asm "
                          "block and it installs at byte-exactness. When provenance says the "
                          "retail object is compiler output, the body must be C - an asm "
                          "block is a transcription and is demoted."),
            }
    except Exception:  # noqa: BLE001 - the note must never break the brief
        asm_origin = None
    # DEFECT #1189: a call with no declaration compiles under C89 implicit-int and silently
    # DROPS float arguments, which no source diff can explain. Surface it in the brief (one
    # readelf per unit, cheap) so a lane declares the prototype before editing the call site.
    implicit = None
    try:
        import implicit_calls as _IC  # noqa: PLC0415
        pths = M.unit_paths(module, name)
        if pths["src"].is_file() and pths["retail"].is_file():
            _found = _IC.scan(pths["src"], pths["retail"])
            if _found.get("implicit_calls"):
                implicit = _found
    except Exception:  # noqa: BLE001 - an advisory check must never break the brief
        implicit = None
    return {
        "unit": name,
        "module": module,
        "blocked": [{"kind": k, "why": w} for k, w in screened["blocked"]],
        "notes": [{"kind": k, "why": w} for k, w in screened["notes"]],
        **(asm_origin or {}),
        **({"implicit_calls": implicit["implicit_calls"],
            "implicit_calls_means": implicit["means"]} if implicit else {}),
        "candidate": bool(open_unit and not screened["blocked"]),
        "open": open_unit,
        "hint": knowledge.hint_get(name),
        "row": resolved["row"],
        "metric_note": ("row.match_pct and hint.pct are POSITIONAL; body_measure.seq_exact "
                        "(and folded_exact) are the aligned measures. A 100% on one scale is "
                        "not comparable to a number on the other."),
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
                flags: list[str] | None = None, post: str = "",
                src: str | None = None) -> dict:
    """Byte-score a unit: the built object, or a source compiled with known flags.

    Without a source the candidate is the object build.ninja produced
    (build/GF7E01/[<module>/]src/<unit>.o), which is what the hash gate hashes. It used to
    be build/scratch/match/<module>__<unit>.o - a path only a previous sweep writes - so an
    installed, gate-accepted unit measured 0.0% with `why: no candidate object`.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    # `unit_sections` calls this argument `src`; a lane that passed `src` here scored the
    # BUILT object (compiled:false) and read its 100% as a fresh compile of the body.
    source = source or src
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
    # The progress tuple belongs at the TOP level: a lane asked match_score for pct/seq_exact/
    # size and, seeing only the echoed flag list beside a nested `score`, concluded the tool
    # had failed (lane63). Both shapes are returned; nothing is removed.
    metrics: dict = {}
    try:
        import body_report as _BR  # noqa: PLC0415
        metrics = _BR.metrics(Path(out["obj"]), Path(out["retail"]))
    except Exception:  # noqa: BLE001 - the tuple is additive
        metrics = {}
    row = {
        "unit": name,
        "module": module,
        "compiled": True,
        "ok": bool(score["ok"]) and bool(out.get("post_ok", True)),
        "compiler": out["compiler"],
        "flags": out["flags"],
        "post": out["post"],
        "post_ok": out.get("post_ok"),
        "score": score,
        "pct": score.get("pct"),
    }
    for key in ("size_equal", "seq_exact", "folded_exact", "size", "positional_pct"):
        if key in metrics:
            row[key] = metrics[key]
    return row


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


def _dedupe_flag_groups(raw) -> list[str]:
    """A flag list with repeated option GROUPS collapsed, parsed from any stored spelling.

    DEFECT #1077: body_measure.flags was handed to `.split()`, which on a JSON list turns
    `["-O4,p", "-opt", "nocse"]` into tokens with quotes and brackets and, when the same groups
    were written several times by successive registers, reports them all:
    `-sdata 0 -sdata2 0 -sdata 0 -sdata2 0 -use_lmw_stmw off x5 -opt nocommonsubs x3`. The
    recipe still compiles (mwcc ignores a repeat) but `recipe_disagreement` then reports a false
    mismatch and a reader cannot see the real recipe. Groups are an option and its argument.
    """
    import json as _json  # noqa: PLC0415
    toks: list[str]
    if isinstance(raw, (list, tuple)):
        toks = [str(t) for t in raw]
    else:
        text = str(raw or "").strip()
        if text.startswith("[") or text.startswith("(\""):
            try:
                toks = [str(t) for t in _json.loads(text)]
            except ValueError:
                toks = text.split()
        else:
            toks = text.split()
    out: list[str] = []
    seen: set[tuple] = set()
    i = 0
    while i < len(toks):
        tok = toks[i].strip().strip('"\'')
        if not tok:
            i += 1
            continue
        arg = None
        if (tok.startswith("-") and i + 1 < len(toks)
                and not str(toks[i + 1]).startswith("-")
                and "," not in tok):
            arg = str(toks[i + 1]).strip().strip('"\'')
        group = (tok, arg)
        step = 2 if arg is not None else 1
        if group not in seen:
            seen.add(group)
            out.append(tok)
            if arg is not None:
                out.append(arg)
        i += step
    return out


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
        # A unit with no compile rule is the normal case for a lane: it is about to install
        # one. The build will then use the REGISTERED recipe, so answer with that instead of
        # a dead end - a manifest has to name compiler/flags, and naming them wrongly replaces
        # the recipe the project intends.
        try:
            import handlers.lanes as _L  # noqa: PLC0415

            def _tokens(value) -> list[str]:
                if isinstance(value, str):
                    try:
                        return [str(t) for t in _json.loads(value)]
                    except ValueError:
                        return value.split()
                return [str(t) for t in (value or [])]

            def _opt_off(toks: list[str]) -> bool:
                return any(t == "-opt" and i + 1 < len(toks) and toks[i + 1] == "off"
                           for i, t in enumerate(toks))

            # Resolve the raw REGISTRATION before asking resolve_recipe. For an open unit
            # resolve_recipe deliberately DROPS a registered `-opt off` and substitutes the
            # optimiser-on flags (defect #875), so looking only at its answer made every
            # placeholder look like a real recipe and sent lanes off with a `would_use` that
            # the build will never use (`unit_build_flags` reported placeholder=False for
            # all 28 registered `-opt off` units). The registered tokens are the fact this
            # tool exists to report; the resolved ones stay for comparison.
            registered = _tokens(uf.get(f"{module}:{name}") or uf.get(name))
            comp, fl = _L.resolve_recipe(module, name, None, None)
            _, _, posts = _L._conf()
            post = posts.get(f"{module}:{name}") or posts.get(name) or ""
            placeholder = _opt_off(registered) or _opt_off(fl)
            sibling = None
            if placeholder:
                # `-opt off` is a placeholder recipe for an unreconstructed asm unit: nothing
                # can ever match it (m9:fn_12_C5E0 compiles to 1090 words under it instead of
                # 926). Offer the module's real recipe instead of a dead end.
                try:
                    import sqlite3 as _sqs  # noqa: PLC0415
                    _cs = _sqs.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=30)
                    try:
                        own_names = {r[0] for r in _cs.execute(
                            "SELECT name FROM unit WHERE module=?", (module,))}
                    finally:
                        _cs.close()
                except Exception:  # noqa: BLE001 - the split is optional evidence
                    own_names = {name}
                picks: dict[tuple, int] = {}
                for key, value in (uf or {}).items():
                    # Both spellings are live: install_units writes `module:stem`, configure
                    # writes a bare stem. A bare key only counts when this module owns it.
                    if ":" in key:
                        kmod, _, kname = key.rpartition(":")
                        if kmod != module or kname not in own_names:
                            continue
                    elif key not in own_names:
                        continue
                    toks = _tokens(value)
                    if not toks or _opt_off(toks):
                        continue
                    stem = tuple(toks)
                    picks[stem] = picks.get(stem, 0) + 1
                if picks:
                    best = max(picks, key=picks.get)
                    sibling = {"flags": list(best), "used_by": picks[best]}
            observed = None
            try:
                import sqlite3 as _sq  # noqa: PLC0415
                _c = _sq.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=30)
                _row = _c.execute(
                    "SELECT compiler, flags, seq_exact FROM body_measure WHERE unit=? "
                    "ORDER BY size_equal DESC, seq_exact DESC LIMIT 1",
                    (f"{module}:{name}",)).fetchone()
                _c.close()
                if _row:
                    observed = {"compiler": _row[0],
                                "flags": _dedupe_flag_groups(_row[1]),
                                "seq_exact": _row[2]}
            except Exception:  # noqa: BLE001
                observed = None
            mismatch = bool(observed and observed.get("compiler")
                            and observed.get("flags") and
                            (observed["compiler"] != comp or observed["flags"] != list(fl)))
            return {"unit": name, "module": module, "found": False, "installed": False,
                    "observed_recipe": observed,
                    "recipe_disagreement": mismatch,
                    "reason": ("no compile rule yet (unit not installed); the registered "
                               "recipe is a PLACEHOLDER (-opt off) and cannot match"
                               if placeholder else
                               "no compile rule yet (unit not installed); the build will use "
                               "the registered recipe"),
                    "placeholder_recipe": bool(placeholder),
                    "registered_flags": registered,
                    "compiler": comp, "flags": fl, "post": post,
                    "would_use": None if placeholder else
                                 {"compiler": comp, "flags": fl, "post": post,
                                  "cflags": _full_cflags(fl)},
                    **({"sibling_recipe": sibling} if sibling else {})}
        except Exception:  # noqa: BLE001 - the ninja answer is the primary one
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
    # A joined run is still one translation unit: if the body only C++ can parse, compiling
    # it with the .c spelling fails at the parser and says nothing about the units.
    effective = src
    try:
        from handlers.lanes import cpp_required  # noqa: PLC0415
        need, _why = cpp_required(module, resolved[0]["unit"], src)
        if need:
            effective = obj.parent / "joined.cp"
            effective.write_text(src.read_text(errors="replace"))
    except Exception:  # noqa: BLE001 - detection must not block a measurement
        pass
    ok, log = M.build(effective, obj, comp, fl)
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


def _apply_row_classes(result: dict, obj: Path, retail: Path, P) -> None:
    """Classify a diff's rows, naming a word-ORDER residual as `order`, not `semantic`.

    When the size and the register-folded instruction multiset both equal retail's and words
    still differ, every one is a MOVED instruction: the repair is an ordering fixer, not a
    source rewrite. Classifying those rows `semantic` sent a lane to rewrite correct
    expressions while `addr_form_pre --allow-reorder` closed the unit (lane157 #434).
    """
    order_only = False
    try:
        import body_report as _BRu  # noqa: PLC0415
        mm = _BRu.metrics(obj, retail)
        # An EXACT body trivially satisfies both facts; "order" must mean there ARE moved
        # words left, so require a residual.
        order_only = bool(mm.get("size_equal") and mm.get("multiset_equal")
                          and (result.get("difference_count") or 0) > 0)
    except Exception:  # noqa: BLE001 - the classifier must not depend on this
        order_only = False
    if order_only:
        result["residual_class"] = "order"
        result["proposed_fixers"] = ["addr_form_pre --allow-reorder", "sched_move",
                                     "word_move", "sched_swap --masked"]
        result["order_note"] = ("size and register-folded instruction multiset both equal "
                                "retail's: the remaining rows are MOVED instructions, so an "
                                "ordering fixer is the repair - do not rewrite the expressions")
    for row in result.get("first_differences") or []:
        # `class` is the semantic repair class; `kind` is the STRUCTURAL shape the insn_diff
        # vocabulary documents (substituted / candidate-only / retail-only). Most rows carried
        # only `class`, so a consumer reading `kind` got None for them (lane230 #694).
        if not row.get("kind"):
            if not row.get("candidate") and row.get("retail"):
                row["kind"] = "retail-only"
            elif row.get("candidate") and not row.get("retail"):
                row["kind"] = "candidate-only"
            else:
                row["kind"] = "substituted"
        row["class"] = P._classify_pair(row.get("candidate", ""),
                                        row.get("retail", "")) or "semantic"
        if order_only and row["class"] in ("semantic", "displacement"):
            row["merged_class"] = row["class"]
            row["class"] = "order"
    # (offset_space, offset) is NOT unique: the same number can name an instruction in both
    # coordinate spaces, and a substituted row and a one-sided row can share it (lane226 #665).
    # Give every row a stable unique key so a consumer keying by it cannot lose one.
    for n, row in enumerate(result.get("first_differences") or []):
        row.setdefault("row_key", f"{row.get('offset_space') or 'retail'}:"
                                 f"{row.get('offset')}#{n}")
    if result.get("first_differences"):
        result["row_key_means"] = "row_key is UNIQUE per row (space:offset#index)"


def unit_diff(unit: str, source: str | None = None, compiler: str | None = None,
              flags: list[str] | str | None = None, limit: int = 25,
              post: str = "", diagnose: int = -1,
              src: str | None = None) -> dict:
    """Where the candidate and retail instructions diverge, with both sides side by side.

    A percentage says how much is wrong; this says which instruction. The unit's registered
    post steps are applied first, so a relocation delta is a real target difference and not the
    private pool symbol the build would have retargeted.
    """
    from pathlib import Path as _Path  # noqa: PLC0415

    # unit_diff used `module`/`name` below without ever defining them, so ANY post argument
    # raised NameError (unit_diff: name 'module' is not defined) - hidden until a bare fixer
    # name or a wrapped chain reached that path.
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    import insn_diff  # noqa: PLC0415 - only needed when a diff is asked for
    if getattr(insn_diff, "Cs", None) is None:
        # The capstone probe is a module-level import cached in sys.modules; if capstone was
        # installed after the server process started (or the probe import once failed), the
        # cached module keeps Cs=None forever and every diff falls back to objdump. Re-exec
        # the probe; once capstone is importable the reload is a one-time cost.
        import importlib  # noqa: PLC0415
        try:
            importlib.reload(insn_diff)
        except Exception:
            pass
    from handlers.lanes import prepare_candidate  # noqa: PLC0415 - one shared chain
    source = source or src
    if isinstance(flags, str):
        # A lane pasted a flag line; every sibling tool takes a list. Split it rather than
        # rejecting the call (lane42).
        flags = flags.split() or None
    if not source:
        # unit_sections falls back to the best stored body; unit_diff is its sibling and
        # answered with a hard `source: Missing key` (lane37).
        try:
            import cand_store  # noqa: PLC0415
            import tempfile  # noqa: PLC0415
            for row in cand_store.get(f"{module}:{name}", min_pct=0.0, limit=1):
                body = row.get("src") or ""
                if not body:
                    continue
                if "\n" not in body and len(body) < 4096 and Path(body).is_file():
                    source = body
                else:
                    d = Path(tempfile.mkdtemp(prefix="diff-", dir=paths.ROOT / "build" / "scratch"))
                    suffix = ".cp" if row.get("suffix") == ".cp" else ".c"
                    fp = d / f"{name}{suffix}"
                    fp.write_text(body)
                    source = str(fp)
                break
        except Exception:  # noqa: BLE001
            pass
    if not source:
        raise ValueError("unit_diff: pass source (or src); no stored body is available")

    # `post` takes a shell command, but `post_chain` takes fixer NAMES; a lane passed
    # "reg_split" and got `/bin/sh: reg_split: command not found`. Accept a bare registered
    # fixer name and expand it.
    post_source = "caller"
    if not post or not str(post).strip():
        # unit_diff measured the implicit 3-step chain while measure_batch/unit_sections use the
        # unit's REGISTERED chain, so a reg_split-dependent unit read as failing here and
        # installable there (lane133 #331). Default to the same stored chain.
        try:
            import measure_batch as _MB  # noqa: PLC0415
            post = _MB.stored_post(f"{module}:{name}") or post
            post_source = "stored" if post else "none"
        except Exception:  # noqa: BLE001
            pass
    post = _normalise_post(post, module, name)
    # A lane naturally writes the FIXER SCRIPT name (`w_base_materialise_fix.py`), which ran as
    # a shell command: "/bin/sh: w_base_materialise_fix.py: command not found" (lane92). Map a
    # bare script name onto the fixer NAME the chain understands.
    try:
        from handlers.protofast import FIXERS  # noqa: PLC0415
        _script_to_name = {spec[0]: nm for nm, spec in FIXERS.items()}
        def _fix_script_token(tok: str) -> str:
            base = tok.rsplit("/", 1)[-1]
            return _script_to_name.get(base, tok)
        if isinstance(post, list):
            post = [_fix_script_token(str(t)) for t in post]
        elif isinstance(post, str) and post.strip().endswith(".py") and " " not in post.strip():
            post = _fix_script_token(post.strip())
    except Exception:  # noqa: BLE001 - a mapping hiccup must not stop a measurement
        pass
    # A C++ body is installable only under the RIGHT exceptions setting, and the default retry
    # adds `-Cpp_exceptions on` - which CREATES 8 B .extab + 12 B .extabindex when retail owns
    # neither, so a byte-perfect body was reported as a failure (lane56's four m4 units, twice
    # in this file's own history). Infer the setting from retail's own sections whenever the
    # caller did not name one.
    inferred_flags = None
    try:
        if Path(source).suffix.lower() in (".cp", ".cpp", ".cc", ".cxx"):
            retail_pre = M.unit_paths(module, name)["retail"]
            have = M.section_map(retail_pre)
            explicit = list(flags or [])
            if not any("Cpp_exceptions" in f for f in explicit):
                want = "on" if any(k in have for k in (".extab", ".extabindex")) else "off"
                if explicit:
                    flags = [*explicit, "-Cpp_exceptions", want]
                else:
                    from handlers.lanes import resolve_recipe  # noqa: PLC0415
                    comp0, opts0 = resolve_recipe(module, name, compiler, None)
                    compiler = compiler or comp0
                    flags = [*opts0, "-Cpp_exceptions", want]
                inferred_flags = list(flags)
    except Exception:  # noqa: BLE001 - inference must never block a measurement
        inferred_flags = None
    out = prepare_candidate(unit, source, compiler, flags, post)
    if inferred_flags:
        out["flags_inferred"] = inferred_flags
    if not out.get("built"):
        # Keep the SUCCESS shape. Callers read first_differences/relocation_deltas/size
        # unconditionally, and a compile failure answered without them raised
        # `TypeError: 'NoneType' object is not iterable` instead of showing the compiler's
        # diagnostic (lane103 #201).
        return {"built": False, "compiler": out.get("compiler"),
                "flags": out.get("flags"), "error": out.get("error", ""),
                "difference_count": None, "text_pct": None,
                "first_differences": [], "relocation_deltas": [],
                "relocations_equal": False, "sections_equal": False,
                "installable": False, "post_ok": out.get("post_ok"),
                "size": {"candidate_bytes": None, "retail_bytes": None},
                "size_equal": False, "seq_exact": None, "folded_exact": None}
    obj = out["obj"]
    retail = out["retail"]
    result = insn_diff.diff(_Path(obj), _Path(retail), limit)
    result["built"] = True
    result["compiler"] = out["compiler"]
    result["flags"] = out["flags"]
    result["post"] = out["post"]
    result["post_ok"] = out.get("post_ok")
    # A refusal and an ignored post looked identical: `post` alone does not say whether the
    # chain ran, and unit_diff had no per-step outcomes (lane126 #317). Same shape as
    # diff_report.
    result["post_ran"] = out.get("post") or []
    result["post_steps"] = out.get("post_steps") or []
    result["post_command"] = out.get("post_command") or ""
    result["post_log_tail"] = (out.get("post_log") or "")[-500:]
    result["pct"] = out["score"].get("pct")
    result["reloc_equal"] = out["score"].get("reloc_equal")
    # unit_score's consumers read size/seq_exact/folded_exact; unit_diff is used as a
    # replacement for it and answered only text_pct/first_differences, so a caller that pulled
    # `folded_exact` from the diff silently got nothing (lane29). Same numbers, one shape.
    try:
        import body_report as _BR  # noqa: PLC0415
        _m = _BR.metrics(Path(obj), Path(retail))
        result["seq_exact"] = _m["seq_exact"]
        result["folded_exact"] = _m["folded_exact"]
        result["size"] = _m.get("size") or {}   # words, as unit_score reports them
        result["size_equal"] = bool(_m.get("size_equal"))
    except Exception:  # noqa: BLE001 - the diff is the product, the tuple is extra
        pass
    # `installable` is the verdict, so it has to include the chain that was supposed to make
    # the object exact. A failed manifest post left `installable: true` beside a body the
    # post was meant to repair, which is a green light for the wrong object.
    if not out.get("post_ok", True):
        result["installable"] = False
        result["post_log"] = out.get("post_log", "")
    # DEFECT #1149: `post=''` means "raw" to body_report/unit_sections and "the unit's stored
    # chain" here, so the same body read 243 words in one tool and 245 in another, and a body
    # that diffed clean under a substituted chain was reported installable while unit_sections
    # refused it. Name the chain that ran, and never answer installable on the diff alone: the
    # install gate is unit_sections.verdict, so cross-check it and say when they disagree.
    result["post_source"] = post_source
    if result.get("installable"):
        try:
            import unit_sections as _US  # noqa: PLC0415
            import handlers.lanes as _L  # noqa: PLC0415
            _out = _L.prepare_candidate(unit, str(source), compiler, flags, post)
            _ok, _why = _US.verdict(unit, str(source), _out, post) if _out.get("built") else (
                False, ["does not compile under the gate"])
            if not _ok:
                result["installable"] = False
                result["installable_disagrees_with_unit_sections"] = _why[:4]
                result["installable_means"] = (
                    "the diff alone said clean; the install predicate refused this body - "
                    "trust the refusal (see installable_disagrees_with_unit_sections)")
        except Exception as exc:  # noqa: BLE001 - a cross-check must not break the diff
            result["installable_crosscheck"] = f"unavailable: {type(exc).__name__}: {exc}"
    # Per-word database diagnostics. These are RECALLS of project history (atlas rows, phantom
    # argument audits, saved-register pops, past attempts, findings) - guesses, never proof.
    try:
        from handlers import prototyping as _P  # noqa: PLC0415
        import handlers.diagnose as _DG  # noqa: PLC0415
        _apply_row_classes(result, _Path(obj), _Path(retail), _P)
        rows = result.get("first_differences") or []
        _DG.annotate(rows, out.get("module") or "", out.get("unit") or "",
                     budget=diagnose, off_key="offset")
        result["guesses_caveat"] = _DG.GUESS_CAVEAT
        # One module-wide recall was repeated verbatim on 30-50 rows, burying the diff
        # (lane34), and a per-ROW dedupe still repeated the same two sentences on nearly
        # every row because each row's list carried one row-specific extra guess
        # (lane224 #676). Emit every distinct guess ONCE in `guesses_index` and let a row
        # reference it by index: the diff keeps every recall, at a fraction of the payload.
        index: list[dict] = []
        ids: dict[tuple, int] = {}
        for row in rows:
            guesses = row.get("guesses")
            if not guesses:
                continue
            refs = []
            for g in guesses:
                key = (g.get("source"), g.get("note"), g.get("confidence"))
                if key not in ids:
                    ids[key] = len(index)
                    index.append(g)
                refs.append(ids[key])
            row["guesses"] = refs
        if index:
            result["guesses_index"] = index
            result["guesses_means"] = (
                "each row's `guesses` is a list of INDICES into this table; the same recall is "
                "stored once however many rows share it")
            result["distinct_guess_sets"] = len(index)
    except Exception:  # noqa: BLE001 - diagnostics must never break a diff
        pass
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


def _full_cflags(extra: list[str]) -> str:
    """The build's complete mwcc line for a unit: base CFLAGS plus the registered extras.

    `would_use.flags` is only the unit's EXTRA flags. A lane compared that to the ninja rule
    and concluded the tools measure with a reduced recipe; the tools do prepend CFLAGS, and
    this field makes the full line visible.
    """
    try:
        import match as _M  # noqa: PLC0415
        return " ".join([*_M.CFLAGS, *extra])
    except Exception:  # noqa: BLE001
        return " ".join(extra)


def _lane_notices(lane: str) -> list:
    try:
        import handlers.protofast as _PF  # noqa: PLC0415
        return _PF._lane_touch(lane)
    except Exception:  # noqa: BLE001
        return []


def _post_used_compact(value) -> str:
    """The post that produced a verdict, described rather than transcribed (defect #1140).

    `post_used` was the expanded 79-step `&&` chain - one ~10 KB single line that dwarfed every
    other field in a unit_sections reply while `post_steps` already carried the same information
    per step. A short chain is returned verbatim; a long one becomes the step names plus a
    character count, and `post_command` keeps the exact text for reproduction.
    """
    import re as _re  # noqa: PLC0415

    text = str(value or "")
    if len(text) <= 400:
        return text
    names = _re.findall(r"--name\s+([A-Za-z0-9_.\-]+)", text)
    seen: list[str] = []
    for n in names:
        if n not in seen:
            seen.append(n)
    return (f"{len(names) or '?'} step(s) [{len(text)} chars; post_steps has the per-step "
            f"results, post_command the exact text]: " + ", ".join(seen))


def _normalise_post(post: str, module: str, name: str) -> str:
    """Expand bare fixer names in EVERY `&&` segment, then wrap each step.

    Three call sites grew three different rules: unit_score expanded a chain, unit_sections
    expanded only a single bare name, and post_chain expanded a list. A lane that called
    unit_sections with "fuse_split && sym_size_fix" (the registry's own spelling) had step0
    run as `fuse_split` and died with ENOENT while the identical chain proved through
    post_chain. One rule, one place.
    """
    if not post:
        return post
    if isinstance(post, (list, tuple)):
        # A manifest row often carries "post": ["a","b"]; the list was rendered as the string
        # "[reg_split]" and run as a command, so the unit measured 97.96% with
        # `[reg_split]: command not found` (lane46's auto_fn_8004EB70_text).
        post = " && ".join(str(x) for x in post if str(x).strip())
    try:
        import register_recipe as _RR  # noqa: PLC0415
        post = _RR.expand_chain(post, f"{module}:{name}") or post
    except Exception:  # noqa: BLE001 - an unknown string is left alone
        pass
    return _wrap_chain(post, module, name)


def _wrap_chain(post: str, module: str, name: str) -> str:
    """Wrap every step of a raw `&&` chain in post_step.py, as post_chain does.

    A raw chain stops at the first fixer that exits non-zero for "not applicable", while the
    MCP post_chain path wraps each step so a no-op is skipped. Passing the same chain to
    unit_sections therefore failed where post_chain succeeded (small2).
    """
    if not post or "&&" not in post or "post_step.py" in post:
        return post
    base = f"build/GF7E01/{module}/src" if module != "main" else "build/GF7E01/src"
    obj = f"{base}/{name}.o"
    parts = [part.strip() for part in post.split("&&") if part.strip()]
    wrapped = []
    for i, part in enumerate(parts):
        script = next((tok.split("/")[-1] for tok in part.split() if tok.endswith(".py")), "")
        label = script[:-3] if script.endswith(".py") else f"step{i}"
        wrapped.append(f"$python tools/post_step.py --object {obj} --name {label} -- {part}")
    return " && ".join(wrapped)


def _section_table(a: dict, b: dict) -> list[dict]:
    """Per-section comparison of two `M.section_map` results, for an auditable verdict.

    `section_map` values are `(index, size, payload)`.
    """
    out = []
    for name in sorted(set(a) | set(b)):
        av, bv = a.get(name), b.get(name)
        csz = None if av is None else av[1]
        rsz = None if bv is None else bv[1]
        if av is None:
            status = "retail-only"
        elif bv is None:
            status = "candidate-only" if csz else "absent-both"
        elif csz != rsz:
            status = "size-differs"
        elif av[2] != bv[2]:
            status = "contents-differ"
        else:
            status = "match"
        out.append({"name": name, "candidate_bytes": csz, "retail_bytes": rsz,
                    "status": status})
    return out


def unit_sections(unit: str, source: str | None = None, compiler: str | None = None,
                  flags: list[str] | None = None, post: str = "",
                  image: bool = False, src: str | None = None,
                  lane: str | None = None, owner: str | None = None) -> dict:
    """The acceptance check: does the candidate match its split object in EVERY section?

    `unit_score` compares .text and relocations and says nothing about the other allocatable
    sections. 115 units passed it while differing in .text length, extab, .sdata2 or .bss, and one
    .bss difference moved every symbol after it and failed all 23 hash targets at once. This is the
    check that predicts the gate, so a wave should run it before every submit.
    """
    import tempfile  # noqa: PLC0415
    # Sibling tools take `src`; unit_sections took `source` and cost a round trip every time
    # a lane copied a call across. Accept both, prefer the explicit one.
    source = source or src
    if not source:
        # A lane that wants "does the best body I already have reproduce retail?" had to
        # materialise the path by hand every time (lane25, lane31). Use the best stored body,
        # and say which one was used so the answer is attributable.
        try:
            import cand_store  # noqa: PLC0415
            import tempfile  # noqa: PLC0415
            resolved0 = paths.resolve_unit(unit)
            full = f"{resolved0['module']}:{resolved0['unit']}"
            for row in cand_store.get(full, min_pct=0.0, limit=1):
                body = row.get("src") or ""
                if not body:
                    continue
                if "\n" not in body and len(body) < 4096 and Path(body).is_file():
                    source = body
                else:
                    # cand_store keeps the BODY TEXT, not a path (lane25/31 saw "source
                    # missing" for a unit that had stored bodies).
                    d = Path(tempfile.mkdtemp(prefix="sections-",
                                              dir=paths.ROOT / "build" / "scratch"))
                    suffix = ".cp" if row.get("suffix") == ".cp" else ".c"
                    p = d / f"{resolved0['unit']}{suffix}"
                    p.write_text(body)
                    source = str(p)
                break
        except Exception:  # noqa: BLE001 - fall through to the error
            pass
    if not source:
        raise ValueError("unit_sections: pass source (or src); no stored body is available "
                         "for this unit")
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    import handlers.lanes as _L  # noqa: PLC0415
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    # Inline asm is transposed disassembly, not a reconstruction. The CLI and the installer both
    # refuse non-allow-listed asm blocks; this handler did not, so a wave reported "100% ok" for
    # bodies the drain would drop. Same reader as faithful/install_units - one rule.
    try:
        from handlers.prototyping import _asm_report  # noqa: PLC0415
        asm = _asm_report(source, name)
        if asm["asm_blocks"] and not asm["asm_allowed"]:
            return {"unit": name, "module": module, "built": False, "ok": False,
                    "verdict": f"asm block(s) {asm['asm_blocks']} have no provenance - not "
                               f"installable whatever the sections say",
                    "asm_blocks": asm["asm_blocks"]}
    except Exception:  # noqa: BLE001 - the check must never mask a measurement
        pass
    # `post` takes a shell command, but `post_chain` takes fixer NAMES; a lane passed
    # "reg_split" and got `/bin/sh: reg_split: command not found`. Accept a bare registered
    # fixer name and expand it - including each segment of an `&&` chain.
    if isinstance(post, str) and post.strip() == "all":
        # `post:"all"` was executed as the shell command `all` (lane55). It is the canonical
        # chain's name everywhere else.
        post = " && ".join(__import__("handlers.protofast", fromlist=["x"]).CANONICAL_ORDER)
    if isinstance(post, str) and ("+" in post or "," in post) and "&&" not in post:
        # "a,b" was run as ONE shell command and the call still returned a plain 75% with no
        # hint the chain never ran (lane40). A comma spec is a list, as everywhere else - and
        # so is a `+`-joined chain, which was handed to /bin/sh verbatim and died with
        # "command not found" (lane173 #501).
        post = " && ".join(x.strip() for x in post.replace("+", ",").split(",") if x.strip())
    post = _normalise_post(post, module, name)
    # Same inference as unit_diff (see there): a `.cp` body compiled under the default
    # `-Cpp_exceptions on` creates retail-absent .extab/.extabindex, so a byte-perfect body
    # was reported ok=false. Take the setting from retail unless the caller named one.
    try:
        if Path(source).suffix.lower() in (".cp", ".cpp", ".cc", ".cxx"):
            have = M.section_map(M.unit_paths(module, name)["retail"])
            explicit = list(flags or [])
            if not any("Cpp_exceptions" in f for f in explicit):
                want = "on" if any(k in have for k in (".extab", ".extabindex")) else "off"
                if explicit:
                    flags = [*explicit, "-Cpp_exceptions", want]
                else:
                    from handlers.lanes import resolve_recipe  # noqa: PLC0415
                    comp0, opts0 = resolve_recipe(module, name, compiler, None)
                    compiler = compiler or comp0
                    flags = [*opts0, "-Cpp_exceptions", want]
    except Exception:  # noqa: BLE001 - inference must never block a measurement
        pass
    out = prepare_candidate(unit, source, compiler, flags, post)
    if not out.get("built"):
        return {"unit": name, "module": module, "built": False,
                "cpp_mode": out.get("cpp_mode") or {},
                "error": (out.get("error") or "")[-800:],
                "hint": out.get("hint", "")}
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
    # DEFECT #1513: section CONTENTS are not section LAYOUT. install_units hard-drops a
    # candidate whose type/flags/align/entsize differ from retail: a -func_align 8 recipe
    # gave .text align 8 where every retail split object is align 4, the linker inserted
    # padding BEFORE the section, and 550,679 bytes of main.dol moved while every section
    # still compared byte-equal. Mirror that gate here so a lane sees the blocker where it
    # can still change the recipe, not after a 100%/reloc-equal object reaches the drain.
    layout_hard: list[str] = []
    try:
        _rl = M.section_layout(retail)
        _cl = M.section_layout(cand)
    except Exception:  # noqa: BLE001 - a layout read that fails cannot be a pass
        _rl = _cl = {}
    for _name in sorted(_rl):
        _got = _cl.get(_name)
        if _got is None:
            continue  # already reported as missing above
        _want = _rl[_name]
        if (_got[0] != _want[0] or sorted(_got[1]) != sorted(_want[1])
                or _got[3] != _want[3] or _got[4] != _want[4]):
            layout_hard.append(
                f"{_name} layout {_got[0]}/{_got[1]}/align {_got[3]}/entsize {_got[4]} "
                f"vs retail {_want[0]}/{_want[1]}/align {_want[3]}/entsize {_want[4]}")
    score = out.get("score") or {}
    post_ok = bool(out.get("post_ok", True))
    cpp = out.get("cpp_mode") or {}
    missing = cpp.get("missing_exports") or []
    # Sections+relocations cannot see the symbol table, and the REL hash covers it: a body can
    # match every section and still move the image because its local symbols differ. Report the
    # full nm comparison and fold it into the bar.
    # CODE units only: a data unit's split object carries dtk-synthesized gap_* labels that a
    # source cannot define, so a full symbol-table comparison would reject every data unit.
    is_code = bool((M.section_bytes(retail) or {}).get(".text")) if retail.is_file() else False
    sym = _L.symtab_diff(cand, retail) if is_code else {"equal": None}
    symtab_equal = sym.get("equal") if is_code else None
    # Symbol-table differences are ADVISORY at the install gate (install_units documents it:
    # an extra local helper or undefined reference cannot move the image, and the
    # duplicate/undefined preflights cover the cases that can). Treating ANY difference as
    # fatal made byte-exact installed units score ok:false for an extra LOCAL `ctor_...`
    # symbol (lane45: auto_fn_800F29A0_text, auto_fn_800237E8_text). A MISSING or CHANGED
    # retail symbol stays hard - those can break the link; extras are advisory.
    sym_hard = bool(is_code and symtab_equal is False
                    and ((sym.get("missing") or []) or (sym.get("changed") or [])))
    sym_advisory = bool(is_code and symtab_equal is False and not sym_hard)
    symtab_note = ""
    if is_code and symtab_equal is False:
        # The INSTALL path maps the compiler's local extab labels (@etb_/@eti_) positionally;
        # a measurement that compares names literally reports them as missing symbols
        # (near2). Say so instead of letting a lane chase a link failure that cannot happen.
        diffs = [str(x) for key in ("extra", "missing", "changed")
                 for x in (sym.get(key) or [])]
        labels = ("@etb_", "@eti_")
        if diffs and all(any(lbl in d for lbl in labels) for d in diffs):
            symtab_note = ("the only symbol differences are compiler-local extab labels "
                           "(@etb_/@eti_): the install path maps them positionally. Run "
                           "local_sym_alias AFTER extab_len to make the mapping explicit.")
    # `ok` is the acceptance bar, so a failed manifest post cannot leave it green: the post
    # is the step that makes some units exact, and scoring the object without it measured a
    # different object than an install would build (match_score already folded post_ok in).
    verdict = "sections match" if not diff else "; ".join(diff[:4])
    if layout_hard:
        verdict = ("section LAYOUT differs from retail: " + "; ".join(layout_hard[:4])
                   + (" | " + verdict if diff else ""))
    # Retail owning extab/extabindex while the candidate owns NEITHER is a SPELLING fact, not
    # something a fixer can repair: extab_len only resizes an existing section and
    # local_sym_alias only renames its symbols. The same body compiled as .c (or a .cp that
    # carries the exception construct) emits the ETB and matches sections exactly, and
    # cpp_mode already knows the language (lane158 #442 - the old note sent a lane chasing a
    # C++ construct when there was nothing to emit, and another to extab_len).
    _etab_missing = any(str(d).startswith(("extab not in candidate",
                                          "extabindex not in candidate")) for d in diff)
    if _etab_missing:
        # DEFECT #1569: cpp_mode's `language` read "c++" even for a .c file here, so the
        # parenthetical sent lanes looking for a C++ construct that was not in their source.
        # The actionable fact is the SUPPLIED FILE's extension, not a compiler label.
        _suffix = Path(source).suffix.lower() or ".c"
        verdict += (" | retail owns extab/extabindex and the candidate emits none: that is the "
                    "SPELLING - the C spelling of the same body emits the pair. extab_len "
                    "only resizes an existing section and local_sym_alias only renames its "
                    "symbols, so neither can create it"
                    + f" (this body was supplied as {_suffix})")
    if not post_ok:
        verdict = "post chain failed: " + (out.get("post_log") or "").strip()[-300:]
    # Section equality cannot see symbol linkage. A .cp body without extern "C" defines a
    # mangled name and leaves retail's plain symbol undefined; the link then fails after a
    # full gate build. Refuse here, where the reason is local and the fix is known.
    if missing:
        verdict = ("candidate does not define retail symbol(s) "
                   + ", ".join(missing[:4])
                   + " - a .cp definition is mangled unless it is extern \"C\""
                   + (f" | {verdict}" if diff or not post_ok else ""))
    if sym_advisory:
        verdict = ("symbol table has advisory extra symbol(s) "
                   + ", ".join((sym.get("extra") or [])[:3])
                   + " - not a link input" + (f" | {verdict}" if diff else ""))
    if sym_hard and not missing:
        verdict = ("symbol table differs from retail ("
                   + ", ".join((sym.get("missing") or [])[:3]
                               + (sym.get("extra") or [])[:3]
                               + (sym.get("changed") or [])[:3])
                   + ")" + (f" | {verdict}" if diff or not post_ok else ""))
    image_safe = None
    image_attempts = 0
    image_flaky = False
    image_error = ""
    # ONE OWNER FOR THE SHARED TREE. An image proof stages the candidate into src/ and rebuilds
    # the linked image in the tree everyone shares, so a lane running one while another lane or
    # a drain builds yields two concurrent ninja runs, red images and different DOLs (lane105
    # #229, lane108 #233). A lane therefore verifies OBJECT-level only (text/sections/relocs/
    # symtab); the image is proven by the orchestrator once, at install (land_manifest), which
    # is the only place that rebuilds the tree.
    lane_image_hold = False
    if image:
        from handlers import buildgate as _BG  # noqa: PLC0415
        lane_image_hold = not _BG.is_owner(owner)
    if lane_image_hold:
        from handlers import buildgate as _BG2  # noqa: PLC0415
        verdict += " | " + _BG2.lane_note("unit_sections")
    if image and not lane_image_hold and not diff and post_ok and not missing:
        try:
            import link_screen as _LS  # noqa: PLC0415
            # A screen rebuilds the shared tree; a concurrent lane can make one run fail
            # without the input changing (measured: ok/Safe, then ok/BAD, then ok/Safe on
            # identical bytes). Screen twice and require the same answer before calling it a
            # defect: a lone failure with all four section facts true is transient.
            entry = {"unit": f"{module}:{name}", "src": source, "compiler": compiler,
                     "flags": flags or [], "post": post}
            first = bool(_LS.screen_entries([entry], take_lock=True))
            image_attempts = 1
            image_safe = first
            if not first:
                second = bool(_LS.screen_entries([entry], take_lock=True))
                image_attempts = 2
                image_safe = second
                image_flaky = second
                if not second:
                    _why = (getattr(_LS, "LAST_ERRORS", {}) or {}).get(f"{module}:{name}", "")
                    # The image proof is RECIPE-SENSITIVE for a .cp body: a flags list that
                    # differs from the registered recipe can add/drop extab, so the object
                    # changes the built image although every section matched under the
                    # caller's recipe (defect #171). Retry once with the registered recipe.
                    _reg_ok = False
                    try:
                        from handlers.lanes import resolve_recipe as _rr  # noqa: PLC0415
                        _rc, _rf = _rr(module, name, None, None)
                        if (compiler, list(flags or [])) != (_rc, list(_rf or [])):
                            _entry2 = {"unit": f"{module}:{name}", "src": source,
                                       "compiler": _rc, "flags": list(_rf or []), "post": post}
                            _third = bool(_LS.screen_entries([_entry2], take_lock=True))
                            image_attempts = 3
                            if _third:
                                image_safe = True
                                _reg_ok = True
                                verdict += (" | image proof passed with the REGISTERED recipe "
                                            f"({_rc} {' '.join(_rf or [])}); the supplied flags "
                                            "differ")
                    except Exception:  # noqa: BLE001 - the retry is advisory
                        _reg_ok = False
                    if not _reg_ok:
                        # "the object changes the built image" was ALSO printed when no object
                        # the chain built ever reached the linker ("addr_form_pre: command not
                        # found", lane104 #197): name the real cause when there is one.
                        verdict += (" | image proof failed twice on identical input"
                                    + (f": {_why}" if _why else ""))
                        image_error = _why
                else:
                    verdict += (" | image proof failed once and passed on retry "
                                "(concurrent build); treated as safe")
        except Exception as exc:  # noqa: BLE001
            image_safe = None
            verdict += f" | image proof failed to run: {exc}"
    # `image=true` asks for the image proof, so its ABSENCE is not a pass: a red baseline or a
    # crash left image_safe null while ok stayed true, and lane4 read that as evidence of a
    # match (it had to gate on image_safe explicitly to be safe).
    ok = (bool(score.get("ok")) and post_ok and not missing and not layout_hard
          and not sym_hard and (image_safe is not False)
          and (image_safe is True if image else True))
    if image and image_safe is None:
        verdict += " | image proof did not run (no image verdict): not installable until it does"
    recipe_mismatch_note = None
    if image and image_safe is False:
        verdict += (" | image proof failed: the object changes the built image "
                    "(the section verdict above is not the install verdict)")
        # The image proof is RECIPE-sensitive: the same body under flags that differ from the
        # registered recipe can change the linked image while every section still matches
        # (lane94 #171: a .cp unit measured with ['-O4,p'] failed image, with the registered
        # ['-Cpp_exceptions','on'] it passed). Say which recipe is authoritative instead of
        # leaving a lane to conclude the body is wrong.
        try:
            import handlers.lanes as _L2  # noqa: PLC0415
            _rc, _rf = _L2.resolve_recipe(module, name, None, None)
            if (compiler, list(flags or [])) != (_rc, list(_rf or [])):
                recipe_mismatch_note = (
                    f"the image was built with {compiler or '(default)'} "
                    f"{' '.join(flags or [])}; the REGISTERED recipe for this unit is {_rc} "
                    f"{' '.join(_rf or [])} - re-measure with it before blaming the body")
        except Exception:  # noqa: BLE001
            recipe_mismatch_note = None
    registered_note = None
    registered_entry = ""
    if not post:
        try:
            import handlers.lanes as _L  # noqa: PLC0415
            _mw, _fl, _posts = _L._conf()
            registered_entry = (_posts.get(f"{module}:{name}") or _posts.get(name) or "")
        except Exception:  # noqa: BLE001
            registered_entry = ""
        if registered_entry:
            registered_note = f"no post passed; the registered chain ran: {registered_entry}"
        else:
            stored_post = ""
            try:
                import reuse as _R  # noqa: PLC0415
                stored_post = ((_R.unit(f"{module}:{name}").get("best_measured_recipe")
                                or {}).get("post") or "")
            except Exception:  # noqa: BLE001
                stored_post = ""
            registered_note = (
                "no post passed and the unit has NO REGISTERED chain: the body was measured "
                "raw. The registered recipe and the chain a lane stored with its best "
                "measurement are different sources; a stored chain exists here - pass "
                f"post=<that chain> to measure it: {stored_post[:200]}"
                if stored_post else
                "no post passed and the unit has NO registered chain: the body was measured "
                "raw")
    return {"unit": name, "module": module, "built": True,
            **({"notices": _lane_notices(lane)} if lane else {}),
            **({"registered_post": bool(registered_entry),
                "post_chain_used": registered_entry,
                "post_note": registered_note} if registered_note else {}),
            "pct": score.get("pct"),
            # `pct` is the TEXT percentage only. A unit whose .text is exact but whose
            # extabindex/symtab differ reports pct 100 and ok false; callers read the 100 as a
            # pass and stopped looking (lane117 #280). Name what the number measures.
            "pct_means": ("TEXT percentage only; `ok`/`installable` is the install verdict and "
                          "is false when any section, relocation or symbol differs"),
            "ok": ok,
            **({"post_note_extra": ("after a manifest post, prepare_candidate ALSO runs the "
                                    "build's link_alias/reloc_offset_alias/autopost steps, so "
                                    "the measured object is not only your post's output. Use "
                                    "post_chain's `command` to reproduce it exactly.")}
               if post and not registered_note else {}),
            "image_safe_means": ("null means the link screen was NOT attempted (no image=true, "
                                 "or a lane call: lanes verify OBJECT-level only and the "
                                 "orchestrator proves the image at install)"),
            **({"symtab_note": symtab_note} if symtab_note else {}),
            # The INSTALLER always runs the canonical prefix (link_alias, reloc_offset_alias,
            # autopost) after a row's post; a verification with no post does not, so a body can
            # read a few points low and look like a bad transcription (lane256 #769). Say it.
            **({"post_prefix_note": (
                "no `post` argument was given, so the canonical PREFIX (link_alias, "
                "reloc_offset_alias, autopost - which the installer always runs after a row's "
                "post) has NOT been applied: a byte-exact body can read a few points low. "
                "Re-run with post='all' before concluding the body is wrong")}
               if not post else {}),
            "post_ok": post_ok,
            # DEFECT #1158: a lane saw this tool return ok:true/pct:100 and then a different
            # answer for the same source, compiler and flags on the next call, with no field
            # saying whether the second answer came from the object CACHE. Name the replay and
            # the object it replayed: a cache hit is a real measurement of a real object, but a
            # caller chasing an irreproducible verdict has to know which path it is on.
            **({"cached": True,
                "cache_means": ("this answer replayed a content-addressed object from a "
                                "previous measurement of the same source bytes + retail object "
                                "+ compiler + flags + post; the object is identical, and "
                                "object_sha1 identifies it")}
               if out.get("cached") else {"cached": False}),
            **({"post_regressed": out["post_regressed"]} if out.get("post_regressed") else {}),
            # `post_ok` follows the INSTALLER, which continues after a failing registered post,
            # so a chain whose steps refused still read `post_ok: true` with no reason and the
            # returned pct looked like a raw-body regression (lane226 #681). Name the step.
            **({"post_failures": out["post_failures"],
                "post_failures_means": out.get("post_failures_means")}
               if out.get("post_failures") else {}),
            "post_log_tail": ((out.get("post_log") or "").strip()[-300:]
                              or ("; ".join(out.get("post_failures") or []))),
            **({"post_steps": out["post_steps"]} if out.get("post_steps") else {}),
            "reloc_equal": score.get("reloc_equal"),
            "sections_match": not diff, "section_diff": diff,
            "layout_diff": layout_hard,
            # A PASSING verification returned only `section_diff: []`, so the audit could not
            # say WHICH sections were compared (lane211 #640). List every section both sides
            # own with its sizes and status, pass or fail.
            "sections": _section_table(a, b),
            "symtab_equal": symtab_equal,
            "symtab_advisory": sym_advisory,
            "symtab_diff": {k: sym.get(k) for k in ("extra", "missing", "changed")},
            "image_safe": image_safe,
            "image_attempts": image_attempts,
            "image_flaky": image_flaky,
            **({"image_error": image_error} if image_error else {}),
            **({"image_recipe_note": recipe_mismatch_note} if recipe_mismatch_note else {}),
            "cpp_mode": cpp,
            # The manifest contract: a row must carry the post that produced the verdict, or the
            # gate re-measures the object WITHOUT the chain and drops a row that was exact. This
            # field was empty even when `post='all'` produced the verdict (defect #903), so a
            # lane copying it wrote an un-reproducible row.
            "post_used": _post_used_compact(post or registered_entry or ""),
            "verdict": verdict}


# ---------------------------------------------------------------------------
# unit_frame: the r1 slot map, read straight off the retail assembly.

import re as _re

_FRAME_ST = _re.compile(
    r"\bstwu\s+r1,\s*(-?(?:0x[0-9a-fA-F]+|\d+))\(\s*r1\s*\)")
# An aligned frame is built as `subfic r11,r11,-0xb0; stwux r1,r1,r11` (clrlwi/mr first), so
# the stwu form never appears and frame_size came back null for the m9 layout units.
_FRAME_SUBFIC = _re.compile(r"\bsubfic\s+\w+,\s*\w+,\s*(-?(?:0x[0-9a-fA-F]+|\d+))")
_FRAME_STWUX = _re.compile(r"\bstwux\s+r1")
_SLOT = _re.compile(
    r"\b(stw|sth|stb|stfs|stfd|psq_st|psq_l|lwz|lhz|lbz|lfs|lfd)"
    r"\s+(f?r\d+),\s*(-?(?:0x[0-9a-fA-F]+|\d+))\(\s*(r1|r12)\s*\)")
# A slot whose address is taken is reached through `addi rN,r1,X` (or r12 = the old r1 in an
# aligned frame), never by a load/store with an r1 base. Those slots were invisible.
_ADDR_TAKEN = _re.compile(
    r"\b(addi|addic|addis)\s+(f?r\d+),\s*(r1|r12),\s*(-?(?:0x[0-9a-fA-F]+|\d+))")
_STMW = _re.compile(r"\b(stmw|lmw)\s+r(\d+),\s*(-?(?:0x[0-9a-fA-F]+|\d+))\(\s*r1\s*\)")
_MR = _re.compile(r"\bmr\s+(f?r\d+),\s*(f?r\d+)")

_STORES = {"stw", "sth", "stb", "stfs", "stfd", "psq_st"}
_WIDTH = {"stw": 4, "lwz": 4, "lhz": 2, "sth": 2, "lbz": 1, "stb": 1, "lfd": 8, "stfd": 8,
          "lfs": 4, "stfs": 4, "psq_st": 8, "psq_l": 8}


def _num(s: str) -> int:
    s = s.strip()
    neg = s.startswith("-")
    s = s.lstrip("-+")
    v = int(s, 16) if s.lower().startswith("0x") else int(s)
    return -v if neg else v


def _parse(text: str) -> dict:
    """r1-referenced slot inventory from an instruction listing (asm or objdump)."""
    frame = None
    pending_subfic = None
    slots: dict[int, dict] = {}
    saves = []
    moves = []
    for line in text.splitlines():
        if frame is None:
            fm = _FRAME_ST.search(line)
            if fm:
                frame = abs(_num(fm.group(1)))
            else:
                sub = _FRAME_SUBFIC.search(line)
                if sub:
                    pending_subfic = abs(_num(sub.group(1)))
                elif pending_subfic and _FRAME_STWUX.search(line):
                    frame = pending_subfic
        sm = _SLOT.search(line)
        if sm:
            mn, reg, off = sm.group(1), sm.group(2), _num(sm.group(3))
            base = sm.group(4)
            ent = slots.setdefault(off, {"stores": [], "loads": [], "width": _WIDTH[mn],
                                         "base": base})
            key = "stores" if mn in _STORES else "loads"
            if reg not in ent[key]:
                ent[key].append(reg)
            continue
        at = _ADDR_TAKEN.search(line)
        if at:
            reg, base, off = at.group(2), at.group(3), _num(at.group(4))
            if off:
                ent = slots.setdefault(off, {"stores": [], "loads": [], "width": 0,
                                             "base": base})
                takers = ent.setdefault("address_taken", [])
                if reg not in takers:
                    takers.append(reg)
            continue
        stm = _STMW.search(line)
        if stm:
            mn, first, off = stm.group(1), int(stm.group(2)), _num(stm.group(3))
            count = 32 - first
            saves.append({"mnemonic": mn, "first": first, "count": count,
                          "base_off": f"{off:#x}",
                          "note": f"{'stores' if mn == 'stmw' else 'loads'} r{first}..r31 "
                                  f"at {off:#x}+4..{off + 4 * count:#x}"})
            continue
        mr = _MR.search(line)
        if mr and mr.group(1) != mr.group(2):
            moves.append(f"{mr.group(1)}<-{mr.group(2)}")
    if not saves:
        # A prologue that saves four or five callee-saved registers one `stw` at a time has no
        # stmw, so `save_windows` reported [] and a lane read that as "nothing saved" (lane192
        # #581). Report the same window from the individual r1-relative stores.
        indiv = []
        for off, ent in sorted(slots.items()):
            if off <= 0 or ent.get("base") != "r1":
                continue
            for reg in ent["stores"]:
                num = reg[1:] if reg.startswith("r") else ""
                if num.isdigit() and int(num) >= 13:
                    indiv.append((int(num), off))
        if indiv:
            saves.append({
                "mnemonic": "stw", "first": min(r for r, _ in indiv), "count": len(indiv),
                "base_off": f"{min(o for _, o in indiv):#x}", "individual": True,
                "registers": [f"r{r}@{o:#x}" for r, o in sorted(indiv)],
                "note": ("individual `stw` saves (no stmw): the same save window, written one "
                         "word at a time")})
    ordered = [{"off": f"{o:#x}", "stores": v["stores"], "loads": v["loads"],
                "width": v["width"], "base": v.get("base", "r1"),
                **({"address_taken": v["address_taken"]} if v.get("address_taken") else {})}
               for o, v in sorted(slots.items()) if o != 0]
    return {"frame_size": frame, "slots": ordered, "save_windows": saves,
            "reg_moves": moves}


def unit_frame(unit: str, source: str | None = None, compiler: str | None = None,
               flags: list[str] | None = None) -> dict:
    """Turn a handwritten body to retail's addresses, slot by slot.

    MWCC's layout is by ASCENDING SIZE with REVERSE DECLARATION ORDER as the tie-break, not
    plain declaration order (measured: m8:fn_11_1F6F0, m9:fn_12_193FC). The earlier wording
    sent lanes down three declaration-order iterations that could never work. The frame is
    read from `stwu` or from the aligned form `subfic r11,r11,-X; stwux r1,r1,r11`; slots
    whose address is taken (`addi rN,r1,X`) are included, because a layout body reaches its
    arrays and structures only that way. This parses the answer out of the retail split
    assembly: frame size, every r1 slot (which registers store to / load from it, access
    width), the stmw/lmw callee-saved window, and the prologue `mr` homes (which incoming
    arg lands in which callee-saved register). With a candidate source it builds the object
    the way an install would and returns the same map plus a per-slot ALIGNMENT table
    against retail: offsets whose reg sets differ are exactly the declaration-order and
    array-size levers to pull.
    """
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    paths_ = M.unit_paths(module, name)
    asm_file = paths_["asm"]
    if not asm_file.is_file():
        return {"unit": f"{module}:{name}", "error": f"no retail asm at {asm_file}"}
    out = {"unit": f"{module}:{name}", "module": module, "name": name,
           "retail": _parse(asm_file.read_text(errors="ignore"))}
    if not source:
        return out
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    cand = prepare_candidate(unit, source, compiler, flags, "")
    if not cand.get("built"):
        return {**out, "built": False, "error": (cand.get("error") or "")[-800:]}
    obj = str(cand["obj"])
    import subprocess  # noqa: PLC0415
    dis = subprocess.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", obj],
                         capture_output=True, text=True).stdout
    cmap = _parse(dis)
    out["candidate"] = cmap
    out["built"] = True
    out["compiler"] = cand.get("compiler")
    out["flags"] = cand.get("flags")
    rs = {int(s["off"], 16): s for s in out["retail"]["slots"]}
    cs = {int(s["off"], 16): s for s in cmap["slots"]}
    align = []
    for off in sorted(set(rs) | set(cs)):
        a, b = rs.get(off), cs.get(off)
        if a is None:
            align.append({"off": f"{off:#x}", "status": "extra", "candidate": b})
        elif b is None:
            align.append({"off": f"{off:#x}", "status": "missing", "retail": a})
        elif a["stores"] != b["stores"] or a["loads"] != b["loads"]:
            align.append({"off": f"{off:#x}", "status": "differs",
                          "retail": a, "candidate": b})
    out["alignment"] = align
    if out["retail"]["frame_size"] != cmap["frame_size"]:
        out["frame_delta"] = {"retail": out["retail"]["frame_size"],
                              "candidate": cmap["frame_size"]}
    return out
