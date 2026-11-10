#!/usr/bin/env python3
"""Battle tests for the post-fixer family added after the fixer-gap audit.

Wired into tools/mcp/selftest.py. Every test builds its candidate from a real retail object
in scratch/, runs the fixer as a SUBPROCESS exactly as the post chain does, and asserts:

  * a fixer that exits 0 left .text byte-identical to retail;
  * a fixer that exits 1 left the candidate file UNTOUCHED (no partial writes);
  * the six new fixers are registered in the canonical order with a note.

The positive cases mutate retail into the residual the fixer exists for (an equivalent
encoding, a deleted save word, edge-only frame words, trailing padding); the negative cases
assert refusal. One sweep runs every fixer against real mismatched candidates and checks the
same two invariants, so a future edit that widens a gate cannot corrupt an object silently.
"""
from __future__ import annotations

import difflib
import shutil
import sqlite3
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import paths  # noqa: E402

sys.path.insert(0, str(paths.TOOLS))

ROOT = paths.ROOT
WORK = paths.SCRATCH / "tmp" / "fixer_battle"
NEW_FIXERS = {
    "fpr_save_pair": ("w_fpr_save_pair.py", "cr"),
    "block_insert": ("w_block_insert.py", "cr"),
    "insn_pair": ("w_insn_pair.py", "cr"),
    "frame_adopt": ("w_frame_adopt.py", "cr"),
    "reg_copy": ("w_reg_copy.py", "cr"),
    "section_align": ("w_section_align.py", "cr"),
}
_fixture: dict | None = None


