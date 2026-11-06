#!/usr/bin/env python3
"""w_small3 lane: lift a unit set with an inferred prototype, then sweep recipes to exact.

The `extab` units are not a source-shape problem. MWCC derives the whole 8-byte extab
record from the frame it emits, so a byte-exact `.text` reproduces extab/extabindex for
free - provided the compile has `-Cpp_exceptions on` (which `M.build_like_install`
retries into, and `source_suffix` turns into `.cp`). What actually blocked these units in
every earlier lane is the *prototype*: `build/GF7E01/ctx.h` either has no entry for an
`auto_fn_*` unit or a placeholder like `extern u32 fn_800E33E0(f32,f32,f32,f32,f32,f32)`
for a leaf that really takes `(f32 *r3, f32 *r4, f32 f1)`. m2c assigns parameter
registers from the declaration, so the wrong one comes back as a body full of
`M2C_ERROR(/* Read from unset register $r3 */)`.

`extab_hand_draft` already infers the prototype from argument-register liveness but then
pays 7 compilers x 8 flag sets per unit (56 compiles) before it knows anything, and it
stops at `M.score`'s section verdict. This lane keeps the inference, orders the recipe
ladder by what the registry says the unit's own build used, stops at the first
installable object, and hands the residual of the best attempt back so the next edit is
informed rather than blind.

    python3 tools/w_small3_sweep.py --jobs 12                  # every unit in w_small3_set
    python3 tools/w_small3_sweep.py --units main:fn_801B575C --jobs 1 -v
    python3 tools/w_small3_sweep.py --matrix                   # wide recipe ladder

Every attempt is journaled in `w_small3_cand`, and the per-unit best in `w_small3_ledger`.
"""
from __future__ import annotations

import argparse
import hashlib
import io
import json
import os
import re
import shutil
import sqlite3
import sys
import time
import traceback
from contextlib import redirect_stdout
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "scratch" / "work" / "w_small3" / "lift"
CTX = ROOT / "build" / "GF7E01" / "ctx.h"
EXC = ["-Cpp_exceptions", "on"]

UNSET = re.compile(r"Read from unset register \$([rf])(\d+)")
LINE = re.compile(r"^/\*\s*[0-9A-F]{8}\s+[0-9A-F]{8}\s+[0-9A-F]{2}(?: [0-9A-F]{2}){3}\s*\*/\s*(.*)$")
NO_DEST = {
    "cmpwi", "cmpi", "cmpw", "cmplwi", "cmpli", "cmplw", "fcmpu", "fcmpo",
    "stb", "sth", "stw", "stfs", "stfd", "stbu", "sthu", "stwu", "stfsu", "stfdu",
    "stbx", "sthx", "stwx", "stfsx", "stfdx", "stfiwx", "stwcx.", "stwc.", "sthc.",
    "stfsux", "stfdux", "stfwx", "stbux", "sthux", "stwux",
    "trap", "tw", "twi", "nop", "sync", "isync", "eieio",
}
GPR = [f"r{i}" for i in range(3, 11)]
FPR = [f"f{i}" for i in range(1, 14)]


def _regs(text: str) -> list[str]:
    return re.findall(r"\b(r\d+|f\d+)\b", text.split("#")[0])


def arg_regs(lines: list[str]) -> tuple[int, int]:
    """Highest GPR/FPR argument index read before written: (hi_gpr, hi_fpr)."""
    defined: set[str] = set()
    hi_g, hi_f = 2, 0
    for raw in lines:
        m = LINE.match(raw.strip())
        if not m:
            continue
        ins = m.group(1).split("#")[0].strip()
        if not ins:
            continue
        parts = ins.split(None, 1)
        op = parts[0]
        rest = parts[1] if len(parts) > 1 else ""
        regs = _regs(rest)
        if op.startswith("b") or op in ("bctrl", "bl", "blr", "bnl", "bdnz", "bdz", "bc"):
            continue
        writes = [] if op in NO_DEST else regs[:1]
        srcs = regs[1:] if writes else regs
        for r in srcs:
            if r in defined:
                continue
            if r in GPR:
                hi_g = max(hi_g, int(r[1:]))
            elif r in FPR:
                hi_f = max(hi_f, int(r[1:]))
        defined.update(writes)
    return hi_g, hi_f


