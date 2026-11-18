#!/usr/bin/env python3
"""Measured wall atlas and prioritised work queue for the unmatched units.

Every matching wave re-discovers the same compiler walls. This tool aggregates the
per-unit measurements already in scratch/data/project.db, re-compiles the best
recorded candidate for each unmatched unit (one-unit compiles are cheap; the
whole-image build is not) through the same chain `install_units.verify` uses --
`match.build_like_install`, the module's addressing mode, and the registered post
chain -- decodes the residual instruction by instruction, and labels each unit with a
named wall plus the row that proves it. It then ranks the unmatched units by expected
value = bytes x probability of closing, where the probability comes from the measured
residual, not from a guess.

`best_pct` is the **positional** score `match.score` publishes: a word counts only when
the same word sits at the same byte offset in retail. It used to be difflib's equal-word
share, which credits a word that moved, and that inflated 89% of rows by 5 points or
more (tools/atlas_truth.py measures the delta and keeps the old claim as the finding).

Read-only with respect to source; the only writes are new tables
(wall_atlas, wall_atlas_unit, atlas_queue) and one finding row.

    python3 tools/wall_atlas.py --build              # measure + write all three tables
    python3 tools/wall_atlas.py --build --limit 40   # smoke test on the 40 best units
    python3 tools/wall_atlas.py --report             # print from the tables, no compiles
"""
from __future__ import annotations

import argparse
import concurrent.futures
import difflib
import hashlib
import json
import os
import re
import shlex
import sqlite3
import subprocess
import sys
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_atlas")
COMPILE_DIR = WORK / "obj"
COMPILERS_OK = ("GC/", "ProDG/", "Wii/", "SN/")

import match as M  # noqa: E402

try:
    from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
    # DEFECT #1455: without CS_MODE_PS capstone decodes a Gekko PAIRED-SINGLE instruction as
    # its VMX128 (Wii) namesake - ps_add -> xsaddsp, ps_sel -> xxsel, ps_cmpu1 -> xscmpgtdp,
    # ps_mul -> xvmulsp.  `body_report` builds the opcode bag through `W.dis`, and that bag is
    # what `body_measure.classes` stores, so every unit containing ps arithmetic carried a
    # residual class named after an instruction the GameCube does not have.  32 units were
    # affected (22 open, 10 matched) and the error was silent - nothing raised, the class name
    # was just wrong, which is exactly the kind of lie a class-keyed lever acts on.
    _MD = Cs(CS_ARCH_PPC, CS_MODE_32 + CS_MODE_BIG_ENDIAN
             + getattr(__import__("capstone"), "CS_MODE_PS", 0))
except Exception:  # pragma: no cover - capstone is present in this environment
    _MD = None

TS = time.time()
HERE = Path(__file__).resolve()
CACHE_PATH = WORK / "measure_cache.json"
CACHE: dict[str, dict] = {}
CACHE_LOCK = threading.Lock()


CACHE_VERSION = 3

# Everything the build runs after compiling a unit, in order. A measurement is a
# function of these tools too, so their bytes belong in the cache key.
POST_TOOLS = ("link_alias.py", "reloc_offset_alias.py", "autopost.py",
              "jumptable_sym.py", "pool_sym.py", "local_sym_alias.py",
              "data_fix.py", "extab_rename.py")


def measurement_chain() -> str:
    """Fingerprint of the measurement chain: build helper, post tools, post config.

    The first cache keyed on the source path's bytes and a version number that the
    loader wrote and never compared (``raw.get("rows", {})`` ignored ``v``). Bumping
    the version or changing a post tool therefore kept serving measurements of a
    different object, which is indistinguishable from a unit "getting worse".
    """
    h = hashlib.sha256()
    h.update(f"wall_atlas/v{CACHE_VERSION}".encode())
    h.update((ROOT / "tools" / "match.py").read_bytes())
    for name in POST_TOOLS:
        p = ROOT / "tools" / name
        h.update(name.encode())
        h.update(p.read_bytes() if p.is_file() else b"missing")
    for name in ("unit_post.json", "extab_rename.json"):
        p = ROOT / "config" / "GF7E01" / name
        h.update(name.encode())
        h.update(p.read_bytes() if p.is_file() else b"missing")
    return h.hexdigest()[:16]


def load_cache():
    global CACHE
    chain = measurement_chain()
    try:
        raw = json.loads(CACHE_PATH.read_text())
    except Exception:
        CACHE = {}
        return CACHE
    # A version or chain mismatch is *not* an empty cache to be silently refilled: it is
    # a measurement of a different object. Discard it loudly, once.
    if not isinstance(raw, dict) or raw.get("v") != CACHE_VERSION or \
            raw.get("chain") != chain:
        print(f"cache: discarding {CACHE_PATH} (v={raw.get('v') if isinstance(raw, dict) else '?'}"
              f" chain={raw.get('chain') if isinstance(raw, dict) else '?'}"
              f" != v={CACHE_VERSION} chain={chain})", flush=True)
        CACHE = {}
        return CACHE
    CACHE = raw.get("rows", {})
    return CACHE


def save_cache():
    with CACHE_LOCK:
        snapshot = dict(CACHE)
    tmp = CACHE_PATH.with_suffix(".tmp")
    tmp.write_text(json.dumps({"v": CACHE_VERSION, "chain": measurement_chain(),
                               "rows": snapshot}))
    tmp.replace(CACHE_PATH)


# ---------------------------------------------------------------- the install chain
_AUTODATA = re.compile(r"auto_\d+_[0-9A-Fa-f]+_(data|sdata|sdata2|rodata)$")


def _sysrun(cmd, shell: bool = False) -> None:
    subprocess.run(cmd, shell=shell, capture_output=True, cwd=ROOT, check=False)


def run_post(module: str, stem: str, obj: Path, retail: Path) -> str:
    """The post-compile chain `install_units.verify` runs before it scores.

    Measuring without it rejects units the image accepts: a body that only reaches
    100% after `autopost` renamed its private jump table is scored as a residual when
    the recipe that was stored does not mention the post step at all.
    """
    conf = ROOT / "config" / "GF7E01"
    try:
        registered = json.loads((conf / "unit_post.json").read_text())
    except Exception:
        registered = {}
    cmd = registered.get(stem) or registered.get(f"{module}:{stem}")
    if cmd:
        c = cmd.replace("$python", sys.executable)
        emitter = (f"build/GF7E01/src/{stem}.o" if module == "main"
                   else f"build/GF7E01/{module}/src/{stem}.o")
        _sysrun(c.replace(emitter, str(obj)), shell=True)
    if _AUTODATA.match(stem):
        _sysrun([sys.executable, str(ROOT / "tools" / "data_fix.py"), str(obj), stem,
                 "--force"])
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
        p = ROOT / "tools" / tool
        if p.is_file():
            _sysrun([sys.executable, str(p), str(obj), str(retail)])
    if not cmd:
        for tool in ("jumptable_sym.py", "pool_sym.py"):
            p = ROOT / "tools" / tool
            if p.is_file():
                _sysrun([sys.executable, str(p), str(obj), str(retail)])
    try:
        renames = json.loads((conf / "extab_rename.json").read_text()).get(stem)
    except Exception:
        renames = None
    if renames:
        _sysrun([sys.executable, str(ROOT / "tools" / "extab_rename.py"), str(obj), *renames])
    return "registered" if cmd else "default"


