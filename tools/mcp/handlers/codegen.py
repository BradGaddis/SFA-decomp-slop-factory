#!/usr/bin/env python3
"""Paired-single authoring and multi-word schedule moves - the two capability gaps.

`psq_author` turns a retail function's Gekko paired-single instructions into the source
shapes that can emit them. It is evidence first: it counts the retail sites, separates
prologue/Restore pairs from arithmetic, and only then offers forms, each tied to the sites
it would explain. It does not claim a body it has not measured.

`sched_block_move` replaces the one-instruction limit of the `sched_move` fixer with a
whole-block analysis: it finds runs of >= N words that retail keeps together but the
candidate splits, checks that every crossed word is independent (reusing the fixer's own
safety model), and returns the move plus the source-level hoist it implies. It writes
nothing.
"""
from __future__ import annotations

import re
import struct
import time
from collections import Counter

import paths

ROOT = paths.ROOT
_PSQ = re.compile(r"^(psq_l|psq_st|psq_lx|psq_stx)\s+")
_PS = re.compile(r"^ps_(?!q)")
_FPR = re.compile(r"\bf(\d+)\b")
_IMM = re.compile(r"0x([0-9A-Fa-f]+)|(-?\d+)")


def _resolve(unit: str):
    resolved = paths.resolve_unit(unit)
    return resolved["module"], resolved["unit"], f"{resolved['module']}:{resolved['unit']}"


def _asm(module: str, name: str) -> list[tuple[int, str]]:
    try:
        from handlers.prototyping import _parse_asm_lines  # noqa: PLC0415
        return _parse_asm_lines(module, name)
    except Exception:  # noqa: BLE001
        return []


def _int(text: str) -> int | None:
    if not text:
        return None
    sign = -1 if text.startswith("-") else 1
    body = text.lstrip("+-")
    return sign * (int(body, 16) if body.lower().startswith("0x") else int(body))


