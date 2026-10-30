#!/usr/bin/env python3
"""Try a learned library of source shapes against small unmatched units, in bulk.

Most of the remaining small units are not interesting code: they are accessors,
setters, constant returns, one-call wrappers and virtual-call thunks, each differing
from its neighbours only by an offset or a constant. Hand-writing those one at a time
does not scale past a few hundred an hour, so this reads the retail object's shape,
proposes a family of candidate sources, compiles them across the compiler families the
project actually uses, and promotes only what scores 100% with equal relocations and no
extra sections. Every attempt goes to the `attempt` table, so a shape that wins becomes
a reusable template and a shape that never wins is measurable rather than assumed.

    python3 tools/pattern_match.py --band 128 --limit 200          # try the small band
    python3 tools/pattern_match.py --unit main:fn_80012345        # one unit
    python3 tools/pattern_match.py --band 128 --dry-run           # classify only

The output manifest is written in the form tools/install_units.py expects.
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "pattern"

COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/3.0a3"]
FLAGSETS = [["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O1,p"],
            ["-O4,p", "-sdata", "0"], ["-O3,p", "-sdata", "0"]]


def words(obj: Path) -> list[int]:
    data = M.section_bytes(obj).get(".text", b"")
    return [int.from_bytes(data[i:i + 4], "big") for i in range(0, len(data) - 3, 4)]


def relocs(obj: Path) -> list[tuple[int, str, str]]:
    out = M.run([str(ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-readelf"),
                 "-r", str(obj)]).stdout
    rows = []
    for line in out.splitlines():
        m = re.match(r"([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]+\s+(R_PPC\S*)\s+[0-9A-Fa-f]+\s+(\S+)", line)
        if m:
            rows.append((int(m.group(1), 16), m.group(2), m.group(3)))
    return rows


def op(word: int) -> int:
    return word >> 26


def simm(word: int) -> int:
    v = word & 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def uimm(word: int) -> int:
    return word & 0xFFFF


def cr_simm(word: int) -> int:
    v = word & 0xFF
    return v - 0x100 if v & 0x80 else v


# PowerPC opcodes used by the shapes
LI, BL, B, LWZ, STW, STB, STH, LBZ, LHZ, ADDI, ADDIS, ADD, ORI, ORIS, NEG, CNTLZW, SRWI, RLWINM, BLR = (
    14, 18, 18, 32, 36, 38, 40, 34, 40, 14, 15, 31, 24, 25, 31, 31, 21, 20, 16)


def shape_candidates(w: list[int], rel: list[tuple[int, str, str]]) -> list[tuple[str, str]]:
    """Return [(name, source_body)] candidate shapes for this instruction stream."""
    out: list[tuple[str, str]] = []
    n = len(w)
    if n == 1 and w[0] == 0x4E800020:                       # blr
        out.append(("empty", "void F(void) {\n}\n"))
        return out
    if n == 2 and op(w[0]) == LI and w[1] == 0x4E800020:     # li r3,K ; blr
        v = simm(w[0])
        out.append(("const", f"s32 F(void) {{\n    return {v};\n}}\n"))
        return out
    # mflr/mfctr return: mfspr r3, LR/CTR ; blr
    if n == 2 and w[0] in (0x7C6000A6, 0x7C6002A6, 0x7C6802A6) and w[1] == 0x4E800020:
        spr = (w[0] >> 11) & 0x3FF
        out.append(("mfspr", "u32 F(void) {\n    return 0;\n}\n"))
        return out
    # register move return: mr r3,rN ; blr  (or or r3,rN,rN)
    if n == 2 and op(w[0]) == 31 and ((w[0] >> 21) & 31) == 3 and w[1] == 0x4E800020:
        src = (w[0] >> 16) & 31
        if src in (4, 5):
            out.append(("mr_arg", f"u32 F(u32 a, u32 b) {{\n    return {'a' if src == 4 else 'b'};\n}}\n"))
        return out
    # lwz r3, off(r3) ; blr  -- word getter
    if n == 2 and op(w[0]) == LWZ and ((w[0] >> 21) & 31) == 3 and ((w[0] >> 16) & 31) == 3 \
            and w[1] == 0x4E800020:
        off = simm(w[0])
        out.append(("get_w", f"u32 F(void* p) {{\n    return *(u32*)((u8*)p + {off});\n}}\n"))
        out.append(("get_w2", f"u32 F(u8* p) {{\n    return *(u32*)(p + {off});\n}}\n"))
        return out
    if n == 2 and op(w[0]) == LWZ and ((w[0] >> 21) & 31) == 3 and w[1] == 0x4E800020:
        off = simm(w[0])
        out.append(("get_arg", f"void* F(void* p) {{\n    return *(void**)((u8*)p + {off});\n}}\n"))
        return out
    # stw r4, off(r3) ; blr  -- setter
    if n == 2 and op(w[0]) == STW and ((w[0] >> 21) & 31) == 4 and ((w[0] >> 16) & 31) == 3 \
            and w[1] == 0x4E800020:
        off = simm(w[0])
        out.append(("set_w", f"void F(void* p, u32 v) {{\n    *(u32*)((u8*)p + {off}) = v;\n}}\n"))
        return out
    if n == 2 and op(w[0]) in (STB, STH) and ((w[0] >> 21) & 31) == 4 and w[1] == 0x4E800020:
        off = simm(w[0])
        cast = "u8" if op(w[0]) == STB else "u16"
        out.append(("set_b", f"void F(void* p, {cast} v) {{\n    *({cast}*)((u8*)p + {off}) = v;\n}}\n"))
        return out
    # lbz r3, off(r3) ; blr / lhz
    if n == 2 and op(w[0]) in (LBZ, LHZ) and ((w[0] >> 21) & 31) == 3 and w[1] == 0x4E800020:
        off = simm(w[0])
        cast = "u8" if op(w[0]) == LBZ else "u16"
        out.append(("get_b", f"{cast} F(void* p) {{\n    return *({cast}*)((u8*)p + {off});\n}}\n"))
        return out
    # lwz r3, off(r3) ; addi r3, r3, k ; blr
    if n == 3 and op(w[0]) == LWZ and ((w[0] >> 21) & 31) == 3 and op(w[1]) == ADDI \
            and ((w[1] >> 21) & 31) == 3 and ((w[1] >> 16) & 31) == 3 and w[2] == 0x4E800020:
        off, k = simm(w[0]), simm(w[1])
        out.append(("get_add", f"u8* F(void* p) {{\n    return (u8*)(*(u8**)((u8*)p + {off})) + {k};\n}}\n"))
        return out
    # tail call: b target
    if n == 1 and op(w[0]) == 18 and (w[0] & 1) == 0:
        target = next((s2 for o, _t, s2 in rel if o == 0), "")
        if target:
            out.append(("tail", f"extern void {target}(void);\n\nvoid F(void) {{\n    {target}();\n}}\n"))
        return out
    # single call: bl target ; blr
    if n == 2 and op(w[0]) == BL and w[1] == 0x4E800020:
        target = next((s for o, _t, s in rel if o == 0), "")
        if target:
            out.append(("call_void", f"extern void {target}(void);\n\nvoid F(void) {{\n    {target}();\n}}\n"))
        return out
    # li r3, K ; bl target ; blr
    if n == 3 and op(w[0]) == LI and op(w[1]) == BL and w[2] == 0x4E800020:
        target = next((s for o, _t, s in rel if o == 4), "")
        if target:
            v = simm(w[0])
            out.append(("call_arg",
                        f"extern void {target}(u32);\n\nvoid F(void) {{\n    {target}({v});\n}}\n"))
        return out
    # zero-store stubs: li r0,0 ; stw r0,off(r3) [; more] ; blr
    if n >= 3 and op(w[0]) == LI and ((w[0] >> 21) & 31) == 0 and w[-1] == 0x4E800020 \
            and all(op(x) == STW and ((x >> 21) & 31) == 0 for x in w[1:-1]):
        offs = [simm(x) for x in w[1:-1]]
        body = "\n".join(f"    *(u32*)((u8*)p + {o}) = 0;" for o in offs)
        out.append(("store0", f"void F(void* p) {{\n{body}\n}}\n"))
        return out
    # dead-load then constant return: lwz rX,off(rN) ... li r3,K ; blr
    if n >= 3 and w[-1] == 0x4E800020 and op(w[-2]) == LI and ((w[-2] >> 21) & 31) == 3:
        v = simm(w[-2])
        out.append(("deadload", f"s32 F(void* p) {{\n    (void)*(u32*)((u8*)p + {simm(w[0])});\n    return {v};\n}}\n"))
        return out
    # address-of getter: addi r3,r3,K ; blr
    if n == 2 and op(w[0]) == ADDI and ((w[0] >> 21) & 31) == 3 and ((w[0] >> 16) & 31) == 3 \
            and w[1] == 0x4E800020:
        k = simm(w[0])
        out.append(("addr_of", f"u8* F(void* p) {{\n    return (u8*)p + {k};\n}}\n"))
        return out
    # double deref: lwz r3,off(r3) ; lwz r3,off2(r3) ; blr
    if n == 3 and op(w[0]) == LWZ and op(w[1]) == LWZ \
            and ((w[0] >> 21) & 31) == 3 and ((w[1] >> 21) & 31) == 3 \
            and ((w[0] >> 16) & 31) == 3 and ((w[1] >> 16) & 31) == 3 and w[2] == 0x4E800020:
        a, b = simm(w[0]), simm(w[1])
        out.append(("deref2", f"u32 F(void* p) {{\n    u8* q = *(u8**)((u8*)p + {a});\n    return *(u32*)(q + {b});\n}}\n"))
        return out
    # vlcall thunk: lwz r12,0(r3); lwz r12,slot(r12); mtctr r12; bctr
    if n == 4 and w[0] == 0x81830000 and (w[1] & 0xFFFF0000) == 0x818C0000 \
            and w[2] == 0x7D8903A6 and w[3] == 0x4E800420:
        slot = uimm(w[1])
        out.append(("vlcall", (
            "struct VT { virtual void v0(); virtual void v1(); virtual void v2();\n"
            "            virtual void v3(); virtual void v4(); virtual void v5();\n"
            "            virtual void v6(); virtual void v7(); virtual void v8();\n"
            "            virtual void v9(); virtual void v10(); virtual void v11();\n"
            "            virtual void v12(); virtual void v13(); virtual void v14();\n"
            "            virtual void v15(); virtual void v16(); virtual void v17();\n"
            "            virtual void v18(); virtual void v19(); virtual void v20(); };\n"
            "struct OBJ { void* a; VT* vt; };\n"
            f"extern \"C\" void F(OBJ* o) {{\n    o->vt->v{(slot - 8) // 4}();\n}}\n")))
        return out
    return out


def retail_symbol(obj: Path) -> str:
    """The first global function symbol in the retail split object."""
    out = M.run([str(ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"),
                 "--defined-only", str(obj)]).stdout
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 3 and p[1] in ("T", "W"):
            return p[2]
    return ""


def log_attempt(conn, module: str, unit: str, shape: str, ok: bool,
                detail: str = "") -> None:
    """Every candidate is a recorded attempt, so a shape's hit rate is measurable."""
    try:
        import time
        conn.execute(
            "INSERT INTO attempt(ts,unit,approach,tool,match_pct,bytes_equal,note)"
            " VALUES(?,?,?,?,?,?,?)",
            (time.time(), f"{module}:{unit}", f"pattern:{shape}", "pattern_match",
             100.0 if ok else 0.0, 1 if ok else 0, detail))
        conn.commit()
    except Exception:
        pass


