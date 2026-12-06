#!/usr/bin/env python3
"""Rapid prototyping tools: classify, batch-try, scaffold, peek - so a unit's inner
loop runs in MCP calls instead of hand-rolled shell scripts.

Built on the machinery that already exists (`prepare_candidate`, `insn_diff`, the
`unit_frame` slot parser, the lane thread pool). Nothing here redefines the bar:
`unit_sections` remains the claim test; these tools tell you WHY a body differs and
let you try many bodies per call.
"""
from __future__ import annotations

import collections
import concurrent.futures
import difflib
import hashlib
import json
import re
import struct
from pathlib import Path

import match as M
import paths

# ---------------------------------------------------------------- reg/name helpers

_REG = re.compile(r"\b(?:r\d+|f\d+|fr\d+)\b")
_BRANCHY = re.compile(r"^b[a-z]*\s")


def _norm(ins: str) -> str:
    """instruction with every register token replaced: equal norms => register-only diff."""
    return _REG.sub("@", ins)


def _regs(ins: str) -> list[str]:
    return _REG.findall(ins)


def _classify_pair(cand: str, retail: str) -> str:
    """Classify one aligned (candidate, retail) instruction pair that differs."""
    if cand == retail:
        return None
    if _norm(cand) == _norm(retail):
        ra, rb = _regs(cand), _regs(retail)
        mapping: dict[str, str] = {}
        ok = len(ra) == len(rb)
        for x, y in zip(ra, rb):
            if mapping.setdefault(x, y) != y:
                ok = False
        inj = len(set(mapping.values())) == len(mapping)
        if not ok:
            return "color-conflict"
        if inj and any(x != y for x, y in mapping.items()):
            return "register-home"
        return "register-home"
    ma = cand.split()[0] if cand.split() else ""
    mb = retail.split()[0] if retail.split() else ""
    if ma == mb and _BRANCHY.match(ma or "b") and _norm(cand) == _norm(retail):
        return "displacement"
    if ma == mb and ma.startswith("b"):
        return "displacement"
    return "semantic"


def _resid(cand_obj: Path, retail_obj: Path, limit: int = 12,
           module: str | None = None, unit: str | None = None,
           diagnose: int = -1) -> dict:
    """Core classifier: sequence-align the streams, name every residual, fold cascades."""
    import insn_diff as ID  # noqa: PLC0415
    ia, ib = ID.instructions(cand_obj), ID.instructions(retail_obj)
    net_words = len(ia) - len(ib)
    sm = difflib.SequenceMatcher(a=ia, b=ib, autojunk=False)
    classes: dict[str, int] = {}
    residues: list[dict] = []
    words: dict[int, tuple] = {}  # full per-offset map, independent of the display limit
    # Whole-function reorder: the SAME instruction multiset in another order. SequenceMatcher
    # splits this into insert/delete pairs of unequal size and every word was labelled
    # semantic, so the lane was told to change the source when the fix is a scheduler fixer.
    # Compare NORMS (registers replaced): a reordered window whose registers also differ was
    # split into replace pairs and every word was labelled "semantic", sending a lane to the
    # source when the residual is scheduler ordering (lane128 #313).
    whole_reorder = (ia != ib and
                     collections.Counter(_norm(x) for x in ia)
                     == collections.Counter(_norm(x) for x in ib))
    if whole_reorder:
        moved = [k for k in range(max(len(ia), len(ib)))
                 if k >= len(ia) or k >= len(ib) or ia[k] != ib[k]]
        for k in moved:
            words[k * 4] = (ib[k] if k < len(ib) else "",
                            ia[k] if k < len(ia) else "", "reorder")
            if len(residues) < limit:
                residues.append({
                    "retail_off": f"0x{k * 4:03X}", "class": "reorder",
                    "retail": ib[k] if k < len(ib) else "",
                    "candidate": ia[k] if k < len(ia) else "",
                    "note": "same instruction multiset as retail, different order "
                            "(no source change implied)",
                })
        classes["reorder"] = len(moved)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if whole_reorder:
            break
        if tag == "equal":
            continue
        if tag in ("insert", "delete"):
            extra = ia[i1:i2] if tag == "insert" else ib[j1:j2]
            cls = "extra-word" if tag == "insert" else "missing-word"
            classes[cls] = classes.get(cls, 0) + len(extra)
            if j1 < len(ib) or i1 < len(ia):
                words[(j1 if j1 < len(ib) else i1) * 4] = (
                    ib[j1] if j1 < len(ib) else "",
                    ia[i1] if i1 < len(ia) else "", cls)
            if len(residues) < limit:
                residues.append({
                    "retail_off": f"0x{j1 * 4:03X}", "class": cls,
                    "retail": ib[j1] if j1 < len(ib) else "",
                    "candidate": ia[i1] if i1 < len(ia) else "",
                    "words": extra[:6],
                    "note": ("candidate emits this word; retail does not"
                             if tag == "insert" else "retail emits this word; candidate does not"),
                })
            continue
        # A window that holds the SAME instructions in another order is a reorder, not a
        # semantic difference. Pairing such a window word-by-word labelled every word
        # "semantic/register", which sends a lane looking for a source change when the fix is
        # reg_split/slot_perm/addr_form. Compare the multisets first.
        if (i2 - i1) == (j2 - j1) and (i2 - i1) > 1 and \
                collections.Counter(_norm(x) for x in ia[i1:i2]) \
                == collections.Counter(_norm(x) for x in ib[j1:j2]):
            for k in range(i2 - i1):
                words[(j1 + k) * 4] = (ib[j1 + k], ia[i1 + k], "reorder")
                if len(residues) < limit:
                    residues.append({
                        "retail_off": f"0x{(j1 + k) * 4:03X}", "class": "reorder",
                        "retail": ib[j1 + k], "candidate": ia[i1 + k],
                        "note": "same instructions in the other order (multiset equal over "
                                "this window once registers are normalised)",
                    })
            classes["reorder"] = classes.get("reorder", 0) + (i2 - i1)
            continue
        # replace: pair what lines up, classify each pair
        n = min(i2 - i1, j2 - j1)
        sub = {}
        for k in range(n):
            c = _classify_pair(ia[i1 + k], ib[j1 + k]) or "semantic"
            sub[c] = sub.get(c, 0) + 1
            words[(j1 + k) * 4] = (ib[j1 + k], ia[i1 + k], c)
            if len(residues) < limit:
                residues.append({
                    "retail_off": f"0x{(j1 + k) * 4:03X}", "class": c,
                    "retail": ib[j1 + k], "candidate": ia[i1 + k],
                })
        if i2 - i1 > n:
            sub["extra-word"] = sub.get("extra-word", 0) + (i2 - i1 - n)
        if j2 - j1 > n:
            sub["missing-word"] = sub.get("missing-word", 0) + (j2 - j1 - n)
        for c, k2 in sub.items():
            classes[c] = classes.get(c, 0) + k2
    classes = {k: v for k, v in classes.items() if v}
    # A BLOCK is one non-equal alignment opcode: the unit a lane ranks by, because an edit
    # can add words (lower seq) while merging blocks (more correct).
    blocks = sum(1 for tag, *_ in sm.get_opcodes() if tag != "equal")
    raw = ID.diff(cand_obj, retail_obj, limit=1)
    raw_diffs = raw["difference_count"]
    aligned = sum(classes.values())
    # A cascade: positional word diffs the alignment explains away (shifted-equal tails).
    cascade = max(raw_diffs - aligned, 0)
    if not residues and classes and words:
        # classes can be non-empty while no residue was appended (all in a window the
        # classifier folded). Show the remaining words rather than a silent [].
        for off, (retail_w, cand_w, klass) in sorted(words.items())[:limit]:
            residues.append({"off": f"0x{off:03X}", "retail_off": f"0x{off:03X}", "class": klass,
                             "retail": retail_w, "candidate": cand_w,
                             "note": "listed from the word map (no separate residue row)"})
    verdict = _verdict(classes, cascade, raw_diffs, net_words)
    # attach database diagnostics per bad word (a guess, explicitly labelled as one)
    if module and unit:
        import handlers.diagnose as DG  # noqa: PLC0415
        DG.annotate(residues, module, unit, budget=diagnose,
                    off_key="retail_off", class_key="class")
    _net_cls = (classes.get("extra-word", 0) - classes.get("missing-word", 0)) \
        if classes else 0
    _note = ""
    if classes and _net_cls != net_words:
        # `classes` counts ALIGNMENT residues, not the size change: a shifted tail contributes
        # residues on both sides. Say the two numbers and where the difference sits, so the
        # bucket counts cannot be read as a size contradiction (defects #266/#274).
        _note = (f"classes_net_words {_net_cls:+d} is an ALIGNMENT-residue count, not a size "
                 f"prediction: .text is {net_words:+d} word(s). Rank on net_words and "
                 f"residual_blocks.")
    return {"difference_count": raw_diffs, "aligned_diffs": aligned,
            "residual_blocks": blocks, "net_words": net_words,
            "classes_net_words": _net_cls,
            "classes_net_words_means": ("extra-word residues minus missing-word residues over "
                                        "the alignment; NOT a size delta (use net_words)"),
            **({"classes_note": _note} if _note else {}),
            "cascade_shifted_words": cascade, "classes": classes,
            "residues": residues, "words": words, "verdict": verdict,
            "guesses_caveat": GUESS_CAVEAT,
            "installable": raw["installable"], "text_pct": raw["text_pct"],
            "size_match": raw["size_match"], "relocations_equal": raw["relocations_equal"],
            "relocation_deltas": raw.get("relocation_deltas", [])[:6]}


