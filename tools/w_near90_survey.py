#!/usr/bin/env python3
"""Classify the residual of every probed near-miss into a lever family.

For each unit the probe kept an object; this aligns it to retail instruction by instruction
and records, per residual group: the wholesale-insertion case (a missing/extra instruction)
separately from a same-position replacement, and for replacements whether only a register,
only an immediate/offset, or the whole opcode differs.

    python3 tools/w_near90_survey.py --band a
    python3 tools/w_near90_survey.py --report
"""
from __future__ import annotations

import argparse
import difflib
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

DB = Path("/var/tmp/w_near90/work/w_near90.db")
OBJ = Path("/var/tmp/w_near90/work/obj")
SCHEMA = """
create table if not exists resid (
  module text, unit text, compiler text, flags text, pct real,
  groups int, insn_delta int, first_off int, first_r text, first_c text,
  kinds text, classes text, detail text, section_diff text,
  primary key (module, unit)
);
"""


def stream(obj: Path) -> list[str]:
    r = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "-r", "--section=.text", str(obj)])
    out = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) >= 3 and p[0].strip().endswith(":") and p[1].strip():
            try:
                bytes.fromhex(p[1].replace(" ", ""))
            except ValueError:
                continue
            out.append(p[2].strip())
        elif len(p) >= 2 and p[0].strip().endswith(":") and "R_PPC" in p[-1]:
            if out:
                out[-1] = out[-1] + "  [" + p[-1].strip().replace("R_PPC_", "") + "]"
    return out


def split(insn: str) -> tuple[str, str]:
    if " " in insn:
        a, b = insn.split(" ", 1)
        return a, b
    return insn, ""


def regs(ops: str) -> tuple[str, ...]:
    return tuple(re.findall(r"\br\d+|\bf\d+|\bcr\d", ops))


def classify(r: str, c: str) -> str:
    mr, orr = split(r)
    mc, oc = split(c)
    if "[" in r or "[" in c:          # reloc annotation: compare the symbol only
        symr = r[r.index("[") + 1:r.rindex("]")]
        symc = c[c.index("[") + 1:c.rindex("]")]
        if mr == mc and symr != symc:
            return "reloc-sym"
    if mr != mc:
        return f"opcode {mr}->{mc}"
    if regs(orr) != regs(oc):
        if regs(orr) and regs(oc) and len(regs(orr)) == len(regs(oc)):
            dr = [(a, b) for a, b in zip(regs(orr), regs(oc)) if a != b]
            if dr and all(a.startswith("f") for a, _ in dr):
                return "fpr-home"
            if dr and all(a.startswith("r") for a, _ in dr):
                return "gpr-home"
            return "register"
        return "operand-shape"
    return "immediate"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--band", default="a")
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args(argv)
    c = sqlite3.connect(DB)
    c.executescript(SCHEMA)
    if a.report:
        for row in c.execute(
                "select kind, count(*), sum(bytes) from (select r.classes kind, p.bytes from resid r"
                " join pool p on p.module=r.module and p.unit=r.unit) group by 1"
                " order by 2 desc"):
            print(row)
        return 0
    rows = list(c.execute(
        "select module, unit, compiler, flags, max(pct) from probe where built=1"
        " group by module, unit"))
    done = 0
    for module, unit, comp, flags, pct in rows:
        tag = "-".join(flags.split()).replace("/", "_").replace(",", "_")
        obj = OBJ / f"{module}__{unit}__{comp.replace('/', '_')}__{tag}.o"
        if not obj.is_file():
            # fall back to any variant kept for this unit
            cands = sorted(OBJ.glob(f"{module}__{unit}__*.o"))
            if not cands:
                continue
            obj = cands[0]
        retail = M.unit_paths(module, unit)["retail"]
        try:
            sa, sr = stream(obj), stream(retail)
        except Exception:  # noqa: BLE001
            continue
        ca, ra = M.section_bytes(obj), M.section_bytes(retail)
        sec = ",".join(f"{k}:{len(ca.get(k) or b'')}/{len(ra.get(k) or b'')}"
                       for k in sorted(set(ca) | set(ra)) if ca.get(k) != ra.get(k))
        sm = difflib.SequenceMatcher(None, sr, sa, autojunk=False)
        groups = []
        kernels = []
        for t, i1, i2, j1, j2 in sm.get_opcodes():
            if t == "equal":
                continue
            g = {"tag": t, "off": i1 * 4, "r": sr[i1:i2], "c": sa[j1:j2]}
            groups.append(g)
            if t == "replace" and (i2 - i1) == (j2 - j1):
                for x, y in zip(sr[i1:i2], sa[j1:j2]):
                    kernels.append(classify(x, y))
            else:
                kernels.append("insert" if t == "insert" else
                               "delete" if t == "delete" else "replace-block")
        first = groups[0] if groups else {}
        first_off = first.get("off", -1)
        kinds = ",".join(sorted({k.split(" ")[0] for k in kernels}))
        classes = max(set(kernels), key=kernels.count) if kernels else "equal"
        c.execute("insert or replace into resid values (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                  (module, unit, comp, flags, pct, len(groups),
                   len(sa) - len(sr), first_off,
                   (first.get("r") or [""])[0], (first.get("c") or [""])[0],
                   kinds, classes, json.dumps(groups[:12]), sec))
        done += 1
    c.commit()
    print(f"classified {done} units")
    for row in c.execute("select classes, count(*) from resid group by 1 order by 2 desc"):
        print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