def unit_protos(asm_path: Path) -> list[tuple[str, int, int]]:
    out: list[tuple[str, list[str]]] = []
    cur = None
    for raw in asm_path.read_text(errors="replace").splitlines():
        s = raw.strip()
        if s.startswith(".fn "):
            cur = (s.split()[1].rstrip(","), [])
            out.append(cur)
        elif s.startswith(".endfn"):
            cur = None
        elif cur is not None:
            cur[1].append(raw)
    return [(n, *arg_regs(ls)) for n, ls in out]


def _m2c(asm_path: Path, ctx: Path, gotos: bool) -> str:
    cmd = [sys.executable, "-m", "m2c", "-t", "ppc-mwcc", "--valid-syntax",
           "--context", str(ctx)]
    if gotos:
        cmd.append("--gotos-only")
    cmd.append(str(asm_path))
    env = {**os.environ, "PYTHONPATH": f"{ROOT / 'tools'}:{os.environ.get('PYTHONPATH', '')}"}
    import subprocess  # noqa: PLC0415
    proc = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True, env=env)
    return proc.stdout if proc.stdout.strip() else ""


def _ctx(stock: str, decls: list[str], path: Path) -> Path:
    path.write_text(stock + "\n/* inferred unit prototypes */\n" + "\n".join(decls) + "\n")
    return path


def lift_variants(module: str, unit: str, base: Path) -> list[tuple[str, str]]:
    """[(label, source text)] - one m2c lift per argument-type spelling."""
    paths = M.unit_paths(module, unit)
    asm_text = paths["asm"].read_text(errors="replace")
    aug = M.augment_with_jump_tables(asm_text, module)
    asm_path = paths["asm"]
    if aug != asm_text:
        asm_path = base.with_suffix(".asm.s")
        asm_path.write_text(aug)
    stock = CTX.read_text() if CTX.is_file() else ""
    protos = unit_protos(asm_path)
    out: list[tuple[str, str]] = []
    for gtype in ("void *", "s32"):
        decls = []
        for name, g, f in protos:
            args = [gtype] * (g - 2) + ["f32"] * f
            decls.append(f"extern void {name}({', '.join(args) if args else 'void'});")
        ctx = _ctx(stock, decls, base.with_suffix(f".{gtype.replace(' ', '').strip('*')}.h"))
        text = _m2c(asm_path, ctx, False)
        if not text or "Decompilation failure" in text:
            text = _m2c(asm_path, ctx, True)
        if not text or "Decompilation failure" in text:
            continue
        try:
            text = M.sanitize_source(text, module)
        except Exception:  # noqa: BLE001
            pass
        try:
            import m2c_clean  # noqa: PLC0415 - artifacts m2c adds, not source
            text = m2c_clean.clean(text)[0]
        except Exception:  # noqa: BLE001
            pass
        if "#include" not in text:
            text = '#include "types.h"\n\n' + text
        # `.c` for every unit, extab included. A C compile with `-Cpp_exceptions on` emits
        # the same extab record (measured: auto_fn_800D1DB8's `1008000000000000` byte for
        # byte), and C has no equivalent of C++'s `f(...)`: an unprototyped call in C is a
        # K&R call with no `crclr cr1eq`, which is what retail's call sites look like (3 of
        # 166 units contain a crclr at all). Writing `.cp` forces every callee m2c could not
        # type into a varargs prototype and silently adds two instructions per call.
        out.append((gtype, text))
    return out


def _declare(text: str, names: list[str]) -> str:
    """Add `extern M2C_UNK` declarations for identifiers m2c used but never declared.

    m2c lifts a call to `free` as `free(p)` and leaves the declaration to the context
    file, which the *source* does not inherit. In C a bare `X()` is an unprototyped
    declaration that accepts any argument list; inside the `extern "C"` block a `.cp`
    lift carries, that is also a C-linkage reference, so the object names the same
    symbol retail does. Ellipsis spelling would work too but changes nothing here.
    """
    lines = text.splitlines()
    pos = 0
    for idx, line in enumerate(lines):
        if line.startswith("#include"):
            pos = idx + 1
        if line.strip() == 'extern "C" {':
            pos = idx + 1
    decls = []
    for name in names:
        if re.search(rf"\b{re.escape(name)}\s*\(", text):
            decls.append(f"extern M2C_UNK {name}(...);")
        else:
            decls.append(f"extern M2C_UNK {name};")
    return "\n".join(lines[:pos] + decls + lines[pos:]) + "\n"