def _verdict(classes: dict, cascade: int, raw: int, net_words: int | None = None) -> str:
    if not classes:
        return "instruction streams align; any remaining word diffs are pure displacement"
    parts = []
    if classes.get("reorder") and set(classes) == {"reorder"}:
        return (f"REORDER: {classes['reorder']} word(s) hold the same instructions in another "
                f"order; no source change is implied (try reg_split/slot_perm/addr_form)")
    # The direction must come from the class counts, not from one class in isolation: a body
    # ONE WORD SHORT was told "SINGLE EXTRA WORD" because extra-word was 1 while missing-word
    # was 3.
    if classes.get("extra-word") and classes.get("missing-word"):
        if net_words == 0:
            parts.append(f"net .text size is EQUAL: the {classes['extra-word']} extra / "
                         f"{classes['missing-word']} missing words are alignment residues, not "
                         f"a size change - rank on residual block count, not this line "
                         f"({cascade} cascade diffs)")
        else:
            parts.append(f"MIXED insert/delete: {classes['extra-word']} extra, "
                         f"{classes['missing-word']} missing - the net size delta "
                         f"({net_words:+d}) decides the direction ({cascade} cascade diffs)")
    elif classes.get("extra-word") == 1 and cascade > 4:
        parts.append("SINGLE EXTRA WORD: removing it re-aligns the tail "
                     f"({cascade} of {raw} positional diffs are cascade, not content)")
    elif classes.get("extra-word", 0) > 1 and cascade > 4:
        # `extra-word` counts residues in a shifted tail, not the net size. Say the net when
        # the two disagree (a body with net +1 reported "6 EXTRA WORDS").
        if net_words is not None and net_words <= 0:
            parts.append(f"{classes['extra-word']} INSERT residues in a shifted tail but the "
                         f"net .text is {net_words:+d} word(s) vs retail")
        else:
            parts.append(f"{classes['extra-word']} EXTRA WORDS in a shifted tail "
                         f"({cascade} cascade diffs)")
    if classes.get("missing-word") == 1 and cascade > 4 and not classes.get("extra-word"):
        parts.append(f"SINGLE MISSING WORD: the tail shifts ({cascade} cascade diffs)")
    elif classes.get("missing-word", 0) > 1 and cascade > 4 and not classes.get("extra-word"):
        parts.append(f"{classes['missing-word']} MISSING WORDS in a shifted tail "
                     f"({cascade} cascade diffs)")
    if all(c in ("register-home", "color-tie") for c in classes):
        parts.append("REGISTER-ONLY: try declaration permutation (slot->order lever) before "
                     "calling it a color wall")
    if classes.get("color-conflict"):
        parts.append("color-conflict: same slot wants inconsistent register maps "
                     "(allocator tiebreak territory)")
    if classes.get("semantic"):
        parts.append("semantic diffs present: fix the expression shapes first")
    return "; ".join(parts) or "mixed residuals"


# ---------------------------------------------------------------- DB diagnostics
#
# Every guess below is a RECALL from project.db, not proof. The database is a history of
# measurements made by lanes that may have used a different recipe, an older source, or a
# different compiler than the call that is reading it. The tools surface it labelled as a
# guess so an agent starts from what the project already learned instead of re-deriving it
# - and still verifies with unit_sections before claiming anything.

GUESS_CAVEAT = ("These diagnostics are database recalls (wall atlas, phantom-arg audits, "
                "saved-register pops, past attempts, findings). They are guesses, not proof: "
                "the unit may have moved on since they were recorded. Verify with unit_sections.")


def _asm_report(path, unit_name: str | None = None) -> dict:
    """Inline asm blocks in a candidate, with the fidelity gate's own definition.

    An `asm void f(...) { /* retail words copy-pasted */ }` or a bare `__asm { }` block is
    transposed disassembly, not a reconstruction: it matches bytes but is what this project
    forbids. The installer and the faithfulness gate judge it with tools/faithful.find_asm;
    the MCP surfaces use the SAME reader so a lane cannot be told it passed here and be
    rejected there.
    """
    try:
        from asm_provenance import asm_gate  # noqa: PLC0415 - one gate, every path
        text = Path(path).read_text(errors="replace")
        gate = asm_gate(unit_name or Path(path).stem, path)
    except Exception:  # noqa: BLE001 - never fail a measurement over this check
        return {"asm_blocks": [], "asm_allowed": True}
    names = [b["name"] for b in gate["blocks"]]
    if not names:
        return {"asm_blocks": [], "asm_allowed": True}
    # The verdict is provenance, not the curated allow-list: a block is admissible when the
    # evidence says the original authors wrote assembly (see tools/asm_provenance.py).
    return {"asm_blocks": names, "asm_allowed": gate["valid"],
            "asm_unproven": gate["unproven"],
            "asm_reasons": {b["name"]: b["reasons"] for b in gate["blocks"]}}


def _diag_connect():
    import sqlite3  # noqa: PLC0415
    con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db", timeout=30)
    con.execute("PRAGMA busy_timeout=30000")
    con.row_factory = sqlite3.Row
    # the structured findings sidecar is created by the wave_findings tool; make the read
    # side tolerant of a database that has never had a wave report yet.
    con.execute(
        "CREATE TABLE IF NOT EXISTS finding_unit ("
        "ts REAL, module TEXT, unit TEXT, klass TEXT, off INTEGER, topic TEXT, claim TEXT, "
        "evidence TEXT, confidence TEXT, recipe TEXT, source TEXT, wave TEXT, author TEXT)")
    return con


def _guess(source: str, note: str, confidence: str = "low") -> dict:
    return {"source": source, "note": note, "confidence": confidence}


def _retail_insn_at(module: str, unit: str, byte_off: int) -> str:
    """The retail instruction at a section-relative byte offset, from the split asm."""
    try:
        path = M.unit_paths(module, unit)["asm"]
        if not path.is_file():
            return ""
        base = None
        target = None
        for line in path.read_text(errors="ignore").splitlines():
            m = re.match(r"/\* ([0-9A-Fa-f]{8}) [0-9A-Fa-f]{8}\s+[0-9A-Fa-f ]+\*/\s+(.*)", line)
            if not m:
                continue
            va = int(m.group(1), 16)
            if base is None:
                base = va
            if va - base == byte_off:
                target = m.group(2).strip()
                break
        return target or ""
    except Exception:  # noqa: BLE001 - the guess is optional
        return ""


def _diagnose(module: str, unit: str, klass: str, off: int,
              retail: str, cand: str, limit: int = 4,
              allow_general: bool = True) -> list[dict]:
    """Database-backed guesses for ONE bad word. Never raises; empty list on any failure."""
    import sys  # noqa: PLC0415
    try:
        con = _diag_connect()
    except Exception:  # noqa: BLE001 - diagnostics are best-effort
        return []
    out: list[dict] = []

    def block(fn):
        """Run one evidence query; a malformed/stale row must not discard the other blocks."""
        try:
            fn()
        except Exception as exc:  # noqa: BLE001
            print(f"diagnose {unit} {klass}: {exc}", file=sys.stderr)

    def atlas():
        row = con.execute(
            "SELECT best_pct, best_src, best_compiler, best_flags, first_diff_off, "
            "retail_insn, cand_insn, note, mislabel FROM wall_atlas_unit "
            "WHERE module=? AND unit=?", (module, unit)).fetchone()
        if not row:
            return
        if row["best_src"] and row["best_pct"] is not None:
            flags = row["best_flags"] or ""
            out.append(_guess(
                "wall_atlas_unit",
                f"best recorded body scores {row['best_pct']}% with {row['best_compiler']} "
                f"{flags} at {row['best_src']}"))
        if row["note"]:
            out.append(_guess("wall_atlas_unit.note", row["note"][:300]))
        if row["mislabel"]:
            out.append(_guess("wall_atlas_unit.mislabel", row["mislabel"][:300], "medium"))
        if row["first_diff_off"] is not None:
            try:
                near = abs(int(row["first_diff_off"]) - off) <= 8
            except (TypeError, ValueError):
                near = False
            if near and row["retail_insn"]:
                # The atlas is a measurement from an earlier body. A lane was handed a
                # stored row claiming retail word 18 is `creqv 6,6,6` when the retail object
                # has `crclr` there. Check the recorded word against the ASM before
                # presenting it, and demote a mismatch instead of calling it medium.
                actual = _retail_insn_at(module, unit, off)
                stale = bool(actual and not str(row["retail_insn"]).strip().startswith(
                    actual.split()[0] if actual.split() else "\0"))
                g = _guess(
                    "wall_atlas_unit.diff" + (".stale" if stale else ""),
                    (f"atlas is STALE at this spot: it recorded {row['retail_insn']}, the "
                     f"retail asm now has {actual}" if stale else
                     f"atlas recorded this spot: {row['retail_insn']} vs {row['cand_insn']}"),
                    "low" if stale else "medium")
                if stale:
                    g["stale"] = True
                out.append(g)

    def phantom():
        callee = retail.split()[1] if retail.startswith("bl ") else None
        if callee:
            pa = con.execute(
                "SELECT callee, arity, positions, regs, evidence FROM phantom_arg "
                "WHERE unit=? AND callee=? LIMIT 2", (unit, callee)).fetchall()
        else:
            pa = con.execute(
                "SELECT callee, arity, positions, regs, evidence FROM phantom_arg "
                "WHERE unit=? LIMIT 2", (unit,)).fetchall()
        for r in pa:
            out.append(_guess(
                "phantom_arg",
                f"{r['callee']} arity {r['arity']}: retail sets {r['regs']} "
                f"(positions {r['positions']}); audit says '{r['evidence']}' - a dropped "
                f"argument reads as a register-colour tie", "medium"))

    def saved():
        if klass not in ("register-home", "color-conflict", "color-tie"):
            return
        sr = con.execute(
            "SELECT delta, retail_saves, cand_saves, prologue_eq FROM savereg_pop "
            "WHERE unit=? ORDER BY ts DESC LIMIT 1", (unit,)).fetchone()
        if sr:
            out.append(_guess(
                "savereg_pop",
                f"last saved-register measurement: retail saves {sr['retail_saves']}, "
                f"candidate {sr['cand_saves']}, delta {sr['delta']}, "
                f"prologue_equal={sr['prologue_eq']}"))

    def sigs():
        ds = con.execute(
            "SELECT words, diff_words, first_off, retail_insn, cand_insn, sig FROM diff_sig "
            "WHERE unit=? ORDER BY ts DESC LIMIT 1", (unit,)).fetchone()
        if ds:
            out.append(_guess(
                "diff_sig",
                f"last recorded signature: {ds['diff_words']}/{ds['words']} words differ, "
                f"sig={ds['sig']} (first: {ds['retail_insn']} vs {ds['cand_insn']})"))

    def tries():
        at = con.execute("SELECT COUNT(*) AS n, MAX(match_pct) AS best FROM attempt "
                         "WHERE unit=?", (unit,)).fetchone()
        if at and at["n"]:
            last = con.execute("SELECT approach, match_pct FROM attempt WHERE unit=? "
                               "ORDER BY ts DESC LIMIT 1", (unit,)).fetchone()
            out.append(_guess(
                "attempt",
                f"{at['n']} past attempts for this unit, best {at['best']}%; last approach "
                f"'{last['approach']}' at {last['match_pct']}%"))

    def wave_rows():
        # Exact structured recall first: same unit, same residual class (or a general claim),
        # nearest byte offset first. This is the wave-to-wave loop: the previous wave's
        # end-of-run report shows up on the exact bad word the next wave hits.
        rows = con.execute(
            "SELECT unit, klass, off, claim, evidence, confidence, recipe, wave "
            "FROM finding_unit WHERE (unit=? OR unit='') AND module=? "
            "ORDER BY (unit=''), (klass = ?) DESC, (klass='general') DESC, "
            "(off IS NULL), ABS(COALESCE(off, -1) - ?), ts DESC LIMIT 3",
            (unit, module, klass, off)).fetchall()
        if not allow_general:
            # A module-wide, offset-less row is the SAME note on every residue, which made a
            # diff look like every word had the same two leads (defects #262/#281). Attach such
            # rows only to the first residue of the call; per-unit and per-word rows always pass.
            rows = [r for r in rows if r["unit"] or r["off"] is not None]
        for r in rows:
            where = f"word {r['off']:#x}" if r["off"] is not None else "unit-level"
            extra = f" | recipe: {r['recipe']}" if r["recipe"] else ""
            # A module-wide row (unit='') used to print exactly like a row about THIS unit,
            # with its recipe attached, so a lane read another unit's FOLDED-ADDEND recipe as
            # a diagnosis of its own body. Say which unit the evidence is about.
            scope = r["unit"] or "module-wide"
            out.append(_guess(
                f"wave_finding/{r['klass']}@{scope}",
                f"[{scope}] {where}: {r['claim'][:240]}{extra} "
                f"(confidence {r['confidence']}, wave {r['wave'] or '?'})", r["confidence"]))

    def findings():
        key = {"register-home": "register", "color-conflict": "register",
               "extra-word": "extra", "missing-word": "missing",
               "displacement": "cascade", "semantic": "semantic"}.get(klass, "")
        fnd = con.execute(
            "SELECT topic, claim FROM finding WHERE claim LIKE ? OR evidence LIKE ? "
            "ORDER BY ts DESC LIMIT 2", (f"%{unit}%", f"%{unit}%")).fetchall()
        for r in fnd:
            out.append(_guess(f"finding/{r['topic']}", r["claim"][:260]))
        if key:
            fnd2 = con.execute(
                "SELECT topic, claim FROM finding WHERE (claim LIKE ? OR claim LIKE ?) "
                "ORDER BY ts DESC LIMIT 1", (f"%{key}%", f"%{key.capitalize()}%")).fetchall()
            for r in fnd2:
                out.append(_guess(f"finding/{r['topic']}", r["claim"][:220]))

    def lease():
        cl = con.execute("SELECT agent, status, why FROM claim WHERE unit=? ORDER BY ts DESC "
                         "LIMIT 1", (unit,)).fetchone()
        if cl and cl["status"] not in (None, "released", "done"):
            out.append(_guess("claim", f"unit is claimed by {cl['agent']} "
                                       f"(status {cl['status']}): {cl['why']}"))

    try:
        # Blocks close over `out`; rebinding it per block gives each evidence source its
        # own bag so the merge below can quota them (wave knowledge first, never truncated
        # out by a verbose atlas row).
        bags: dict[str, list] = {}
        for bname, fn in (("wave", wave_rows), ("atlas", atlas), ("phantom", phantom),
                          ("saved", saved), ("sigs", sigs), ("tries", tries),
                          ("findings", findings), ("lease", lease)):
            out = bags.setdefault(bname, [])
            block(fn)
    finally:
        con.close()
    quota = {"wave": 2, "atlas": 2, "phantom": 1, "saved": 1, "sigs": 1,
             "tries": 1, "findings": 1, "lease": 1}
    merged: list[dict] = []
    for bname, q in quota.items():
        for g in bags.get(bname, [])[:q]:
            if g not in merged:
                merged.append(g)
    return merged[:limit]



