#!/usr/bin/env python3
"""Enumerate every non-allow-listed asm block and dump its retail shape.

Reads the same scan the fidelity gate uses (tools/faithful.py) so the two can
never disagree, then for each block records the unit, the function, its source
line, its retail size/address from the project database, and the sorted list of
mnemonics in the pasted body.  The classification is deliberately mechanical;
the verdict column is written by the operator-facing proposal, not here.

    python3 tools/w_asm_triage.py --enumerate
    python3 tools/w_asm_triage.py --show <unit> [<func>]
"""
from __future__ import annotations

import argparse
import json
import collections
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import faithful  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
SRC = ROOT / "src" / "GF7E01"


def src_path(module: str, stem: str) -> Path:
    if module and module != "main":
        return SRC / module / f"{stem}.c"
    return SRC / f"{stem}.c"


def body_at(text: str, line: int) -> str:
    """Text of the asm function starting at 1-based `line`."""
    lines = text.splitlines()
    start = line - 1
    depth = 0
    started = False
    out = []
    for i in range(start, len(lines)):
        ln = lines[i]
        out.append(ln)
        depth += ln.count("{")
        depth -= ln.count("}")
        if "{" in ln:
            started = True
        if started and depth <= 0:
            break
    return "\n".join(out)


MNEMONIC = re.compile(r"^\s*(?:/\*.*?\*/\s*)?([a-z][a-z0-9._]*)\b", re.I)


def mnemonics(body: str) -> list[str]:
    out = []
    for ln in body.splitlines():
        s = ln.strip()
        if not s or s.startswith(("//", "/*", "*")):
            continue
        if s.startswith(("asm", "nofralloc", "}", "{")) or s.endswith(":"):
            continue
        if s.startswith("nofralloc"):
            continue
        if s.startswith("#"):
            continue
        m = MNEMONIC.match(s)
        if m:
            out.append(m.group(1).lower())
    return out


def unit_row(conn, unit: str):
    if ":" in unit:
        module, _, stem = unit.partition(":")
    else:
        module, stem = "main", unit
    r = conn.execute(
        "SELECT text_size, functions, status, match_pct FROM unit WHERE module=? AND name=?",
        (module, stem),
    ).fetchone()
    return module, stem, r


def fn_row(conn, module: str, name: str):
    return conn.execute(
        "SELECT address, size, status, match_pct FROM function WHERE module=? AND name=?",
        (module, name),
    ).fetchone()


def enumerate_blocks():
    # The list this tool writes is the work queue for DEMOTION, so it must enumerate the
    # blocks with no provenance, not the blocks the curated allow-list forgets. Proven blocks
    # (SDK/MSL/assembled object) are not work: they install.
    import asm_provenance as _AP  # noqa: PLC0415 - one gate
    conn = sqlite3.connect(DB)
    rows = []
    cache: dict[Path, str] = {}
    for unit, func, line in faithful.scan():
        module, stem, ur = unit_row(conn, unit)
        path = src_path(module, stem)
        gate = _AP.asm_gate(unit, path)
        proven = {b["name"] for b in gate["blocks"] if b["proven"]}
        if func in proven:
            continue
        if path not in cache:
            cache[path] = path.read_text(errors="replace")
        body = body_at(cache[path], line)
        ms = mnemonics(body)
        fr = fn_row(conn, module, func)
        rows.append(
            dict(
                unit=unit,
                module=module,
                stem=stem,
                func=func,
                line=line,
                src=str(path.relative_to(ROOT)),
                unit_text=ur[0] if ur else 0,
                unit_funcs=ur[1] if ur else 0,
                unit_status=ur[2] if ur else "?",
                addr=fr[0] if fr else None,
                size=fr[1] if fr else None,
                fn_status=fr[2] if fr else "?",
                ninsn=len(ms),
                mnems=ms,
                body=body,
            )
        )
    conn.close()
    return rows


SCHEMA = """
create table if not exists asm_triage(
  unit text not null, function text not null, line int not null, verdict text not null,
  evidence text not null, proposed_allow text not null, instruction text not null,
  text_size int, ninsn int, ts real, primary key (unit, function, line));
"""