def positional_words(rt: bytes, ct: bytes) -> tuple[int, int]:
    """(words retail has, words equal *at the same byte offset*).

    The number `match.score` publishes and `install_units.verify` enforces. The atlas
    used difflib's equal-word count instead, which credits a word that *moved* as a
    match, so one inserted word near the front makes the remaining 90% score high
    while an install sees 0%.
    """
    n = len(rt) // 4
    return n, sum(1 for i in range(n) if rt[i * 4:i * 4 + 4] == ct[i * 4:i * 4 + 4])


# Flags that take a separate value; anything else without a leading '-' is a profile
# name (`O4s_lmw_off`), not a compiler flag, and mwcc exits 0 while ignoring the build.
VALUE_FLAGS = {"-opt", "-sdata", "-sdata2", "-schedule", "-fp_contract", "-inline",
               "-enum", "-Cpp_exceptions", "-lang", "-proc", "-align", "-ipa",
               "-pool", "-strpool", "-rostr", "-char", "-bool", "-max_inline"}


def valid_flags(flags: list[str]) -> list[str]:
    out = []
    for i, tok in enumerate(flags):
        if tok.startswith("-"):
            out.append(tok)
        elif i and flags[i - 1] in VALUE_FLAGS:
            out.append(tok)
        else:
            return []
    return out


# --------------------------------------------------------------------------- walls
# Each wall is a named, falsifiable signature. `prior` is the probability multiplier
# applied to the words-offscore, and `basis` says which measurement sets it.
WALLS = {
    "text+reloc-exact": dict(
        sig="candidate reproduces retail .text and relocations; only packaging remains",
        prior=0.92, basis="measured: 0 differing words and reloc_equal=1"),
    "reloc-addend-folding": dict(
        sig="text byte-identical, relocation addend/symbol differs",
        prior=0.80, basis="measured: 0 differing words, reloc_equal=0"),
    "extab-or-pool-sections": dict(
        sig="text and relocations equal, a data/extab/pool section still differs",
        prior=0.70, basis="measured: M.score sections diff outside .text"),
    "allocator-temp-reg": dict(
        sig="same mnemonic, different temp register, no size change",
        prior=0.05, basis="measured: every differing word is register-only"),
    "fpr-homes": dict(
        sig="same float opcode, different FPR home",
        prior=0.10, basis="measured: register-only difference on f-registers"),
    "load-chain-colouring": dict(
        sig="retail keeps a load in r12 for a re-load chain, candidate uses a temp",
        prior=0.10, basis="measured: r12 vs temp register on a load feeding a load"),
    "arg-setup-scheduling": dict(
        sig="two adjacent instruction words transposed before a call",
        prior=0.05, basis="measured: retail[i]==cand[i+1] and retail[i+1]==cand[i]"),
    "instruction-placement": dict(
        sig="the same instruction word appears at a different offset with no other change",
        prior=0.42, basis="measured: delete+insert of an identical word"),
    "prologue-save-order": dict(
        sig="retail and the candidate save the same registers in a different order",
        prior=0.10, basis="measured: identical stw-to-stack words, reordered in the prologue"),
    "compare-form": dict(
        sig="cmpwi vs cmplwi / clrlwi.+cmplwi for the same zero test",
        prior=0.50, basis="measured: compare opcode pair (pre-1.3 vs 1.3+ lowering)"),
    "load-hoist-above-saves": dict(
        sig="retail hoists a load above the callee-save stores, candidate emits it after",
        prior=0.05, basis="measured: load moved across stw-to-stack words"),
    "constant-propagation": dict(
        sig="mr rX,rY where the candidate constant-folds to li rX,0",
        prior=0.35, basis="measured: mr/li pair on the same destination"),
    "empty-then-branch-layout": dict(
        sig="an unreachable/empty then-arm changes branch placement",
        prior=0.45, basis="measured: branch-only difference"),
    "lbz-rlwimi-byte-assembly": dict(
        sig="retail assembles a byte/bitfield with lbz + rlwimi, candidate does not",
        prior=0.50, basis="measured: lbz/rlwimi opcode pair"),
    "folded-base": dict(
        sig="retail materialises addi rD,rBase,K (or keeps a nested addi); candidate folds it",
        prior=0.15, basis="measured: addi-with-offset vs folded displacement"),
    "lwalloc-7word": dict(
        sig="lwalloc free: size-block transposition all five family units share",
        prior=0.12, basis="measured: 2160-variant grammar search left the same 7 words"),
    "form-other": dict(
        sig="opcode-level residual that the named walls do not cover",
        prior=0.20, basis="measured: opcode differs, pattern unrecognised"),
    "body-mismatch": dict(
        sig="candidate has retail's length but >22% of the body is a different reconstruction",
        prior=0.06, basis="measured: word alignment, residual diffuse across the body"),
    "no-compiling-body": dict(
        sig="no candidate ever reproduces retail's .text length",
        prior=0.05, basis="measured: size deltas / no compilable source"),
}

WALL_ORDER = list(WALLS)


def db() -> sqlite3.Connection:
    con = sqlite3.connect(DB, timeout=180)
    con.row_factory = sqlite3.Row
    con.execute("pragma busy_timeout=180000")
    return con


def norm(unit: str | None, module: str | None) -> tuple[str, str]:
    """Tables disagree: some store 'module:unit', some a bare unit + module column."""
    if not unit:
        return (module or "main", "")
    if ":" in unit:
        m, u = unit.split(":", 1)
        return (m, u)
    return (module or "main", unit)


def parse_flags(raw) -> list[str]:
    if not raw:
        return []
    s = str(raw).strip()
    if s.startswith("["):
        try:
            v = json.loads(s)
            return [str(x) for x in v]
        except Exception:
            pass
    return shlex.split(s)


def is_compiler(c) -> bool:
    return bool(c) and any(str(c).startswith(p) for p in COMPILERS_OK)


# ------------------------------------------------------------------ evidence load
def load_queue(con):
    out = {}
    # The queue is a snapshot; an installed unit can still be on it. Filter at read time so
    # a stale row cannot mint an atlas entry for a unit that is already done.
    for r in con.execute(
            "select q.unit, q.module, q.bytes, q.blocker, q.band, q.functions, q.detail"
            " from queue q"
            " where not exists (select 1 from unit u"
            "                    where u.module=q.module and u.name=q.unit"
            "                      and u.status='matched')"):
        out[(r["module"], r["unit"])] = dict(r)
    return out