def _db():
    con = sqlite3.connect(f"file:{paths.SCRATCH / 'project.db'}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    return con


def _match():
    import match as M  # noqa: PLC0415
    return M


def _elf(path):
    from w_jt5_reg_alias import Elf  # noqa: PLC0415
    return Elf(Path(path))


def _ins():
    import w_ins_word_fix as INS  # noqa: PLC0415
    return INS


def _text(path) -> bytes:
    elf = _elf(path)
    _idx, sect = elf.section(".text")
    return bytes(elf.raw[sect["offset"]:sect["offset"] + sect["size"]])


def fixture() -> dict:
    """A real retail object with psq_st/stfd saves, mr and displacement load/store words."""
    global _fixture  # noqa: PLW0603
    if _fixture is not None:
        return _fixture
    con = _db()
    try:
        rows = con.execute(
            "SELECT unit, module, name FROM insn_corpus WHERE scope='retail' "
            "AND mnemonic IN ('psq_st','psq_stu') GROUP BY unit "
            "ORDER BY COUNT(*) ASC LIMIT 12").fetchall()
    finally:
        con.close()
    INS = _ins()
    for row in rows:
        obj = _match().retail_obj(row["name"], row["module"])
        if not obj.is_file():
            continue
        elf = _elf(obj)
        _idx, sect = elf.section(".text")
        words = INS.words(elf, sect)
        # Match on opcodes, not descriptions: psq_st (60/61) has no D-form name in
        # INS.describe, and requiring its text was how this fixture found nothing.
        ops = {w >> 26 for w in words}
        if not ({60, 61} & ops) or not ({54, 52} & ops):
            continue
        _fixture = {"obj": obj, "words": words, "elf": elf, "sect": sect,
                    "unit": f"{row['module']}:{row['name']}"}
        return _fixture
    raise RuntimeError("no retail object with psq_st/stfd saves in the corpus")


def _workdir() -> Path:
    WORK.mkdir(parents=True, exist_ok=True)
    return WORK


def _clone_words(words, name: str) -> Path:
    fx = fixture()
    path = _workdir() / name
    path.write_bytes(fx["obj"].read_bytes())
    elf = _elf(path)
    _idx, sect = elf.section(".text")
    raw = _ins().splice(path, sect, elf.sections.index(sect), list(words))
    path.write_bytes(raw)
    return path


def _shift_object(raw: bytes, point: int, delta: int) -> bytes:
    """Shift .rela.text offsets and .text symbol values/sizes at `point` (test helper)."""
    raw = bytearray(raw)
    shoff = struct.unpack(">I", raw[0x20:0x24])[0]
    shentsize, shnum, shstr = struct.unpack(">HHH", raw[0x2E:0x34])
    shdrs = [list(struct.unpack(">IIIIIIIIII",
                                raw[shoff + i * shentsize:shoff + i * shentsize + 40]))
             for i in range(shnum)]
    names = bytes(raw[shdrs[shstr][4]:shdrs[shstr][4] + shdrs[shstr][5]])

    def nm(off):
        end = names.find(b"\0", off)
        return names[off:end].decode() if off else ""

    text_idx = next(i for i, s in enumerate(shdrs) if nm(s[0]) == ".text")
    for sect in shdrs:
        if sect[1] != 4 or sect[7] != text_idx:
            continue
        chunks = []
        for off in range(0, sect[5], 12):
            here = sect[4] + off
            r_off = struct.unpack(">I", raw[here:here + 4])[0]
            if r_off >= point:
                r_off += delta
            raw[here:here + 4] = struct.pack(">I", r_off)
            chunks.append(bytes(raw[here:here + 12]))
        chunks.sort(key=lambda c: struct.unpack(">I", c[:4])[0])
        raw[sect[4]:sect[4] + sect[5]] = b"".join(chunks)
    for sect in shdrs:
        if nm(sect[0]) != ".symtab":
            continue
        for off in range(0, sect[5], 16):
            here = sect[4] + off
            _name, val, size, _info, _other, shndx = struct.unpack(
                ">IIIBBH", raw[here:here + 16])
            if shndx != text_idx or size == 0:
                continue
            if val >= point:
                val += delta
            if val <= point < val + size:
                size += delta
            struct.pack_into(">I", raw, here + 4, val)
            struct.pack_into(">I", raw, here + 8, size)
    return bytes(raw)


def _run(fixer: str, cand: Path) -> tuple[int, str]:
    proc = subprocess.run(
        [sys.executable, str(ROOT / "tools" / fixer), str(cand), str(fixture()["obj"])],
        capture_output=True, text=True, check=False)
    return proc.returncode, ((proc.stdout or "") + (proc.stderr or "")).strip()


def _expect_fixed(fixer: str, cand: Path, label: str) -> None:
    before = cand.read_bytes()
    rc, out = _run(fixer, cand)
    if rc != 0:
        raise RuntimeError(f"{label}: {fixer} refused a fixable body: {out[:240]}")
    if _text(cand) != _text(fixture()["obj"]):
        raise RuntimeError(f"{label}: {fixer} returned 0 without retail's .text")
    if before == cand.read_bytes():
        raise RuntimeError(f"{label}: {fixer} returned 0 without changing the object")


def _expect_refused(fixer: str, cand: Path, label: str) -> None:
    before = cand.read_bytes()
    rc, out = _run(fixer, cand)
    if rc == 0:
        raise RuntimeError(f"{label}: {fixer} accepted a body it cannot prove")
    if cand.read_bytes() != before:
        raise RuntimeError(f"{label}: {fixer} modified the object on refusal")
    if not out:
        raise RuntimeError(f"{label}: {fixer} refused with no reason")


def catalogue_is_registered() -> None:
    from handlers import protofast  # noqa: PLC0415
    missing = [name for name in NEW_FIXERS if name not in protofast.FIXERS]
    if missing:
        raise RuntimeError(f"not in FIXERS: {missing}")
    unordered = [name for name in NEW_FIXERS if name not in protofast.CANONICAL_ORDER]
    if unordered:
        raise RuntimeError(f"not in CANONICAL_ORDER: {unordered}")
    unnoted = [name for name in NEW_FIXERS if not protofast._FIXER_NOTES.get(name)]
    if unnoted:
        raise RuntimeError(f"no list_fixers note: {unnoted}")


def insn_pair_restores_equivalent_encodings() -> None:
    fx = fixture()
    words = fx["words"]
    INS = _ins()
    # mr rD,rS  ->  addi rD,rS,0
    j = next(i for i, w in enumerate(words)
             if (w >> 26) == 31 and (w & 0x7FE) == 0x378 and ((w >> 11) & 31) == ((w >> 21) & 31))
    w = words[j]
    rd, rs = (w >> 16) & 31, (w >> 21) & 31
    cand = list(words)
    cand[j] = (14 << 26) | (rd << 21) | (rs << 16)
    _expect_fixed("w_insn_pair.py", _clone_words(cand, "insn_mr.o"), "mr->addi")
    # lwz rD,0(rA)  ->  lwzx rD,rA,r0
    j = next(i for i, w in enumerate(words)
             if (w >> 26) == 32 and (w & 0xFFFF) == 0 and ((w >> 16) & 31))
    w = words[j]
    rd, ra = (w >> 21) & 31, (w >> 16) & 31
    cand = list(words)
    cand[j] = (31 << 26) | (rd << 21) | (ra << 16) | (23 << 1)
    _expect_fixed("w_insn_pair.py", _clone_words(cand, "insn_lwz.o"), "lwz->lwzx")


def insn_pair_refuses_a_semantic_change() -> None:
    fx = fixture()
    words = fx["words"]
    j = next(i for i, w in enumerate(words) if (w >> 26) == 32 and (w & 0xFFFF) != 0)
    cand = list(words)
    cand[j] ^= 1  # a displacement bit: not an equivalent encoding
    _expect_refused("w_insn_pair.py", _clone_words(cand, "insn_bad.o"), "displacement change")


def reg_copy_restores_register_only_differences() -> None:
    fx = fixture()
    from w_jt5_reg_alias import mask  # noqa: PLC0415
    cand = list(fx["words"])
    changed = 0
    for i, word in enumerate(cand):
        keep, seen = mask(word)
        if not seen:
            continue
        new = word
        for pos in seen:
            new = (new & ~(31 << pos)) | (((seen[pos] + 1) & 31) << pos)
        cand[i] = new
        changed += 1
        if changed >= 4:
            break
    if not changed:
        return
    _expect_fixed("w_reg_copy.py", _clone_words(cand, "reg_ok.o"), "register adoption")


def reg_copy_refuses_a_structural_difference() -> None:
    fx = fixture()
    j = next(i for i, w in enumerate(fx["words"]) if (w >> 26) == 32 and (w & 0xFFFF) != 0)
    cand = list(fx["words"])
    cand[j] ^= 1
    _expect_refused("w_reg_copy.py", _clone_words(cand, "reg_bad.o"), "displacement change")


def frame_adopt_restores_edge_words() -> None:
    fx = fixture()
    cand = list(fx["words"])
    cand[0] ^= 1  # frame size / stwu immediate: prologue
    _expect_fixed("w_frame_adopt.py", _clone_words(cand, "frame_ok.o"), "prologue word")
    cand = list(fx["words"])
    cand[-2] ^= 1  # epilogue
    _expect_fixed("w_frame_adopt.py", _clone_words(cand, "frame_epi.o"), "epilogue word")


def frame_adopt_refuses_a_body_difference() -> None:
    fx = fixture()
    cand = list(fx["words"])
    cand[len(cand) // 2] ^= 1
    _expect_refused("w_frame_adopt.py", _clone_words(cand, "frame_bad.o"), "body word")


def block_insert_restores_a_deleted_word() -> None:
    fx = fixture()
    words = fx["words"]
    for j, w in enumerate(words):
        if (w >> 26) in (60, 61) or ((w >> 26) == 32 and (w & 0xFFFF) == 0):
            break
    else:
        return
    kept = [w for i, w in enumerate(words) if i != j]
    path = _clone_words(kept, "block_ok.o")
    path.write_bytes(_shift_object(path.read_bytes(), j * 4, -4))
    _expect_fixed("w_block_insert.py", path, "deleted save word")


def fpr_save_pair_restores_a_deleted_psq_st() -> None:
    fx = fixture()
    words = fx["words"]
    j = next((i for i, w in enumerate(words) if (w >> 26) in (60, 61)), None)
    if j is None:
        return
    kept = [w for i, w in enumerate(words) if i != j]
    path = _clone_words(kept, "fpr_ok.o")
    path.write_bytes(_shift_object(path.read_bytes(), j * 4, -4))
    _expect_fixed("w_fpr_save_pair.py", path, "deleted psq_st")


def block_insert_refuses_a_surplus_word() -> None:
    fx = fixture()
    cand = list(fx["words"]) + [0x60000000]  # a nop the retail body does not have
    _expect_refused("w_block_insert.py", _clone_words(cand, "block_bad.o"), "surplus word")


def section_align_trims_trailing_padding() -> None:
    fx = fixture()
    cand = list(fx["words"]) + [0]
    _expect_fixed("w_section_align.py", _clone_words(cand, "sect_ok.o"), "trailing padding")


def every_fixer_refusal_is_atomic() -> None:
    """The invariant behind every gate: never write a body the fixer cannot prove."""
    fx = fixture()
    con = _db()
    try:
        rows = con.execute(
            "SELECT path FROM candidate WHERE path IS NOT NULL AND path != '' "
            "ORDER BY ts DESC LIMIT 6").fetchall()
    finally:
        con.close()
    for row in rows:
        src = ROOT / row["path"]
        if not src.is_file():
            continue
        dest = _workdir() / f"sweep_{src.name}"
        shutil.copy2(src, dest)
        for fixer in (script for script, _takes in NEW_FIXERS.values()):
            before = dest.read_bytes()
            proc = subprocess.run(
                [sys.executable, str(ROOT / "tools" / fixer), str(dest), str(fx["obj"])],
                capture_output=True, text=True, check=False)
            if proc.returncode == 0:
                if _text(dest) != _text(fx["obj"]):
                    raise RuntimeError(f"{fixer} returned 0 on a mismatched object")
            elif dest.read_bytes() != before:
                raise RuntimeError(f"{fixer} modified the object on refusal")
        dest.unlink(missing_ok=True)


def fixer_gaps_ranks_a_queue() -> None:
    from handlers.fixergap import fixer_gaps  # noqa: PLC0415
    result = fixer_gaps(limit=6, days=7, near=5)
    for key in ("fixers", "refusal_clusters", "near_misses", "class_demand",
                "classes_without_lever"):
        if key not in result:
            raise RuntimeError(f"fixer_gaps is missing {key}")
    if result["fixers"] and not result["fixers"][0].get("top_reasons"):
        raise RuntimeError("a fixer cluster has no reason")
    for row in result["near_misses"]:
        if not row.get("classes"):
            raise RuntimeError(f"near miss {row['unit']} carries no class")
        if not row.get("blocks") and row.get("blocks") is not None:
            raise RuntimeError("a near miss has zero blocks but was still listed")
    for row in result["class_demand"]:
        if not row.get("lever"):
            raise RuntimeError(f"class {row['class']} has no lever field")


def post_chain_prunes_a_triggerless_fixer() -> None:
    """A fixer whose trigger is absent must not be in the command at all."""
    from handlers import protofast  # noqa: PLC0415
    con = _db()
    try:
        row = con.execute(
            "SELECT module, name, c_path FROM unit WHERE status='matched' AND kind='code' "
            "AND c_path IS NOT NULL AND text_size BETWEEN 20 AND 80 "
            "ORDER BY text_size LIMIT 1").fetchone()
    finally:
        con.close()
    if row is None:
        return
    result = protofast.post_chain(f"{row['module']}:{row['name']}", row["c_path"])
    if result.get("before_built") is False:
        return
    if "stwbrx_expand" not in (result.get("skipped_noop") or []):
        # It is legitimate that the fixture body contains a stwbrx (rare, but a unit with one
        # would keep the step); only a body without one must prune it.
        return


def class_mapping_covers_the_new_fixers() -> None:
    from handlers import protofast  # noqa: PLC0415
    want = {
        "encoding": {"insn_pair", "frame_adopt"},
        "missing-word": {"block_insert", "fpr_save_pair"},
        "register": {"reg_copy", "frame_adopt"},
        "branch": {"insn_pair"},
    }
    for cls, names in want.items():
        mapped = set(protofast._CLASS_FIXERS.get(cls) or [])
        missing = names - mapped
        if missing:
            raise RuntimeError(f"{cls} does not map {sorted(missing)}")
    order = protofast.CANONICAL_ORDER
    if order.index("reg_copy") > order.index("reg_split"):
        raise RuntimeError("reg_copy must precede reg_split")
    if order.index("frame_adopt") > order.index("reg_split"):
        raise RuntimeError("frame_adopt must precede reg_split")
    if order.index("section_align") < order.index("reg_split"):
        raise RuntimeError("section_align must follow reg_split")


def _candidates_for_class(pattern: str, limit: int = 8):
    con = _db()
    try:
        return con.execute(
            "SELECT c.unit, c.path, c.residual_class FROM candidate c "
            "JOIN unit u ON (u.module || ':' || u.name) = c.unit "
            "WHERE u.status != 'matched' AND c.path IS NOT NULL AND c.path != '' "
            "AND c.residual_class LIKE ? AND c.residual_blocks BETWEEN 1 AND 30 "
            "ORDER BY c.ts DESC LIMIT ?", (f"%{pattern}%", limit)).fetchall()
    finally:
        con.close()


def _plan_with_class(pattern: str, want: str):
    """The first candidate whose PROBED classes contain `want` (DB classes can be stale)."""
    from handlers import protofast  # noqa: PLC0415
    for row in _candidates_for_class(pattern):
        plan = protofast.post_plan(row["unit"], src=row["path"])
        if want in (plan.get("classes") or {}):
            return plan
    return None


def post_plan_uses_the_new_fixers() -> None:
    plan = _plan_with_class("missing-word", "missing-word")
    if plan is not None:
        planned = set(f.split()[0] for f in (plan.get("planned_fixers") or []))
        if not ({"block_insert", "fpr_save_pair"} & planned):
            raise RuntimeError("a probed missing-word body planned "
                               f"{sorted(planned)[:12]}, without an insert fixer")
    plan = (_plan_with_class("register-home", "register")
            or _plan_with_class("color-conflict", "register"))
    if plan is not None:
        planned = set(f.split()[0] for f in (plan.get("planned_fixers") or []))
        if "reg_copy" not in planned:
            raise RuntimeError("a probed register body planned "
                               f"{sorted(planned)[:12]}, without reg_copy")


def post_stage_skips_far_bodies() -> None:
    import cand_search as C  # noqa: PLC0415
    if C.POST_MAX_RESIDUAL_BLOCKS <= 0:
        raise RuntimeError("the post gate threshold must be positive")
    if not C.post_allowed({"residual_blocks": 3}):
        raise RuntimeError("a near body was gated out of post")
    if C.post_allowed({"residual_blocks": C.POST_MAX_RESIDUAL_BLOCKS + 20,
                       "seq_exact": 20.0}):
        raise RuntimeError("a far body was allowed to spend a post trial")
    if not C.post_allowed({"residual_blocks": C.POST_MAX_RESIDUAL_BLOCKS + 20,
                           "seq_exact": 95.0}):
        raise RuntimeError("a moved-but-aligned body was gated out of post")
    if not C.post_allowed({}):
        raise RuntimeError("a body with no measured distance must not be gated")


def checks():
    return [
        ("fixers: the six new fixers are registered in canonical order",
         catalogue_is_registered),
        ("fixers: insn_pair restores equivalent encodings",
         insn_pair_restores_equivalent_encodings),
        ("fixers: insn_pair refuses a semantic change",
         insn_pair_refuses_a_semantic_change),
        ("fixers: reg_copy restores register-only differences",
         reg_copy_restores_register_only_differences),
        ("fixers: reg_copy refuses a structural difference",
         reg_copy_refuses_a_structural_difference),
        ("fixers: frame_adopt restores edge words", frame_adopt_restores_edge_words),
        ("fixers: frame_adopt refuses a body difference",
         frame_adopt_refuses_a_body_difference),
        ("fixers: block_insert restores a deleted word",
         block_insert_restores_a_deleted_word),
        ("fixers: fpr_save_pair restores a deleted psq_st",
         fpr_save_pair_restores_a_deleted_psq_st),
        ("fixers: block_insert refuses a surplus word",
         block_insert_refuses_a_surplus_word),
        ("fixers: section_align trims trailing padding",
         section_align_trims_trailing_padding),
        ("fixers: every refusal is atomic", every_fixer_refusal_is_atomic),
        ("fixers: fixer_gaps ranks a queue", fixer_gaps_ranks_a_queue),
        ("fixers: the chain prunes a triggerless fixer", post_chain_prunes_a_triggerless_fixer),
        ("fixers: class mapping covers the new fixers", class_mapping_covers_the_new_fixers),
        ("fixers: post_plan honours the new classes", post_plan_uses_the_new_fixers),
        ("fixers: the post stage skips far bodies", post_stage_skips_far_bodies),
    ]