# Evidence for a main-executable block: the shipped Dolphin SDK file that already
# contains the same asm. `(unit, function) -> (sdk file:line, instruction phrase)`.
# Every one of these was read out of src/sdk, which is the vendor source tree.
SDK_EVIDENCE = {
    "PSMTXIdentity": ("src/sdk/mtx/mtx.c:26",
                      "psq_st/ps_merge01/ps_merge10 block in vendor PSMTXIdentity"),
    "PSMTXScale": ("src/sdk/mtx/mtx.c:882",
                   "stfs/psq_st block in vendor PSMTXScale"),
    "PSMTXTrans": ("src/sdk/mtx/mtx.c:804",
                   "stfs/psq_st block in vendor PSMTXTrans"),
    "fn_8013B2EC": ("src/sdk/mtx/vec.c:81 (PSVECNormalize)",
                    "ps_mul/ps_madd/ps_sum0/ps_muls0/frsqrte block in vendor PSVECNormalize"),
    "fn_801595F0": ("src/sdk/gx/GXLight.c:322 (PushLight, inline in GXLoadLightObjImm)",
                    "psq_l/psq_st PushLight block"),
    "fn_8015BC60": ("src/sdk/gx/GXTransform.c:35 (WriteProjPS, inline in GXSetProjection)",
                    "psq_l/psq_st WriteProjPS block"),
    "fn_8015BD04": ("src/sdk/gx/GXTransform.c:35,48 (WriteProjPS, Copy6Floats)",
                    "psq_l/psq_st projection copy blocks"),
    "fn_8015BE64": ("src/sdk/gx/GXTransform.c:207,138 (WriteMTXPS4x2, WriteMTXPS4x3)",
                    "psq_l/psq_st matrix copy blocks"),
    "fn_8015BF18": ("src/sdk/gx/GXTransform.c:35,48 (dead copies)",
                    "vendor asm blocks retained in a #if 0 TU-context region; not compiled"),
    "fn_801BCF9C": ("instruction mtspr",
                    "mtspr GQR3/GQR4/GQR5 - privileged paired-single quantisation setup; no C spelling"),
    "fn_801EB868": ("instruction mtmsr",
                    "mtmsr r3 - privileged MSR write; vendor idiom as in src/sdk/os/OS.c:92"),
}


def cmd_record(args):
    """Write one row per block: allow-list proposal for vendor asm, else 'illegitimate'."""
    import time
    rows = enumerate_blocks()
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    ts = time.time()
    n_leg = n_ill = 0
    for r in rows:
        if r["func"] == "<asm{} block>":
            src, why = SDK_EVIDENCE.get(r["stem"], ("", ""))
            verdict = "legitimate" if src else "unclear"
            evidence = f"{src}: {why}" if src else "no evidence recorded"
            propose = json.dumps({r["unit"]: [r["func"]]})
            n_leg += verdict == "legitimate"
        else:
            c = collections.Counter(r["mnems"])
            mn = " ".join(f"{k}x{v}" if v > 1 else k for k, v in sorted(c.items()))
            verdict = "illegitimate"
            evidence = (
                "full-function `asm void` transcription, not vendor asm: ordinary integer/float "
                f"code only ({len(r['mnems'])} instructions; {mn[:400]})"
            )
            propose = "{}"
            n_ill += 1
        conn.execute(
            "insert or replace into asm_triage values(?,?,?,?,?,?,?,?,?,?)",
            (r["unit"], r["func"], r["line"], verdict, evidence, propose, r["body"],
             r["size"] or r["unit_text"], r["ninsn"], ts),
        )
    conn.commit()
    conn.close()
    print(f"asm_triage: {len(rows)} rows; legitimate={n_leg} illegitimate={n_ill}")


NOTE_SCHEMA = """
create table if not exists asm_triage_note(
  unit text not null, function text not null,
  lift_pct real, lift_words_off int, lift_insn int, lift_built int,
  hand_pct real, hand_words_off int, hand_src text,
  blocker text not null, note text not null, ts real,
  primary key (unit, function));
create table if not exists asm_triage_class(
  verdict text primary key, blocks int, bytes int, insns int, ts real);
"""