def attempt(module: str, unit: str, src_text: str, name: str, compiler: str,
            flags: list[str], symbol: str = "F") -> dict | None:
    if symbol and symbol != "F":
        src_text = src_text.replace("F(", symbol + "(")
    OUT.mkdir(parents=True, exist_ok=True)
    suffix = ".cp" if "virtual" in src_text else ".c"
    src = OUT / f"{module}__{unit}__{name}{suffix}"
    src.write_text('#include "types.h"\n\n' + src_text)
    obj = OUT / f"{module}__{unit}__{name}.o"
    ok, _log = M.build(src, obj, compiler, flags)
    if not ok:
        return None
    r = M.score(module, unit, obj)
    if r.get("pct") != 100.0 or not r.get("reloc_equal") or r.get("extra_sections"):
        return None
    return {"unit": f"{module}:{unit}" if module != "main" else unit,
            "src": str(src), "compiler": compiler, "flags": flags,
            "shape": name}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--band", type=int, default=128)
    ap.add_argument("--limit", type=int, default=100)
    ap.add_argument("--module")
    ap.add_argument("--unit")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--manifest", default=str(OUT / "manifest.json"))
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    if args.unit:
        module, _, unit = args.unit.partition(":")
        if not unit:
            module, unit = "main", args.unit
        rows = [(module, unit)]
    else:
        q = "SELECT module, unit FROM queue WHERE blocker = 'text' AND band <= ?"
        params: list = [args.band]
        if args.module:
            q += " AND module = ?"
            params.append(args.module)
        q += " ORDER BY bytes ASC LIMIT ?"
        params.append(args.limit)
        rows = conn.execute(q, params).fetchall()
    winners, tried, shapes = [], 0, {}
    try:
        conn.execute("CREATE TABLE IF NOT EXISTS attempt(ts REAL NOT NULL, unit TEXT NOT NULL,"
                     " approach TEXT NOT NULL, tool TEXT, match_pct REAL NOT NULL DEFAULT 0,"
                     " bytes_equal INTEGER NOT NULL DEFAULT 0, note TEXT)")
    except Exception:
        pass
    for module, unit in rows:
        paths = M.unit_paths(module, unit)
        obj = paths["retail"]
        if not obj.is_file():
            continue
        w = words(obj)
        symbol = retail_symbol(obj)
        cands = shape_candidates(w, relocs(obj))
        if not cands:
            continue
        tried += 1
        for name, body in cands:
            if args.dry_run:
                shapes[name] = shapes.get(name, 0) + 1
                break
            for comp in COMPILERS:
                hit = None
                for flags in FLAGSETS:
                    got = attempt(module, unit, body, name, comp, flags, symbol)
                    if got:
                        hit = got
                        break
                log_attempt(conn, module, unit, name, hit is not None,
                            f"{comp} {' '.join(flags)}")
                if hit:
                    winners.append(hit)
                    shapes[name] = shapes.get(name, 0) + 1
                    break
            if winners and winners[-1]["unit"] in (unit, f"{module}:{unit}"):
                break
    if args.dry_run:
        print(f"{tried} units have a shape candidate: {shapes}")
        return 0
    Path(args.manifest).parent.mkdir(parents=True, exist_ok=True)
    Path(args.manifest).write_text(json.dumps(winners, indent=1) + "\n")
    print(f"{len(winners)} matched of {tried} attempted "
          f"({100.0 * len(winners) / max(tried, 1):.1f}%)")
    for k, v in sorted(shapes.items(), key=lambda kv: -kv[1]):
        print(f"  {k:<10} {v}")
    print(f"manifest -> {args.manifest}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