def collect_evidence(con, queue):
    """Every recorded per-unit measurement, normalised, newest table first."""
    ev: dict[tuple[str, str], list[dict]] = {}

    def add(key, row):
        if key not in queue:
            return
        ev.setdefault(key, []).append(row)

    def rows(sql, cols, table):
        for r in con.execute(sql):
            yield table, r

    # (table, unit, module, pct, size_match, reloc_ok, words, src, compiler, flags, extra)
    specs = [
        ("reloclass",
         "select unit,module,pct,text_ok,reloc_ok,classes,src,compiler,flags from reloclass",
         lambda r: dict(pct=r["pct"], size_match=r["text_ok"], reloc_ok=r["reloc_ok"],
                        cls=r["classes"], src=r["src"], compiler=r["compiler"],
                        flags=r["flags"], words=None)),
        ("wide_unit",
         "select unit,module,best_pct,best_src,best_compiler,best_flags,cands,blocker from wide_unit",
         lambda r: dict(pct=r["best_pct"], size_match=None, reloc_ok=None,
                        src=r["best_src"], compiler=r["best_compiler"],
                        flags=r["best_flags"], words=None, cands=r["cands"])),
        ("shortpath",
         "select unit,module,src,compiler,flags,pct,cand_bytes,retail_bytes,diff_words from shortpath",
         lambda r: dict(pct=r["pct"], size_match=int(r["cand_bytes"] and r["cand_bytes"] == r["retail_bytes"]),
                        reloc_ok=None, src=r["src"], compiler=r["compiler"], flags=r["flags"],
                        words=r["diff_words"], cand_bytes=r["cand_bytes"],
                        retail_bytes=r["retail_bytes"])),
        ("savereg_pop",
         "select unit,module,src,compiler,flags,pct,diff_words,bytes,retail_bytes,reloc"
         " from savereg_pop where compile=1",
         lambda r: dict(pct=r["pct"], size_match=int(r["bytes"] and r["bytes"] == r["retail_bytes"]),
                        reloc_ok=r["reloc"], src=r["src"], compiler=r["compiler"],
                        flags=r["flags"], words=r["diff_words"])),
        ("savereg_rescore",
         "select unit,src,compiler,profile,pct,diff,bytes,retail_bytes,reloc from savereg_rescore",
         # `profile` is a named variant (`O4s_lmw_off`), not a flag list. Storing it in
         # `flags` made the atlas recompile with `mwcc O4s_lmw_off`, which exits 0 and
         # ignores the token, so the measurement was of the default recipe under a
         # label that claimed otherwise.
         lambda r: dict(pct=r["pct"], size_match=int(r["bytes"] == r["retail_bytes"]),
                        reloc_ok=r["reloc"], src=r["src"], compiler=r["compiler"],
                        flags=None, profile=r["profile"], words=r["diff"])),
        ("lift_score",
         "select unit,module,src,compiler,flags,pct,size_match,reloc_equal,first_diff,"
         "retail_word,cand_word,text_size from lift_score",
         lambda r: dict(pct=r["pct"], size_match=r["size_match"], reloc_ok=r["reloc_equal"],
                        src=r["src"], compiler=r["compiler"], flags=r["flags"],
                        words=None, first_off=r["first_diff"],
                        retail_word=r["retail_word"], cand_word=r["cand_word"])),
        ("lift_score_best",
         "select unit,module,best_pct,best_src,best_recipe from lift_score_best",
         lambda r: dict(pct=r["best_pct"], size_match=None, reloc_ok=None,
                        src=r["best_src"], compiler=None, flags=r["best_recipe"], words=None)),
        ("convnode_unit",
         "select unit,source,compiler,flags,best_pct,base_diff,size_match,reloc_ok,residual"
         " from convnode_unit",
         lambda r: dict(pct=r["best_pct"], size_match=r["size_match"], reloc_ok=r["reloc_ok"],
                        src=r["source"], compiler=r["compiler"], flags=r["flags"],
                        words=r["base_diff"], residual=r["residual"])),
        ("variant_home",
         "select unit,source,compiler,flags,diff_words,bytes,retail_bytes,reloc_ok,homes"
         " from variant_home",
         lambda r: dict(pct=None, size_match=int(r["bytes"] and r["bytes"] == r["retail_bytes"]),
                        reloc_ok=r["reloc_ok"], src=r["source"], compiler=r["compiler"],
                        flags=r["flags"], words=r["diff_words"], homes=r["homes"])),
        ("optlattice",
         "select unit,source,compiler,flags,diff,size,retail_size,reloc from optlattice",
         lambda r: dict(pct=None, size_match=int(r["size"] == r["retail_size"])
                        if r["size"] is not None and r["retail_size"] is not None else None,
                        reloc_ok=r["reloc"], src=r["source"], compiler=r["compiler"],
                        flags=r["flags"], words=r["diff"])),
        ("needstu",
         "select unit,module,text_pct,text_len,retail_len,body,compiler,flags from needstu",
         lambda r: dict(pct=r["text_pct"], size_match=int(r["text_len"] == r["retail_len"]),
                        reloc_ok=None, src=r["body"], compiler=r["compiler"],
                        flags=r["flags"], words=None)),
        ("diff_sig",
         "select unit,module,words,diff_words,extra_words,retail_insn,cand_insn,sig from diff_sig",
         lambda r: dict(pct=None, size_match=None, reloc_ok=None, src=None, compiler=None,
                        flags=None, words=r["diff_words"], sig=r["sig"],
                        retail_insn=r["retail_insn"], cand_insn=r["cand_insn"])),
        ("attempt",
         "select unit,approach,match_pct,bytes_equal,tool from attempt",
         lambda r: dict(pct=r["match_pct"], size_match=r["bytes_equal"], reloc_ok=None,
                        src=None, compiler=r["tool"] if is_compiler(r["tool"]) else None,
                        flags=None, words=None, approach=r["approach"])),
    ]
    for table, sql, make in specs:
        for r in con.execute(sql):
            key = norm(r["unit"], r["module"] if "module" in r.keys() else None)
            if key not in queue:
                continue
            row = make(r)
            row["table"] = table
            add(key, row)
    return ev


# ------------------------------------------------------------------ instruction diff
def text_words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def dis(w: bytes) -> tuple[str, str]:
    if len(w) != 4:
        return ("", "")
    if _MD is not None:
        for insn in _MD.disasm(w, 0):
            return (insn.mnemonic, insn.op_str)
    return ("", "")


REG_RE = re.compile(r"\b(f\d+|r\d+|cr\d)\b")
BRANCH = re.compile(r"^(b|bl|ba|bla|beq|bne|bge|ble|bgt|blt|bso|bns|bdnz|bdz|bctrl|blr|"
                    r"bnelr|beqlr|bgtlr|blelr|bltlr|bgelr|bnel|beql|bgel|blel|bgtl|bltl)$")


def regs(op: str) -> list[str]:
    return REG_RE.findall(op)


def imm_of(op: str):
    m = re.search(r"(-?0x[0-9a-fA-F]+|-?\d+)\s*(?:\(|$)", op)
    if not m:
        return None
    try:
        return int(m.group(1), 0)
    except ValueError:
        return None