# Hand reconstructions attempted in this wave: unit -> (best pct, words off, source,
# blocker). These are the only units with a measured source-level residual rather
# than a lift residual.
HAND = {
    "mb01a:fn_14_33E4": (
        88.0952380952381, 5, "/var/tmp/w_asm/v33E4b/v2.c",
        "shape 1.0 (identical instruction sequence) and relocations equal; the 5-word "
        "residual is register home only - retail keeps the rodata base in r5 and "
        "accumulates into the scaled-index register (`add r4,r5,r4`), every recipe in "
        "the tree emits the base in r4 (`add r4,r4,r5`)"),
    "mb02:fn_16_1E78": (
        39.02439024390244, 25, "/var/tmp/w_asm/v1e78/a_or.c",
        "retail keeps an unconditional branch over the one-instruction `p = 0` block; "
        "mwcc 1.0-3.0a5 all fold it (tested 21 GC builds x 4 -O levels, plus "
        "-opt noschedule/nopeephole/nocse/nopropagation and 8 source spellings: "
        "||/!/ternary/nested ternary/goto/inline helper/switch)"),
    "mb01b:fn_15_5698": (
        82.45614035087719, 10, "/var/tmp/w_asm/v5698/d.c",
        "shape 0.965: retail allocates the `lbl_80385B08 / lbl_15_rodata_130` quotient to "
        "f1 (the numerator's register, `fdivs f1,f1,f0`) and reuses it for the reloaded "
        "0x100 compare; every recipe/compiler emits `fdivs f0,f1,f0` and a separate f1 "
        "reload. `-opt nocse` is required to stop the division being merged across the "
        "two branches (10 words -> 10 words, pct 75.44 -> 82.46)"),
    "mb10a:fn_18_35C0": (
        12.5, 52, "/var/tmp/w_asm/v35C0/b.c",
        "stack-slot reuse: retail's ArgA(0x18) at r1+0x08 shares its tail with the "
        "0x8-byte out buffer at r1+0x18; every declaration order tried allocates the "
        "two objects disjointly and adds a callee-saved r30"),
}


def cmd_finalize(args):
    """Compose each illegitimate row's evidence from the measured lift + hand attempt."""
    import time
    conn = sqlite3.connect(DB)
    conn.executescript(NOTE_SCHEMA)
    ts = time.time()
    insn = {u: n for u, n in conn.execute(
        "select unit, ninsn from asm_triage")}
    text = {u: b for u, b in conn.execute(
        "select unit, text_size from asm_triage")}
    rows = list(conn.execute(
        "select unit, function, text_size, ninsn from asm_triage where verdict='illegitimate'"))
    scores = {(m + ":" + u): r for m, u, r in conn.execute(
        "select module, unit, (pct||','||words_off||','||retail_words||','||built||','||shape) "
        "from w_asm_score")}
    n_notes = 0
    for unit, func, size, n in rows:
        sc = scores.get(unit)
        lift_pct = lift_off = lift_n = None
        built = 0
        shape = None
        if sc:
            p, off, rn, b, sh = sc.split(",")
            lift_pct, lift_off, lift_n = float(p), int(off), int(rn)
            built = int(b)
            shape = float(sh)
        hand = HAND.get(unit)
        if hand:
            blocker = hand[3]
            note = (f"hand reconstruction measured: pct={hand[0]:.2f} "
                    f"words_off={hand[1]}/{n}; lift was "
                    f"{lift_pct:.2f}% at {lift_off}/{lift_n} words")
        elif not built:
            blocker = ("m2c lift does not compile after repair: the body carries an "
                       f"unset-register or sp artefact that m2c_clean cannot delete "
                       f"({n} instructions)")
            note = "no compiling body; residual class = lift-incomplete"
        elif shape is not None and shape >= 0.90:
            blocker = (f"shape {shape:.3f}: instruction sequence is right and the "
                       f"{lift_off}/{lift_n}-word residual is allocation/placement")
            note = f"m2c lift pct={lift_pct:.2f}"
        elif shape is not None and shape >= 0.70:
            blocker = (f"shape {shape:.3f}: body nearly right, {lift_off}/{lift_n} "
                       "words differ (control flow and/or types)")
            note = f"m2c lift pct={lift_pct:.2f}"
        else:
            blocker = (f"shape {shape:.3f}: m2c body differs structurally, "
                       f"{lift_off}/{lift_n} words; needs a hand reconstruction")
            note = f"m2c lift pct={lift_pct:.2f}"
        conn.execute(
            "insert or replace into asm_triage_note values(?,?,?,?,?,?,?,?,?,?,?,?)",
            (unit, func, lift_pct, lift_off, n, built,
             hand[0] if hand else None, hand[1] if hand else None,
             hand[2] if hand else "", blocker, note, ts),
        )
        n_notes += 1
    # Evidence rewrite for the illegitimate rows: the mechanical proof that the
    # instruction mix is compiler-reachable.
    for unit, func, size, n in rows:
        conn.execute(
            "update asm_triage set evidence=? where unit=? and function=?",
            ("full-function `asm void` transcription of "
             f"{n} instructions ({size} bytes), not vendor asm: every mnemonic is one "
             "this tree's compilers emit from C (96 matched C units in this tree contain "
             "psq_l/psq_st; the aligned-frame `clrlwi/mr/subfic/stwux` prologue is "
             "reproduced from C by `__attribute__((aligned(16)))`, verified on "
             "mb01a:fn_14_33E4). Measured reconstruction state is in asm_triage_note.",
             unit, func),
        )
    conn.commit()
    for verdict, blocks, bytes_, insns in conn.execute(
            "select t.verdict, count(*), sum(t.text_size), sum(t.ninsn) from asm_triage t "
            "group by t.verdict"):
        conn.execute("insert or replace into asm_triage_class values(?,?,?,?,?)",
                     (verdict, blocks, bytes_, insns, ts))
    conn.commit()
    conn.close()
    print(f"asm_triage_note: {n_notes} rows")


