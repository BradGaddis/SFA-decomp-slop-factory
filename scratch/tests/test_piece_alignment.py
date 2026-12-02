#!/usr/bin/env python3
"""The piece map must charge a residual by ALIGNMENT, not by position.

Measured on `main:auto_fn_8003F224_text` (post-chained body, stored at 99.15 % seq, size
equal): the positional compare reported 77 residual words over 38 hot lines.  The body is
one word off, so every word after it was compared against the wrong neighbour.  Lanes
rewrote those 38 lines; the alignment says 5 words on 4 lines, which is exactly what
`1 - seq_exact` predicts ((1 - 0.9915) * 586 = 5).

`body_report._exact` -- the number every lane quotes as sequence-exact -- has always been
alignment-based.  These reproducers pin the map to the same definition, and pin the donor
plan (`body_try_piece`) to it too, because the plan is what spends the seed budget.

Patching is confined to `handlers.piece`'s own `_words`/`_instructions` wrappers and saved
in a `finally`: `insn_diff` shares `match`, and a leaked patch breaks unrelated reproducers
(see test_insn_diff_denominator.py).
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

from handlers import piece as P  # noqa: E402
import body_try_piece as BTP  # noqa: E402


def _words(*values: int) -> bytes:
    return b"".join(v.to_bytes(4, "big") for v in values)


def _records(*spans):
    """[{line, addr, end}] from (line, first_offset, end_offset) triples."""
    out = []
    for line, start, end in spans:
        out.append({"line": line, "addr": start, "end": end})
    # _line_for scans linearly and needs the records sorted by address, as line_table emits.
    out.sort(key=lambda r: r["addr"])
    return out


def _map(cand: bytes, retail: bytes, records, lines: int, **kw):
    orig = (P._words, P._instructions)
    try:
        P._words = lambda _p: cand if str(_p).endswith("cand.o") else retail
        P._instructions = lambda p: ["i"] * (len(cand) // 4 if str(p).endswith("cand.o")
                                             else len(retail) // 4)
        return P._pieces(Path("cand.o"), Path("retail.o"), records,
                         [f"line {i}" for i in range(1, lines + 1)], **kw)
    finally:
        P._words, P._instructions = orig


def check_a_single_substitution_is_one_residual_on_its_own_line():
    retail = _words(0x1000, 0x2000, 0x3000, 0x4000, 0x5000)
    cand = _words(0x1000, 0x2FFF, 0x3000, 0x4000, 0x5000)
    recs = _records((1, 0, 8), (2, 8, 20))
    pieces, summary = _map(cand, retail, recs, 2)
    assert summary["aligned"] is True, summary
    assert summary["residual_words"] == 1, summary
    assert summary["positional_residual_words"] == 1, summary
    assert summary["seq_exact"] == 80.0, summary
    by_line = {p["line"]: p for p in pieces}
    assert by_line[1]["residual"] == 1, by_line[1]
    assert by_line[2]["residual"] == 0, by_line[2]


def check_an_inserted_word_does_not_convict_the_whole_tail():
    """The measured failure: one inserted instruction made every later word 'wrong'."""
    retail = _words(0x1000, 0x2000, 0x3000, 0x4000, 0x5000)
    cand = _words(0x1000, 0x2000, 0x2FFF, 0x3000, 0x4000, 0x5000)
    recs = _records((1, 0, 8), (2, 8, 24))
    pieces, summary = _map(cand, retail, recs, 2)
    assert summary["positional_residual_words"] >= 3, summary
    assert summary["residual_words"] == 0, summary
    assert summary["extra_words"] == 1, summary
    assert summary["seq_exact"] == 83.33, summary


def check_a_word_matched_elsewhere_is_not_a_residual():
    """A moved instruction matches a different retail copy; it is not a wrong line."""
    retail = _words(0x1000, 0x2000, 0x1000, 0x4000)
    cand = _words(0x1000, 0x1000, 0x2000, 0x4000)
    recs = _records((1, 0, 8), (2, 8, 16))
    _pieces, summary = _map(cand, retail, recs, 2)
    assert summary["residual_words"] == 0, summary
    assert summary["extra_words"] == 0, summary
    assert summary["shifted_words"] >= 1, summary


def check_a_body_without_line_records_keeps_the_positional_map():
    """No `.line` section: nothing to attribute, but the summary must say so, not lie."""
    retail = _words(0x1000, 0x2000)
    cand = _words(0x1000, 0x2FFF)
    _pieces, summary = _map(cand, retail, [], 2)
    assert summary["aligned"] is False, summary
    assert summary["seq_exact"] is None, summary
    assert summary["positional_residual_words"] == 1, summary


def check_the_donor_plan_asks_only_about_words_retail_still_needs():
    retail = _words(0x1000, 0x2000, 0x3000, 0x4000)
    base = _words(0x1000, 0x2000, 0x2FFF, 0x3000, 0x4000)   # one insertion, nothing wrong
    spans = {1: (0, 16), 2: (16, 12)}
    assert BTP._alignment_gaps(base, retail, spans) == []

    wrong = _words(0x1000, 0x2FFF, 0x3000, 0x4000)          # one substitution
    gaps = BTP._alignment_gaps(wrong, retail, spans)
    assert [j for j, _line in gaps] == [1], gaps


def check_a_shifted_donor_still_donates_its_line():
    retail = _words(0x1000, 0x2000, 0x3000, 0x4000)
    donor = _words(0x9000, 0x1000, 0x2000, 0x3000, 0x4000)
    r2d = BTP._retail_to_donor(donor, retail)
    assert r2d.get(1) == 2 and r2d.get(3) == 4, r2d