def residual_class(unit: str, source: str, compiler: str | None = None,
                   flags: list[str] | None = None, post: str = "",
                   limit: int = 12, diagnose: int = -1) -> dict:
    """Classify a candidate's residual against retail: rename / insertion-cascade / color /
    semantic, with the counts and the fix each class implies.

    The question a wave actually asks after a low pct is WHICH LINE OF C to change and
    whether the body is one edit away or a known allocator wall. Word diffs (unit_diff)
    answer neither; this aligns the streams, names every residual, and folds the cascade
    a single inserted/missing word causes (one 428-byte unit measured 31 word diffs but
    had 2 real residuals - one extra `li` shifted the whole tail).
    """
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    from handlers.protofast import _obj_sha  # noqa: PLC0415
    out = prepare_candidate(unit, source, compiler, flags, post)
    if not out.get("built"):
        return {"built": False, "error": (out.get("error") or "")[-1200:]}
    res = _resid(Path(out["obj"]), Path(out["retail"]), limit,
                 module=out["module"], unit=out["unit"], diagnose=diagnose)
    asm = _asm_report(source, out["unit"])
    res.update(built=True, unit=out["unit"], module=out["module"],
               compiler=out["compiler"], flags=out["flags"], **asm)
    if asm["asm_blocks"] and not asm["asm_allowed"]:
        res["verdict"] = ("NOT ADMISSIBLE: source contains asm block(s) "
                          f"{asm['asm_blocks']} - inline asm is transposed disassembly, not a "
                          "reconstruction (the install faithfulness gate rejects it). Rewrite "
                          "as real C. | " + (res.get("verdict") or ""))
    return res


