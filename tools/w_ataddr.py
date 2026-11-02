#!/usr/bin/env python3
"""Wave w_ataddr: SDK hardware-register spelling for the unmatched hardware units.

A hardware poke written as a literal cast
    *(volatile u32 *)0xCC006800 = 0;
compiles to `li; lis; stw` on every installed compiler, but retail has
`lis; li; stw`: the base symbol is materialised first and the offset is folded
into the store. Declaring the block the SDK way
    #define AT_ADDRESS(addr) : (addr)
    volatile u32 __EXIRegs[0x40] AT_ADDRESS(0xCC006800);
    __EXIRegs[0xA] = 0;
emits the base `lis` first, folds the offset into the store, and needs no
relocation - exactly retail.

This tool is the whole lane: census, rewrite, compiler sweep, manifest.

    python3 tools/w_ataddr.py census
    python3 tools/w_ataddr.py rewrite <unit> [--src <candidate>] [--out <dir>]
    python3 tools/w_ataddr.py score   <unit> <src> [--compiler X] [--flag ...]
    python3 tools/w_ataddr.py sweep   <unit> <src> [--fast]
    python3 tools/w_ataddr.py manifest <out.json>
    python3 tools/w_ataddr.py report

Read-only with respect to src/ and config/: candidates are written under the
wave's own exchange directory and promoted only through integrate.py.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = Path("/var/tmp/w_ataddr")

import match as M  # noqa: E402

# --------------------------------------------------------------------------- blocks
# (base, sdk name, element C type, element size). A hardware address belongs to the
# last block at or below it; every block shares the 0xCC00 high half, which is why any
# of them reproduces retail's `lis rX, 0xcc00`.
BLOCKS = [
    (0xCC002000, "__VIRegs", "unsigned short", 2),
    (0xCC003000, "__PIRegs", "unsigned int", 4),
    (0xCC004000, "__MEMRegs", "unsigned short", 2),
    (0xCC005000, "__DSPRegs", "unsigned short", 2),
    (0xCC006000, "__DIRegs", "unsigned int", 4),
    (0xCC006400, "__SIRegs", "unsigned int", 4),
    (0xCC006800, "__EXIRegs", "unsigned int", 4),
    (0xCC006C00, "__AIRegs", "unsigned int", 4),
    (0xCC008000, "__GXFifo", "unsigned char", 1),
]

# The GX write-gather pipe is addressed two ways in retail, and the unit's own asm
# says which: `lis 0xcc00; stw 0x8000` writes through 0xCC008000, `lis 0xcc01;
# stw -0x8000` writes through the 0xCC010000 alias. Same store, different base
# materialisation, so the declaration has to match the unit.
GX_BASE = {"cc00": 0xCC008000, "cc01": 0xCC010000}

TYPE_SIZE = {"u8": 1, "s8": 1, "char": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4,
             "int": 4, "unsigned": 4, "f32": 4, "u64": 8, "s64": 8, "f64": 8}


def block_for(addr: int, gx_base: int = 0xCC008000):
    pick = None
    for base, name, ctype, size in BLOCKS:
        if name == "__GXFifo":
            if 0xCC008000 <= addr < 0xCC00A000:
                pick = (gx_base, name, ctype, size)
            continue
        if addr >= base:
            pick = (base, name, ctype, size)
    return pick


def type_size(ty: str) -> int:
    ty = ty.strip()
    if "*" in ty or ty in ("void", "void *"):
        return 4
    return TYPE_SIZE.get(ty, 4)


def _idx(delta: int, esize: int) -> str:
    n = delta // esize
    return f"-{abs(n):#x}" if n < 0 else f"{n:#x}"


def emit_access(addr: int, ty: str, gx_base: int = 0xCC008000) -> str:
    """The SDK spelling of a read/write at `addr` of C type `ty`."""
    blk = block_for(addr, gx_base)
    if blk is None:
        return f"*(volatile {ty} *){addr:#010X}"
    base, name, ctype, esize = blk
    delta = addr - base
    tsz = type_size(ty)
    if name == "__GXFifo":
        # The pipe is a union in the SDK; a u8 store and a u32 store are both direct.
        if tsz == esize:
            return f"{name}[{_idx(delta, esize)}]"
        return f"*(volatile {ty} *)({name} + {_idx(delta, 1)})"
    if tsz == esize and delta % esize == 0:
        return f"{name}[{_idx(delta, esize)}]"
    if tsz == 1 and delta >= 0:
        return f"{name}[{delta:#x}]" if esize == 1 else f"*(u8 *)((u8 *){name} + {delta:#x})"
    return f"*(volatile {ty} *)((u8 *){name} + {delta:#x})"


# --------------------------------------------------------------------------- census
HW_LIS = re.compile(r"lis\s+r\d+,\s*0x(cc00|cc01)\b", re.I)
HW_WINDOW = (0xCC00, 0xCC01, 0xCD00)
SCHEMA = """
CREATE TABLE IF NOT EXISTS w_ataddr (
    module TEXT NOT NULL, unit TEXT NOT NULL, bytes INTEGER, status TEXT,
    hsites INTEGER, hw_blocks TEXT, best_src TEXT, best_pct REAL, words_off INTEGER,
    wall TEXT, has_src INTEGER, rewritten INTEGER, PRIMARY KEY (module, unit));