def _retype(text: str, lineno: int) -> str:
    """Retype the variable `*name = ...` dereferences, at the reported line.

    `*arg0 = &lbl` is m2c dereferencing a value parameter: the shipped function really
    takes a pointer there, so the *declaration* is what is wrong. The ABI slot and the
    emitted code are identical, which is why this is a typing fix and not a body edit.
    """
    lines = text.splitlines()
    at = lineno - 1
    if not (0 <= at < len(lines)):
        return text
    names = re.findall(r"\*\s*(\w+)", lines[at])
    if not names:
        return text
    head = next((i for i, l in enumerate(lines)
                 if re.match(r"^[\w\s\*]+\w+\s*\([^;]*\)\s*\{\s*$", l)), None)
    if head is None:
        return text
    sig = lines[head]
    for name in names:
        before = sig
        sig = re.sub(rf"(\b(?:u8|u16|u32|s8|s16|s32|f32|f64|char|int|void)\b"
                     rf"(?:\s*\*)*)\s*\b{name}\b", rf"\1 *{name}", sig, count=1)
        if sig == before:
            for j in range(head + 1, min(head + 60, len(lines))):
                decl = re.match(rf"^(\s+)([A-Za-z_][\w ]*?)\s+{name}\s*;", lines[j])
                if decl:
                    lines[j] = f"{decl.group(1)}{decl.group(2)} *{name};"
                    break
    lines[head] = sig
    return "\n".join(lines) + "\n"


def _cast_void_ptr(text: str, lineno: int) -> str:
    """Cast a `void *` operand to u32 where mwcc C refuses to compare it with an integer.

    `illegal operand` on `temp_r3 != (u32) *(u32 *) ...` is the same typing artifact as
    `pointer/array required`: m2c typed the callee's result as `void *` because it only saw
    it widened to 32 bits. The register and the comparison are unchanged by the cast.
    """
    lines = text.splitlines()
    at = lineno - 1
    if not (0 <= at < len(lines)):
        return text
    names = set(re.findall(r"void \*(\w+)", text))
    line = lines[at]
    for name in sorted(names, key=len, reverse=True):
        if re.search(rf"(?<![\w(]){re.escape(name)}\b(?!\s*[\[.])", line):
            line = re.sub(rf"(?<![\w(]){re.escape(name)}\b", f"(u32) {name}", line, count=1)
    if line != lines[at]:
        lines[at] = line
        return "\n".join(lines) + "\n"
    return text


def _split_args(raw: str) -> list[str]:
    out, depth, cur = [], 0, ""
    for ch in raw:
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
            continue
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def _guess_proto(text: str, name: str) -> str | None:
    """A prototype for `name` read off its call sites in the lifted body.

    A `(...)` declaration makes mwcc emit `crclr cr1eq` before every call, which retail
    does not have: the original TU had a real declaration for the callee, so the argument
    registers are all the two compiles share. Counting the arguments at the call site and
    typing each one from its own spelling recovers a prototype that produces the same call.
    """
    ptrs = set(re.findall(r"(?:void|u8|u16|u32|s8|s16|s32|f32|\w+)\s*\*\s*(\w+)", text))
    calls = []
    for m in re.finditer(rf"(?<![\w.>]){re.escape(name)}\s*\(([^;]{{0,400}}?)\)\s*[;,)]", text):
        args = m.group(1)
        if "extern" in text[max(0, m.start() - 40):m.start()]:
            continue
        calls.append(_split_args(args))
    if not calls:
        return None
    counts = {len(c) for c in calls}
    if len(counts) != 1:
        return None
    n = counts.pop()
    if n == 0:
        return "void"
    types = []
    for i in range(n):
        kinds = set()
        for call in calls:
            a = call[i]
            if a.startswith("&"):
                kinds.add("p")
            elif re.match(r"^\(\s*(?:s|u)\d+\s*\)", a) or a.startswith("M2C_BITWISE"):
                kinds.add("i")
            elif a.startswith("M2C_FIELD") or a.startswith("*"):
                kinds.add("p")
            elif a in ptrs:
                kinds.add("p")
            elif re.fullmatch(r"-?(?:0x[0-9A-Fa-f]+|\d+)[UL]*", a):
                kinds.add("i")
            else:
                kinds.add("p")
        types.append("void *" if kinds == {"p"} else "s32")
    return ", ".join(types)