def try_body(unit: str, variants: list, compilers: list[str] | None = None,
             flags_sets: list[list[str]] | None = None, jobs: int = 8,
             limit: int = 4, diagnose: int = -1,
             flags: list[str] | None = None, post: str = "") -> dict:
    """Compile and classify MANY bodies in one call, sorted by pct.

    Each variant: {"label": str, "src": path} or {"label": str, "text": inline C,
    "suffix": "c"|"cp"}. Recipes default to the registered one; `compilers` /
    `flags_sets` expand a grid. Returns per-(variant,recipe) pct, difference_count,
    residual classes + verdict, and the first diverging words - so an agent explores
    spelling space without writing files or looping unit_diff by hand.

    DEFECT #1568: `post` is the chain applied to every variant, including the base
    measurement and the eventual publish. A variant-level `post` overrides it. Before
    this, a body whose exactness lived in its chain scored ~58/69 with try_body while
    unit_score with the same chain scored 93/93, so lanes ranked the wrong bodies.
    """
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    from handlers.protofast import _obj_sha  # noqa: PLC0415
    # An empty (or filtered-to-empty) list used to crash at `vp[0]` with an IndexError, so a
    # caller that built its variants programmatically saw a traceback instead of an answer
    # (lane124 #302).
    if not variants:
        return {"unit": unit, "variants": 0, "results": [],
                "error": "try_body: no variants provided (pass at least one {label,src|text})"}
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    retail = Path(M.unit_paths(module, name)["retail"])
    store = M.WORK / "prototyping"
    store.mkdir(parents=True, exist_ok=True)

    # normalize variants -> (label, path)
    vp = []
    for i, v in enumerate(variants):
        label = (v.get("label") if isinstance(v, dict) else None) or f"v{i}"
        # `text: ""` used to fall through to the src branch and crash on paths.input_path(None):
        # an empty inline body is a compile error to report, not a missing file.
        if isinstance(v, dict) and v.get("text") is not None:
            suffix = v.get("suffix", "c")
            clean = re.sub(r"\W", "", label)
            # Two variants whose labels normalise together (or a stale file from an earlier
            # call) must never share a path: a lane saw three different bodies measure
            # byte-identically in one try_body call (lane58). The content hash makes the
            # file name the body's identity.
            digest = hashlib.sha1(v["text"].encode("utf-8", "replace")).hexdigest()[:8]
            p = store / f"{name}-{clean}-{digest}.{suffix}"
            p.write_text(v["text"])
            vp.append((label, str(p)))
        else:
            src = v.get("src") if isinstance(v, dict) else v
            if not src:
                vp.append((label, None))
                continue
            p = paths.input_path(src)
            if not p.is_file():
                vp.append((label, None))
            else:
                vp.append((label, str(p)))

    # A variant may carry its OWN compiler/flags. The schema accepted the keys and then
    # compiled every variant with the registered recipe, so four variants labelled
    # 'GC/2.6 O2p', 'GC/1.3.2 O2p', ... all came back as GC/1.3.2 -O4,p and read as "the
    # compiler does not matter for this unit" when nothing had been varied (lane158 #441).
    v_recipe: dict[str, tuple] = {}
    for i, v in enumerate(variants):
        if not isinstance(v, dict):
            continue
        if v.get("compiler") is None and v.get("flags") is None:
            continue
        label = v.get("label") or f"v{i}"
        # `flags: "-O2,p"` (the command-line spelling) was turned into a LIST OF CHARACTERS,
        # which mwcc then rejected token by token - so both variants failed with the same
        # usage error and the response echoed the registered recipe's flags, reading as "the
        # compiler does not matter" (lane236 #711). Accept both spellings.
        _vf = v.get("flags")
        if isinstance(_vf, str):
            import shlex as _shlex  # noqa: PLC0415
            _vf = _shlex.split(_vf)
        v_recipe[label] = (v.get("compiler"), (list(_vf) if _vf is not None else None))
    comps = list(compilers) if compilers else [None]
    # A single `flags` list means ONE flag set (callers passed it and it was silently
    # ignored, so the registered recipe was measured instead - mid25).
    if flags_sets:
        fsets = [list(f) for f in flags_sets]
    elif flags:
        fsets = [list(flags)]
    else:
        fsets = [None]

    # The base for fixed/broke semantics is variant[0]: measure it explicitly so the full
    # per-word map always exists, then ledger every other variant against it.
    import handlers.permute as _P  # noqa: PLC0415
    if not vp:
        return {"unit": unit, "variants": len(variants), "results": [],
                "error": "try_body: none of the variants names a readable src or a text body"}
    base_label, base_path = vp[0]
    # DEFECT #1568: resolve the post chain BEFORE measuring the base. The global `post`
    # is the default for every variant; a variant-level `post` overrides it. Previously
    # the base was measured with post="" while other variants used their own chain, so
    # fixed/broke deltas were computed against a different recipe than the winner.
    v_post: dict[str, str] = {}
    for i, v in enumerate(variants):
        label = (v.get("label") if isinstance(v, dict) else None) or f"v{i}"
        own_post = v.get("post") if isinstance(v, dict) else None
        v_post[label] = own_post if own_post else post
    base_post = v_post.get(base_label, post)
    base_text = paths.input_path(base_path).read_text(errors="replace") if base_path else ""
    base_hash = _P._hash(f"{module}:{name}", base_text)
    _own0 = v_recipe.get(base_label)
    base_res = (_P._measure(f"{module}:{name}", base_path,
                            _own0[0] if _own0 else comps[0],
                            _own0[1] if _own0 else fsets[0], base_post) if base_path else None)
    base_words = (base_res or {}).get("words", {})
    texts = {}
    for label, path in vp:
        if path:
            try:
                texts[label] = paths.input_path(path).read_text(errors="replace")
            except OSError:
                pass
    # shared cache: a body already measured by any permute_* call is never recompiled
    cached = {}
    try:
        con = _P._connect()
        try:
            _P._seed(con)
        except Exception:  # noqa: BLE001 - an old DB must not block the measurement
            pass
        for row in con.execute("SELECT * FROM permute_try WHERE unit=? AND base_hash=?",
                               (f"{module}:{name}", base_hash)):
            cached[(row["payload"], row["compiler"], row["flags"])] = dict(row)
        con.close()
    except Exception:  # noqa: BLE001
        cached = {}

    def run(item):
        label, path = item
        if path is None:
            return {"label": label, "built": False, "error": "source missing"}
        try:
            return _run_variant(label, path, v_post.get(label, post))
        except Exception as exc:  # noqa: BLE001 - a bad variant is a row, not a lost row
            return {"label": label, "built": False,
                    "error": f"{type(exc).__name__}: {exc}"[-500:]}

    def _run_variant(label, path, post=""):
        asm = _asm_report(path, name)
        bad_asm = bool(asm["asm_blocks"]) and not asm["asm_allowed"]
        rows = []
        own = v_recipe.get(label)
        cells = ([(own[0], own[1])] if own else [(c, f) for c in comps for f in fsets])
        for comp, fl in cells:
                key = (label, comp or "", " ".join(fl or []))
                # The ledger cache has no post column; a no-post row replays with a
                # different chain would report the wrong score. Only legacy no-post
                # trials may use it; a post chain always re-measures (defect #1568).
                if not post and key in cached and cached[key].get("seq_exact") is not None:
                    c = cached[key]
                    rows.append({"label": label, "compiler": c["compiler"],
                                 "flags": c["flags"], "built": True,
                                 "src": str(path), "pct": c["pct"],
                                 "seq_exact": c.get("seq_exact"),
                                 "folded_exact": c.get("folded_exact"),
                                 "classes_means": ("a cached trial stores no residual classes; "
                                                   "re-measure this body with probe_body for "
                                                   "them") if not c.get("verdict") else None,
                                 "difference_count": c["diff_count"],
                                 "classes": {}, "verdict": c["verdict"],
                                 "installable": bool(c["ok"]), "cached": True,
                                 "fixed": json.loads(c["fixed_json"] or "[]"),
                                 "broke": json.loads(c["broke_json"] or "[]"),
                                 "asm_blocks": asm["asm_blocks"]})
                    continue
                try:
                    # A per-variant `post` was accepted by the schema and then DROPPED here -
                    # the metrics and object were identical to the no-post trial with no
                    # applied/refused report (lane31). The chain is part of the trial.
                    out = prepare_candidate(f"{module}:{name}", path, comp, fl, post)
                except Exception as exc:  # noqa: BLE001 - one bad CELL, not a lost batch
                    # An invalid flag set ("-opt noscheduling") raised out of
                    # resolve_recipe and killed every other trial in the call (lane29 had to
                    # probe flag sets one at a time). A rejected recipe is a row.
                    rows.append({"label": label, "compiler": comp, "flags": fl,
                                 "built": False,
                                 "pct": None, "seq_exact": None, "folded_exact": None,
                                 "size": None, "difference_count": None, "classes": {},
                                 "verdict": "compile failed", "installable": False,
                                 "error": f"{type(exc).__name__}: {exc}"[-500:],
                                 **asm})
                    continue
                if not out.get("built"):
                    rows.append({"label": label, "compiler": out.get("compiler"),
                                 "flags": out.get("flags"), "built": False,
                                 "pct": None, "seq_exact": None, "folded_exact": None,
                                 "size": None, "difference_count": None, "classes": {},
                                 "verdict": "compile failed", "installable": False,
                                 "error": (out.get("error") or "")[-500:], **asm})
                    continue
                # Diagnostics cost words x queries per TRIAL. `diagnose` caps the total:
                # -1 keeps the legacy per-trial annotation, 0 strips it, N keeps it only for
                # the N best trials (applied after the grid below).
                r = _resid(Path(out["obj"]), retail, limit, module=module, unit=name,
                           diagnose=(diagnose if diagnose != 0 else 0))
                verdict = r["verdict"]
                cpp = out.get("cpp_mode") or {}
                missing = cpp.get("missing_exports") or []
                if missing:
                    verdict = ("does not define retail symbol(s) " + ", ".join(missing[:4])
                               + " (mangled .cp definition: needs extern \"C\")"
                               + (f" | {verdict}" if verdict else ""))
                if bad_asm:
                    verdict = ("NOT ADMISSIBLE: source contains asm block(s) "
                               f"{asm['asm_blocks']} (transposed disassembly) | " + verdict)
                try:
                    import body_report as _BR  # noqa: PLC0415
                    _bm = _BR.metrics(Path(out["obj"]), retail)
                    seq_exact, folded_exact = _bm["seq_exact"], _bm["folded_exact"]
                except Exception:  # noqa: BLE001
                    seq_exact = folded_exact = None
                rows.append({"label": label, "compiler": out["compiler"],
                             "flags": out["flags"], "built": True,
                             # The object this trial produced, so a winner can be disassembled
                             # without re-probing it (the response had no path at all).
                             "src": str(path), "obj": out.get("obj"),
                             # Same evidence probe_body now reports: identical metrics with
                             # a different object hash is a real result, not a cache replay.
                             **({"object_sha1": _obj_sha(out.get("obj"))}
                                if _obj_sha(out.get("obj")) else {}),
                             "pct": r["text_pct"],
                             "pct_means": "positional; rank on seq_exact/folded_exact",
                             "seq_exact": seq_exact, "folded_exact": folded_exact,
                             "size": {"cand": len((M.section_bytes(Path(out["obj"])) or {})
                                                  .get(".text", b"")) // 4,
                                      "retail": len((M.section_bytes(retail) or {})
                                                    .get(".text", b"")) // 4,
                                      "unit": "words"},
                             "difference_count": r["difference_count"],
                             "classes": r["classes"], "verdict": verdict,
                             "installable": r["installable"] and not bad_asm and not missing,
                             "cpp_mode": cpp,
                             "residues": r["residues"][:limit],
                             "reloc_equal": r["relocations_equal"],
                             "asm_blocks": asm["asm_blocks"],
                             "_words": r["words"], "_ok": r["installable"],
                             "_pct": r["text_pct"], "_dc": r["difference_count"]})
        return rows

    flat: list[dict] = []
    # With more than one compiler/flag cell, EVERY variant goes through `run` so the grid is
    # actually expanded. Treating variant 0 as a single "base" made a 10-compiler request run
    # only comps[0] (a lane saw variants:1, trials:1).
    multi = len(comps) > 1 or len(fsets) > 1
    # the base row (measured once) is the ledger baseline for fixed/broke
    if base_res and base_res.get("built") and not multi:
        # Measure the base through the same path as every other variant: the old row carried
        # `classes: {}` and no seq metrics, so a lane saw an empty classification and ranked
        # on positional pct (mid12).
        _brows = _run_variant(base_label, base_path, base_post)
        if _brows:
            flat.append({**_brows[0], "base": True})
        else:
            flat.append({"label": base_label,
                         "compiler": base_res["compiler"], "flags": base_res["flags"],
                         "built": True, "pct": base_res["pct"],
                         "difference_count": base_res["diff_count"],
                         "classes": {}, "verdict": base_res["verdict"],
                         "installable": base_res["ok"], "base": True})
    if base_res is not None and not base_res.get("built"):
        flat.append({"label": base_label, "built": False,
                     "error": (base_res.get("error") or "base variant did not compile")[-500:],
                     "base": True})
    grid = vp if multi else (vp[1:] if base_res and base_res.get("built") else vp)
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, min(jobs, 16))) as pool:
        for res in pool.map(run, grid):
            flat.extend(res if isinstance(res, list) else [res])
    # DEFECT #1053: a FAILED variant reached `flat` twice - once as a bare
    # {label, built:false, res:[], _ok:false} row and once as the full {label, compiler,
    # built:false, verdict:'compile failed'} row - so `results` showed the same variant twice and
    # `trials` overstated the work (a 1-variant x 3-compiler run reported 4+). One row per
    # (label, compiler, flags), preferring a built row and otherwise the more informative one.
    _seen: dict[tuple, dict] = {}
    for _row in flat:
        _k = (str(_row.get("label")), str(_row.get("compiler")), str(_row.get("flags")))
        _prev = _seen.get(_k)
        if (_prev is None
                or (_row.get("built") and not _prev.get("built"))
                or (bool(_row.get("built")) == bool(_prev.get("built"))
                    and len(json.dumps(_row, default=str))
                    > len(json.dumps(_prev, default=str)))):
            _seen[_k] = _row
    flat = list(_seen.values())

    if diagnose == 0:
        for row in flat:
            for res in row.get("residues") or []:
                res.pop("guesses", None)
    elif diagnose > 0:
        ranked = sorted((r for r in flat if r.get("built")),
                        key=lambda r: -(r.get("pct") or 0))
        keep = {id(r) for r in ranked[:diagnose]}
        for row in flat:
            if id(row) in keep:
                continue
            for res in row.get("residues") or []:
                res.pop("guesses", None)

    # every measured trial goes to the shared permutation ledger (permute_try/word/effect),
    # so an idea tested here teaches permute_plan/for the next unit.
    for row in flat:
        words = row.pop("_words", None)
        if words is None:
            continue
        try:
            delta = _P.record_trial(
                f"{module}:{name}", module, "body", base_hash, row["label"],
                row.get("compiler"), row.get("flags"),
                {"pct": row.get("pct"), "diff_count": row.get("difference_count"),
                 "ok": bool(row.get("installable")), "verdict": row.get("verdict", ""),
                 "words": words},
                base_words, strategy=(row["label"].split(":", 1)[0]
                                      if ":" in row["label"] else "body"),
                scope=module, author="mcp:try_body",
                base_text=base_text, winner_text=texts.get(row["label"]))
            row.update({k: delta.get(k) for k in ("fixed", "broke", "promoted")})
        except Exception as exc:  # noqa: BLE001 - a ledger write must not fail the trial
            row["ledger_error"] = str(exc)[:200]
    # Deterministic tiebreak: rows that tie on the verdict must not shuffle between calls
    # (a lane could not identify which compiler produced the winning row).
    flat.sort(key=lambda r: (not r.get("installable"), -(r.get("pct") or 0),
                             str(r.get("label") or ""), str(r.get("compiler") or ""),
                             " ".join(r.get("flags") or [])))
    published = None
    hit = next((r for r in flat
                if r.get("installable") and r.get("src") and not r.get("base")), None)
    if hit:
        try:
            import time as _time  # noqa: PLC0415
            from handlers.publish import publish_measured_body  # noqa: PLC0415
            pub_path = Path(hit["src"])
            published = publish_measured_body(
                f"{module}:{name}", texts.get(hit["label"]) or pub_path.read_text(
                    errors="replace"), row=hit, compiler=hit.get("compiler"),
                flags=hit.get("flags") or [], post=v_post.get(hit["label"], post),
                 suffix=pub_path.suffix or ".c",
                path=str(pub_path), wave=f"try_body_{int(_time.time())}",
                label=str(hit.get("label") or "try"), author="mcp:try_body",
                previous=base_res, installable=True, source_kind="try_body",
                record_finding=False)
        except Exception as exc:  # noqa: BLE001 - persistence must not fail the trial
            published = {"published": False, "error": f"{type(exc).__name__}: {exc}"[:300]}
    return {"unit": f"{module}:{name}", "variants": len(vp), "trials": len(flat),
            "base_label": base_label, "published": published,
            "results": flat}