CREATE TABLE IF NOT EXISTS w_ataddr_score (
    ts REAL, module TEXT, unit TEXT, src TEXT, variant TEXT, compiler TEXT,
    flags TEXT, pct REAL, ok INTEGER, reloc_ok INTEGER, extra TEXT, first_diff INTEGER,
    retail_bytes INTEGER, cand_bytes INTEGER, sections TEXT, PRIMARY KEY (module, unit, src, variant, compiler));
"""


def conn():
    c = sqlite3.connect(DB)
    c.executescript(SCHEMA)
    c.execute("PRAGMA busy_timeout=120000")
    return c


def census() -> dict:
    c = conn()
    units = {(m, n): (s, b) for m, n, s, b in
             c.execute("SELECT module,name,status,text_size FROM unit") if s != "matched"}
    atlas = {}
    for row in c.execute("SELECT module,unit,wall,best_pct,best_src,words_off FROM wall_atlas_unit"):
        m, u, wall, pct, src, wo = row
        atlas[(m, u)] = (wall, pct, src, wo)
    out = []
    for (m, u), (status, size) in units.items():
        base = ROOT / "build" / "GF7E01" / ("asm" if m == "main" else f"{m}/asm")
        path = base / f"{u}.s"
        if not path.is_file():
            continue
        text = path.read_text(errors="replace")
        obj = ROOT / "build" / "GF7E01" / ("obj" if m == "main" else f"{m}/obj") / f"{u}.o"
        hits = []
        if obj.is_file():
            blob = obj.read_bytes()
            for i in range(0, len(blob) - 3, 4):
                w = int.from_bytes(blob[i:i + 4], "big")
                if (w >> 26) == 15 and ((w >> 16) & 0x1F) == 0 and (w & 0xFFFF) in HW_WINDOW:
                    hits.append(f"{w & 0xFFFF:04x}")
        else:
            hits = HW_LIS.findall(text)
        if not hits:
            continue
        wall, pct, src, wo = atlas.get((m, u), (None, None, None, None))
        src_blocks = set()
        gx = 0xCC010000 if "cc01" in hits else 0xCC008000
        if src and Path(src).is_file():
            for a in HW_ADDR.findall(Path(src).read_text(errors="replace")):
                b = block_for(int(a, 16), gx)
                if b:
                    src_blocks.add(b[1])
        blocks = sorted(src_blocks) or ["?"]
        has = bool(src and Path(src).is_file())
        out.append((m, u, size, status, len(hits), ",".join(blocks), src, pct, wo, wall,
                    1 if has else 0))
    c.executemany(
        "INSERT OR REPLACE INTO w_ataddr(module,unit,bytes,status,hsites,hw_blocks,best_src,"
        "best_pct,words_off,wall,has_src,rewritten) VALUES (?,?,?,?,?,?,?,?,?,?,?,0)", out)
    c.commit()
    return {"units": len(out), "with_src": sum(o[10] for o in out),
            "bytes": sum(o[2] or 0 for o in out),
            "by_module": dict((m, sum(1 for o in out if o[0] == m))
                              for m in sorted({o[0] for o in out})),
            "by_wall": dict((w, sum(1 for o in out if o[9] == w))
                            for w in sorted({o[9] for o in out}, key=str))}


# --------------------------------------------------------------------------- rewrite
M2C_FIELD = re.compile(
    r"M2C_FIELD\(\s*(?P<base>[^,]+?)\s*,\s*(?P<ty>[A-Za-z_]\w*)\s*\*\s*,\s*(?P<off>0x[0-9A-Fa-f]+|\d+)\s*\)")
LITERAL = re.compile(
    r"\*\s*\(\s*(?:volatile\s+)?(?P<ty>(?:u|s)(?:8|16|32|64)|void\s*\*|void|[A-Za-z_]\w*)"
    r"\s*\*\s*\)\s*(?P<addr>0x[0-9A-Fa-f]{8})")
BASEPTR = re.compile(
    r"\(\s*(?P<ty>[A-Za-z_]\w*)\s*\*\s*\)\s*(?P<addr>0x[0-9A-Fa-f]{8})(?:\s*\+\s*(?P<off>0x[0-9A-Fa-f]+|\d+))?")
HW_ADDR = re.compile(r"0x(?:CC00|CC01|CC08)[0-9A-Fa-f]{4}")


def _num(tok: str) -> int:
    return int(tok, 0)


def _scaled_offset(base_addr: int, off: int, ty: str) -> int:
    """Byte address of `(T *)base + off`, but only when the result is a hardware block.

    m2c emits the block base as a byte offset in some candidates and as a scaled
    pointer in others; trusting C scaling on `(u16 *)0xCC000000 + 0x5000` lands at
    0xCC00A000, which is not a register block. The block table decides.
    """
    scaled = base_addr + off * type_size(ty)
    if block_for(scaled) and (scaled - block_for(scaled)[0]) < 0x4000:
        return scaled
    return base_addr + off


def rewrite_text(text: str, unit: str, gx_base: int = 0xCC008000) -> tuple[str, list[str]]:
    """Replace literal hardware casts with the SDK AT_ADDRESS spelling."""
    text_before = text
    used: dict[str, str] = {}

    def note(addr: int, ty: str) -> bool:
        blk = block_for(addr, gx_base)
        if blk is None or not (0xCC000000 <= addr < 0xCC010000):
            return False
        used[blk[1]] = f"{blk[2]} {blk[1]}[] AT_ADDRESS({blk[0]:#010X});"
        return True

    # M2C_FIELD(base, T *, off) -> access at base+off
    def field(m):
        base = m.group("base").strip()
        ty = m.group("ty")
        off = _num(m.group("off"))
        bm = BASEPTR.fullmatch(base) or BASEPTR.search(base)
        if bm:
            addr = _num(bm.group("addr"))
            if bm.group("off"):
                addr = _scaled_offset(addr, _num(bm.group("off")), bm.group("ty"))
            addr += off
        elif HW_ADDR.fullmatch(base):
            addr = _num(base) + off
        else:
            return m.group(0)
        if not note(addr, ty):
            return m.group(0)
        return emit_access(addr, ty, gx_base)

    text = M2C_FIELD.sub(field, text)

    def literal(m):
        ty, addr = m.group("ty"), _num(m.group("addr"))
        if not note(addr, ty.replace("void *", "u32").replace("void", "u32")):
            return m.group(0)
        return emit_access(addr, ty.replace("void *", "u32").replace("void", "u32"), gx_base)

    text = LITERAL.sub(literal, text)

    # A bare `(T *)0xCC00NNNN` used as a base register value.
    def baseptr(m):
        ty, addr = m.group("ty"), _num(m.group("addr"))
        off = _num(m.group("off")) if m.group("off") else 0
        if off:
            addr = _scaled_offset(addr, off, ty)
        if not [b for b in BLOCKS if b[0] <= addr < 0xCC020000]:
            return m.group(0)
        blk = block_for(addr, gx_base)
        if blk is None:
            return m.group(0)
        used[blk[1]] = f"{blk[2]} {blk[1]}[] AT_ADDRESS({blk[0]:#010X});"
        return f"({ty} *){blk[1]}" if addr == blk[0] else f"({ty} *)((u8 *){blk[1]} + {addr - blk[0]:#x})"

    text = BASEPTR.sub(baseptr, text)

    if not used:
        return text, []
    prelude = ["#define AT_ADDRESS(addr) : (addr)"]
    for name in sorted(used):
        # A source that already declares the array (an SDK-style body) keeps its own.
        if re.search(rf"\b{re.escape(name)}\s*\[", text_before):
            continue
        prelude.append("volatile " + used[name])
    if len(prelude) == 1 and "#define AT_ADDRESS" in text:
        return text, sorted(used)
    block = "\n".join(prelude) + "\n"
    lines = text.splitlines()
    pos = 0
    for i, line in enumerate(lines):
        if line.startswith(("#include", "#define")):
            pos = i + 1
        elif line.strip() and not line.lstrip().startswith("/*"):
            break
    lines.insert(pos, block)
    return "\n".join(lines), sorted(used)


def cmd_rewrite(args) -> dict:
    c = conn()
    row = c.execute("SELECT best_src FROM w_ataddr WHERE module=? AND unit=?",
                    (args.module, args.unit)).fetchone()
    src = Path(args.src or (row[0] if row and row[0] else ""))
    if not src.is_file():
        return {"ok": False, "why": f"no candidate source for {args.module}:{args.unit}"}
    text = src.read_text(errors="replace")
    asm = M.unit_paths(args.module, args.unit)["asm"]
    gx = 0xCC008000
    if asm.is_file() and re.search(r"lis\s+r\d+,\s*0xcc01", asm.read_text(errors="replace"), re.I):
        gx = 0xCC010000
    out_text, blocks = rewrite_text(text, args.unit, gx)
    out_dir = Path(args.out) if args.out else WORK / "cand"
    out_dir.mkdir(parents=True, exist_ok=True)
    out = out_dir / f"{args.module}__{args.unit}.c"
    out.write_text(out_text)
    changed = out_text != text
    c.execute("UPDATE w_ataddr SET rewritten=? WHERE module=? AND unit=?",
              (1 if changed else 0, args.module, args.unit))
    c.commit()
    return {"unit": args.unit, "src": str(src), "out": str(out), "blocks": blocks,
            "changed": changed, "hw_left": len(HW_ADDR.findall(out_text))}


# --------------------------------------------------------------------------- score
def _unit_hint(module: str, unit: str) -> tuple[str, list[str]]:
    conf = ROOT / "config" / "GF7E01"
    mw, flags = {}, {}
    try:
        mw = json.loads((conf / "unit_mw.json").read_text())
    except Exception:
        pass
    try:
        flags = json.loads((conf / "unit_flags.json").read_text())
    except Exception:
        pass
    return mw.get(unit) or "GC/1.3", list(flags.get(unit) or ["-O4,p"])


def score_one(module: str, unit: str, src: Path, compiler: str, flags: list[str],
              post: bool = False, record: bool = True) -> dict:
    opts = M.with_module_flags(module, list(flags))
    retail = M.unit_paths(module, unit)["retail"]
    if not retail.is_file():
        return {"built": False, "why": f"no retail object {retail}"}
    obj = Path(tempfile.mkdtemp(prefix="w_ataddr-", dir="/var/tmp")) / f"{unit}.o"
    ok, log, used = M.build_like_install(src, obj, compiler, opts, retail)
    if not ok:
        return {"built": False, "compiler": compiler, "flags": used, "error": log[-800:]}
    if post:
        for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
            script = ROOT / "tools" / tool
            if script.is_file():
                import subprocess
                subprocess.run([sys.executable, str(script), str(obj), str(retail)],
                               capture_output=True, cwd=str(ROOT))
    r = M.score(module, unit, obj, retail)
    r["built"] = True
    r["compiler"] = compiler
    r["flags"] = used
    r["cand_bytes"] = obj.stat().st_size
    if record:
        c = conn()
        c.execute(
            "INSERT OR REPLACE INTO w_ataddr_score(ts,module,unit,src,variant,compiler,flags,"
            "pct,ok,reloc_ok,extra,first_diff,retail_bytes,cand_bytes,sections) "
            "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (time.time(), module, unit, str(src), "sdk" if "AT_ADDRESS" in src.read_text(errors="replace") else "raw",
             compiler, " ".join(used), r["pct"], 1 if r["ok"] else 0,
             1 if r.get("reloc_equal") else 0, ",".join(r.get("extra_sections") or []),
             r.get("first_diff", -1), len(M.section_bytes(retail).get(".text", b"")),
             len(M.section_bytes(obj).get(".text", b"")), json.dumps(r["sections"])))
        c.commit()
    return r


VARIANTS = [None, ["-opt", "noschedule"]]

# Retail's hardware blocks in this game were built before mwcc 3.0: the pre-3.0
# scheduler emits `lis; li; stw` (base first) while every 3.x compiler emits
# `li; lis; stw` for the same source. Ordering the sweep by that evidence makes the
# first compile the winning one on most units.
COMPILER_ORDER = ["GC/1.2.5n", "GC/1.2.5", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/2.0"]


def cmd_sweep(args) -> dict:
    src = Path(args.src)
    mw_hint, fl_hint = _unit_hint(args.module, args.unit)
    comps = ([mw_hint] + [c for c in COMPILER_ORDER if c != mw_hint])
    if args.compilers:
        comps = args.compilers.split(",")
    variants = [None] + VARIANTS if not args.fast else [None]
    best = None
    tried = 0
    for comp in comps:
        for var in variants:
            flags = fl_hint if var is None else list(fl_hint) + var
            r = score_one(args.module, args.unit, src, comp, flags)
            tried += 1
            if not r.get("built"):
                continue
            if best is None or (r["ok"], r["pct"]) > (best["ok"], best["pct"]):
                best = r
            if r["ok"]:
                break
        if best and best["ok"]:
            break
    if best and not best["ok"]:
        # a full pass with post applied on the best recipe, since the install gate does
        r = score_one(args.module, args.unit, src, best["compiler"], best["flags"], post=True)
        if r.get("built") and (r["ok"], r["pct"]) > (best["ok"], best["pct"]):
            best = r
    return {"unit": args.unit, "tried": tried, "best": {
        k: best.get(k) for k in ("ok", "pct", "compiler", "flags", "reloc_equal",
                                 "sections", "first_diff", "extra_sections")} if best else None}


# --------------------------------------------------------------------------- batch
def _one_unit(row, compilers: str | None, fast: bool) -> dict:
    module, unit = row
    try:
        rw = cmd_rewrite(argparse.Namespace(module=module, unit=unit, src=None, out=None))
    except Exception as exc:  # noqa: BLE001
        return {"unit": f"{module}:{unit}", "stage": "rewrite", "error": repr(exc)}
    if not rw.get("out"):
        return {"unit": f"{module}:{unit}", "stage": "rewrite", "error": rw.get("why")}
    try:
        res = cmd_sweep(argparse.Namespace(module=module, unit=unit, src=rw["out"],
                                           compilers=compilers, fast=fast))
    except Exception as exc:  # noqa: BLE001
        return {"unit": f"{module}:{unit}", "stage": "sweep", "error": repr(exc),
                "out": rw["out"]}
    res["unit"] = f"{module}:{unit}"
    res["src"] = rw["out"]
    res["blocks"] = rw.get("blocks")
    return res


def cmd_batch(args) -> dict:
    import concurrent.futures
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    c = conn()
    q = ("SELECT module,unit FROM w_ataddr WHERE has_src=1")
    if args.only:
        q += f" AND unit IN ({','.join('?' * len(args.only.split(',')))})"
    rows = [(m, u) for m, u in c.execute(q, tuple(args.only.split(',')) if args.only else ())]
    results = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for res in pool.map(lambda r: _one_unit(r, args.compilers, args.fast), rows):
            results.append(res)
            b = res.get("best") or {}
            print(f"{res['unit']:<28} {b.get('pct', 0):6.2f} "
                  f"{'EXACT' if b.get('ok') else '     '} {b.get('compiler', '')} "
                  f"{(b.get('flags') or [])} wo_after="
                  f"{len(res.get('error', ''))}{res.get('error', '')}", flush=True)
    exact = [r for r in results if (r.get("best") or {}).get("ok")]
    return {"units": len(results), "exact": len(exact),
            "exact_units": sorted(r["unit"] for r in exact),
            "failed_build": sum(1 for r in results if r.get("error"))}


# --------------------------------------------------------------------------- diff
def disasm(obj: Path) -> list[str]:
    import subprocess
    out = subprocess.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn", str(obj)],
                         capture_output=True, text=True).stdout
    ins = []
    for line in out.splitlines():
        if "\t" in line and ":" in line.split("\t")[0]:
            ins.append(line.split("\t")[-1].strip())
    return ins


def cmd_diff(args) -> dict:
    src = Path(args.src)
    comp = args.compiler or _unit_hint(args.module, args.unit)[0]
    flags = args.flag or _unit_hint(args.module, args.unit)[1]
    r = score_one(args.module, args.unit, src, comp, flags, record=False)
    if not r.get("built"):
        return r
    cand = Path(r["candidate"])
    retail = Path(r["target"])
    a, b = disasm(retail), disasm(cand)
    diffs = []
    for i in range(max(len(a), len(b))):
        x = a[i] if i < len(a) else "-"
        y = b[i] if i < len(b) else "-"
        if x != y:
            diffs.append({"off": f"{i*4:#04x}", "retail": x, "cand": y})
    return {"unit": args.unit, "compiler": comp, "flags": flags, "pct": r["pct"],
            "ok": r["ok"], "first_diff": r.get("first_diff"),
            "reloc_equal": r.get("reloc_equal"), "sections": r["sections"],
            "ndiff": len(diffs), "diff": diffs[:args.limit]}


# --------------------------------------------------------------------------- report
def cmd_report(args) -> dict:
    c = conn()
    rows = list(c.execute(
        "SELECT module,unit,bytes,status,hsites,hw_blocks,best_pct,words_off,wall,has_src,"
        "rewritten FROM w_ataddr ORDER BY words_off IS NULL, words_off, bytes"))
    out = {"census": {
        "units": len(rows),
        "with_body": sum(1 for r in rows if r[9]),
        "bytes": sum(r[2] or 0 for r in rows),
        "by_block": {},
        "by_wall": {},
    }, "scores": [], "units": rows}
    for r in rows:
        for b in (r[5] or "").split(","):
            if b:
                out["census"]["by_block"][b] = out["census"]["by_block"].get(b, 0) + 1
        w = str(r[8])
        out["census"]["by_wall"][w] = out["census"]["by_wall"].get(w, 0) + 1
    for row in c.execute(
            "SELECT unit,compiler,flags,pct,ok,reloc_ok,cand_bytes,retail_bytes,src FROM "
            "w_ataddr_score ORDER BY ok DESC, pct DESC"):
        out["scores"].append(dict(zip(("unit", "compiler", "flags", "pct", "ok",
                                       "reloc_ok", "cand_bytes", "retail_bytes", "src"), row)))
    return out


def cmd_manifest(args) -> dict:
    c = conn()
    rows = list(c.execute(
        "SELECT s.module,s.unit,s.src,s.compiler,s.flags,s.cand_bytes,s.retail_bytes "
        "FROM w_ataddr_score s WHERE s.ok=1 AND s.first_diff=-1 ORDER BY s.unit"))
    seen = {}
    for m, u, src, comp, flags, cb, rb in rows:
        seen[(m, u)] = {"module": m, "unit": u, "src": src,
                        "compiler": comp, "flags": flags.split()}
    entries = sorted(seen.values(), key=lambda e: (e["module"], e["unit"]))
    Path(args.out).write_text(json.dumps(entries, indent=1))
    return {"manifest": args.out, "units": len(entries)}


def main(argv=None) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("census")
    p = sub.add_parser("rewrite")
    p.add_argument("module")
    p.add_argument("unit")
    p.add_argument("--src")
    p.add_argument("--out")
    p = sub.add_parser("score")
    p.add_argument("module")
    p.add_argument("unit")
    p.add_argument("src")
    p.add_argument("--compiler")
    p.add_argument("--flag", action="append")
    p.add_argument("--post", action="store_true")
    p = sub.add_parser("sweep")
    p.add_argument("module")
    p.add_argument("unit")
    p.add_argument("src")
    p.add_argument("--compilers")
    p.add_argument("--fast", action="store_true")
    p = sub.add_parser("batch")
    p.add_argument("--jobs", type=int, default=6)
    p.add_argument("--only")
    p.add_argument("--compilers")
    p.add_argument("--fast", action="store_true")
    p = sub.add_parser("diff")
    p.add_argument("module")
    p.add_argument("unit")
    p.add_argument("src")
    p.add_argument("--compiler")
    p.add_argument("--flag", action="append")
    p.add_argument("--limit", type=int, default=40)
    p = sub.add_parser("manifest")
    p.add_argument("out")
    sub.add_parser("report")
    args = ap.parse_args(argv)
    if args.cmd == "census":
        print(json.dumps(census(), indent=2))
    elif args.cmd == "rewrite":
        print(json.dumps(cmd_rewrite(args), indent=2))
    elif args.cmd == "score":
        comp = args.compiler or _unit_hint(args.module, args.unit)[0]
        flags = args.flag or _unit_hint(args.module, args.unit)[1]
        print(json.dumps(score_one(args.module, args.unit, Path(args.src), comp, flags,
                                   post=args.post), indent=2, default=str))
    elif args.cmd == "sweep":
        print(json.dumps(cmd_sweep(args), indent=2, default=str))
    elif args.cmd == "diff":
        print(json.dumps(cmd_diff(args), indent=2, default=str))
    elif args.cmd == "batch":
        print(json.dumps(cmd_batch(args), indent=2))
    elif args.cmd == "manifest":
        print(json.dumps(cmd_manifest(args), indent=2))
    elif args.cmd == "report":
        print(json.dumps(cmd_report(args), indent=2, default=str))
    return 0


if __name__ == "__main__":
    sys.exit(main())