def classify_position(rw: bytes, cw: bytes, ctx: dict) -> tuple[str, str]:
    """Return (wall, human reason) for one differing word.

    One side may be empty (a word retail has and the candidate lacks, or the
    reverse). Those are the strongest signatures in the atlas: a missing
    `addi rD,rBase,K` is the folded-base family, an extra `b` after an arm is the
    empty-then layout, and both cost exactly one instruction word.
    """
    rmn, rop = dis(rw)
    cmn, cop = dis(cw)
    if not rmn and not cmn:
        return ("form-other", "undecodable word")
    if not cw and rmn:
        rimm = imm_of(rop)
        if rmn == "addi" and rimm not in (None, 0):
            return ("folded-base", f"retail-only {rmn} {rop}")
        if BRANCH.match(rmn):
            return ("empty-then-branch-layout", f"retail-only {rmn} {rop}")
        return ("form-other", f"retail-only {rmn} {rop}")
    if not rw and cmn:
        cimm = imm_of(cop)
        if cmn == "addi" and cimm not in (None, 0):
            return ("folded-base", f"candidate-only {cmn} {cop}")
        if BRANCH.match(cmn):
            return ("empty-then-branch-layout", f"candidate-only {cmn} {cop}")
        return ("form-other", f"candidate-only {cmn} {cop}")
    if rmn == cmn:
        rr, cr = regs(rop), regs(cop)
        if rr != cr:
            if any(x.startswith("f") for x in rr + cr):
                return ("fpr-homes", f"{rmn} {rop} / {cmn} {cop}")
            if "r12" in rr and "r12" not in cr and rmn in ("lwz", "lha", "lhzu", "lfs", "lfd"):
                return ("load-chain-colouring", f"{rmn} {rop} / {cmn} {cop}")
            return ("allocator-temp-reg", f"{rmn} {rop} / {cmn} {cop}")
        # same opcode, same registers, different immediate: displacement folding
        if rmn in ("lwz", "lhz", "lha", "lfs", "lfd", "stw", "sth", "stb", "lbz",
                   "addi", "addis"):
            return ("folded-base", f"{rmn} {rop} / {cmn} {cop} (displacement)")
        return ("form-other", f"{rmn} {rop} vs {cmn} {cop} (same op, different constant)")
    pair = {rmn, cmn}
    if pair == {"mr", "li"}:
        return ("constant-propagation", f"{rmn} {rop} / {cmn} {cop}")
    if pair == {"cmpwi", "cmplwi"} or pair == {"cmpw", "cmplw"} or \
            (rmn.startswith("clrlwi") and cmn.startswith(("cmplwi", "cmpwi"))) or \
            (cmn.startswith("clrlwi") and rmn.startswith(("cmplwi", "cmpwi"))):
        # the pre-1.3 / 1.3+ boundary: a zero test on a u32 lowers to cmplwi on
        # GC/1.0-2.7 and cmpwi on 3.0a3+, and clrlwi.+cmplwi is the boolean form
        return ("compare-form", f"{rmn} {rop} / {cmn} {cop}")
    if rmn == "lbz" and cmn in ("lwz", "lhz", "lha", "lbz"):
        return ("lbz-rlwimi-byte-assembly", f"{rmn} {rop} / {cmn} {cop}")
    if rmn in ("rlwimi", "rlwinm") and cmn not in ("rlwimi", "rlwinm"):
        return ("lbz-rlwimi-byte-assembly", f"{rmn} {rop} / {cmn} {cop}")
    rimm, cimm = imm_of(rop), imm_of(cop)
    if rmn == "addi" and rimm not in (None, 0) and cmn not in ("addi",):
        return ("folded-base", f"{rmn} {rop} / {cmn} {cop}")
    if cmn == "addi" and cimm not in (None, 0) and rmn not in ("addi",):
        return ("folded-base", f"{rmn} {rop} / {cmn} {cop}")
    if BRANCH.match(rmn) or BRANCH.match(cmn):
        return ("empty-then-branch-layout", f"{rmn} {rop} / {cmn} {cop}")
    return ("form-other", f"{rmn} {rop} / {cmn} {cop}")


def analyse_diff(rt: list[bytes], ct: list[bytes]) -> dict:
    """Align retail .text against the candidate and label every residual word.

    Positional comparison mislabels a one-word insertion: every later word looks
    different. `difflib` on the word sequence gives the real edit script, so the
    residual is the number of words that actually change, and a missing
    instruction stays a one-word residual instead of a 200-word one.
    """
    sm = difflib.SequenceMatcher(None, rt, ct, autojunk=False)
    ops = sm.get_opcodes()
    matched = sum(i2 - i1 for tag, i1, i2, j1, j2 in ops if tag == "equal")
    detail = []
    labels: list[str] = []
    change = 0

    paired = []            # (rword|None, cword|None, retail byte offset)
    for tag, i1, i2, j1, j2 in ops:
        if tag == "equal":
            continue
        if tag == "replace":
            n = max(i2 - i1, j2 - j1)
            for k in range(n):
                r = rt[i1 + k] if i1 + k < i2 else b""
                c = ct[j1 + k] if j1 + k < j2 else b""
                paired.append((r, c, (i1 + k) * 4))
            change += n
        elif tag == "delete":
            for k in range(i1, i2):
                paired.append((rt[k], b"", k * 4))
            change += i2 - i1
        else:  # insert
            for k in range(j1, j2):
                paired.append((b"", ct[k], i1 * 4))
            change += j2 - j1

    # sequence-level signature: a true adjacent swap is argument-setup scheduling,
    # not two independent home changes
    swap = set()
    for idx in range(len(paired) - 1):
        r0, c0, _ = paired[idx]
        r1, c1, _ = paired[idx + 1]
        if r0 and c0 and r1 and c1 and r0 == c1 and r1 == c0 and r0 != r1:
            swap.add(idx)
            swap.add(idx + 1)

    for idx, (r, c, off) in enumerate(paired):
        if idx in swap:
            wall = "arg-setup-scheduling"
            note = "adjacent transposition before a call"
        else:
            wall, note = classify_position(r or b"", c or b"", {})
        labels.append(wall)
        if len(detail) < 40:
            detail.append(dict(off=off, wall=wall,
                               retail=(f"{dis(r)[0]} {dis(r)[1]}".strip() if r else "-"),
                               cand=(f"{dis(c)[0]} {dis(c)[1]}".strip() if c else "-"),
                               note=note))

    # A word retail has that the candidate also has, at a different offset: the
    # instruction is the same and only its placement changed. That is not a colouring
    # residual, and it is not "form-other" either -- the measured classes are
    # prologue-save order, a load hoisted across the saves, and plain placement.
    deletes = [(i, r) for i, (r, c, _) in enumerate(paired) if r and not c]
    inserts = [(i, c) for i, (r, c, _) in enumerate(paired) if c and not r]
    used_j = set()
    for i, r in deletes:
        options = [(abs(j - i), j) for j, c in inserts if c == r and j not in used_j]
        if not options:
            continue
        _, j = min(options)
        used_j.add(j)
        word = dis(r)
        between = [dis(paired[k][0] or paired[k][1])[0] for k in range(min(i, j), max(i, j))]
        off = paired[i][2]
        if word[0] in ("stw", "stfd", "stmw") and off <= 48:
            wall = "prologue-save-order"
        elif word[0] in ("lwz", "lha", "lhz", "lfs", "lfd") and \
                any(m in ("stw", "stmw", "stfd", "stwu") for m in between):
            wall = "load-hoist-above-saves"
        else:
            wall = "instruction-placement"
        labels[i] = wall
        labels[j] = wall
        for k in (i, j):
            if k < len(detail):
                detail[k]["wall"] = wall
                detail[k]["note"] = f"same word, moved {abs(j - i)} slot(s)"

    return dict(diffs=change, size_delta=len(ct) - len(rt), detail=detail, labels=labels,
                nwords=len(rt), nwords_cand=len(ct), matched=matched,
                words_off=max(len(rt) - matched, len(ct) - matched))