def _parse_asm_lines(module: str, name: str) -> list[tuple[int, str]]:
    """(vaddr, instruction-text) pairs from the retail split asm."""
    import handlers.units as U  # noqa: PLC0415
    path = M.unit_paths(module, name)["asm"]
    rows = []
    for line in path.read_text(errors="ignore").splitlines():
        m = re.match(r"/\* ([0-9A-Fa-f]{8}) [0-9A-Fa-f]{8}\s+([0-9A-F ]+)\*/\s+(.*)", line)
        if m:
            rows.append((int(m.group(1), 16), m.group(3).strip()))
    return rows


def _callsites(rows: list[tuple[int, str]]) -> list[dict]:
    """Every bl: target plus the register-assignments observed before it (arg patterns)."""
    out = []
    for idx, (va, ins) in enumerate(rows):
        m = re.match(r"bl\s+(\S+)", ins)
        if not m:
            continue
        args = {}
        address = {}
        for k in range(max(0, idx - 14), idx):
            va2, ins2 = rows[k]
            mm = re.match(r"(\w+)\s+(f?r\d+)", ins2)
            if not mm:
                continue
            mnem, reg = mm.group(1), mm.group(2)
            num = int(re.sub(r"\D", "", reg))
            is_arg = (1 <= num <= 13) if reg.startswith("f") else (3 <= num <= 10)
            if not is_arg:
                continue
            # A store whose SOURCE is the argument register reads it; it does not set it.
            # Counting `stw r5, 0x30(r1)` as an argument write invented parameters that do
            # not exist (m9:fn_12_C5E0, fn_800D2EF8).
            if mnem in ("stw", "sth", "stb", "stfs", "stfd", "stwu", "stm"):
                continue
            # `lis r5, sym@ha` materialises the base for a later load into the real argument;
            # it is not an argument value (fn_80110358 takes one argument, not two).
            if mnem == "lis":
                address[reg] = ins2
                continue
            args[reg] = ins2
        out.append({"address": f"0x{va:08X}", "target": m.group(1), "arg_writes": args,
                    "address_regs": address})
    return out


def _candidate_write_path(target, index: int, row: dict):
    """Where candidate `index` is written when `save_to` names a FILE.

    The top-ranked body owns the requested path. Every other body goes beside it with its
    sha1 suffix, because writing them all to one path left the file holding the WORST ranked
    body (defect #920: a lane asked for main:auto_fn_800D3E08_text.c and got body e80c4e01 at
    48.78 % while the tool's own candidates[0] was 24cc5c9e at 100 %).
    """
    from pathlib import Path  # noqa: PLC0415
    target = Path(target)
    if index == 0:
        return target
    return target.with_name(f"{target.stem}_{(row.get('sha1') or '')[:8]}{target.suffix}")


def candidate_body(unit: str, min_pct: float = 0.0, limit: int = 3,
                   save_to: str = "", include_source: bool = True) -> dict:
    """The best stored candidate BODY(S) for a unit - finish a near miss instead of re-lifting.

    `cand_store` saves every scored body under `w_cand_src` (content-addressed), but the only
    access was a CLI. A lane that inherited "shape 95.8, one word" had to re-derive the body
    from the disassembly. This returns the stored text with its recipe and score; pointing
    `save_to` at a directory writes `<unit>.<suffix>` there; a path that ends in a source
    suffix is treated as the output file itself, so it can be measured or submitted directly.
    """
    import cand_store  # noqa: PLC0415
    import sqlite3  # noqa: PLC0415
    # Resolve first: `w_cand_src` is keyed "module:name", and a bare name silently looked in
    # the wrong key. Then drop rows whose source DEFINES A DIFFERENT FUNCTION: a tu_decls
    # wrapper is stored under a member's unit key and contains a sibling's body, so two of four
    # "candidates" for m9:fn_12_193FC were fn_12_196C8's source.
    try:
        resolved = paths.resolve_unit(unit)
        module, name = resolved["module"], resolved["unit"]
        full = f"{module}:{name}"
    except Exception:  # noqa: BLE001 - keep the lookup working for an unknown key
        module, name, full = None, None, unit
    try:
        rows = cand_store.get(full, min_pct=min_pct, limit=max(limit * 3, 12))
    except Exception as exc:  # noqa: BLE001 - a lookup failure must be visible, not fatal
        return {"unit": unit, "error": f"candidate lookup failed: {exc}"}
    skipped_foreign = 0
    if module and rows:
        try:
            import match as _M  # noqa: PLC0415
            import reuse as _R  # noqa: PLC0415
            own = _R._func_names(_M.unit_paths(module, name)["retail"])
            kept = []
            for row in rows:
                if _R._defines_function(row.get("src") or "", own):
                    kept.append(row)
                else:
                    skipped_foreign += 1
            rows = kept
        except Exception:  # noqa: BLE001 - filtering is best-effort, never a hard failure
            skipped_foreign = 0
    unit = full if module else unit
    # Rank by the measure that predicts closing, not by the fixed-offset percentage:
    # size_equal first, then sequence-exact, then folded, and only then raw pct. A recorded
    # body_measure (tools/handlers/memo.py) carries those numbers; a body with no measurement
    # keeps its pct position but is labelled unmeasured.
    try:
        import handlers.memo as MEMO  # noqa: PLC0415
    except Exception:  # noqa: BLE001
        MEMO = None
    ranked = []
    for r in rows:
        # Rank by the best measurement at ANY recipe, but REPORT one the caller can reproduce:
        # the same body measured with the recipe the row advertises. A lane that re-measured a
        # body under its stored GC/2.6 recipe got 52.57 while the tool showed the 58.45 measured
        # under GC/1.3, and concluded the stored measure was untrustworthy.
        best = MEMO.best_for(r["unit"], r["sha1"]) if MEMO else None
        exact = (MEMO.lookup(r["unit"], r["sha1"], r["compiler"], r["flags"], "")
                 if MEMO else None)
        ranked.append((r, best, exact))
    ranked.sort(key=lambda rm: (
        0 if (rm[1] and rm[1].get("size_equal")) else 1,
        -(rm[1].get("seq_exact") if rm[1] and rm[1].get("seq_exact") is not None else -1),
        -(rm[1].get("folded_exact") if rm[1] and rm[1].get("folded_exact") is not None else -1),
        -(rm[0].get("pct") or 0)))  # rm = (candidate row, best measure, exact-recipe measure)
    # Over-fetch to allow for foreign sources, then honour the caller's limit.
    ranked = ranked[:max(1, limit)]
    out = []
    written = []
    written_sha1 = []
    for i, (r, best, exact) in enumerate(ranked):
        # Prefer the measurement made at the row's OWN recipe (post-free), which is the one a
        # caller reproduces by compiling the body with the recipe shown beside it.
        measure = exact or best
        row = {"unit": r["unit"], "pct": r["pct"], "compiler": r["compiler"],
               "flags": r["flags"].split() if isinstance(r["flags"], str) else r["flags"],
               "suffix": r.get("suffix") or ".c", "sha1": r["sha1"], "src": r["src"],
               "measured": ({k: measure[k] for k in
                             ("size_equal", "seq_exact", "folded_exact", "positional_pct")}
                            if measure else None),
               "measured_recipe": (measure or {}).get("measured_with"),
               "measured_at_row_recipe": bool(exact),
               "best_any_recipe": ({k: best[k] for k in
                                    ("size_equal", "seq_exact", "folded_exact")}
                                   if best else None)}
        if not include_source:
            # 20 variants x ~6 KB of text makes a 130 KB response a lane cannot read. The
            # caller can ask for the metadata only and materialise what it needs with save_to.
            row["src_sha1"] = row.pop("sha1", None)
            row["src_chars"] = len(row.pop("src", "") or "")
            row["source_omitted"] = True
        out.append(row)
        if save_to:
            # `save_to` accepts a directory OR a file. It only documented a directory, so a
            # lane that named the output file got a DIRECTORY called `main__fn_X.c/` with a
            # differently named source inside it. A path with a source suffix is the file.
            target = Path(save_to)
            if not target.is_absolute():
                target = paths.ROOT / target
            if target.suffix.lower() in (".c", ".cp", ".cpp", ".cc"):
                target.parent.mkdir(parents=True, exist_ok=True)
                out_path = _candidate_write_path(target, i, r)
                out_path.write_text(r["src"])
                written.append(str(out_path))
                written_sha1.append({"path": str(out_path),
                                     "sha1": r.get("sha1"),
                                     "pct": r.get("pct"),
                                     "rank": i})
            else:
                target.mkdir(parents=True, exist_ok=True)
                # Include the sha1: with `limit` bodies the unit-only name overwrote the
                # same file each time, leaving only the last one.
                name = (r["unit"].replace(":", "_") + "_" + (r.get("sha1") or "")[:8]
                        + (r.get("suffix") or ".c"))
                (target / name).write_text(r["src"])
                written.append(str(target / name))
    result = {"unit": unit, "count": len(out), "candidates": out}
    if skipped_foreign:
        result["skipped_foreign"] = (
            f"{skipped_foreign} stored source(s) define another unit's function (tu_decls "
            f"wrappers) and were excluded")
    if written:
        result["written"] = written
        # The file at `save_to` is the TOP-RANKED body; say so, with its sha1, so a caller
        # can `sha1sum` it instead of trusting the rank order blind (defect #920).
        result["written_sha1"] = written_sha1
        result["best_saved"] = written_sha1[0] if written_sha1 else None
    if not out:
        # Say where the number came from when no body was stored: an old `attempt` row is
        # still evidence of how close the unit got, even though it cannot give the text back.
        try:
            con = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db")
            con.row_factory = sqlite3.Row
            try:
                rec = cand_store.recorded(unit, conn=con, min_pct=min_pct)
            finally:
                con.close()
            result["recorded"] = [dict(r) for r in rec[:limit]]
        except Exception:  # noqa: BLE001
            pass
        result["note"] = ("no stored body for this unit; `recorded` shows scores/recipes from "
                          "older tables that did not keep the source")
    return result


