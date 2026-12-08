#!/usr/bin/env python3
"""Score a SET of candidate bodies against many recipes, install-identically, ranked.

WHY THIS EXISTS
---------------
Ten separate lane directories contained their own `sweep.py`, five more a `hunks.py` or
`gapdiff.py`, each a near-copy of the last.  Every copy re-derived the same three things and
none of them agreed on how to rank a body: most printed the fixed-offset `pct`, which FALLS
when a correction relocates a block, so a sweep could report a body as worse after it was
fixed.  That cost lanes real time (a size-exact 86%-sequence body lost to a 7.29% one).

This is the single implementation:

  * it compiles through `lanes.prepare_candidate` - the SAME path an install takes, so the
    C++-body conversion, the manifest post chain and the registered fixer chain all apply; a
    sweep that builds differently from the install measures an object nobody will ship;
  * it ranks by the progress tuple `(size_equal, seq_exact, folded_exact)`;
  * it writes every measurement to `handlers.memo` keyed by body content, so `candidate_body`
    and `unit_triage` see it afterwards without recompiling.

USAGE
    python3 tools/body_sweep.py --unit m4:fn_8_4E168 --dir scratch/work/w_near100
    python3 tools/body_sweep.py --unit m9:fn_12_2153C --src a.c --src b.c \
        --compilers GC/1.3,GC/1.3.2 --flags "-O4,p" --top 5
    python3 tools/body_sweep.py --unit X --dir d --post "addr_form_pre" --hunks 3

Exit code is 0 when at least one cell is installable (size, sections and relocations equal),
1 otherwise - so a lane can gate on it.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for p in (ROOT / "tools", ROOT / "tools" / "mcp"):
    if str(p) not in sys.path:
        sys.path.insert(0, str(p))


def _sources(args) -> list[str]:
    out: list[str] = []
    for s in args.src or []:
        out.append(str(Path(s)))
    for d in args.dir or []:
        base = Path(d)
        if not base.is_dir():
            raise ValueError(f"--dir is not a directory: {d} (to name individual bodies use "
                             f"src=, which takes file paths)")
        out.extend(str(p) for p in sorted(base.glob("*.c")) + sorted(base.glob("*.cp")))
    if not out:
        raise ValueError("nothing to sweep: pass --src and/or --dir")
    seen, uniq = set(), []
    for s in out:
        if s not in seen:
            seen.add(s)
            uniq.append(s)
    return uniq


def one(job) -> dict:
    """One (source, compiler, flags) cell. Runs in a worker process.

    `job` is (unit, src, compiler, flags, post[, record]); `record=False` keeps the cell out
    of the memo, which is what the caller asks for when it is only pricing a variant.
    """
    unit, src, compiler, flags, post = job[:5]
    record = job[5] if len(job) > 5 else True
    # Efficacy loop: a caller that recorded a tool_suggestion passes its id (and optionally
    # the base tuple) here; the ORACLE writes the outcome, never the suggesting tool.
    suggestion_id = job[6] if len(job) > 6 else None
    base_objective = job[7] if len(job) > 7 else None
    # A manifest row writes flags the way the brief prints them ("-O4,p -Cpp_exceptions on");
    # land_manifest passes that through unchanged, prepare_candidate then treats the whole
    # string as ONE flag and the cell fails with size null, so a lane's byte-exact rows were
    # refused with no reason (lane59). Split the string form here, the chokepoint every cell
    # passes through.
    if isinstance(flags, str):
        flags = flags.split()
    # `post` as the literal string "all" is the canonical chain everywhere else (unit_sections
    # expands it), but prepare_candidate only expands REGISTERED fixer names - so a manifest row
    # with post:"all" compiled with NO post at all and its byte-exact body failed the install
    # predicate on relocations (lane65's last unit). Expand it here, the shared cell.
    if isinstance(post, str) and post.strip() == "all":
        try:
            from handlers.protofast import CANONICAL_ORDER  # noqa: PLC0415
            post = " && ".join(CANONICAL_ORDER)
        except Exception:  # noqa: BLE001 - an import hiccup must not change a cell
            pass
    import body_report as BR  # noqa: PLC0415
    from pathlib import Path as P  # noqa: PLC0415
    import handlers.lanes as L  # noqa: PLC0415

    # THE GATE IS A COMPILE PRECONDITION, NOT A CALLER'S PROBLEM.
    # The lander compares the image before and after it drains, so a single mwcc that runs
    # while CAMPAIGN/drain.lock is up makes it report "the build or a gate failed" and skip a
    # verified row - the class that dropped main:auto_fn_800AA8A4_text twice. Every compile in
    # the project funnels through this cell, so waiting here covers the factory, the lanes and
    # any tool that forgot to ask. A stale CAMPAIGN (no pid, or older than 20 minutes) is
    # ignored rather than allowed to stop the tree.
    _gate = [P("build/scratch/queue/CAMPAIGN"), P("build/scratch/queue/drain.lock")]
    if any(p.exists() for p in _gate):
        import time as _t  # noqa: PLC0415
        _end = _t.monotonic() + 90
        while _t.monotonic() < _end and any(p.exists() for p in _gate):
            try:
                if _t.time() - (P("build/scratch/queue/CAMPAIGN").stat().st_mtime) > 1200:
                    break
            except OSError:
                pass
            _t.sleep(3)

    try:
        out = L.prepare_candidate(unit, src, compiler, flags, post or "")
    except Exception as exc:  # noqa: BLE001 - a bad cell is data, not a crash
        return {"unit": unit, "src": src, "compiler": compiler, "flags": flags,
                "built": False, "error": f"{type(exc).__name__}: {exc}"[-600:]}
    if not out.get("built"):
        return {"unit": unit, "src": src, "compiler": compiler, "flags": flags,
                "built": False, "error": (out.get("error") or "")[-600:]}
    m = BR.metrics(P(out["obj"]), P(out["retail"]))
    # A block is one non-equal alignment opcode; ranking without it can prefer a body with
    # MORE blocks because it scores higher on seq (big6).
    try:
        import difflib as _dl  # noqa: PLC0415
        import insn_diff as _ID  # noqa: PLC0415
        _a = _ID.instructions(P(out["obj"]))
        _b = _ID.instructions(P(out["retail"]))
        blocks = sum(1 for tag, *_ in _dl.SequenceMatcher(a=_a, b=_b,
                                                          autojunk=False).get_opcodes()
                     if tag != "equal")
        # A register-masked count is what a lane quoting a hand-rolled differ sees; report
        # both so inherited numbers stay comparable.
        import re as _re  # noqa: PLC0415
        def _mask(text: str) -> str:
            return _re.sub(r"\br\d+\b", "rN", text)
        blocks_masked = sum(1 for tag, *_ in _dl.SequenceMatcher(
            a=[_mask(x) for x in _a], b=[_mask(x) for x in _b],
            autojunk=False).get_opcodes() if tag != "equal")
    except Exception:  # noqa: BLE001
        blocks = None
    # DEFECT (measured 2026-11-18): two different block counts shared one column.
    # `insn_diff.instructions()` renders operands from the OBJECT, so a relocation target's
    # symbol spelling becomes part of the token: main:auto_fn_8001915C_text measured
    # seq_exact 100.0 (every word equal) and blocks 8 at the same time, and body_sweep
    # overwrote body_report.metrics' count with it.  `objective()` ranks on this number and
    # `post_allowed()` gates on `blocks == 0`, so a text-exact body could be refused the one
    # chain that closes it.  metrics() measures the count over the SAME opcode lists that
    # produce seq_exact, so at seq 100 it must read 0: that is the canonical definition.
    # The insn_diff count stays as a diagnostic (`residual_blocks_masked`, and
    # `residual_blocks_insn_diff` for a lane that quotes it).
    canonical = m.get("residual_blocks")
    if canonical is not None:
        if blocks is not None and blocks != canonical:
            m["residual_blocks_insn_diff"] = blocks
        blocks = canonical
    if blocks is None:
        blocks = m.get("residual_blocks")
    # installable is THE install predicate (tools/unit_sections.verdict: relocations, symbol
    # table, extra sections, ownership, asm transcripts), not "the text looks right". The old
    # size+multiset+seq test passed objects whose .data/relocations/symtab differ, and
    # sweep_harvest turned those into manifest rows the drain then dropped.
    try:
        import unit_sections as US  # noqa: PLC0415
        ok, reasons = US.verdict(unit, src, out, post or "")
    except Exception as exc:  # noqa: BLE001 - never turn a check failure into "installable"
        ok, reasons = False, [f"verdict unavailable: {type(exc).__name__}: {exc}"]
    try:
        text = P(src).read_text(errors="replace")
    except OSError:
        text = ""
    # A body can be "exact" because it TRANSCRIBES retail's assembly into an asm block. That
    # reproduces the bytes and reconstructs nothing, so it is not installable and must never be
    # counted as a close: eleven of the first nineteen "exact" rows a fleet sweep found were
    # transcriptions, and only the submit guard caught them.
    #
    # The question is provenance, not the mere presence of `asm`: a block the evidence says the
    # developers wrote (a shipped SDK/MSL asm routine, an assembler-only instruction, an
    # assembled retail object) IS the original code and installs. `asm_block` keeps its old name
    # but now means "transcription with no provenance".
    try:
        import hashlib as _h  # noqa: PLC0415
        # Object IDENTITY, not file bytes: MWCC embeds the source path in `.comment`, so two
        # bodies with identical sections landed in different files and the duplicate-object
        # report never fired (dup_a.c vs dup_b.c). Sections + relocs + symbols are what "same
        # object" means for a sweep.  Computed BEFORE the memo write so body_measure stores it:
        # the post corpus window groups stored bodies by the object they compile to (2026-11-18:
        # 101,550 unchained size-equal bodies are only ~12,600 distinct objects).
        import match as _M  # noqa: PLC0415
        o = P(out["obj"])
        sig = (_M.section_bytes(o) or {},
               tuple(sorted((k, tuple(v)) for k, v in (_M.relocations(o) or {}).items())),
               tuple(sorted(_M.defined_symbols(o))))
        obj_sha = _h.sha1(repr(sig).encode()).hexdigest()
    except OSError:
        obj_sha = ""
    m["obj_sha"] = obj_sha
    asm_block = False
    if text and record:
        try:
            from asm_provenance import gate_text  # noqa: PLC0415
            g = gate_text(unit, text)
            asm_block = bool(g["has_asm"] and not g["valid"])
        except Exception:  # noqa: BLE001
            asm_block = False
    if text and record:
        try:
            import handlers.memo as MEMO  # noqa: PLC0415
            res = L.paths.resolve_unit(unit)
            # The block count is part of the ranking tuple's fifth term, so it belongs in
            # the memo row: a caller that serves this measurement instead of recompiling
            # must rank the body the same way this one did.
            m["residual_blocks"] = blocks
            # C3: how many install-predicate sections still fail.  Travels with the
            # memo so a served row ranks identically to a freshly measured one.
            m["section_gap"] = 0 if ok else len(reasons or [])
            MEMO.record(f"{res['module']}:{res['unit']}",
                        hashlib.sha1(text.encode()).hexdigest(),
                        out.get("compiler"), out.get("flags"), post or "", m)
        except Exception:  # noqa: BLE001 - the memo is a cache
            pass
    score = out.get("score") or {}
    # `compiler`/`flags` identify the CELL the caller asked for; the effective values (module
    # memory model, exceptions retry) go in their own fields. Reporting only the effective
    # pair made two distinct cells look like the same row and made a mis-requested cell
    # impossible to reproduce: a lane saw "GC/1.3" twice and every compiler identical.
    if suggestion_id:
        try:
            import db as _db  # noqa: PLC0415
            import json as _json  # noqa: PLC0415
            import time as _t  # noqa: PLC0415
            obj = [1 if m["size_equal"] else 0, 1 if m["multiset_equal"] else 0,
                   m["seq_exact"], m["folded_exact"]]
            delta = None
            improved = None
            if isinstance(base_objective, (list, tuple)) and len(base_objective) == 4:
                delta = [(a or 0) - (b or 0) for a, b in zip(obj, base_objective)]
                # Lexicographic: the first non-zero dimension decides.  any(>0) called a
                # size drop with a seq gain an improvement.
                improved = next((d > 0 for d in delta if d), False)
            con = _db.connect()
            try:
                if not con.execute("SELECT 1 FROM tool_suggestion WHERE id=?",
                                   (int(suggestion_id),)).fetchone():
                    con.close()
                    raise RuntimeError("unknown suggestion")
                con.execute(
                    "INSERT INTO tool_outcome(suggestion_id, ts, measured_by, unit, "
                    "objective, delta, improved, closed, path) VALUES (?,?,?,?,?,?,?,?,?)",
                    (int(suggestion_id), _t.time(), "body_sweep.one", unit,
                     _json.dumps(obj), _json.dumps(delta) if delta is not None else None,
                     1 if improved else 0, 1 if ok else 0, str(src)))
                con.commit()
            finally:
                con.close()
        except Exception:  # noqa: BLE001 - efficacy must never fail a measurement
            pass
    return {"unit": unit, "src": src, "obj_sha": obj_sha, "compiler": compiler,
            "flags": flags,
            "effective_compiler": out.get("compiler"), "effective_flags": out.get("flags"),
            "residual_blocks": blocks, "residual_blocks_masked": blocks_masked,
            "section_gap": (0 if ok else len(reasons or [])),
            "built": True,
            "size_equal": m["size_equal"], "seq_exact": m["seq_exact"],
            "folded_exact": m["folded_exact"], "multiset_equal": m["multiset_equal"],
            "size": m["size"], "first_structural": m["first_structural"],
            "opcode_bag": m["opcode_bag"], "opcode_bag_retail_only": m["opcode_bag_retail_only"],
            "positional_pct": score.get("pct"), "reloc_equal": score.get("reloc_equal"),
            "asm_block": asm_block,
            "installable": bool(ok),
            "not_installable": reasons[:4]}


def _best_per_source(rows: list[dict]) -> list[dict]:
    """For each source body, the best row by the ranking AND the best by seq_exact."""
    import collections as _c  # noqa: PLC0415
    by: dict[str, list[dict]] = _c.defaultdict(list)
    for r in rows:
        by[str(r.get("src") or "")].append(r)
    out = []
    for src, group in sorted(by.items()):
        best = _rank(group)[0]
        by_seq = sorted(group, key=lambda r: -(r.get("seq_exact") or -1))[0]
        def _mini(r):
            return {"compiler": r.get("compiler"), "flags": r.get("flags"),
                    "seq_exact": r.get("seq_exact"), "folded_exact": r.get("folded_exact"),
                    "size_equal": r.get("size_equal"),
                    "installable": r.get("installable")}
        out.append({"src": Path(src).name, "best_ranked": _mini(best),
                    "best_seq": _mini(by_seq),
                    "cells": len(group)})
    return out


def _rank(rows: list[dict]) -> list[dict]:
    def key(r):
        return (0 if r.get("size_equal") else 1,
                # Fewer residual BLOCKS first: an edit can add a word and lower seq while
                # merging blocks, which is the more-correct body (big6's prologue).
                r.get("residual_blocks") if r.get("residual_blocks") is not None else 10 ** 6,
                -(r.get("seq_exact") or -1),
                -(r.get("folded_exact") or -1),
                -(r.get("positional_pct") or 0))
    return sorted(rows, key=key)


def sweep(unit: str, src: list[str] | None = None, directory: list[str] | None = None,
          compilers: str | None = None, flags: list[str] | None = None, post: str = "",
          floor: float = 0.0, top: int = 10, jobs: int = 6, record: bool = True,
          budget_s: float = 0.0, aliases: bool = False) -> dict:
    """Sweep bodies x recipes for ONE unit. Returns ranked rows and the installable subset.

    With no `compilers`/`flags` the unit's REGISTERED recipe is used - the one the link will
    use. Overriding only half of it (e.g. `-O4,p` without `-lang=c++ -Cpp_exceptions off`)
    compiles a different object: a fully matched C++ unit measured 503/503 with relocations
    unequal that way, i.e. a false miss. Pass both or neither.
    """
    ap = argparse.Namespace(src=src, dir=directory)
    sources = _sources(ap)
    dropped_other = []
    if directory:
        # A directory can hold bodies for MANY units; every one of them was measured against
        # this unit and the bogus cell ranked second at folded 12.77 in a lane's sweep
        # (lane130 #321). Keep the files named for this unit; fall back to all only when none
        # is, and say what was dropped.
        _stem = unit.partition(":")[2] or unit
        _mine = [s for s in sources if Path(s).stem.startswith(_stem)]
        if _mine:
            dropped_other = [s for s in sources if s not in _mine]
            sources = _mine
    if compilers and flags:
        comps = [c for c in compilers.split(",") if c]
        # `flags` is a LIST OF FLAG SETS ("-O4,p -sdata 0" per element). Callers (and the MCP
        # boundary) also pass one set as argv tokens ["-O4,p","-sdata","0"]; treating those
        # as separate sets compiles "cells" that are single tokens. If no element contains a
        # space, it is one set.
        # A token that does not start with '-' (a value like "0") proves argv form; two
        # single-token sets ("-O4,p", "-O4,s") are both dash-prefixed and stay separate.
        if len(flags) > 1 and not any(" " in f for f in flags) and \
                any(not f.startswith("-") for f in flags):
            flagsets = [list(flags)]
        else:
            flagsets = [f.split() for f in flags]
        # Validate the recipe before compiling anything. `check_flags` raises on an unknown
        # `-opt` suboption inside build_like_install, which surfaced as N anonymous failed
        # cells instead of the one-line reason.
        try:
            import match as _M  # noqa: PLC0415
            for fl in flagsets:
                _M.check_flags(fl)
        except Exception as exc:  # noqa: BLE001 - report the recipe error, do not compile
            raise ValueError(f"invalid flags {flags}: {exc}") from exc
    elif not compilers and not flags:
        comps, flagsets = [None], [None]
    else:
        raise ValueError("pass both --compilers and --flags, or neither "
                             "(the registered recipe is used when both are omitted)")
    recipe = ("registered" if comps == [None]
              else f"{compilers} / {flags}")
    work, seen_cells = [], set()
    for c in comps:
        for f in flagsets:
            for src_path in sources:
                cell = (src_path, c, tuple(f or ()))
                if cell in seen_cells:
                    continue
                seen_cells.add(cell)
                work.append((unit, src_path, c, f, post, record))
    os.environ.setdefault("MWCC_TMP", str(ROOT / "build" / "scratch" / "body_sweep" / "tmp"))
    # A 5-body sweep exceeded the MCP capture limit (900 s) and the caller got NOTHING back,
    # losing every measured cell (lane97 defect #175, lane98 #177). With `budget_s` the sweep
    # measures cells one at a time and stops cleanly at the deadline, returning what it has
    # plus the cells that remain - a partial answer beats a killed handler, and each finished
    # cell is still recorded.
    truncated_cells: list[str] = []
    if budget_s and budget_s > 0:
        import time as _time  # noqa: PLC0415
        deadline = _time.monotonic() + float(budget_s)
        rows = []
        for idx, w in enumerate(work):
            if rows and _time.monotonic() >= deadline:
                truncated_cells = [str(w2[1]) for w2 in work[idx:]]
                break
            rows.append(one(w))
    elif jobs <= 1 or len(work) == 1:
        rows = [one(w) for w in work]
    else:
        import multiprocessing  # noqa: PLC0415
        ctx = multiprocessing.get_context(
            "fork" if "fork" in multiprocessing.get_all_start_methods() else "spawn")
        with ProcessPoolExecutor(max_workers=min(jobs, len(work)), mp_context=ctx) as ex:
            rows = list(ex.map(one, work))
    # Two requested cells can normalise to the same effective command (module memory model,
    # exceptions retry). Keep both rows - the caller asked for both - but say they are the
    # same compile, so repeated numbers do not read as a ranking bug.
    by_effective: dict[tuple, int] = {}
    for r in rows:
        if not r.get("built"):
            continue
        key = (r.get("src"), r.get("effective_compiler"),
               tuple(r.get("effective_flags") or ()), r.get("post", ""))
        by_effective[key] = by_effective.get(key, 0) + 1
    for r in rows:
        if not r.get("built"):
            continue
        key = (r.get("src"), r.get("effective_compiler"),
               tuple(r.get("effective_flags") or ()), r.get("post", ""))
        r["same_compile_as_other_cells"] = by_effective.get(key, 0) > 1
    # Two different sources can compile to the SAME object. Say so: a lane passed four
    # sources, got three rows and could not tell why one vanished.
    by_obj: dict[str, list[str]] = {}
    for r in rows:
        if r.get("built") and r.get("obj_sha"):
            # Name the CELL, not just the file: three variants of one body plus two compilers
            # produced bare repeats that could not be told apart (lane17).
            by_obj.setdefault(r["obj_sha"], []).append(
                f"{Path(r['src']).name} [{r.get('effective_compiler') or r.get('compiler') or '?'}"
                f" {' '.join(r.get('effective_flags') or r.get('flags') or [])}]".strip())
    # A cell measured twice (same source, same recipe) produced the same name twice, so a
    # 3-file group read as 6 entries and the count was misleading (lane28). One entry per
    # distinct cell, in measurement order.
    for sha, names in by_obj.items():
        by_obj[sha] = list(dict.fromkeys(names))
    duplicate_objects = [names for names in by_obj.values() if len(names) > 1]
    # The name says "objects" but the list holds source file names; give the object identity
    # as well so a caller can tell "same bytes" from "same name".
    duplicate_object_groups = [{"obj_sha": sha, "sources": names}
                               for sha, names in by_obj.items() if len(names) > 1]
    # Same COMMAND ("same_compile_as_other_cells") is not the same as same BYTES: two
    # compilers can emit an identical object. Say the byte fact separately.
    for r in rows:
        if r.get("built"):
            r["same_object_as_other_cells"] = len(by_obj.get(r.get("obj_sha"), [])) > 1
    failed = [r for r in rows if not r.get("built")]
    scored = _rank([r for r in rows if r.get("built")
                    and (r.get("folded_exact") or 0) >= floor])
    exact = [r for r in scored if r.get("installable")]
    transcribed = [r for r in scored
                   if r.get("asm_block") and r.get("size_equal")
                   and r.get("seq_exact") == 100.0]
    result = {"unit": unit, "recipe": recipe, "cell_count": len(work),
              "measured_cells": len(rows),
              "truncated": bool(truncated_cells),
              "remaining_cells": truncated_cells,
              **({"next": ("budget_s reached: re-run with these remaining sources, or raise "
                           "budget_s")} if truncated_cells else {}),
              "cells_means": "`cells` is a COUNT; the scored rows are in `ranked`",
              "cells": len(work),
              "duplicate_objects": duplicate_objects,
              "duplicate_objects_means": ("source file names that compiled to the same "
                                          "object; duplicate_object_groups carries the sha1"),
              # The full list can be 14 groups of 2-12 identical sources and dominated the
              # payload while `ranked` was truncated. Keep the first groups, count the rest.
              "duplicate_object_groups": duplicate_object_groups[:5],
              "duplicate_group_count": len(duplicate_object_groups),
              "duplicate_source_count": sum(len(g) for g in duplicate_object_groups),
              "failed_cells": len(failed),
              # `size: null` with no per-cell reason left a summariser guessing (lane213 #647).
              "failed": [{"src": Path(r.get("src") or "").name,
                          "compiler": r.get("compiler"), "flags": r.get("flags"),
                          "error": (r.get("error") or r.get("log") or "")[-200:]}
                         for r in failed[:10]],
              # `results` is the name the sibling tools use; `ranked` is the same list. Both are
              # present so a caller writing `r["results"]` is not silently empty.
              "results": scored[:top],
              "results_means": "alias of `ranked` (the same top-N rows)",
              # `rows` is a compatibility alias, OPT-IN: returning three identical arrays
              # tripled the payload (lane250 #750). `results` stays because it is the name the
              # documented shape uses; ask for `rows` with aliases=true.
              **({"rows": scored[:top],
                  "rows_means": "alias of `ranked` (asked for with aliases=true)"}
                 if aliases else {"rows_means": ("not included: pass aliases=true if you read "
                                                 "`rows`; `results`/`ranked` are the same list")}),
              "transcriptions": [{"src": Path(r["src"]).name,
                                  "note": "byte-exact asm transcription - not installable"}
                                 for r in transcribed],
              # The ranking is (size_equal, residual_blocks, seq, folded) on purpose, but a
              # top-N cut then hides a body with a much better seq that is one word off - a
              # lane read "no v_cond row" as "v_cond is worse" (lane152 #413). Name the winner
              # per body and per metric so the cut cannot hide it.
              "best_per_source": _best_per_source(scored),
              "installable": exact, "ranked": scored[:top],
              # Say when ranked is a slice: 32 scored cells with top=12 looked like only 12
              # were built (lane15 read the omission as missing compilers).
              "ranked_total": len(scored),
              "ranked_truncated": len(scored) > top,
              "grading": ("rank by (size_equal, seq_exact, folded_exact); composed by "
                          "lanes.prepare_candidate so the cell is the install object"),
              **({"directory_filtered_out": [Path(x).name for x in dropped_other]}
                 if dropped_other else {})}
    if failed:
        result["failures"] = [{"src": Path(r["src"]).name, "compiler": r["compiler"],
                               "flags": r["flags"], "error": r["error"]}
                              for r in failed[:5]]
    if record and not scored and failed:
        result["next"] = ("every cell failed to compile; the error is a declaration/linkage "
                          "problem before it is a codegen one")
    return result


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", action="append")
    ap.add_argument("--dir", action="append")
    ap.add_argument("--compilers", default="",
                    help="comma list; omit BOTH --compilers and --flags to use the "
                         "registered recipe")
    ap.add_argument("--flags", action="append")
    ap.add_argument("--post", default="")
    ap.add_argument("--floor", type=float, default=0.0)
    ap.add_argument("--top", type=int, default=10)
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--json", action="store_true")
    from argvutil import parse  # --flags -O4,p
    a = parse(ap, argv)
    r = sweep(a.unit, a.src, a.dir, a.compilers or None, a.flags, a.post,
              a.floor, a.top, a.jobs)
    if a.json:
        print(json.dumps(r, indent=1))
    else:
        for row in r["ranked"]:
            tag = "EXACT" if row.get("installable") else (
                "SIZE " if row.get("size_equal") else "     ")
            fs = row.get("first_structural")
            first = f"{fs['off']} R {fs['retail'][:26]} C {fs['cand'][:26]}" if fs else ""
            # A failed cell can reach `ranked` with compiler/flags None; formatting it with
            # :10s raised TypeError and killed the whole table (small2).
            comp_txt = str(row.get("compiler") or "?")
            fl = row.get("flags")
            fl_txt = " ".join(fl) if isinstance(fl, list) else str(fl or "")
            print(f"{tag} {Path(row['src']).name:26s} {comp_txt:10s} "
                  f"{fl_txt:18s} "
                  f"size={row['size']['cand']}/{row['size']['retail']} "
                  f"seq={row['seq_exact']:6.2f} fold={row['folded_exact']:6.2f} {first}")
        if r.get("failures"):
            print(f"-- {r['failed_cells']} cell(s) failed to compile:")
            for f in r["failures"]:
                # DEFECT #1222: a failure row can carry `flags` as a STRING (the recipe that
                # failed to parse) or omit it, and ' '.join(str) raises TypeError while the
                # sweep is printing its own report - so a run with one bad cell crashed instead
                # of showing which cell failed.
                _fl = f.get("flags")
                _fl_txt = " ".join(_fl) if isinstance(_fl, (list, tuple)) else str(_fl or "")
                _err = str(f.get("error") or "").splitlines()
                print(f"   {f.get('src')} {f.get('compiler')} {_fl_txt}: "
                      f"{_err[-1] if _err else ''}")
        print(f"cells={r['cells']} scored={len(r['ranked'])} exact={len(r['installable'])} "
              f"recipe={r['recipe']}")
    return 0 if r["installable"] else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