def dominant(labels: list[str]) -> tuple[str, float]:
    if not labels:
        return ("", 0.0)
    counts: dict[str, int] = {}
    for l in labels:
        counts[l] = counts.get(l, 0) + 1
    best = max(counts.items(), key=lambda kv: (kv[1], -WALL_ORDER.index(kv[0])
                                               if kv[0] in WALL_ORDER else -99))
    return best[0], best[1] / len(labels)


# ------------------------------------------------------------------- measurement
def candidate_recipes(ev_rows, limit=3):
    seen = set()
    out = []
    ranked = [r for r in ev_rows if r.get("src") and r.get("compiler")
              and is_compiler(r["compiler"])]
    ranked.sort(key=lambda r: (r.get("pct") if r.get("pct") is not None else -1), reverse=True)
    for r in ranked:
        src = r["src"]
        if not Path(src).is_file():
            continue
        # A recorded "flags" field is sometimes a named profile (`O4s_lmw_off`,
        # `nostrength`) copied out of savereg_rescore.profile. It is not a compiler
        # flag; mwcc exits 0 while ignoring it, so measuring it measures nothing. Those
        # rows are still evidence of a stage reached, but they are not a recipe.
        flags = valid_flags(parse_flags(r.get("flags")))
        if parse_flags(r.get("flags")) and not flags:
            continue
        key = (src, r["compiler"], tuple(flags))
        if key in seen:
            continue
        seen.add(key)
        out.append(dict(src=src, compiler=r["compiler"], flags=list(flags), table=r["table"],
                        recorded_pct=r.get("pct")))
        if len(out) >= limit:
            break
    return out


def measure_unit(job) -> dict:
    module, unit, recipes = job
    paths = M.unit_paths(module, unit)
    retail = paths["retail"]
    res = dict(module=module, unit=unit, measured=0, retail_exists=retail.is_file(),
               shelves=[], error="")
    if not retail.is_file():
        res["error"] = "no retail object"
        return res
    rt = text_words(M.section_bytes(retail).get(".text", b""))
    res["retail_words"] = len(rt)
    digest = hashlib.sha1(f"{module}:{unit}".encode()).hexdigest()[:12]
    sha_retail = hashlib.sha256(retail.read_bytes()).hexdigest()[:16]
    chain = measurement_chain()
    best = None
    for k, rec in enumerate(recipes):
        try:
            sha = hashlib.sha1(Path(rec["src"]).read_bytes()).hexdigest()
        except OSError:
            continue
        # The module's addressing mode is part of the recipe, not a detail of the caller:
        # 102 REL rows were measured under main's memory model, so their relocation list
        # could never equal retail's and their percentage measured the wrong arm.
        eff = M.with_module_flags(module, list(rec["flags"]))
        ck = f"{module}:{unit}|{sha}|{rec['compiler']}|{' '.join(eff)}|{sha_retail}|{chain}"
        cached = CACHE.get(ck)
        if cached:
            row = dict(recipe=dict(rec, flags=cached.get("used") or eff), compiled=True,
                       ana=cached["ana"], pct=cached["pct"],
                       words_off=cached["words_off"],
                       reloc_equal=cached.get("reloc_equal"),
                       sections=cached.get("sections", {}), obj="cache")
            res["shelves"].append(row)
            key = (0 if row["ana"]["size_delta"] == 0 else 1,
                   abs(row["ana"]["size_delta"]), row["words_off"])
            if best is None or key < best[0]:
                best = (key, row)
            if key[0] == 0 and row["words_off"] == 0 and row["reloc_equal"]:
                break
            continue
        obj = COMPILE_DIR / f"{digest}_{k}.o"
        if obj.exists():
            obj.unlink()
        try:
            ok, log, used = M.build_like_install(Path(rec["src"]), obj, rec["compiler"],
                                                 eff, retail)
        except Exception as exc:  # invalid flag, missing compiler
            ok, log, used = False, f"build error: {exc}", eff
        if not ok or not obj.is_file():
            res["shelves"].append(dict(recipe=rec, compiled=False, log=log[-300:]))
            continue
        run_post(module, unit, obj, retail)
        ct = text_words(M.section_bytes(obj).get(".text", b""))
        ana = analyse_diff(rt, ct)
        nwords, matched = positional_words(
            M.section_bytes(retail).get(".text", b""),
            M.section_bytes(obj).get(".text", b""))
        pct = 100.0 * matched / nwords if nwords else 0.0
        words_off = max(len(rt), len(ct)) - matched
        try:
            sc = M.score(module, unit, obj=obj)
            reloc_equal = sc.get("reloc_equal")
            sections = sc.get("sections", {})
        except Exception as exc:
            reloc_equal, sections = None, {"error": str(exc)}
        store = dict(ana=ana, pct=round(pct, 2), words_off=words_off, used=list(used),
                     reloc_equal=reloc_equal, sections=sections)
        with CACHE_LOCK:
            CACHE[ck] = store
        row = dict(recipe=dict(rec, flags=list(used)), compiled=True, ana=ana,
                   pct=round(pct, 2), words_off=words_off, reloc_equal=reloc_equal,
                   sections=sections, obj=str(obj))
        res["shelves"].append(row)
        key = (0 if ana["size_delta"] == 0 else 1, abs(ana["size_delta"]), words_off)
        if best is None or key < best[0]:
            best = (key, row)
        if ana["size_delta"] == 0 and words_off == 0 and reloc_equal:
            break
    res["measured"] = sum(1 for s in res["shelves"] if s.get("compiled"))
    if best:
        res["best"] = best[1]
    return res