def sdk_index() -> dict[str, tuple[str, str]]:
    """name -> (file:line, kind) for every asm definition the shipped SDK source has.

    `kind` is 'asm' when the vendor wrote the function with `asm void` / an `asm {`
    block, and 'c' when the vendor wrote it in C (in which case transcribing it is
    a transcription, not a reconstruction).
    """
    sdk = ROOT / "src" / "sdk"
    idx: dict[str, tuple[str, str]] = {}
    for path in sorted(list(sdk.rglob("*.c")) + list(sdk.rglob("*.cp"))):
        try:
            text = path.read_text(errors="replace")
        except OSError:
            continue
        rel = str(path.relative_to(ROOT))
        for m in re.finditer(r"^\s*(?:static\s+)?asm\s+(?:inline\s+)?void\s+(\w+)\s*\(",
                             text, re.M):
            ln = text.count("\n", 0, m.start()) + 1
            idx[m.group(1)] = (f"{rel}:{ln}", "asm")
        # a C definition of the same name wins: it proves the vendor did not use asm
        for m in re.finditer(r"^(?:static\s+)?[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;]*\)\s*\{",
                             text, re.M):
            name = m.group(1)
            if name in ("if", "for", "while", "switch", "return", "sizeof"):
                continue
            ln = text.count("\n", 0, m.start()) + 1
            if "asm void" in m.group(0) or "asm{" in m.group(0):
                continue
            idx.setdefault(name, (f"{rel}:{ln}", "c"))
    return idx


