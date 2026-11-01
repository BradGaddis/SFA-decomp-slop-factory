#!/usr/bin/env python3
"""Make an m2c lift compile: repair the type errors m2c leaves behind, mechanically.

An m2c lift of a medium function almost never compiles as-is: m2c infers `s32`
for a value that is used as a pointer, emits one prototype per call site (so a
second call with a different arity is a hard error), and leaves `M2C_UNK`
returns uncast. On this project that is the whole gap between "143 units in a
band have a lift" and "7 of them can even be scored" -- a compile failure is
invisible to every scoring lane, so nothing downstream can ever measure them.

This tool closes exactly those three classes and nothing else:

  * every lifted `/* extern */` prototype becomes unprototyped
    (`extern M2C_UNK name();`), which accepts any argument list;
  * a pointer<->integer conversion error gets a cast at the reported line, on
    the right-hand side of the assignment (or the returned expression);
  * an undeclared identifier gets a one-line `extern M2C_UNK name;`.

It is deliberately conservative: casts are only added between 32-bit int and
pointer types, which cannot change code generation; a narrowing cast (to u8,
s16, ...) *can* change it, so those errors are left alone and reported. The
loop stops when the object builds or when a round stops making progress.

    python3 tools/lift_scaffold.py --unit m4:fn_8_50B0C --out /var/tmp/w/lift
    python3 tools/lift_scaffold.py --dir build/scratch/lift --out /var/tmp/w/lift
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

PROTO = re.compile(r"^\s*(?:extern\s+)?(M2C_UNK\w*|s32|u32|s16|u16|s8|u8|void\s*\*?|"
                   r"\w+\s*\*)\s+(\w+)\s*\([^;]*\);\s*(?:/\*\s*extern\s*\*/)?\s*$")
CALLERR = re.compile(r"function call '(\w+)\(.*?\)' does not match")
CONVERR = re.compile(r"(?:illegal implicit|cannot)\s+conversion from '([^']*)' to '([^']*)'")
ERR_LINE = re.compile(r"^#\s+(\d+):")
CAREt = re.compile(r"^#\s+Error:.*$")
UNDECL = re.compile(r"undefined identifier '(\w+)'|undeclared identifier '(\w+)'")
DECL = re.compile(r"^\s*(?P<indent>\s+)(?P<text>(?:const\s+|static\s+|volatile\s+)*"
                  r"(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|int|unsigned|float|double|"
                  r"char|void|M2C_UNK\w*|[A-Z]\w*)\s*\**\s*\**\s*(?P<name>\w+)\s*"
                  r"(?:\[[^\]]*\])?\s*;\s*)$")


def parse_errors(log: str) -> list[dict]:
    """Every diagnostic with its line number and message, in order."""
    out = []
    cur = None
    for raw in log.splitlines():
        m = ERR_LINE.match(raw)
        if m:
            cur = {"line": int(m.group(1)), "msg": ""}
            out.append(cur)
            continue
        if cur is not None and raw.startswith("#"):
            body = raw[1:].strip()
            if body and not body.startswith("File:") and not body.startswith("---"):
                if body.startswith("Error:") or cur["msg"]:
                    cur["msg"] += " " + body
    for e in out:
        e["msg"] = e["msg"].replace("Error:", "").strip()
    return out


def local_types(lines: list[str]) -> dict[str, str]:
    """name -> declared type, from the function's leading declarations."""
    out: dict[str, str] = {}
    for line in lines:
        m = DECL.match(line)
        if not m:
            continue
        text = m.group("text")
        name = m.group("name")
        ty = text[: text.rfind(name)].strip()
        out[name] = re.sub(r"\s+", " ", ty)
    return out


def strip_prototypes(text: str) -> str:
    """Unprototype every lifted extern prototype so any call arity compiles."""
    lines = text.splitlines()
    out = []
    for line in lines:
        if "/* extern */" in line:
            m = PROTO.match(line)
            if m:
                out.append(f"extern M2C_UNK {m.group(2)}();")
                continue
        out.append(line)
    return "\n".join(out) + "\n"