# --------------------------------------------------------------------- classify
def classify_unit(key, qrow, ev_rows, meas) -> dict:
    module, unit = key
    bytes_ = qrow["bytes"] or 0
    nwords = max(1, bytes_ // 4)
    out = dict(module=module, unit=unit, bytes=bytes_, blocker=qrow["blocker"],
               band=qrow["band"], wall="no-compiling-body", wall_basis="record",
               best_pct=0.0, size_match=None, reloc_ok=None, words_off=None,
               compiler=None, flags=None, src=None, first_off=None,
               retail_insn=None, cand_insn=None, diff_json=None,
               measured=0, note="", mislabel="", delta=None)

    # recorded best (used when nothing compiles now)
    ranked = [r for r in ev_rows if r.get("pct") is not None]
    if ranked:
        best_rec = max(ranked, key=lambda r: (1 if r.get("size_match") else 0, r["pct"]))
        out["best_pct"] = round(best_rec["pct"], 2)
        out["size_match"] = best_rec.get("size_match")
        out["reloc_ok"] = best_rec.get("reloc_ok")
        if best_rec.get("src"):
            out["src"] = best_rec["src"]
        if is_compiler(best_rec.get("compiler")):
            out["compiler"] = best_rec["compiler"]
        out["flags"] = str(best_rec.get("flags") or "") or None
        if best_rec.get("words") is not None and best_rec.get("size_match"):
            out["words_off"] = best_rec["words"]
        if best_rec.get("retail_insn") not in (None, "", "?"):
            out["retail_insn"] = best_rec["retail_insn"]
            out["cand_insn"] = best_rec.get("cand_insn")

    # any evidence that retail .text length was ever reproduced
    any_size = any(r.get("size_match") == 1 for r in ev_rows)
    ever_compiled = any(r.get("pct") is not None and (r.get("pct") or 0) > 0 for r in ev_rows)

    best = meas.get("best") if meas else None
    if best:
        ana = best["ana"]
        out["measured"] = 1
        out["wall_basis"] = "measured-insn"
        out["src"] = best["recipe"]["src"]
        out["compiler"] = best["recipe"]["compiler"]
        out["flags"] = " ".join(best["recipe"]["flags"])
        out["size_match"] = int(ana["size_delta"] == 0)
        out["reloc_ok"] = None if best.get("reloc_equal") is None else int(bool(best["reloc_equal"]))
        # `ana["size_delta"]` is in *instruction words*; the table column and the
        # probability tiers are in bytes, and `delta // 4` treated words as bytes.
        delta = ana["size_delta"] * 4
        out["delta"] = delta
        # Positional, not difflib: `ana["matched"]` counts words that moved as equal, so a
        # single inserted word near the front reported 40-70% for a body an install scores
        # at 1%. `match.score` is the number the installer enforces and the one stored here.
        out["words_off"] = best["words_off"]
        out["best_pct"] = best["pct"]
        out["diff_json"] = json.dumps(ana["detail"][:12])
        if ana["detail"]:
            d0 = ana["detail"][0]
            out["first_off"] = d0["off"]
            out["retail_insn"] = d0["retail"]
            out["cand_insn"] = d0["cand"]
        wall, share = dominant(ana["labels"]) if ana["labels"] else ("", 0.0)
        if not out["words_off"] and delta == 0:
            if out["reloc_ok"] == 1:
                sec = best.get("sections") or {}
                bad = [s for s, v in sec.items() if v != "ok"]
                out["wall"] = "text+reloc-exact" if not bad else "extab-or-pool-sections"
                out["note"] = ("sections differ: " + ",".join(bad)) if bad else "installable now"
            else:
                out["wall"] = "reloc-addend-folding"
                out["note"] = "text identical, relocations differ"
        elif delta == 0:
            out["wall"] = wall or "form-other"
            out["note"] = f"{out['words_off']} word(s), dominant share {share:.0%}"
            if out["words_off"] > max(10, 0.22 * ana["nwords"]):
                # the length is right but a fifth of the body is a different
                # reconstruction: no colouring lever closes that, so do not sell it as one
                out["wall"] = "body-mismatch"
                out["note"] = (f"{out['words_off']}/{ana['nwords']} words differ "
                               f"({share:.0%} of residual is {wall})")
        else:
            # A short residual with a clean signature is a named wall that costs words
            # (missing addi, missing b, byte assembly), not "no compiling body": only a
            # diffuse or large length mismatch means the body never reproduced retail.
            if abs(delta) <= 12 and share >= 0.45 and wall not in ("", "form-other",
                                                                   "no-compiling-body"):
                out["wall"] = wall
                out["note"] = (f"{out['words_off']} word(s) incl. {delta:+d} B length, "
                               f"dominant share {share:.0%}")
            elif abs(delta) <= 4 and wall not in ("", "no-compiling-body"):
                out["wall"] = wall
                out["note"] = f"{out['words_off']} word(s) incl. {delta:+d} B length"
            else:
                out["wall"] = "no-compiling-body"
                out["note"] = (f"size {ana['nwords_cand'] * 4}/{ana['nwords'] * 4} B "
                               f"({delta:+d})")
    else:
        # nothing compiled now: fall back to the recorded residual
        if any_size and out["best_pct"] >= 99:
            out["wall"] = "reloc-addend-folding"
            out["wall_basis"] = "record"
        elif any_size and out["words_off"] is not None:
            out["wall"] = "form-other"
            out["wall_basis"] = "record"
        else:
            out["wall"] = "no-compiling-body"
            out["wall_basis"] = "record"
            if not ever_compiled:
                out["note"] = "no candidate compiles"
            elif out["best_pct"]:
                out["note"] = (f"recorded {out['best_pct']}% (unmeasured: no body was "
                               f"compiled for this row, scale unverified)")

        if out["words_off"] is None and out["size_match"] and out["best_pct"]:
            out["words_off"] = max(1, round(nwords * (100.0 - out["best_pct"]) / 100.0))
        if out["wall"] == "form-other" and out["words_off"] is not None and \
                out["words_off"] > max(10, 0.22 * nwords):
            out["wall"] = "body-mismatch"

    # a TU-join candidate is not a split unit: matching it does not install anything
    if str(unit).startswith("tu_"):
        out["note"] = (out["note"] + "; " if out["note"] else "") + \
            "TU-join unit: closing it needs a split, it is not installable as one unit"

    # the lwalloc free family is measured to death: five units, 7 words, every
    # statement grammar already tried. Name it separately so it never looks like a
    # fresh allocator-temp-registration find.
    for r in ev_rows:
        if r.get("table") == "variant_home" and r.get("homes"):
            try:
                homes = json.loads(r["homes"]) if isinstance(r["homes"], str) else r["homes"]
            except Exception:
                homes = {}
            if isinstance(homes, dict) and {"idx", "limit", "size"} <= set(homes):
                out["wall"] = "lwalloc-7word"
                out["note"] = f"lwalloc free family; homes {r['homes']}"
                break

    # record/measurement conflict -> the atlas must not silently prefer either
    recs = [r for r in ev_rows if r.get("words") is not None and r.get("size_match")]
    fl = []
    if out["measured"] and recs:
        src_rec = min(recs, key=lambda r: r["words"])
        rec_words = src_rec["words"]
        if out["words_off"] is not None and out["words_off"] > rec_words + 2:
            fl.append(f"measured {out['words_off']} words with {out['compiler']} "
                      f"{out['flags']} but the {src_rec['table']} row "
                      f"({src_rec.get('src')}) claims {rec_words}")
    if out["wall"] in ("no-compiling-body", "body-mismatch") and any_size and out["measured"]:
        fl.append("a recorded row has retail's length but the current candidate does not")
    if out["wall"] in ("allocator-temp-reg", "instruction-placement", "folded-base",
                       "constant-propagation", "fpr-homes", "compare-form",
                       "load-chain-colouring", "prologue-save-order") \
            and out["blocker"] != "text":
        fl.append(f"queue blocker={out['blocker']} but the measured residual is codegen "
                  f"({out['wall']}, {out['words_off']} words)")
    out["mislabel"] = "; ".join(fl)
    if out["blocker"] != "text" and out["wall"] not in ("no-compiling-body", "body-mismatch"):
        out["note"] = (out["note"] + "; " if out["note"] else "") + \
            f"queue blocker={out['blocker']} but residual is codegen"
    return out


def probability(u) -> float:
    """P(close) from the measured residual, and nothing else.

    The priors are set from what waves have actually closed, not from how mechanical a
    difference looks. Six walls were measured as dead ends and still carried priors of
    0.40-0.55: allocator temp-register choice survived 11 compilers x 14 source shapes
    (fn_11_AFE8), and argument-setup transposition, FPR homes, the prologue save order, the
    load hoist above the callee-save stores and load-chain colouring each survived every flag
    set and source shape a wave could build.

    A named wall is a *tooling* problem once the body compiles, so its ceiling is
    high and the words-off tier does the work. `no-compiling-body` has no measured
    residual at all: its ceiling is set by how much wall a wave would have to
    reconstruct, so unit size and the best stage reached so far both multiply in.

    Module level so `tools/queue_audit.py` ranks with exactly the number the atlas
    publishes, instead of a second copy that drifts.
    """
    wall = u.get("wall")
    base = WALLS.get(wall, WALLS["form-other"])["prior"]
    w = u.get("words_off")
    if wall == "no-compiling-body":
        b = u.get("bytes") or 0
        length = 1.0 if b <= 512 else 0.6 if b <= 1024 else 0.3 if b <= 2048 else 0.12
        pct = u.get("best_pct") or 0.0
        stage = 1.0 if pct >= 25 else 0.5 if pct >= 5 else 0.25
        return base * length * stage
    if w is None:
        return base * 0.3
    if w == 0:
        tier = 1.0
    elif w <= 1:
        tier = 0.85
    elif w <= 3:
        tier = 0.65
    elif w <= 6:
        tier = 0.42
    elif w <= 12:
        tier = 0.22
    else:
        tier = 0.1
    delta = u.get("delta", u.get("size_delta"))
    if u.get("size_match") == 0 and delta:
        # a length mismatch inside a named wall is the costliest form of it
        tier *= 0.6 if abs(delta) <= 8 else 0.35
    if str(u.get("unit", "")).startswith("tu_"):
        tier *= 0.5
    return base * tier


# ----------------------------------------------------------------------- writing
SCHEMA = """
DROP TABLE IF EXISTS wall_atlas;
CREATE TABLE wall_atlas (
    wall TEXT PRIMARY KEY,
    units INTEGER NOT NULL,
    bytes INTEGER NOT NULL,
    units_measured INTEGER NOT NULL,
    best_pct REAL,
    exact_words0 INTEGER NOT NULL,   -- 0 differing instruction words
    within1 INTEGER NOT NULL,
    within2 INTEGER NOT NULL,
    within3 INTEGER NOT NULL,
    median_words_off REAL,
    signature TEXT,
    evidence TEXT,
    ts REAL
);
DROP TABLE IF EXISTS wall_atlas_unit;
CREATE TABLE wall_atlas_unit (
    module TEXT NOT NULL,
    unit TEXT NOT NULL,
    bytes INTEGER,
    band INTEGER,
    blocker TEXT,
    wall TEXT NOT NULL,
    wall_basis TEXT,
    best_pct REAL,
    size_match INTEGER,
    reloc_ok INTEGER,
    words_off INTEGER,
    size_delta INTEGER,
    best_compiler TEXT,
    best_flags TEXT,
    best_src TEXT,
    first_diff_off INTEGER,
    retail_insn TEXT,
    cand_insn TEXT,
    diff_words_json TEXT,
    measured INTEGER,
    note TEXT,
    mislabel TEXT,
    ts REAL,
    PRIMARY KEY (module, unit)
);
DROP TABLE IF EXISTS atlas_queue;
CREATE TABLE atlas_queue (
    rank INTEGER PRIMARY KEY,
    module TEXT NOT NULL,
    unit TEXT NOT NULL,
    bytes INTEGER,
    blocker TEXT,
    wall TEXT,
    best_pct REAL,
    words_off INTEGER,
    size_delta INTEGER,
    size_match INTEGER,
    reloc_ok INTEGER,
    prob REAL,
    ev REAL,
    prob_basis TEXT,
    best_compiler TEXT,
    best_flags TEXT,
    best_src TEXT,
    first_diff_off INTEGER,
    retail_insn TEXT,
    cand_insn TEXT,
    ts REAL
);
CREATE INDEX IF NOT EXISTS atlas_queue_unit ON atlas_queue(module, unit);
"""


def write_tables(con, units, queue_rows):
    for attempt in range(12):
        try:
            con.execute("pragma busy_timeout=180000")
            con.executescript(SCHEMA)
            break
        except sqlite3.OperationalError as exc:
            if "locked" not in str(exc) or attempt == 11:
                raise
            time.sleep(10)
    con.executemany(
        "insert into wall_atlas_unit (module,unit,bytes,band,blocker,wall,wall_basis,best_pct,"
        "size_match,reloc_ok,words_off,size_delta,best_compiler,best_flags,best_src,first_diff_off,"
        "retail_insn,cand_insn,diff_words_json,measured,note,mislabel,ts) "
        "values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(u["module"], u["unit"], u["bytes"], u["band"], u["blocker"], u["wall"],
          u["wall_basis"], u["best_pct"], u["size_match"], u["reloc_ok"], u["words_off"],
          u["delta"], u["compiler"], u["flags"], u["src"], u["first_off"], u["retail_insn"],
          u["cand_insn"], u["diff_json"], u["measured"], u["note"], u["mislabel"], TS)
         for u in units])

    roll = {}
    for u in units:
        r = roll.setdefault(u["wall"], dict(units=0, bytes=0, measured=0, best=0.0,
                                            w0=0, w1=0, w2=0, w3=0, offs=[]))
        r["units"] += 1
        r["bytes"] += u["bytes"] or 0
        r["measured"] += u["measured"]
        r["best"] = max(r["best"], u["best_pct"] or 0.0)
        w = u["words_off"]
        if w is not None:
            r["offs"].append(w)
            if w == 0:
                r["w0"] += 1
            if w <= 1:
                r["w1"] += 1
            if w <= 2:
                r["w2"] += 1
            if w <= 3:
                r["w3"] += 1
    rows = []
    for wall, r in roll.items():
        offs = sorted(r["offs"])
        med = offs[len(offs) // 2] if offs else None
        rows.append((wall, r["units"], r["bytes"], r["measured"], round(r["best"], 2),
                     r["w0"], r["w1"], r["w2"], r["w3"], med,
                     WALLS.get(wall, {}).get("sig", ""), WALLS.get(wall, {}).get("basis", ""), TS))
    con.executemany(
        "insert into wall_atlas (wall,units,bytes,units_measured,best_pct,exact_words0,"
        "within1,within2,within3,median_words_off,signature,evidence,ts) "
        "values (?,?,?,?,?,?,?,?,?,?,?,?,?)", rows)

    # ---- priority queue
    cands = []
    for u in units:
        w = u["words_off"]
        p = max(0.005, min(0.97, probability(u)))
        ev = (u["bytes"] or 0) * p
        basis = WALLS.get(u["wall"], {}).get("basis", "")
        if w is not None:
            basis += f"; {w} differing word(s)"
        if u["size_match"] == 0:
            basis += f"; text length off by {u['delta']} B" if u["delta"] else \
                "; text length differs"
        if u["wall"] == "no-compiling-body":
            basis += f"; body never reached retail length (best {u['best_pct']}%)"
        cands.append((ev, p, basis, u))
    cands.sort(key=lambda x: -x[0])
    top = cands[:400]
    con.executemany(
        "insert into atlas_queue (rank,module,unit,bytes,blocker,wall,best_pct,words_off,"
        "size_delta,size_match,reloc_ok,prob,ev,prob_basis,best_compiler,best_flags,best_src,"
        "first_diff_off,retail_insn,cand_insn,ts) "
        "values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        [(i + 1, u["module"], u["unit"], u["bytes"], u["blocker"], u["wall"], u["best_pct"],
          u["words_off"], u["delta"], u["size_match"], u["reloc_ok"], round(p, 3),
          round(ev, 1), basis, u["compiler"], u["flags"], u["src"], u["first_off"],
          u["retail_insn"], u["cand_insn"], TS)
         for i, (ev, p, basis, u) in enumerate(top)])
    con.commit()
    return roll, top