def body_skeleton(unit: str, include_asm: bool = False) -> dict:
    """Turn one retail unit's asm into a fill-in-the-blanks C scaffolder.

    Returns: the frame/slot map rendered as an ORDERED local-declaration list with
    width-derived type suggestions (1=>s8/u8, 2=>s16/u16, 4=>s32/f32, 8=>f64, psq=>16-aligned),
    the prologue arg-homes (`mr` chain), the call sites with the argument registers the
    retail body actually writes, and the `@ha/@l` symbol externs. The transcription that
    used to take a lane's first ten minutes becomes the fill-in step.
    """
    import handlers.units as U  # noqa: PLC0415
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    fmap = U.unit_frame(f"{module}:{name}")["retail"]
    rows = _parse_asm_lines(module, name)
    text = "\n".join(i for _, i in rows)

    symbols = sorted(set(re.findall(r"\b(?:lbl|fn|jtbl)_[0-9A-Za-z_]+(?=@)", text)))
    calls = _callsites(rows)

    frame = fmap.get("frame_size") or 0
    kind_notes = []
    for s in fmap.get("slots", []):
        off = int(s["off"], 16)
        fp = any(r.startswith("f") for r in s["stores"] + s["loads"])
        typ = {1: "u8/s8", 2: "u16/s16", 4: ("f32 or s32/u32" if not fp else "f32"),
               8: "f64/pair"}.get(s["width"], "?")
        where = ("LR save" if off == frame + 4 else
                 "param spill (above frame)" if off >= frame else
                 "callee-save window" if off in _savewin(fmap) else "local")
        kind_notes.append({"off": s["off"], "type": typ, "kind": where,
                           "stores": s["stores"], "loads": s["loads"]})

    labels = [(va, i) for va, i in rows if i.endswith(":")]
    back = [{"from": f"0x{va:08X}", "to": m.group(1)}
            for va, i in rows if (m := re.match(r"(?:b|blt|bne|beq|bge|bgt|bdnz|bdz[^\s]*)\s+(\.L_[0-9A-Fa-f]+)", i))
            and int(m.group(1)[3:], 16) < va]

    skel = {
        "unit": f"{module}:{name}", "frame_size": f"0x{frame:02X}" if frame else "0 (leaf)",
        "slot_map": kind_notes,
        # These are `mr` copies anywhere in the body, not only the prologue: an `mr r8,r28`
        # at .text+0xBC was reported as a prologue home and misled a lane.
        "register_moves": fmap.get("reg_moves", [])[:12],
        "prologue_moves": [],
        "save_windows": fmap.get("save_windows", []),
        "calls": calls,
        "symbol_externs": symbols,
        "loops_backedges": back[:10],
        "suggested_decl_order": [s["off"] for s in kind_notes
                                 if s["kind"] in ("local", "callee-save window")],
    }
    if include_asm:
        skel["asm"] = [{"address": f"0x{va:08X}", "instruction": ins} for va, ins in rows]
    return skel


def _savewin(fmap: dict) -> set[int]:
    offs = set()
    for w in fmap.get("save_windows", []):
        base = int(w["base_off"], 16) if isinstance(w["base_off"], str) else w["base_off"]
        for k in range(1, w["count"] + 1):
            offs.add(base + 4 * k)
    return offs


def _owner_index() -> dict:
    """symbol -> (module, unit, section): scan retail objects' nm tables once, persist."""
    cache = paths.ROOT / "scratch" / "data" / "symbol_owner.json"
    objs = sorted((paths.ROOT / "build" / "GF7E01" / "obj").glob("*.o"))
    for mod_dir in (paths.ROOT / "build" / "GF7E01").glob("*/obj"):
        objs += sorted(mod_dir.glob("*.o"))
    stamp = len(objs)
    if cache.is_file():
        try:
            data = json.loads(cache.read_text())
            if data.get("stamp") == stamp:
                return data["map"]
        except Exception:
            pass
    nm = str(M.BIN / "powerpc-eabi-nm")

    def scan(o: Path):
        module = "main" if o.parent.parent.name == "GF7E01" else o.parent.parent.name
        rows = []
        out = M.run([nm, "--defined-only", "--format=posix", str(o)]).stdout
        for line in out.splitlines():
            parts = line.split()
            if len(parts) >= 2 and parts[1] in ("D", "B", "R", "T", "W", "d", "b", "r"):
                rows.append((parts[0], module, o.stem, parts[1]))
        return rows

    idx = {}
    with concurrent.futures.ThreadPoolExecutor(max_workers=12) as pool:
        for rows in pool.map(scan, objs):
            for sym, module, unit, t in rows:
                idx.setdefault(sym, [module, unit, t])
    cache.parent.mkdir(parents=True, exist_ok=True)
    cache.write_text(json.dumps({"stamp": stamp, "map": idx}))
    return idx


_FORMATS = {"u8": (">B", 1), "s8": (">b", 1), "u16": (">H", 2), "s16": (">h", 2),
            "u32": (">I", 4), "s32": (">i", 4), "f32": (">f", 4), "f64": (">d", 8)}