def psq_author(unit: str, limit: int = 40) -> dict:
    """What paired-single shape the retail body wants, and which source forms can emit it."""
    started = time.time()
    module, name, full = _resolve(unit)
    rows = _asm(module, name)
    sites: list[dict] = []
    arith: Counter = Counter()
    for idx, (addr, insn) in enumerate(rows):
        if _PSQ.match(insn):
            match = re.match(r"(\w+)\s+f(\d+),\s*(-?0x[0-9A-Fa-f]+|-?\d+)\((\w+)\)"
                             r"(?:,\s*(\d+),\s*(\w+))?", insn)
            site = {"off": addr, "insn": insn,
                    "kind": "load" if insn.startswith("psq_l") else "store"}
            if match:
                site.update({"fpr": int(match.group(2)),
                             "disp": _int(match.group(3)),
                             "base": match.group(4),
                             "w": match.group(5),
                             "gqr": match.group(6)})
                site["stack"] = match.group(4) == "r1"
                if site["stack"]:
                    site["kind"] = "prologue-save" if site["kind"] == "store" else "stack-load"
            sites.append(site)
        elif _PS.match(insn):
            arith[insn.split()[0]] += 1
    try:
        import db  # noqa: PLC0415
        con = db.connect()
        try:
            wall = con.execute("SELECT * FROM psq_false_wall WHERE (module||':'||unit)=? "
                               "ORDER BY psq DESC LIMIT 1", (full,)).fetchone()
            wall = dict(wall) if wall else None
            measured = con.execute("SELECT * FROM queue_measured WHERE "
                                   "(module||':'||unit)=? ORDER BY ts DESC LIMIT 1",
                                   (full,)).fetchone()
            measured = dict(measured) if measured else None
            resid = con.execute("SELECT residual_class, blocker, seq_exact, folded_exact, "
                                "path, compiler, flags FROM candidate WHERE unit=? "
                                "ORDER BY ts DESC LIMIT 1", (full,)).fetchone()
            resid = dict(resid) if resid else None
        finally:
            con.close()
    except Exception:  # noqa: BLE001
        wall = measured = resid = None
    saves = [s for s in sites if s.get("kind") == "prologue-save"]
    loads = [s for s in sites if s.get("kind") in ("load", "stack-load")]
    stores = [s for s in sites if s.get("kind") == "store"]
    verdict = ("arithmetic" if arith and (loads or stores)
               else "save-only" if saves and not arith and not (loads or stores)
               else "load-store" if (loads or stores) and not arith
               else "mixed" if arith or saves or loads or stores else "none")
    forms = []
    if saves:
        forms.append({
            "construct": "paired FPR save/restore",
            "why": (f"{len(saves)} psq_st save(s); the prologue saves two consecutive FPRs "
                    "as one paired store"),
            "source_shape": ("keep the saved f32 locals adjacent (a single struct or "
                             "adjacent f32 declarations); the fpr_save_pair fixer covers "
                             "the save order once the body is otherwise aligned"),
            "fixer": "fpr_save_pair",
            "confidence": "high",
        })
    if arith:
        forms.append({
            "construct": "paired-single arithmetic over adjacent f32",
            "why": (f"retail uses {sum(arith.values())} ps_* op(s) "
                    f"({', '.join(sorted(arith)[:5])}) next to {len(loads)} load(s)"),
            "source_shape": ("two adjacent f32 fields of one struct/array element, loaded "
                             "through one pointer: `struct V { f32 x, y; }; v->x + v->y`; "
                             "MWCC pairs them only when the 8-byte alignment is provable "
                             "(declare the aggregate align(8))"),
            "fixer": "none (source shape; no psq authoring fixer exists yet)",
            "confidence": "medium",
        })
    if (loads or stores) and not arith:
        forms.append({
            "construct": "paired load/store of adjacent f32",
            "why": (f"{len(loads)} paired load(s) and {len(stores)} paired store(s); no "
                    "paired arithmetic in the body"),
            "source_shape": ("read/write the pair through an 8-byte-aligned f32 pointer: "
                             "`f32 a = p[0], b = p[1];` and `p[0] = a; p[1] = b;` in one "
                             "struct/array element, never as two separately indexed scalars"),
            "fixer": "none (source shape; fpr_save_pair covers save pairs only)",
            "confidence": "medium",
        })
    if loads and not arith:
        forms.append({
            "construct": "paired load feeding a single-precision binary op",
            "why": (f"{len(loads)} paired load(s) with no arithmetic mnemonic in this body; "
                    "the consumer may be outside the split"),
            "source_shape": ("`f32 a = p[0], b = p[1];` where p is an 8-byte-aligned f32 "
                             "pointer; avoid indexing the pair separately"),
            "fixer": "none",
            "confidence": "low",
        })
    actions = []
    if saves:
        actions.append({"tool": "post_chain",
                        "args": {"unit": full,
                                 "fixes": ["fpr_save_pair"]},
                        "why": "prologue saves are paired; this is the registered fixer",
                        "expected_gain": 3, "cost": 1})
    actions.append({"tool": "unit_frame", "args": {"unit": full},
                    "why": ("confirm the frame and every saved FPR slot before rewriting "
                            "the pair layout"),
                    "expected_gain": 1, "cost": 0})
    if arith:
        actions.append({"tool": "body_skeleton", "args": {"unit": full},
                        "why": ("a skeleton from the retail frame is the honest starting "
                                "point for an arithmetic rewrite"),
                        "expected_gain": 1, "cost": 0})
    return {
        "tool": "psq_author", "unit": full,
        "summary": {"verdict": verdict, "psq_sites": len(sites),
                    "saves": len(saves), "loads": len(loads), "stores": len(stores),
                    "ps_arithmetic": sum(arith.values()),
                    "arith_mnemonics": dict(arith),
                    "wall_row": wall, "measured": measured,
                    "residual": resid},
        "sites": sites[:max(1, min(int(limit), 200))],
        "forms": forms,
        "actions": actions,
        "diagnostics": {"elapsed_ms": round((time.time() - started) * 1000.0, 1),
                        "asm_instructions": len(rows)},
        "next": ("if the residual is prologue-only, run fpr_save_pair; if arithmetic "
                 "remains, rewrite the pair as one aligned aggregate and measure it"
                 if sites else
                 "no paired-single instruction in retail; this unit's wall is elsewhere"),
    }


def _object_path(unit: str, con) -> tuple[str | None, str | None, str]:
    try:
        from handlers.adopt import _object_path as op  # noqa: PLC0415
        return op(unit, con)
    except Exception:  # noqa: BLE001
        return None, None, "none"