def write_finding(con, roll, units, top):
    by_bytes = sorted(roll.items(), key=lambda kv: -kv[1]["bytes"])[:5]
    within3 = sum(r["w3"] for r in roll.values())
    within1 = sum(r["w1"] for r in roll.values())
    within2 = sum(r["w2"] for r in roll.values())
    structural = ("no-compiling-body", "body-mismatch", "form-other")
    def closeable(wall):
        return [u for u in units if u["wall"] == wall and u["words_off"] is not None
                and u["words_off"] <= 3 and u["size_match"] != 0]
    lever = max(roll.items(), key=lambda kv: (
        sum(u["bytes"] or 0 for u in closeable(kv[0]))
        if kv[0] not in structural else -1))
    lwall = lever[0]
    lunits = closeable(lwall)
    measured = sum(1 for u in units if u["measured"])
    claim = (
        f"Wall atlas over {len(units)} unmatched units ({measured} re-compiled and decoded "
        f"instruction by instruction). Top walls by bytes: "
        + "; ".join(f"{w} {r['units']}u/{r['bytes']}B best {r['best']:.1f}%"
                    for w, r in by_bytes)
        + f". {within3} units are within 3 instruction words of exact "
          f"({within1} within 1, {within2} within 2). The wall where a new lever pays most "
          f"is {lwall}: {len(lunits)} units / {sum(u['bytes'] or 0 for u in lunits)} B at "
          f"<=3 words with a compiling body -- "
        + ", ".join(f"{u['module']}:{u['unit']}({u['words_off']}w)" for u in lunits[:8]))
    evidence = (
        "tables wall_atlas (per-wall distribution), wall_atlas_unit (per-unit label, basis, "
        "first differing instruction, mislabel flags), atlas_queue (top 400 by bytes x P). "
        "Method: every candidate source recorded in attempt/wide_unit/reloclass/shortpath/"
        "savereg_*/lift_score*/convnode_unit/needstu was re-compiled at its recorded compiler "
        "and flags, .text was aligned word by word with difflib and each residual word labelled "
        "from its decoded opcode pair (register-only -> allocator-temp-reg / fpr-homes, "
        "delete+insert of an identical word -> instruction-placement / prologue-save-order / "
        "load-hoist-above-saves, addi-with-offset missing -> folded-base, mr/li -> "
        "constant-propagation, cmpwi/cmplwi -> compare-form, branch-only -> "
        "empty-then-branch-layout, lbz+rlwimi -> byte assembly). Top of the queue: "
        + "; ".join(f"{u['module']}:{u['unit']} {u['bytes']}B {u['wall']} {u['words_off']}w"
                    for _, _, _, u in top[:8]))
    con.execute("delete from finding where topic='wall-atlas'")
    con.execute("insert into finding (ts,topic,claim,evidence,confidence) values (?,?,?,?,?)",
                (TS, "wall-atlas", claim, evidence, "high"))
    con.commit()
    return claim