def refine_prototypes(text: str, src: Path, comp: str, flags: list[str]) -> str:
    """Replace `(...)` callee declarations with a prototype read off the call site."""
    names = re.findall(r"(?m)^extern M2C_UNK (\w+)\(\.\.\.\);$", text)
    if not names:
        return text
    obj = src.with_suffix(".proto.o")
    for name in names:
        proto = _guess_proto(text, name)
        if not proto:
            continue
        cand = re.sub(rf"(?m)^(extern M2C_UNK {re.escape(name)})\(\.\.\.\);$",
                      rf"\1({proto});", text)
        if cand == text:
            continue
        src.write_text(cand)
        ok, _log = M.build(src, obj, comp, flags)
        if ok:
            text = cand
    src.write_text(text)
    return text


def make_compilable(text: str, src: Path, comp: str, flags: list[str],
                    work: Path | None = None) -> str:
    """Repair the lift's typing artifacts until mwcc accepts it, or stop trying.

    Each diagnostic class has exactly one repair, applied to the *reported letter*:
    m2c types an expression from its use, so a lift of correct machine code can still
    be unscoreable because a parameter has the wrong width. The repairs are the same
    three `autofix_compile` performs, re-implemented here because it writes a `.c`
    scratch file and `extern "C" {` is a syntax error in C.
    """
    obj = src.with_suffix(".probe.o")
    tried: set[str] = set()
    seen: dict[str, int] = {}
    for _ in range(12):
        src.write_text(text)
        ok, log = M.build(src, obj, comp, flags)
        if ok:
            return text
        names = sorted(set(re.findall(r"[Uu]ndefined identifier '(\w+)'", log)) - tried)
        if names:
            tried.update(names)
            text = _declare(text, names)
            continue
        lineno = None
        message = ""
        for i, line in enumerate(log.splitlines()):
            m = M.ERROR_RE.match(line.replace("\t", " "))
            if m:
                lineno = int(m.group(1))
                message = " ".join(l.lstrip("# ").strip()
                                   for l in log.splitlines()[i + 1:i + 5])
                break
        if lineno is None:
            return text
        if "pointer/array required" in message:
            new = _retype(text, lineno)
            if new != text:
                text = new
                continue
            return text
        if "illegal operand" in message:
            new = _cast_void_ptr(text, lineno)
            if new != text:
                text = new
                continue
            return text
        conv = M.CONV_RE.search(message)
        if conv:
            target = conv.group(1)
            lines = text.splitlines()
            at = lineno - 1
            if 0 <= at < len(lines) and "=" in lines[at] and not lines[at].strip().startswith(
                    ("if", "for", "while")):
                lhs, rhs = lines[at].split("=", 1)
                lines[at] = f"{lhs}= ({target})({rhs.strip().rstrip(';')});"
                text = "\n".join(lines) + "\n"
                continue
        call = re.search(r"function call '(\w+)\(([^)]*)\)' does not match", message)
        if call:
            # m2c inferred the callee's parameter list from the registers that happened to be
            # live at the call, so the prototype it emitted disagrees with the call site it
            # emitted. mwcc prints the call's own argument types in the diagnostic, and those
            # are a valid prototype - adopting them gives the call a *prototype*, which is
            # what keeps mwcc from emitting the varargs `crclr cr1eq` before every `bl`
            # (retail has none: the original TU had a declaration for the callee).
            name = call.group(1)
            types = call.group(2).strip() or "void"
            seen[name] = seen.get(name, 0) + 1
            if seen[name] >= 3:
                types = "..."
            new = re.sub(rf"(?m)^((?:extern\s+)?[A-Za-z_][\w \*]*?\b){re.escape(name)}\s*\([^)]*\)\s*;",
                         rf"\1{name}({types});", text)
            if new != text:
                text = new
                continue
        return text
    return text


_EXTAB: set[str] = set()


def load_extab() -> set[str]:
    """Units whose retail object owns extab/extabindex: they need exceptions switched on."""
    import sqlite3  # noqa: PLC0415
    try:
        c = sqlite3.connect(DB, timeout=60)
        return {r[0] for r in c.execute("SELECT unit FROM w_small3_set WHERE extab=1")}
    except sqlite3.Error:
        return set()