def cast_rhs(line: str, ty: str) -> str | None:
    """Wrap the value of an assignment or return in `ty`."""
    body = line.rstrip("\n")
    if re.search(r"=\s*[^=]", body) and not body.lstrip().startswith(("if", "while", "for")):
        head, _, tail = body.partition("=")
        if tail.rstrip().endswith(";"):
            value = tail.rstrip()[:-1].strip()
            if value.startswith("(") and value.endswith(")") and " " not in value.split("(")[0]:
                pass
            return f"{head}= ({ty}) {value};"
    m = re.match(r"^(\s*)return\s+(.*);\s*$", body)
    if m:
        return f"{m.group(1)}return ({ty}) {m.group(2)};"
    return None


def repair_once(text: str, log: str) -> tuple[str, list[str]]:
    notes: list[str] = []
    lines = text.splitlines()
    ty = local_types(lines)
    errors = parse_errors(log)
    # function-arity errors: unprototype the offending callee if it is declared here
    for e in errors:
        m = CALLERR.search(e["msg"])
        if m:
            name = m.group(1)
            for i, line in enumerate(lines):
                if re.match(rf"^\s*(?:extern\s+)?[\w \*]+\b{name}\s*\([^;]*\);", line):
                    lines[i] = f"extern M2C_UNK {name}();"
                    notes.append(f"unprototype {name}")
                    break
            continue
        m = UNDECL.search(e["msg"])
        if m:
            name = m.group(1) or m.group(2)
            if not re.search(rf"\b{name}\b\s*[=;,)\[]", "\n".join(lines[:1])):
                lines.insert(1, f"extern M2C_UNK {name};")
                notes.append(f"declare {name}")
                ty = local_types(lines)
            continue
        m = CONVERR.search(e["msg"])
        if m:
            src, dst = m.group(1), m.group(2)
            ints = {"s32", "u32", "int", "unsigned", "M2C_UNK"}
            ptr = (lambda t: "*" in t)
            # only same-width int<->pointer conversions are safe to cast: a cast to
            # u8/s16 changes code generation (masking), so leave those alone.
            if not ((src in ints and ptr(dst)) or (ptr(src) and dst in ints)):
                continue
            idx = e["line"] - 1
            if not (0 <= idx < len(lines)):
                continue
            line = lines[idx]
            tgt = dst if dst in ints | {"void *", "void*"} else dst
            fixed = cast_rhs(line, tgt)
            if fixed is None:
                continue
            if fixed != line:
                lines[idx] = fixed
                notes.append(f"cast line {e['line']} -> {tgt}")
    return "\n".join(lines) + "\n", notes


def scaffold(src: Path, out: Path, compiler: str, flags: list[str]) -> tuple[bool, Path, str]:
    text = strip_prototypes(src.read_text())
    out.parent.mkdir(parents=True, exist_ok=True)
    obj = out.parent / (out.stem + ".o")
    best = text
    for _round in range(14):
        out.write_text(text)
        ok, log = M.build(out, obj, compiler, flags)
        if ok:
            return True, out, ""
        new_text, notes = repair_once(text, log)
        if new_text == text:
            return False, out, log
        best = new_text
        text = new_text
    out.write_text(best)
    return False, out, "round limit"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", default="")
    ap.add_argument("--src", default="")
    ap.add_argument("--dir", default="")
    ap.add_argument("--out", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flag", action="append", default=[])
    args = ap.parse_args(argv)
    flags = args.flag or ["-O4,p"]
    out = Path(args.out)
    jobs: list[Path] = []
    if args.src:
        jobs = [Path(args.src)]
    if args.unit:
        module, _, stem = args.unit.rpartition(":")
        jobs.append(ROOT / "build" / "scratch" / "lift" / f"{module}__{stem}.c")
    if args.dir:
        jobs += sorted(Path(args.dir).glob("*.c"))
    if not jobs:
        raise SystemExit("need --unit, --src or --dir")
    failed = 0
    for src in jobs:
        if not src.is_file():
            print(f"{src.name}  MISSING")
            failed += 1
            continue
        ok, path, log = scaffold(src, out / src.name, args.compiler, flags)
        if ok:
            print(f"{src.name}  COMPILES")
        else:
            failed += 1
            last = [l for l in log.splitlines() if "Error" in l or "conversion" in l or
                    "match" in l or "operand" in l]
            print(f"{src.name}  FAIL  {last[-1][:110] if last else log.splitlines()[-1][:110]}")
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