# ------------------------------------------------------------------------ report
def report(con):
    print("== wall_atlas")
    for r in con.execute("select * from wall_atlas order by bytes desc"):
        print(f"{r['wall']:<26} {r['units']:>5}u {r['bytes']:>8}B meas={r['units_measured']:>4} "
              f"best={r['best_pct']:>6} w0={r['exact_words0']:>3} w1={r['within1']:>3} "
              f"w2={r['within2']:>3} w3={r['within3']:>3} med={r['median_words_off']}")
    print("\n== queue wall mix (top 400)")
    for r in con.execute("select wall,count(*) n,sum(bytes) b,sum(prob) p from atlas_queue "
                         "group by 1 order by b desc"):
        print(f"{r['wall']:<26} {r['n']:>4} units {r['b']:>8}B")
    print("\n== atlas_queue top 20")
    for r in con.execute("select * from atlas_queue order by rank limit 20"):
        print(f"{r['rank']:>3} {r['module']}:{r['unit']:<34} {r['bytes']:>6}B "
              f"{r['wall']:<24} {str(r['words_off']):>4}w {r['best_pct']:>6}% "
              f"ev={r['ev']:>8} p={r['prob']} {r['best_compiler']} {r['best_flags']}")
        if r["retail_insn"]:
            print(f"      {r['retail_insn']}  =>  {r['cand_insn']}")
    print("\n== mislabel suspects")
    for r in con.execute("select module,unit,wall,note,mislabel from wall_atlas_unit "
                         "where mislabel != '' order by bytes desc limit 15"):
        print(f"{r['module']}:{r['unit']} [{r['wall']}] {r['mislabel']}")


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", action="store_true", help="measure and write the tables")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--limit", type=int, default=0, help="measure only the N best-recorded units")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--min-pct", type=float, default=-1.0,
                    help="only measure units whose recorded best pct is at least this")
    args = ap.parse_args(argv)

    con = db()
    if args.report:
        report(con)
        return 0
    if not args.build:
        ap.print_help()
        return 2

    WORK.mkdir(parents=True, exist_ok=True)
    COMPILE_DIR.mkdir(parents=True, exist_ok=True)
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    load_cache()
    print(f"cache: {len(CACHE)} measured recipes", flush=True)

    queue = load_queue(con)
    ev = collect_evidence(con, queue)
    print(f"queue={len(queue)} units with evidence={len(ev)}", flush=True)

    # candidate selection
    jobs = []
    for key, qrow in queue.items():
        recs = candidate_recipes(ev.get(key, []), limit=3)
        if not recs:
            continue
        best_pct = max([r.get("pct") or 0 for r in ev.get(key, [])] or [0])
        if best_pct < args.min_pct:
            continue
        jobs.append((key[0], key[1], recs))
    jobs.sort(key=lambda j: -max([r.get("recorded_pct") or 0 for r in j[2]]))
    if args.limit:
        jobs = jobs[:args.limit]
    print(f"measuring {len(jobs)} units", flush=True)

    results = {}
    t0 = time.time()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futs = {pool.submit(measure_unit, j): j for j in jobs}
        done = 0
        for fut in concurrent.futures.as_completed(futs):
            done += 1
            try:
                r = fut.result()
            except Exception as exc:
                m, u, _ = futs[fut]
                r = dict(module=m, unit=u, measured=0, shelves=[], error=str(exc))
            results[(r["module"], r["unit"])] = r
            if done % 200 == 0:
                print(f"  {done}/{len(jobs)} compiled ({time.time() - t0:.0f}s)", flush=True)
    print(f"measure pass {time.time() - t0:.0f}s, {sum(1 for r in results.values() if r.get('measured'))} "
          f"units produced an object", flush=True)
    # Without this the cache was loaded and never written, so every rerun recompiled
    # every recipe (the algorithm was warm in memory only). Persist before the write
    # phase so a later crash in table writing cannot throw the measurements away.
    save_cache()

    units = []
    for key, qrow in queue.items():
        units.append(classify_unit(key, qrow, ev.get(key, []), results.get(key)))

    roll, top = write_tables(con, units, queue)
    claim = write_finding(con, roll, units, top)
    print("\n" + claim)
    report(con)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