def recipe_ladder(unit: str, wide: bool) -> list[tuple[str, list[str]]]:
    import w_small2_registry as R  # noqa: PLC0415
    comp, extras = R.home(unit)
    owns_extab = unit in _EXTAB
    if owns_extab and "-Cpp_exceptions" not in extras:
        extras = ["-Cpp_exceptions", "on"] + list(extras)
    extras = [f for f in extras]
    base = M.with_module_flags(unit.split(":", 1)[0], extras) if extras else []
    module = unit.split(":", 1)[0]
    if not base:
        base = M.with_module_flags(module, [])

    def with_o(level: str) -> list[str]:
        out = [f for f in base if not f.startswith("-O")]
        return out + [f"{level},p"]

    ladder: list[tuple[str, list[str]]] = [
        (comp, with_o("-O4")),
        (comp, with_o("-O3")),
        ("GC/1.3", with_o("-O4")),
        ("GC/2.6", with_o("-O4")),
        (comp, with_o("-O2")),
        ("GC/1.2.5n", with_o("-O4")),
        (comp, with_o("-O4") + ["-proc", "604"]),
        (comp, with_o("-O4") + ["-fp_contract", "off"]),
        ("GC/1.3", with_o("-O2")),
        ("GC/2.6", with_o("-O3")),
    ]
    if wide:
        for c in ("GC/1.3.2", "GC/2.0", "GC/1.0", "GC/1.1p1", "GC/3.0a3"):
            ladder.append((c, with_o("-O4")))
            ladder.append((c, with_o("-O2")))
        ladder += [
            (comp, with_o("-O4") + ["-opt", "nopeephole"]),
            (comp, with_o("-O4") + ["-proc", "750"]),
            (comp, with_o("-O4") + ["-proc", "603"]),
            (comp, with_o("-O4") + ["-fp_contract", "off", "-proc", "604"]),
            ("GC/1.3", with_o("-O4") + ["-proc", "604", "-fp_contract", "off"]),
        ]
    seen, uniq = set(), []
    for c, f in ladder:
        k = (c, tuple(f))
        if k in seen:
            continue
        seen.add(k)
        uniq.append((c, f))
    return uniq


def one(job: dict) -> dict:
    unit = job["unit"]
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    d = OUT / f"{module}__{stem}"
    d.mkdir(parents=True, exist_ok=True)
    res = {"unit": unit, "bytes": job["bytes"], "pct": 0.0, "verdict": "nolift",
           "compiler": "", "flags": [], "src": "", "residual": "", "note": ""}
    try:
        variants = lift_variants(module, stem, d / stem)
    except Exception as exc:  # noqa: BLE001
        res["note"] = f"lift raised {exc!r}"
        return res
    if not variants:
        res["note"] = "m2c could not lift"
        return res
    retail = Path(M.unit_paths(module, stem)["retail"])
    from handlers.lanes import _apply_post  # noqa: PLC0415
    obj = d / f"{stem}.o"
    ext = ".c"
    best = None
    for label, text in variants:
        src = d / f"{stem}.{label.replace(' ', '').replace('*', 'p')}{ext}"
        src.write_text(text)
        comp0, flags0 = job["ladder"][0]
        text = make_compilable(text, src, comp0, flags0, work=d / f"{stem}.af")
        text = refine_prototypes(text, src, comp0, flags0)
        src.write_text(text)
        compiled_once = False
        for comp, flags in job["ladder"]:
            ok, log, used = M.build_like_install(src, obj, comp, flags, retail)
            if not ok:
                if not compiled_once and job.get("autofix", True):
                    # m2c types expressions from usage, so `*arg0 = &lbl` reaches mwcc as a
                    # pointer assigned through an integer, which is a *typing* defect of the
                    # lift, not a body defect. One repair pass buys the whole ladder.
                    try:
                        fixed = M.autofix_compile(src.read_text(), compiler=comp,
                                                  extra=flags, rounds=24, work=d / f"{stem}.af")
                    except Exception:  # noqa: BLE001
                        fixed = ""
                    if fixed and fixed != src.read_text():
                        src.write_text(fixed)
                    compiled_once = True
                    ok, log, used = M.build_like_install(src, obj, comp, flags, retail)
                if not ok:
                    continue
            _apply_post(obj, retail, stem, module)
            score = M.score(module, stem, obj)
            pct = score.get("pct") or 0.0
            if score.get("ok"):
                res.update({"pct": 100.0, "verdict": "exact", "compiler": comp,
                            "flags": used, "src": str(src), "note": ""})
                return res
            if best is None or pct > best[0]:
                best = (pct, comp, used, str(src), score)
            if pct >= 99.99:
                break
    if best is None:
        res["verdict"] = "nocompile"
        res["note"] = "no recipe compiled"
        res["src"] = str(d / f"{stem}.*")
        return res
    pct, comp, used, src, score = best
    res.update({"pct": pct, "verdict": "near", "compiler": comp, "flags": used, "src": src})
    # The residual is the deliverable for a near miss: name the words that differ.
    try:
        import insn_diff  # noqa: PLC0415
        M.build_like_install(Path(src), obj, comp, used, retail)
        _apply_post(obj, retail, stem, module)
        diffs = insn_diff.diff(obj, retail, 8)
        res["residual"] = " | ".join(
            f"{r['offset']}: {r['retail']} != {r['candidate']}"
            for r in diffs.get("first_differences") or [])
        res["note"] = (f"text {diffs.get('text_pct', 0):.2f}% "
                       f"size {diffs.get('candidate_bytes')}/{diffs.get('retail_bytes')}")
    except Exception as exc:  # noqa: BLE001
        res["note"] = f"diff raised {exc!r}"
    return res