def _text_words(path: str) -> list[int] | None:
    try:
        from handlers.adopt import _Elf  # noqa: PLC0415
        elf = _Elf((ROOT / path).read_bytes())
        _, sec = elf.section(".text")
        if sec is None:
            return None
        blob = elf.data(sec)
        return list(struct.unpack(f">{len(blob) // 4}I", blob[:len(blob) // 4 * 4]))
    except Exception:  # noqa: BLE001
        return None


def _blocks(cand: list[int], retail: list[int], min_block: int) -> list[dict]:
    """Runs of >= min_block words where retail and candidate agree but at different slots."""
    n = min(len(cand), len(retail))
    out = []
    seen: set = set()
    # Seed on 4-word keys, extend while equal, keep runs long enough to be a block.
    seeds: dict[tuple, list[int]] = {}
    for j in range(0, len(cand) - min_block + 1):
        seeds.setdefault(tuple(cand[j:j + min_block]), []).append(j)
    for i in range(0, len(retail) - min_block + 1):
        key = tuple(retail[i:i + min_block])
        for j in seeds.get(key, []):
            if j == i:
                continue
            length = min_block
            while (i + length < len(retail) and j + length < len(cand)
                   and retail[i + length] == cand[j + length]):
                length += 1
            if length < min_block or (i, length, j) in seen:
                continue
            seen.add((i, length, j))
            out.append({"retail_off": i * 4, "candidate_off": j * 4,
                        "words": length, "delta_words": j - i,
                        "retail_words": [f"{w:08X}" for w in retail[i:i + length]][:12],
                        "candidate_words": [f"{w:08X}" for w in cand[j:j + length]][:12]})
    out.sort(key=lambda b: (-b["words"], b["retail_off"]))
    # Drop blocks that are fully contained in a larger block (same delta).
    kept = []
    for block in out:
        if any(other is not block and other["delta_words"] == block["delta_words"]
               and other["words"] > block["words"]
               and other["retail_off"] <= block["retail_off"]
               and other["retail_off"] + other["words"] * 4
               >= block["retail_off"] + block["words"] * 4
               for other in out):
            continue
        kept.append(block)
    return kept


def _can_move(cand: list[int], retail: list[int], block: dict) -> tuple[bool, str]:
    try:
        from w_sched_move import can_cross, modelled  # noqa: PLC0415
    except Exception as exc:  # noqa: BLE001
        return False, f"sched_move safety model unavailable: {type(exc).__name__}"
    src, dst = block["candidate_off"] // 4, block["retail_off"] // 4
    if src == dst:
        return True, ""
    lo, hi = sorted((src, dst))
    for k in range(lo, min(hi + block["words"], len(cand))):
        if modelled(cand[k]) is None:
            return False, "a branch is inside the moved/crossed window"
    moved = cand[src:src + block["words"]]
    crossed = [cand[k] for k in range(lo, hi) if k < len(cand)]
    for word in moved:
        for other in crossed:
            ok, why = can_cross(word, other)
            if not ok:
                return False, why
    return True, ""


def sched_block_move(unit: str, min_block: int = 4, limit: int = 20) -> dict:
    """Find multi-word schedule blocks that retail keeps together and the candidate splits.

    Uses the cached candidate object and the retail object; no compile, no write. Each block
    is checked with the `sched_move` fixer's independence model. A block the one-word fixer
    cannot reach is exactly the `sched_move` defect this tool exists to expose.
    """
    started = time.time()
    module, name, full = _resolve(unit)
    import db  # noqa: PLC0415
    con = db.connect()
    try:
        cand_path, retail_path, how = _object_path(full, con)
    finally:
        con.close()
    diag = {"object_source": how, "errors": {},
            "elapsed_ms": round((time.time() - started) * 1000.0, 1)}
    if not cand_path or not (ROOT / cand_path).is_file():
        return {"tool": "sched_block_move", "unit": full, "blocks": [],
                "summary": {"blocks": 0, "compiled": 0},
                "diagnostics": diag,
                "next": "no cached candidate object; measure a body first"}
    cand = _text_words(cand_path)
    retail = _text_words(retail_path) if retail_path else None
    if cand is None or retail is None:
        return {"tool": "sched_block_move", "unit": full, "blocks": [],
                "summary": {"blocks": 0}, "diagnostics": diag,
                "next": "a .text section is missing from one object"}
    if len(cand) != len(retail):
        return {"tool": "sched_block_move", "unit": full, "blocks": [],
                "summary": {"blocks": 0, "candidate_words": len(cand),
                            "retail_words": len(retail)},
                "diagnostics": diag,
                "next": ("sizes differ; schedule moves require equal .text size - use "
                         "unit_diff/post_plan for the size residual first")}
    min_block = max(2, min(int(min_block), 32))
    blocks = _blocks(cand, retail, min_block)
    for block in blocks:
        ok, why = _can_move(cand, retail, block)
        block["independent"] = ok
        block["refusal"] = why
        block["same_prefix"] = block["retail_off"] == block["candidate_off"]
    blocks = [b for b in blocks if b["words"] < len(retail)]
    blocks.sort(key=lambda b: (-b["words"], b["retail_off"]))
    one_word = [b for b in blocks if b["words"] < 5 and b["independent"]]
    actions = []
    if blocks:
        actions.append({"tool": "post_chain",
                        "args": {"unit": full, "fixes": ["sched_move"]},
                        "why": (f"{len(blocks)} block(s) where retail keeps >= {min_block} "
                                "words together; the registered fixer moves one word at a "
                                "time, so measure it before a source reorder"),
                        "expected_gain": max(1, blocks[0]["words"]), "cost": 1})
        actions.append({"tool": "diff_report", "args": {"unit": full},
                        "why": "map the word runs to source lines before editing",
                        "expected_gain": 1, "cost": 0})
    return {
        "tool": "sched_block_move", "unit": full,
        "summary": {"blocks": len(blocks), "one_word_blocks": len(one_word),
                    "longest": blocks[0]["words"] if blocks else 0,
                    "candidate_words": len(cand), "retail_words": len(retail),
                    "candidate_object": cand_path},
        "blocks": blocks[:max(1, min(int(limit), 60))],
        "actions": actions,
        "diagnostics": diag,
        "next": ("take blocks[0]; a block the one-word sched_move cannot reach is the "
                 "source-level hoist this tool names" if blocks else
                 "no multi-word block difference; the residual is not a schedule move"),
    }