def data_peek(unit: str | None = None, symbol: str | None = None,
              section: str | None = None, offset: int | None = None,
              fmt: str = "u32", count: int = 8) -> dict:
    """Read retail data bytes: literals and pool constants without opening objects by hand.

    Either name a symbol (owner found via the retail nm index, address from
    config/GF7E01/symbols.txt) or give unit+section+offset. Decodes fmt per count
    (u8/s8/u16/s16/u32/s32/f32/f64). Also lists which installed sources already name
    the symbol - free type/usage evidence.
    """
    out: dict = {}
    if symbol:
        syms = {}
        found_file = None
        txt = (paths.ROOT / "config" / "GF7E01" / "symbols.txt").read_text(errors="ignore")
        for line in txt.splitlines():
            m = re.match(r"(\S+) = (\.?\w+):0x([0-9A-Fa-f]+);\s*//[^;]*size:0x([0-9A-Fa-f]+)", line)
            if m:
                syms[m.group(1)] = (m.group(2), int(m.group(3), 16), int(m.group(4), 16))
        if symbol not in syms:
            # REL-module symbols live per-module in the single symbols.txt as `.rel`
            # objects (module prefix in the name) or under m<n>/subfolders. Search the
            # whole config tree before declaring the symbol unknown.
            main_symbols = paths.ROOT / "config" / "GF7E01" / "symbols.txt"
            for extra in sorted((paths.ROOT / "config" / "GF7E01").rglob("symbols*.txt")):
                # Skip only MAIN's file. Skipping every file named symbols.txt also skipped
                # config/GF7E01/m9/symbols.txt, so half the tree's symbols read as unknown.
                if extra == main_symbols:
                    continue
                for line in extra.read_text(errors="ignore").splitlines():
                    m = re.match(r"(\S+) = (\.?\w+):0x([0-9A-Fa-f]+);\s*//[^;]*size:0x([0-9A-Fa-f]+)", line)
                    if m and m.group(1) == symbol:
                        syms[symbol] = (m.group(2), int(m.group(3), 16), int(m.group(4), 16))
                        found_file = extra
                        break
                if symbol in syms:
                    break
        if symbol not in syms:
            return {"error": f"symbol {symbol} not found under config/GF7E01/*/symbols.txt"}
        sec, addr, size = syms[symbol]
        if found_file is not None and found_file.parent != (paths.ROOT / "config" / "GF7E01"):
            out["module"] = found_file.parent.name
        out["symbol"], out["section"], out["address"] = symbol, sec, f"0x{addr:08X}"
        out["size"] = f"0x{size:X}"
        owner = _owner_index().get(symbol)
        if owner:
            out["owner_unit"] = f"{owner[0]}:{owner[1]}"
            unit = unit or out["owner_unit"]
    if not unit:
        return {**out, "error": ("need unit (or a symbol whose owner resolves); this symbol "
                                 "lives in a module symbol file - pass unit=<module:unit> to "
                                 "decode it")}
    resolved = paths.resolve_unit(unit)
    obj = M.unit_paths(resolved["module"], resolved["unit"])["retail"]
    secs = M.section_bytes(obj)
    if section is None and symbol:
        sec_norm = sec if sec.startswith(".") else "." + sec
        section = sec_norm if sec_norm in secs else (sec if sec in secs else None)
    if not section or section not in secs:
        return {**out, "unit": unit, "sections": sorted(secs),
                "error": f"section {section} not in {unit}'s object"}
    data = secs[section]
    # A DOL symbol's address in symbols.txt is ABSOLUTE (0x80386B48), so it is larger than
    # the section length and the old check refused to decode the symbol it had just located
    # (lane57, twice). Subtract the section's sh_addr; REL has sh_addr 0 and is unchanged.
    try:
        sh_addr = M.section_addrs(obj).get(section, 0)
    except Exception:  # noqa: BLE001 - a readelf hiccup must not stop a peek
        sh_addr = 0
    if offset is not None:
        base = offset
    elif symbol:
        rel = addr - sh_addr
        if not (0 <= rel < max(len(data), 1)) and 0 <= addr < max(len(data), 1):
            rel = addr         # section is section-relative already
        if 0 <= rel < max(len(data), 1):
            base = rel
        else:
            # The unit object cannot answer for this symbol: split objects carry NOBITS
            # sections at sh_addr 0, so `lbl_80386B48` in .sbss is unreachable there. Read
            # the retail IMAGE at the absolute address instead.
            code0, w0 = _FORMATS[fmt]
            raw = M.dol_read(addr, count * w0)
            if raw is not None:
                vals = [struct.unpack_from(code0, raw, i * w0)[0]
                        for i in range(len(raw) // w0)]
                return {**out, "unit": unit, "section": section, "offset": hex(addr),
                        "fmt": fmt, "values": vals, "source": "retail-image",
                        "note": "decoded from build/GF7E01/main.dol at the absolute address"}
            return {**out, "unit": unit, "section": section, "section_addr": hex(sh_addr),
                    "error": (f"address 0x{addr:X} is not inside {section} "
                              f"(sh_addr 0x{sh_addr:X}, size 0x{len(data):X}) and the retail "
                              f"image does not map it; pass offset=")}
    else:
        return {**out, "unit": unit, "section": section,
                "error": "pass a symbol or offset="}
    vals = []
    code, w = _FORMATS[fmt]
    for i in range(count):
        o = base + i * w
        if o + w <= len(data):
            vals.append(struct.unpack(code, data[o:o + w])[0])
    out.update({"unit": unit, "section": section, "offset": hex(base), "fmt": fmt,
                "values": vals})
    if symbol:
        refs = []
        for src in (paths.ROOT / "src" / "GF7E01").rglob("*"):
            if src.suffix in (".c", ".cp", ".cpp", ".h") and src.is_file():
                try:
                    for n, line in enumerate(src.read_text(errors="ignore").splitlines()):
                        if symbol in line and ("extern" in line or "=" in line or "(" in line):
                            refs.append(f"{paths.relative(src)}:{n + 1}: {line.strip()[:120]}")
                            if len(refs) >= 5:
                                break
                except OSError:
                    continue
            if len(refs) >= 5:
                break
        out["referenced_by"] = refs
    return out


def callee_signature(unit: str, target: str | None = None, max_each: int = 4) -> dict:
    """How retail CALLS something - the m8:fn_11_AFE8 lever, made mechanical.

    A 'register-color tie' is often a dropped call argument: the retail callee reads a
    register the candidate never sets. This lists each bl target's argument-register
    writes at every call site, plus how installed sibling sources DECLARE that target
    (their extern lines, verbatim, with file:line) - the exact two facts needed to fix
    a callee signature without hand-grepping.
    """
    import handlers.units as U  # noqa: PLC0415
    resolved = paths.resolve_unit(unit)
    module, name = resolved["module"], resolved["unit"]
    rows = _parse_asm_lines(module, name)
    calls = _callsites(rows)
    if target:
        calls = [c for c in calls if c["target"] == target]
    seen: dict[str, list] = {}
    for c in calls:
        seen.setdefault(c["target"], []).append(c)
    out_targets = []
    for tgt, cs in seen.items():
        decls = _find_decls(tgt)
        out_targets.append({"target": tgt, "callsites": cs[:max_each],
                            "declarations": decls})
    return {"unit": f"{module}:{name}", "targets": out_targets}


def _find_decls(symbol: str) -> list[str]:
    hits = []
    pat = re.compile(r"\b" + re.escape(symbol) + r"\b")
    for src in (paths.ROOT / "src" / "GF7E01").rglob("*"):
        if src.suffix not in (".c", ".cp", ".h") or not src.is_file():
            continue
        try:
            for n, line in enumerate(src.read_text(errors="ignore").splitlines()):
                if pat.search(line) and "extern" in line:
                    hits.append(f"{paths.relative(src)}:{n + 1}: {line.strip()[:160]}")
                    if len(hits) >= 4:
                        return hits
        except OSError:
            continue
    return hits


def region_diff(unit: str, source: str | None = None, offset: int = 0,
                compiler: str | None = None, flags: list[str] | str | None = None,
                post: str = "", window: int = 8,
                diagnose: int = -1, lane: str | None = None,
                src: str | None = None) -> dict:
    """Side-by-side listings around one offset - zoom into a residual without re-reading files."""
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    from handlers.protofast import _obj_sha  # noqa: PLC0415
    import insn_diff as ID  # noqa: PLC0415
    # Every sibling tool calls this argument `src`; region_diff took only `source`, so a lane
    # that copied a call got "Missing key: source" for a body it had passed (lane84, lane82).
    source = source or src
    if not source:
        raise ValueError("region_diff: pass source (or src)")
    if isinstance(flags, str):
        flags = flags.split()
    out = prepare_candidate(unit, source, compiler, flags, post)
    if not out.get("built"):
        # Keep the response shape on failure: callers read `rows` unconditionally and a
        # missing key reads as a tool crash rather than `built: false`.
        return {"built": False, "rows": [], "error": (out.get("error") or "")[-1200:]}
    ia = ID.instructions(Path(out["obj"]))
    ib = ID.instructions(Path(out["retail"]))
    # Accept "0x70" as well as 112: a caller passing a hex string crashed or, worse, a str
    # comparison read as zero. Echo the request so a mismatch is visible.
    idx0 = (int(offset, 0) if isinstance(offset, str) else int(offset)) // 4
    # ALIGN the two streams first. Strict fixed-offset pairing made one extra early word mark
    # every later row as differing (displacement/semantic/color-conflict), so a lane saw 4
    # "differences" where the real one was a single extra `fmr` and a 1-word shift (lane117
    # #282). Retail index -> candidate index through the alignment; an unmatched retail word is
    # reported as missing, not as a difference against the shifted word.
    import re as _re  # noqa: PLC0415
    def _norm(text: str) -> str:
        return _re.sub(r"\b[rf]\d+\b", "R", text)
    import difflib as _dl  # noqa: PLC0415
    _sm = _dl.SequenceMatcher(a=[_norm(x) for x in ia], b=[_norm(x) for x in ib],
                              autojunk=False)
    c2r: dict[int, int] = {}
    for _m in _sm.get_matching_blocks():
        for _k in range(_m.size):
            c2r[_m.b + _k] = _m.a + _k
    lo, hi = max(0, idx0 - window), min(max(len(ia), len(ib)), idx0 + window + 1)
    rows = []
    for k in range(lo, hi):
        ci = c2r.get(k)
        cand = ia[ci] if ci is not None and ci < len(ia) else ""
        row = {"off": f"0x{k * 4:03X}", "retail": ib[k] if k < len(ib) else "",
               "candidate": cand,
               "candidate_off": f"0x{ci * 4:03X}" if ci is not None else "",
               "shifted": ci is not None and ci != k,
               "same": bool(cand) and cand == ib[k]}
        if not cand and k < len(ib):
            # When the two streams differ in SIZE the sequence alignment leaves some retail
            # words unmapped, and a blank candidate at 0x0 read as "the prologue is missing"
            # for a word the candidate clearly emits a little later (lane146 #438). Report the
            # nearest candidate word with the same mnemonic instead of an empty cell.
            want = (ib[k].split() or [""])[0]
            near = None
            for j in range(max(0, k - 4), min(len(ia), k + 5)):
                if (ia[j].split() or [""])[0] == want:
                    near = j
                    break
            if near is not None:
                row["candidate_near"] = ia[near]
                row["candidate_near_off"] = f"0x{near * 4:03X}"
                row["class_hint"] = "shifted"
        rows.append(row)
    import handlers.diagnose as DG  # noqa: PLC0415
    for row in rows:
        if not row["same"]:
            row["class"] = (row.pop("class_hint", None)
                            or _classify_pair(row["candidate"], row["retail"]) or "semantic")
        else:
            row.pop("class_hint", None)
        if row.get("candidate_near"):
            row["candidate_near_note"] = (
                "this retail word is unmapped in the alignment, but the candidate emits the "
                "same mnemonic nearby - read it as SHIFTED, not missing")
    DG.annotate([r for r in rows if not r["same"]], out["module"], out["unit"],
                budget=diagnose, skip=())
    diffs_here = [r["off"] for r in rows if not r["same"]]
    shifted_here = [r["off"] for r in rows if r["same"] and r["shifted"]]
    return {"built": True, "unit": out["unit"], "offset": f"0x{idx0 * 4:03X}",
            "aligned": True,
            "aligned_means": ("rows pair retail with its ALIGNED candidate word; "
                              "`candidate_off` is that word's real offset and `shifted` marks a "
                              "row the stream moved - a shifted row is not a difference"),
            "offset_unit": "bytes; pass word_index * 4 (the value is divided by 4 internally)",
            "requested_offset": str(offset),
            "first_row_off": rows[0]["off"] if rows else "",
            "differences_in_window": diffs_here,
            # A shifted row is NOT a difference; listing the two separately keeps the key
            # usable for locating the residue (lane148 #398).
            "shifted_rows": shifted_here,
            "shifted_means": "these rows only moved (same word, different offset)",
            **({"window_note": "no differing word in this window; widen `window` or pass the "
                               "offset of a listed difference"}
               if not diffs_here else {}),
            "window": window, "rows": rows, "cpp_mode": out.get("cpp_mode") or {},
            "guesses_caveat": GUESS_CAVEAT}


def _row_hint(directory: Path, name: str) -> dict:
    """The manifest row (with its recipe and chain) for `name`, from any manifest in `directory`.

    A verified manifest is the one that carries the chain that makes a body exact, and it may use
    either the bare-list or the {"rows": [...]} shape. Reading only `manifest.json` scored
    m10:fn_13_3BC0 at 34.03 % (584 vs 576 B) and mb10a:fn_18_541C at 56.60 % while manifest_gate
    kept both (defect #886).
    """
    import json as _j  # noqa: PLC0415

    try:
        candidates = sorted(Path(directory).glob("manifest*.json"))
    except OSError:
        return {}
    for cand_manifest in candidates:
        try:
            data = _j.loads(cand_manifest.read_text())
        except (OSError, ValueError):
            continue
        rows = data.get("rows") if isinstance(data, dict) else data
        if not isinstance(rows, list):
            continue
        for row in rows:
            if (isinstance(row, dict) and (row.get("unit") or "").endswith(name)
                    and (row.get("post") or row.get("compiler") or row.get("flags"))):
                return row
    return {}


def manifest_check(directory: str, module: str | None = None, jobs: int = 6,
                   rewrite: bool = False) -> dict:
    """Harvest a wave dir after a crash: score every source, write the passing manifest.

    A lane that dies mid-grind leaves .c/.cp files on disk and no manifest - the harvest
    cost was a full agent session. This makes it one call: for each source whose file
    stem names a real unit, run THE BAR (`unit_sections`, registered recipe + post chain +
    live status), and (re)write `manifest.json` with the verified rows only.
    """
    import handlers.units as U  # noqa: PLC0415
    import handlers.lanes as L  # noqa: PLC0415
    from handlers.lanes import resolve_recipe  # noqa: PLC0415
    import sqlite3  # noqa: PLC0415
    p = Path(directory)
    if not p.is_absolute():
        p = paths.ROOT / p
    files = sorted({p for p in p.rglob("*.c")} | {p for p in p.rglob("*.cp")}
                   | {p for p in p.rglob("*.cpp")})
    # A lane keeps its sources outside the mandated manifest-only directory. Harvesting that
    # directory found nothing and said "passed nothing", which reads as a failure. If a
    # manifest is there, validate the paths it references instead.
    manifest = p / "manifest.json"
    lint = None
    if manifest.is_file():
        try:
            from handlers.protofast import manifest_lint as _lint  # noqa: PLC0415
            lint = _lint(str(manifest))
        except Exception as exc:  # noqa: BLE001
            lint = {"error": f"{type(exc).__name__}: {exc}"}
    if not files:
        return {"harvested": 0, "files": 0, "manifest": lint,
                "note": ("no source files in this directory; validated the manifest it "
                         "references instead" if lint else "no sources and no manifest")}
    db = sqlite3.connect(paths.ROOT / "scratch" / "data" / "project.db")
    # sqlite connections are thread-bound; a shared connection across the pool raises
    # ProgrammingError from every worker except the creator. Read the unit rows once.
    unit_rows: dict[str, list[tuple]] = {}
    for mod, name, status in db.execute("SELECT module, name, status FROM unit"):
        unit_rows.setdefault(name, []).append((mod, name, status))
    db.close()

    def check(src: Path):
        stem = src.stem
        # The project names units `module:unit` everywhere else (lane_brief, probe_body,
        # unit_sections), so a lane names its files the same way: `m8:fn_11_13240.c` or
        # `m8__fn_11_13240.c`. Matching only the bare stem skipped them as "stem matches no
        # unit" (lane187 #561).
        mod_hint = None
        if ":" in stem:
            mod_hint, _, stem = stem.partition(":")
        elif "__" in stem:
            _m, _, _rest = stem.partition("__")
            if _m and _rest:
                mod_hint, stem = _m, _rest
        # a crashed lane names variants fn_8_37AC_b.cp / fn_8_93B4_v3.c: strip the trailing
        # variant tag and retry, so harvest covers the winning spellings too.
        cands = [stem, re.sub(r"_(?:v?\d+|[a-z]+)$", "", stem)]
        rows = []
        for c in cands:
            rows = unit_rows.get(c, [])
            if rows:
                break
        want_mod = module or mod_hint
        if want_mod:
            rows = [r for r in rows if r[0] == want_mod]
        if not rows:
            return {"src": str(src), "skipped": "stem matches no unit"}
        if len(rows) > 1:
            return {"src": str(src), "skipped": f"ambiguous {rows[:3]}"}
        mod, name, status = rows[0]
        if status == "matched":
            return {"src": str(src), "unit": f"{mod}:{name}", "skipped": "already matched"}
        # A .c body that only C++ can parse fails a C compile with a message that says nothing
        # about the real problem. The harvest rewrites such a body to the .cp spelling the unit
        # must ship as, and points the manifest at that file - otherwise it would "fail" here
        # for a parse reason and never be measured at all.
        src_used = src
        converted = None
        try:
            need, _why = L.cpp_required(mod, name, src)
            if need:
                cp = src.with_suffix(".cp")
                text = src.read_text(errors="replace")
                if not cp.is_file() or cp.read_text(errors="replace") != text:
                    cp.write_text(text)
                src_used, converted = cp, paths.relative(cp)
        except Exception:  # noqa: BLE001 - conversion must not hide the measurement
            pass
        # Fail fast on inline asm: a byte-exact body that is a transpiled disassembly is not a
        # reconstruction. The installer + faithful gate use the same reader (faithful.find_asm),
        # so a source rejected here would also be rejected there - just later.
        asm = _asm_report(src_used, name)
        if asm["asm_blocks"] and not asm["asm_allowed"]:
            return {"src": str(src_used), "unit": f"{mod}:{name}", "pass": False,
                    "verdict": f"inline asm block(s) {asm['asm_blocks']}: transposed "
                               f"disassembly, not a reconstruction",
                    "asm_blocks": asm["asm_blocks"], "converted": converted}
        # A manifest row may carry its own recipe (`-O4,s` for a unit whose registered flags are
        # a default); checking against the registered one reported a correct row as failing.
        row_hint = _row_hint(p, name)
        r = U.unit_sections(f"{mod}:{name}", str(src_used),
                            compiler=row_hint.get("compiler"),
                            flags=row_hint.get("flags"),
                            post=row_hint.get("post") or "")
        comp, flags = resolve_recipe(mod, name, row_hint.get("compiler"),
                                     row_hint.get("flags"))
        cpp = r.get("cpp_mode") or {}
        return {"src": str(src_used), "unit": f"{mod}:{name}", "pass": bool(r.get("ok")),
                "pct": r.get("pct"), "verdict": r.get("verdict"),
                "compiler": comp, "flags": flags, "built": r.get("built", True),
                "converted": converted, "cpp_mode": cpp,
                "error": (r.get("error") or "")[-300:]}

    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, min(jobs, 12))) as pool:
        results = list(pool.map(check, files))
    passed = [r for r in results if r.get("pass")]
    # one row per unit, keeping the best pct (variant files like <unit>_v2.cp are common
    # after a permuter run; two rows for one unit would install the same unit twice).
    best: dict[str, dict] = {}
    for r in passed:
        u = r["unit"]
        if u not in best or (r.get("pct") or 0) > (best[u].get("pct") or 0):
            best[u] = r
    passed = list(best.values())
    if rewrite:
        existing = (p / "manifest.json").is_file()
        existing_rows = 0
        if existing:
            try:
                existing_rows = len(json.loads((p / "manifest.json").read_text()))
            except (OSError, ValueError):
                existing_rows = 0
        # Never clobber a populated manifest with an empty harvest: a lane's manifest is its
        # only durable claim list, and a recursive/partial scan that finds nothing is not
        # evidence that the earlier claims were wrong.
        if not passed and existing_rows:
            # DEFECT #1831: read-only validation of an already-installed wave reported
            # `manifest: null` and looked like a failed harvest. The manifest is still the
            # wave's durable record, so name it even when nothing was re-scored.
            return {"directory": str(p), "sources": len(files), "passed": 0,
                    "manifest": paths.relative(p / "manifest.json"),
                    "manifest_lint": lint,
                    "note": (f"kept the existing manifest ({existing_rows} rows): this scan "
                             f"passed nothing, which is not evidence the claims are false"),
                    "results": results}
        # A harvest row carries five keys; a LANE row carries the recipe, size, post chain,
        # evidence and next steps. Writing the five-key form over a lane manifest destroyed
        # the only durable record of the wave (lane37). Merge by unit instead: the harvest
        # refreshes src/compiler/flags and leaves every other field alone.
        existing = []
        if (p / "manifest.json").is_file():
            try:
                loaded = json.loads((p / "manifest.json").read_text())
                existing = loaded if isinstance(loaded, list) else (loaded.get("units") or [])
            except (OSError, ValueError):
                existing = []
        by_unit = {str(r.get("unit") or "").split(":")[-1]: dict(r) for r in existing
                   if isinstance(r, dict)}
        merged = []
        for r in passed:
            stem = str(r["unit"]).split(":")[-1]
            prior = by_unit.pop(stem, None)
            row = dict(prior) if prior else {}
            row.update({"unit": r["unit"], "src": paths.relative(Path(r["src"])),
                        "compiler": r["compiler"], "flags": list(r["flags"])})
            row.setdefault("notes", "manifest_check harvest: unit_sections ok")
            merged.append(row)
        # Rows the harvest could not verify stay in the file: a lane may still be working them,
        # and dropping them silently is how a half-finished wave lost its record.
        merged.extend(by_unit.values())
        (p / "manifest.json").write_text(json.dumps(merged, indent=1))
    # DEFECT #1831: `manifest` used to be reported only when rewrite=true AND something
    # newly passed. A read-only check of a verified, already-installed wave therefore said
    # `passed: 0, manifest: null` although manifest_lint said ok:true with all rows clean.
    # Name the manifest whenever it exists, and separate "already matched in the DB" from
    # "this scan found nothing", so an installed wave reads as validated, not failed.
    already_matched = [r for r in results if r.get("skipped") == "already matched"]
    out = {"directory": str(p), "sources": len(files), "passed": len(passed),
           "manifest": (paths.relative(p / "manifest.json")
                        if (p / "manifest.json").is_file() else None),
           "manifest_lint": lint,
           "already_matched": len(already_matched),
           "results": [{k: r.get(k) for k in
                        ("unit", "src", "pass", "pct", "verdict", "skipped", "error")
                        if r.get(k) is not None} for r in results]}
    if already_matched and not passed:
        out["note"] = (f"{len(already_matched)} source(s) are already matched in the DB; "
                       f"the existing manifest was validated by manifest_lint rather than "
                       f"re-scored, and its rows were left untouched")
    return out


# DEFECT #1844: prompts/recipes name `handlers.prototyping.body_report`, but the definition
# was moved to protofast and importing it here created a cycle (protofast imports this module
# as PT). A module-level __getattr__ resolves the old spelling lazily: recipes written against
# the historical import path keep working, while the real implementation stays in one place.
_PROTOFAST_REEXPORTS = frozenset({"body_report"})


def __getattr__(name: str):
    if name in _PROTOFAST_REEXPORTS:
        from handlers import protofast  # noqa: PLC0415 - lazy: protofast imports this module
        value = getattr(protofast, name)
        globals()[name] = value  # subsequent imports need no second lookup
        return value
    raise AttributeError(f"module {__name__!r} has no attribute {name!r}")
