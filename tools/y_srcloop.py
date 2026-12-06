#!/usr/bin/env python3
"""Local compile + disassemble + word-diff loop for one hand-authored unit body.

Fast feedback for a lane: compiles a single .c/.cp with the unit's registered
cflags, disassembles it with the project dtk, and word-diffs the .text stream
against the retail split assembly. No tree build, no install.

Usage:
  python3 tools/y_srcloop.py --src scratch/work/.../v3.c [--compiler GC/2.6]
                             [--flags "-O4,p -Cpp_exceptions on"] [-n 60]
                             [--unit auto_fn_8011AAB4_text]
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WIBO = os.path.join(ROOT, "tools", "wibo_private.sh")
DTK = os.path.join(ROOT, "build", "tools", "bin", "dtk")
ASM_DIR = os.path.join(ROOT, "scratch", "work", "w2_laneC", "g4", "mine", "asm")

INCLUDES = [
    "include", "include/libc", "src", "src/sdk", "src/sdk/gx",
    "build/GF7E01/include", "src/sdk/G2D", "src/sdk/ai", "src/sdk/am",
    "src/sdk/amcnotstub", "src/sdk/amcstubs", "src/sdk/ar", "src/sdk/ax",
    "src/sdk/axart", "src/sdk/axfx", "src/sdk/base", "src/sdk/card",
    "src/sdk/db", "src/sdk/demo", "src/sdk/dsp", "src/sdk/dtk", "src/sdk/dvd",
    "src/sdk/exi", "src/sdk/fileCache", "src/sdk/gd", "src/sdk/hio",
    "src/sdk/mcc", "src/sdk/mix", "src/sdk/mtx", "src/sdk/odemustubs",
    "src/sdk/odenotstub", "src/sdk/os", "src/sdk/pad", "src/sdk/perf",
    "src/sdk/seq", "src/sdk/si", "src/sdk/sp", "src/sdk/support", "src/sdk/syn",
    "src/sdk/texPalette", "src/sdk/vi",
]

BASE_CFLAGS = ["-nodefaults", "-proc", "gekko", "-align", "powerpc",
               "-enum", "int", "-fp", "hardware", "-O4,p", "-inline", "auto",
               "-pragma", "cats off", "-pragma", "warn_notinlined off",
               "-maxerrors", "1", "-nosyspath", "-RTTI", "off",
               "-fp_contract", "on", "-str", "reuse", "-multibyte",
               "-use_lmw_stmw", "on", "-DNDEBUG=1"]


def retail_words(unit):
    path = os.path.join(ASM_DIR, unit + ".s")
    if not os.path.exists(path):
        alt = os.path.join(ASM_DIR, unit.replace("_text", "") + ".s")
        if os.path.exists(alt):
            path = alt
        else:
            sys.exit("no retail asm for " + unit)
    words = []
    with open(path) as fh:
        for line in fh:
            m = re.match(r"/\* [0-9A-Fa-f]{8} [0-9A-Fa-f]{8}\s+[0-9A-Fa-f ]+\*/\s*(\S+)\s*(.*)$", line)
            if m:
                op = m.group(1)
                rest = m.group(2).strip()
                rest = rest.split("#")[0].strip()
                words.append((op, rest))
    return words


def norm(op, rest):
    rest = rest.replace(" ", "")
    rest = re.sub(r"@[a-z0-9_]+", "@R", rest)
    return op + " " + rest


TEXT_BASE = 0x8011AAB4


def mask(op, rest):
    """Canonical form with register numbers erased and branch targets as word indices."""
    r = rest.replace(" ", "")
    r = re.sub(r"@[a-z0-9_]+", "@R", r)

    def sub_reg(m):
        return "rX"

    # erase register operands (r0..r31) but keep the mnemonic's non-register operands
    r = re.sub(r"\br(\d+)\b", "rX", r)
    r = re.sub(r"\bf(\d+)\b", "fX", r)

    def repl_branch(m):
        lab = m.group(1)
        mm = re.match(r"([0-9A-Fa-f]+)$", lab)
        if mm:
            v = int(mm.group(1), 16)
            if v > 0x80000000:
                v -= TEXT_BASE
            return "B%d" % (v // 4)
        return lab

    r = re.sub(r"\.L_([0-9A-Fa-f]+)", lambda m: repl_branch(m), r)
    return op + " " + r


def objdump_words(obj, tmpdir):
    out = os.path.join(tmpdir, "cand.s")
    r = subprocess.run([DTK, "elf", "disasm", obj, out],
                       cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        sys.exit("dtk disasm failed: " + r.stderr[-2000:])
    with open(out) as fh:
        text = fh.read()
    words = []
    for line in text.splitlines():
        m = re.match(r"\s*/\*[^*]*\*/\s*(\S+)\s*(.*)$", line)
        if m:
            rest = m.group(2).split("#")[0].strip()
            words.append((m.group(1), rest))
    return words


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", required=True)
    ap.add_argument("--unit", default="auto_fn_8011AAB4_text")
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="")
    ap.add_argument("-n", type=int, default=40)
    ap.add_argument("--all", action="store_true")
    args = ap.parse_args()

    cc = os.path.join(ROOT, "build", "tools", "compilers", args.compiler,
                      "mwcceppc.exe")
    if not os.path.exists(cc):
        sys.exit("no compiler at " + cc)
    cflags = list(BASE_CFLAGS)
    if args.flags:
        cflags = cflags + args.flags.split()
    for inc in INCLUDES:
        cflags += ["-i", os.path.join(ROOT, inc)]

    tmpdir = args.src + ".d"
    os.makedirs(tmpdir, exist_ok=True)
    obj = os.path.join(tmpdir, os.path.basename(args.src) + ".o")
    cmd = [WIBO, cc] + cflags + ["-c", os.path.abspath(args.src), "-o", obj]
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0 or not os.path.exists(obj):
        print("COMPILE FAILED", r.returncode)
        print(r.stdout[-4000:])
        print(r.stderr[-4000:])
        sys.exit(1)

    retail = retail_words(args.unit)
    cand = objdump_words(obj, tmpdir)
    n = min(len(retail), len(cand))
    same = sum(1 for i in range(n) if norm(*retail[i]) == norm(*cand[i]))
    print("retail=%d cand=%d same_pos=%d (%.2f%%)" % (len(retail), len(cand),
                                                     same, 100.0 * same / max(len(retail), 1)))
    import difflib
    sm = difflib.SequenceMatcher(None, [mask(*w) for w in retail],
                                 [mask(*w) for w in cand], autojunk=False)
    mlcs = sum(bl.size for bl in sm.get_matching_blocks())
    sm2 = difflib.SequenceMatcher(None, [norm(*w) for w in retail],
                                  [norm(*w) for w in cand], autojunk=False)
    flcs = sum(bl.size for bl in sm2.get_matching_blocks())
    print("maskedLCS=%d/%d (%.2f%%)  fullLCS=%d (%.2f%%)" %
          (mlcs, len(retail), 100.0 * mlcs / max(len(retail), 1), flcs,
           100.0 * flcs / max(len(retail), 1)))
    limit = len(retail) if args.all else args.n
    shown = 0
    for i in range(n):
        a, b = retail[i], cand[i]
        if norm(*a) == norm(*b):
            continue
        if shown >= limit:
            break
        shown += 1
        tag = "M" if mask(*a) != mask(*b) else " "
        print("w%03X %s R %-10s %-28s | C %-10s %s" %
              (i, tag, a[0], a[1], b[0], b[1]))
    if len(cand) != len(retail):
        print("size delta %+d words" % (len(cand) - len(retail)))


if __name__ == "__main__":
    main()