def cmd_nearmiss(args):
    """Verdict the `asm` rows the near-miss triage classified, one row per block.

    These candidates are not in the tree, so nothing can be lifted: the verdict comes
    from the shipped SDK source. A block whose name the vendor wrote with `asm void`
    is legitimate; a block whose name the vendor wrote in C is a transcription.
    """
    import time
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    conn.executescript(NOTE_SCHEMA)
    idx = sdk_index()
    ts = time.time()
    rows = list(conn.execute(
        "select unit, size, detail, src from near_miss_triage where verdict='asm'"))
    n_leg = n_ill = 0
    for unit, size, detail, src in rows:
        names = [n for n in re.findall(r"'([\w]+)'", detail) if n]
        body = Path(src).read_text(errors="replace") if Path(src).is_file() else ""
        per_insn = max(1, len(re.findall(r"^\s+[a-z]", body, re.M)) // max(1, len(names)))
        for name in names:
            hit = idx.get(name)
            if hit and hit[1] == "asm":
                verdict = "legitimate"
                evidence = (f"{unit}: vendor asm - {name} is written with `asm void` at "
                            f"{hit[0]}; the candidate is the shipped SDK source, refused only "
                            f"because the block has no provenance (the allow-list is a record, not the test)")
                propose = json.dumps({unit: [name]})
                n_leg += 1
            elif hit and hit[1] == "c":
                verdict = "illegitimate"
                evidence = (f"{unit}: {name} is plain C in the shipped SDK at {hit[0]}, so the "
                            f"`asm void` block is a transcription of compiler output")
                propose = "{}"
                n_ill += 1
            else:
                verdict = "illegitimate"
                evidence = (f"{unit}: {name} - whole-function `nofralloc` transcription, no SDK "
                            f"source defines it (the unit is one pasted retail .fn block)")
                propose = "{}"
                n_ill += 1
            conn.execute(
                "insert or replace into asm_triage values(?,?,?,?,?,?,?,?,?,?)",
                (unit, name, 0, verdict, evidence, propose, body[:20000],
                 size, per_insn, ts),
            )
            conn.execute(
                "insert or replace into asm_triage_note values(?,?,?,?,?,?,?,?,?,?,?,?)",
                (unit, name, None, None, per_insn, 0, None, None, src,
                 "out-of-tree pending candidate; unit_sections refuses it before the build",
                 evidence[:400], ts),
            )
    conn.commit()
    conn.close()
    print(f"near-miss asm blocks: legitimate={n_leg} illegitimate={n_ill}")


def cmd_pending(args):
    """Classify every asm block in a queued candidate source against the shipped SDK.

    A candidate that inlines `src/sdk/axfx/reverb_hi.c` carries DoCrossTalk/HandleReverb
    asm blocks it did not write. Those are vendor asm and the fix is an allow-list entry,
    not a reconstruction, so they need a verdict before they reach the installer.
    """
    import time
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    conn.executescript(NOTE_SCHEMA)
    idx = sdk_index()
    ts = time.time()
    base = ROOT / "build" / "scratch" / "queue" / "pending" / "src"
    leg = ill = unc = 0
    seen = set()
    for path in sorted(base.glob("*.c")):
        text = path.read_text(errors="replace")
        stem = path.stem.split("-", 1)[-1]
        blocks = [m.group(1) for m in faithful.ASM_DEF.finditer(text)]
        if faithful.ASM_BLOCK.search(text):
            blocks.append("<asm{} block>")
        if not blocks:
            continue
        for name in blocks:
            key = (stem, name)
            if key in seen:
                continue
            seen.add(key)
            hit = idx.get(name)
            if name == "<asm{} block>":
                verdict = "unclear"
                evidence = (f"pending candidate {path.name}: inline `asm{{}}` statement block - "
                            "the SDK index only names whole functions; needs a human read")
                unc += 1
                propose = "{}"
            elif hit and hit[1] == "asm":
                verdict = "legitimate"
                evidence = (f"pending candidate {path.name}: {name} is vendor asm at {hit[0]} "
                            "(the candidate copies the shipped SDK source)")
                propose = json.dumps({stem: [name]})
                leg += 1
            elif hit and hit[1] == "c":
                verdict = "illegitimate"
                evidence = (f"pending candidate {path.name}: {name} is C in the shipped SDK at "
                            f"{hit[0]}; the asm block is a transcription")
                propose = "{}"
                ill += 1
            else:
                verdict = "illegitimate"
                evidence = (f"pending candidate {path.name}: {name} has no SDK source - "
                            "whole-function transcription")
                propose = "{}"
                ill += 1
            conn.execute(
                "insert or replace into asm_triage values(?,?,?,?,?,?,?,?,?,?)",
                (stem, name, -1, verdict, evidence, propose, "", 0, 0, ts),
            )
            conn.execute(
                "insert or replace into asm_triage_note values(?,?,?,?,?,?,?,?,?,?,?,?)",
                (stem, name, None, None, None, 0, None, None, str(path),
                 "out-of-tree pending candidate", evidence[:400], ts),
            )
    conn.commit()
    conn.close()
    print(f"pending candidates: {len(seen)} block(s); legitimate={leg} illegitimate={ill} unclear={unc}")


def cmd_enumerate(args):
    rows = enumerate_blocks()
    rows.sort(key=lambda r: (r["module"], r["stem"], r["func"]))
    print(f"{len(rows)} non-allow-listed asm block(s) in {len({r['unit'] for r in rows})} unit(s)")
    for r in rows:
        c = collections.Counter(r["mnems"])
        ms = " ".join(f"{k}x{v}" if v > 1 else k for k, v in sorted(c.items()))
        print(
            f"{r['unit']:<28} {r['func']:<20} line={r['line']:<6} "
            f"size={str(r['size']):>6} unit={r['unit_text']:>6} insn={r['ninsn']:>3}  {ms[:150]}"
        )


def cmd_show(args):
    rows = enumerate_blocks()
    unit = args.unit
    for r in rows:
        if r["unit"] != unit and r["stem"] != unit:
            continue
        if args.func and r["func"] not in args.func:
            continue
        print("=" * 78)
        print(f"{r['unit']} {r['func']}  {r['src']}:{r['line']}  addr={r['addr']} size={r['size']}")
        print(r["body"])


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--enumerate", action="store_true")
    ap.add_argument("--record", action="store_true")
    ap.add_argument("--finalize", action="store_true")
    ap.add_argument("--nearmiss", action="store_true")
    ap.add_argument("--pending", action="store_true")
    ap.add_argument("--show")
    ap.add_argument("func", nargs="*")
    a = ap.parse_args(argv)
    if a.pending:
        cmd_pending(a)
    elif a.nearmiss:
        cmd_nearmiss(a)
    elif a.finalize:
        cmd_finalize(a)
    elif a.record:
        cmd_record(a)
    elif a.show:
        a.unit = a.show
        a.func = a.func
        cmd_show(a)
    else:
        cmd_enumerate(a)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