def _init(tmp: str) -> None:
    # wibo's GetTempFileNameA collides when two compile processes share a temp directory:
    # the result is an empty diagnostic or, worse, one worker's object written into the
    # other's path. One directory per process, keyed by pid, removes the failure mode.
    d = Path(tmp) / f"p{os.getpid()}"
    d.mkdir(parents=True, exist_ok=True)
    os.environ["MWCC_TMP"] = str(d)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=10)
    ap.add_argument("--matrix", action="store_true")
    ap.add_argument("--retry", action="store_true", help="re-run units already recorded")
    ap.add_argument("--tag", default="w_small3_sweep")
    ap.add_argument("-v", "--verbose", action="store_true")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=120)
    rows = conn.execute(
        "SELECT unit, bytes FROM w_small3_set ORDER BY bytes").fetchall()
    if a.units:
        want = set(a.units)
        rows = [r for r in rows if r[0] in want]
    if not a.retry:
        done = {r[0] for r in conn.execute(
            "SELECT unit FROM w_small3_ledger WHERE verdict IN ('exact','submitted')")}
        rows = [r for r in rows if r[0] not in done]
    if a.limit:
        rows = rows[: a.limit]
    if not rows:
        print("nothing to do")
        return 0
    global _EXTAB
    _EXTAB = load_extab()
    jobs = []
    for unit, nbytes in rows:
        jobs.append({"unit": unit, "bytes": nbytes, "ladder": recipe_ladder(unit, a.matrix)})
    total = sum(j["bytes"] for j in jobs)
    print(f"{len(jobs)} unit(s), {total} text bytes")
    tmp = OUT / ".tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    results = []
    with ProcessPoolExecutor(max_workers=a.jobs, initializer=_init,
                             initargs=(str(tmp),)) as pool:
        for r in pool.map(one, jobs, chunksize=1):
            results.append(r)
            if r["verdict"] == "exact":
                print(f"EXACT {r['unit']:34s} {r['compiler']:12s} {' '.join(r['flags'])}",
                      flush=True)
            elif a.verbose:
                print(f"  {r['pct']:6.2f}% {r['unit']:34s} {r['verdict']:9s} "
                      f"{r['note'][:80]}", flush=True)
    now = time.time()
    for r in results:
        if r["src"] and Path(r["src"]).is_file():
            body = Path(r["src"]).read_text()
            sha = hashlib.sha1(body.encode()).hexdigest()
            conn.execute("INSERT OR REPLACE INTO w_small3_cand VALUES(?,?,?,?,?,?,?,?,?)",
                         (r["unit"], sha, r["src"], r["compiler"], " ".join(r["flags"]),
                          r["pct"], r["verdict"], r["residual"][:900], now))
        conn.execute("INSERT INTO w_small3_ledger VALUES(?,?,?,?,?,?,?,?)",
                     (r["unit"], r["bytes"], r["compiler"], " ".join(r["flags"]), r["pct"],
                      r["verdict"], (r["residual"] or r["note"])[:900], now))
    conn.commit()
    exact = [r for r in results if r["verdict"] == "exact"]
    from collections import Counter
    print(f"\nverdicts: {dict(Counter(r['verdict'] for r in results))}")
    print(f"{len(exact)} exact of {len(results)} ({sum(r['bytes'] for r in exact)} B)")
    near = sorted((r for r in results if r["verdict"] != "exact"), key=lambda r: -r["pct"])
    for r in near[:15]:
        print(f"  {r['pct']:6.2f}% {r['unit']:34s} {r['note'][:70]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
