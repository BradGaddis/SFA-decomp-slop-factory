#!/usr/bin/env python3
"""Turn SDK-scan hits into installable sources, automatically.

`tools/sdk_match.py` proves that a unit's retail bytes are a shipped SDK function compiled from
this repository's own source tree. The only thing left is mechanical: emit the function as a
translation unit that defines the retail symbol, compile it with the compiler that reproduced the
bytes, and score it. Doing that by hand was a wave's whole afternoon for 45 units; here it is one
pass, and anything that does not score 100% is reported rather than guessed at.

    python3 tools/sdk_emit.py --runs build/scratch/sdk_scan/runs.json --out build/scratch/sdk_emit
    python3 tools/sdk_emit.py --runs ... --manifest /var/tmp/sdk_singles.json

Only single-unit runs are emitted here. A multi-unit run is a translation unit that has to replace
several split units at once, which needs a splits patch; `--list-joins` reports those instead of
pretending they are installable.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION_S = "GF7E01"


def retail_path(module: str, unit: str) -> str:
    """The retail object path the build uses, for a post command that targets it."""
    base = f"build/{VERSION_S}/obj" if module == "main" else f"build/{VERSION_S}/{module}/obj"
    return f"{base}/{unit}.o"
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import make_tu  # noqa: E402

HEADERS = {
    "/gx/": ['#include <dolphin/gx.h>', '#include <dolphin/os.h>', '#include "__gx.h"'],
    "/card/": ['#include <dolphin/card.h>', '#include "__card.h"'],
    "/dvd/": ['#include <dolphin/dvd.h>', '#include <dolphin/os.h>', '#include "__dvd.h"'],
    "/ax/": ['#include <dolphin/ax.h>', '#include <dolphin/os.h>', '#include "__ax.h"'],
    "/axfx/": ['#include <dolphin/ax.h>', '#include <dolphin/axfx.h>', '#include <dolphin/os.h>'],
    "/ar/": ['#include <dolphin/ar.h>', '#include <dolphin/os.h>', '#include "__ar.h"'],
    "/si/": ['#include <dolphin/si.h>', '#include <dolphin/os.h>', '#include "__si.h"'],
    "/vi/": ['#include <dolphin/vi.h>', '#include <dolphin/os.h>', '#include "__vi.h"'],
    "/dsp/": ['#include <dolphin/dsp.h>', '#include <dolphin/os.h>'],
    "/os/": ['#include <dolphin/os.h>'],
}


def source_includes(path: str) -> list[str]:
    """The shipped source's own leading `#include` lines, in order.

    A split unit's includes are part of its shipped context and cannot be inferred from the
    file's directory: AXOut.c includes <dolphin/dsp.h> for DSPTaskInfo, GXTransform.c includes
    <dolphin/gx.h> *and* __gx.h. Rebuilding the list from a marker table dropped exactly the
    header that carried a type the body needs, and the unit then failed to compile with
    "'{' expected" on a type that the original TU never had a problem with.
    """
    p = Path(path)
    if not p.is_file():
        return []
    out: list[str] = []
    for line in p.read_text(errors="replace").splitlines():
        s = line.strip()
        if s.startswith("#include"):
            out.append(s)
            continue
        if not s or s.startswith(("/*", "*", "//")):
            continue
        if s.startswith("#"):
            # a conditional or a define in the header block: keep scanning, but do not carry it
            continue
        break  # first declaration/definition: the header block is over
    # A header included twice in the shipped source (`fake_tgmath.h` under two #if branches) is
    # one include here: the file has no include guard, and the second copy redefines its static
    # functions ("object 'sqrtf(float)' redefined") in a translation unit that compiled fine.
    return list(dict.fromkeys(out))


def headers_for(path: str) -> list[str]:
    own = source_includes(path)
    if own:
        return own
    for marker, lines in HEADERS.items():
        if marker in path:
            return list(lines)
    out = ["#include <dolphin.h>"]
    # The SDK is shipped as one directory per library (src/sdk/ax/AXAlloc.c, src/sdk/mix/mix.c)
    # and the public header for that library is <dolphin/<lib>.h>. <dolphin.h> does not pull
    # every library in, so a unit whose types come from its own library header failed to
    # compile even though the header is in the tree.
    for part in reversed(path.split("/")[:-1]):
        hdr = ROOT / "include" / "dolphin" / f"{part}.h"
        if hdr.is_file():
            line = f'#include <dolphin/{part}.h>'
            if line not in out:
                out.append(line)
            break
    return out


def tree_symbols() -> set[str]:
    """Every symbol the split defines, so an alias only ever targets a real name."""
    out: set[str] = set()
    for f in [ROOT / "config" / "GF7E01" / "symbols.txt"] + sorted(
            (ROOT / "config" / "GF7E01").glob("*/symbols.txt")):
        if f.is_file():
            for line in f.read_text(errors="replace").splitlines():
                name = line.split("=")[0].strip()
                if name and not name.startswith("//"):
                    out.add(name)
    return out


def address_suffixed_aliases(body: str, symbols: set[str]) -> dict[str, str]:
    """`Name_802DE6C0` -> `Name` when the split already defines the real name.

    The retail symbol for a library static carries its address in the split (`DummyCommandBlock`
    has a resolved name, but neighbouring units refer to it as `Name_<addr>`). Where the split
    knows the real name, the alias is mechanical and does not need a compiler round trip.
    """
    out: dict[str, str] = {}
    for m in __import__("re").finditer(r"\b([A-Za-z_]\w*)_([0-9A-Fa-f]{8})\b", body):
        base = m.group(1)
        if base in symbols:
            out[m.group(0)] = base
    return out


def retail_symbol_type(module: str, unit: str) -> str:
    """Retail's binding for the unit's own symbol: 'T' global or 't' local ('' if unknown)."""
    retail = M.unit_paths(module, unit)["retail"]
    if not retail.is_file():
        return ""
    out = subprocess.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", str(retail)],
                         capture_output=True, text=True).stdout
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[2] == unit:
            return parts[1]
    return ""


def emit(sdk: Path, func: str, unit: str, recipe: dict | None = None,
         globalise: bool = False) -> str:
    """Emit one unit's source; `recipe` carries what a wave had to add by hand.

    Some SDK functions reference the library's own private objects. Those are externs whose
    retail name is a split label, and each one has to be stated; a recipe is how a wave records
    the answer once so the emitter reproduces it for every compiler/flag retry afterwards.

    `globalise` strips the source's `static` from the definition. A split unit is one function
    lifted out of its translation unit, and retail's object holds it as a *global* symbol even
    when the SDK source declared it static (dvd.c's state machine is all `static`). Emitting it
    static makes the symbol local, so every other unit that calls it links against nothing - the
    unit still scores 100% and the build fails with "undefined: fn_X referenced from fn_Y".
    """
    recipe = recipe or {}
    body = make_tu.extract(sdk, func)
    if globalise and body:
        # `asm static void F(...)` is still a static definition: the qualifier sits after the
        # `asm` keyword, so a `^static` substitution misses it and the symbol stays local.
        body = re.sub(r"^(?P<pre>(?:asm\s+)?)(?:static\s+)+", r"\g<pre>", body)
    lines = [f"/* {sdk.name}: shipped SDK source, reproduced as the retail object {unit}.",
             " *",
             " * tools/sdk_match.py proved this unit's retail .text is byte-identical to this",
             " * function compiled from src/sdk; the #define gives the definition the retail",
             " * symbol name without touching the body.",
             " */",
             ""]
    lines.append(f"#define {func} {unit}")
    for old, new in address_suffixed_aliases(body, tree_symbols()).items():
        lines.append(f"#define {old} {new}")
    for k, v in (recipe.get("define") or {}).items():
        lines.append(f"#define {k} {v}")
    # An alias has to precede every declaration it renames - *including the ones in the
    # headers*. `#define DSPCheckMailToDSP fn_8014DCB8` emitted after <dolphin/dsp.h> leaves the
    # prototype under the SDK name while every call in the body speaks the retail name, so the
    # call is an implicit-int function and `while (DSPCheckMailToDSP() != 0)` assembles as
    # cmpwi where retail has cmplwi (BOOL is unsigned). Emitting the aliases first makes the
    # header declare the retail name with the header's own type.
    for name, target in (recipe.get("alias") or {}).items():
        lines.append(f"#define {name} {target}")
    lines.append("")
    lines += headers_for(str(sdk))
    lines.append("")
    # The shipped TU's own macros: `BUFFER_MEMSET` is a loop, not a call, and the body the
    # split unit was lifted from saw the loop. They come after the headers (a macro may use a
    # header's type) and before every declaration they can affect.
    for macro in recipe.get("macro") or []:
        lines.extend(str(macro).splitlines())
    # Includes carried over from the SDK source go with the header block: an injected extern
    # whose type comes from a library header (DSPTaskInfo in <dolphin/dsp.h>) is a syntax error
    # if the include is emitted after it.
    late = []
    for block in recipe.get("inject") or []:
        blocks = block if isinstance(block, list) else str(block).splitlines()
        text = "\n".join(blocks)
        if all(l.strip().startswith("#include") or not l.strip() for l in blocks):
            lines.extend(blocks)
        else:
            late.append(blocks)
    # File-local types the unit's own code needs come before any prototype that mentions
    # them; a prototype emitted above its type is a compile error, not a missing identifier.
    for block in recipe.get("type") or []:
        lines.extend(str(block).splitlines())
    for proto in recipe.get("proto") or []:
        lines.append(proto if proto.rstrip().endswith(";") else proto + ";")
    for decl in recipe.get("extern") or []:
        lines.append(decl if decl.rstrip().endswith(";") else decl + ";")
    # File-scope objects the shipped TU defines itself. Declaring them `extern` is enough for
    # most, but a compiler materialises a *defined* array's address differently (it hoists the
    # lis/addi above the intervening calls), so the definition is what reproduces retail's
    # schedule; the build's data_extern post step then points the symbol at the retail data
    # unit so this object owns no storage (see tools/sdk_statics.py). These come after the
    # prototypes: a static initialiser may name a function (`{OnReset, 127}`) whose declaration
    # has to be in scope already.
    for decl in recipe.get("def") or []:
        lines.append(decl if decl.rstrip().endswith(";") else decl + ";")
    # The shipped translation unit's own helpers come after its objects: a helper the emitted
    # function calls may read a file-scope static, and a definition emitted before that static
    # is a compile error. Reproducing the body is what makes the compiler take retail's
    # inlining decision; trim_dead drops the out-of-line copy retail does not own.
    for block in recipe.get("func") or []:
        lines.extend(str(block).splitlines())
        lines.append("")
    for blocks in late:
        lines.extend(blocks)
    lines.append("")
    lines.append(body)
    lines.append("")
    return "\n".join(lines)


def count_sections(obj: Path) -> list[str]:
    return sorted(n for n in M.section_bytes(obj) if n not in (".text",))


def own_binding(obj: Path, name: str) -> str:
    """The binding nm reports for `name` in `obj`: 'T'/'D' global, 't'/'d' local ('' if none)."""
    out = subprocess.run([str(ROOT / "build/tools/binutils/powerpc-eabi-nm"),
                          "--defined-only", str(obj)], capture_output=True, text=True).stdout
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[2] == name:
            return parts[1]
    return ""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--runs", default=str(ROOT / "build" / "scratch" / "sdk_scan" / "runs.json"))
    ap.add_argument("--out", default=str(ROOT / "build" / "scratch" / "sdk_emit"))
    ap.add_argument("--manifest", default="")
    ap.add_argument("--list-joins", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--recipes", default="", help="JSON {unit: {define, extern, proto, alias, "
                    "inject, compiler, flags}} with what a wave had to add by hand")
    args = ap.parse_args(argv)

    runs = json.loads(Path(args.runs).read_text())["runs"]
    recipes = json.loads(Path(args.recipes).read_text()) if args.recipes else {}
    singles = [r for r in runs if len(r["units"]) == 1]
    joins = [r for r in runs if len(r["units"]) > 1]
    if args.list_joins:
        for r in joins:
            print(f"  join {r['size']:5d}B {len(r['units'])}u {r['file']:<32} {r['compiler']:<10} "
                  f"{' '.join(r['units'])}")
        print(f"{len(joins)} join(s), {sum(r['size'] for r in joins)} bytes")
        return 0

    out_dir = Path(args.out)
    out_dir.mkdir(parents=True, exist_ok=True)
    if args.limit:
        singles = singles[: args.limit]
    manifest, failures = [], []
    for r in singles:
        unit = r["units"][0]
        module = r.get("module") or "main"
        key = unit if module == "main" else f"{module}:{unit}"
        src = out_dir / f"{unit}.c"
        obj = out_dir / f"{unit}.o"
        rec = recipes.get(unit) or {}
        flags = list(rec.get("flags") or r.get("flags") or ["-O4,p"])
        retail = M.unit_paths(module, unit)["retail"]
        # Decide the *minimum* post chain the unit needs, by trying the build's own default
        # chain first (link_alias + autopost, which configure.py appends to every unit) and only
        # then the extra renames. install_units.verify and audit_tree run exactly these, so a
        # unit is only called ready for the chain it actually needed - and the chain goes into
        # the manifest as config/<ver>/unit_post.json, so the build reproduces it.
        obj_path = f"build/{VERSION_S}/{'src/' if module == 'main' else module + '/src/'}{unit}.o"
        seen = set()
        candidates = [{"file": r["file"], "func": r["funcs"][0], "compiler": r["compiler"]}]
        candidates += [a for a in (r.get("alts") or []) if a["file"] != r["file"]
                       or a["func"] != r["funcs"][0]]
        score = None
        for cand in candidates:
            ident = (cand["file"], cand["func"])
            if ident in seen:
                continue
            seen.add(ident)
            sdk = ROOT / cand["file"]
            spend = list(rec.get("flags") or cand.get("flags") or r.get("flags") or ["-O4,p"])
            src.write_text(emit(sdk, cand["func"], unit, rec,
                                globalise=retail_symbol_type(module, unit) == "T"))
            compiler = rec.get("compiler") or cand["compiler"]
            ok, log = M.build(src, obj, compiler, spend)
            if not ok:
                failures.append({"unit": unit, "why": "does not compile", "log": log[-400:]})
                continue
            extra = []
            post = None
            for attempt in ("default", "renames"):
                if attempt == "renames":
                    for tool in ("helper_sym.py", "retarget_sym.py", "privdrop.py"):
                        t = ROOT / "tools" / tool
                        if t.is_file():
                            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                                           capture_output=True, check=False)
                            extra.append(tool)
                for tool in ("link_alias.py", "autopost.py"):
                    t = ROOT / "tools" / tool
                    if t.is_file():
                        subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                                       capture_output=True, check=False)
                score = M.score(module, unit, obj)
                if (score.get("pct") == 100.0 and score.get("reloc_equal")
                        and not score.get("extra_sections")):
                    # A unit whose own symbol is local links against nothing: every caller in
                    # the image gets "undefined: fn_X referenced from fn_Y". Scoring cannot see
                    # this, so check the binding the retail object has.
                    want = retail_symbol_type(module, unit)
                    got = own_binding(obj, unit)
                    if want and got and want.isupper() != got.isupper():
                        failures.append({"unit": unit, "why": f"symbol {unit} is {got!r} but "
                                         f"retail has {want!r}", "file": cand["file"],
                                         "func": cand["func"]})
                        score = None
                        break
                    post = " && ".join(f"$python tools/{t} {obj_path} "
                                       f"{retail_path(module, unit)}" for t in extra) if extra else ""
                    break
            if post is not None:
                manifest.append({"unit": key, "src": str(src), "compiler": compiler,
                                 "flags": spend, "post": post})
                break
            if score is not None and score.get("pct") != 100.0:
                # A body that does not even reach 100% .text will not be fixed by another
                # byte-identical source; only keep trying while the code matches and just the
                # symbol references disagree (identical callbacks in different SDK files).
                break
        else:
            if score is not None:
                failures.append({"unit": unit, "why": f"{score.get('pct')}% "
                                 f"reloc_equal={score.get('reloc_equal')} "
                                 f"extra={score.get('extra_sections')}",
                                 "file": r["file"], "func": r["funcs"][0]})
    if args.manifest:
        Path(args.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
    print(json.dumps({"singles_attempted": len(singles), "ready": len(manifest),
                      "failed": len(failures),
                      "bytes_ready": sum(r["size"] for r in singles
                                         if (r["units"][0] if (r.get("module") or "main") == "main"
                                             else f"{r['module']}:{r['units'][0]}")
                                         in {m["unit"] for m in manifest}),
                      "joins_not_emitted": len(joins)}, indent=1))
    for f in failures[:20]:
        print(f"  miss {f['unit']}: {f['why']}  ({f.get('file', '')})")
    if args.manifest:
        print(f"manifest -> {args.manifest}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
