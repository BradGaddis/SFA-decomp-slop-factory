#!/usr/bin/env python3
"""Carve shipped Dolphin SDK functions into single-unit candidate sources (wave w_sdkcarve).

The retail image contains the Dolphin SDK compiled from its own sources, and `src/sdk`
carries that tree, so an unmatched retail unit whose name is an SDK symbol does not need
reconstructing: extract *that one function* from the SDK file and compare the bytes.  A
whole SDK `.c` cannot be installed as the unit because it defines every function of the
file and collides with the sibling units.

Three things stand between "the function's text" and a buildable single-unit source, and
the tool closes each one mechanically, refusing anything it has not just measured:

 1. file-scope state.  A function like `GXSetGPFifo` reads `GPFifo`, `CPUFifo`,
    `CPGPLinked` -- `static` in the SDK file.  They are `extern` data in retail, so the
    candidate declares them `extern` with the SDK declaration's own type (the type decides
    `lbz` vs `lwz`, so a guessed type would change the text).
 2. symbol spelling.  The split renamed those objects `lbl_803868B8`.. so the candidate is
    compiled, its relocations are lined up with retail's by (offset, type), and each
    distinct SDK identifier is renamed to the symbol retail actually records there.  Call
    targets of sibling SDK functions (`__GXFifoReadDisable` -> `fn_80156BAC`) are renamed
    the same way.
 3. the include set.  The SDK file's own includes, then narrower variants.

    python3 tools/w_sdkcarve.py --unit main:__GXSetTmemConfig
    python3 tools/w_sdkcarve.py --from-db --limit 20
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

SDK = ROOT / "src" / "sdk"
DB = ROOT / "scratch" / "data" / "project.db"

RECIPES = [
    ("GC/1.2.5n", ["-O4,p", "-DDEBUG"]),
    ("GC/1.2.5n", ["-O4,p"]),
    ("GC/1.2.5n", ["-O4,p", "-DDEBUG", "-schedule", "off"]),
    ("GC/1.2.5n", ["-O4,p", "-schedule", "off"]),
    ("GC/1.3", ["-O4,p", "-DDEBUG"]),
    ("GC/1.3", ["-O4,p"]),
    ("GC/1.2.5n", ["-O3,p", "-DDEBUG"]),
    ("GC/1.0", ["-O4,p", "-DDEBUG"]),
]

UNDEF_RE = re.compile(r"undefined identifier '([A-Za-z_]\w*)'")


def defs_in(path: Path) -> set[str]:
    out = set()
    for m in re.finditer(r"^[A-Za-z_][\w \*]*\b([A-Za-z_]\w*)\s*\([^;]*\)\s*\{",
                         path.read_text(errors="replace"), re.M):
        out.add(m.group(1))
    return out


def sdk_index() -> dict[str, list[Path]]:
    idx: dict[str, list[Path]] = {}
    for p in sorted(SDK.rglob("*.c")):
        for n in defs_in(p):
            idx.setdefault(n, []).append(p)
    return idx


def extract(path: Path, name: str) -> str | None:
    text = path.read_text()
    for m in re.finditer(rf"(?m)^([A-Za-z_][\w \t\*]*?\b{re.escape(name)}\s*\()", text):
        # skip a prototype: between `name(` and the body there must be no `;`
        close = text.find(")", m.end())
        semi = text.find(";", m.end())
        if close < 0:
            continue
        if 0 <= semi < close:
            continue
        i = text.find("{", close)
        if i < 0:
            continue
        if 0 <= text.find(";", close) < i:
            continue  # a prototype line, not a definition
        depth, j = 0, i
        while j < len(text):
            c = text[j]
            if c == "/" and j + 1 < len(text) and text[j + 1] == "*":
                end = text.find("*/", j + 2)
                j = len(text) if end < 0 else end + 2
                continue
            if c == "/" and j + 1 < len(text) and text[j + 1] == "/":
                end = text.find("\n", j)
                j = len(text) if end < 0 else end
                continue
            if c in "\"'":
                k = j + 1
                while k < len(text):
                    if text[k] == "\\":
                        k += 2
                        continue
                    if text[k] == c:
                        break
                    k += 1
                j = k + 1
                continue
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        return text[m.start():j + 1]
    return None


def includes(path: Path) -> list[str]:
    return [l for l in path.read_text().splitlines() if l.lstrip().startswith("#include")]


# ---------------------------------------------------------------- file-scope declarations
QUAL = re.compile(r"^(?:static|extern|const|volatile|register)\s+")
DECL_RE = re.compile(
    r"^(?P<type>(?:struct\s+|union\s+|enum\s+)?[A-Za-z_]\w*)\s*(?P<stars>\**)\s*"
    r"(?P<name>[A-Za-z_]\w*)\s*(?P<arr>(?:\[[^\]]*\])*)\s*(?:=|;)")


def file_scope(path: Path) -> tuple[dict[str, str], dict[str, str]]:
    """name -> extern declaration (data), name -> signature (functions) at file scope.

    Only top-level, column-0 declarations count; anything inside a function body is
    indented, which is how the SDK sources are written throughout this tree.
    """
    data: dict[str, str] = {}
    funcs: dict[str, str] = {}
    for raw in path.read_text(errors="replace").splitlines():
        if not raw or raw[0] in " \t#/}" or raw.startswith("*"):
            continue
        line = raw.strip()
        line = ATTR.sub("", line)
        seen_quals = []
        while True:
            m = QUAL.match(line)
            if not m:
                break
            seen_quals.append(m.group(0).strip())
            line = line[m.end():]
        if not line.endswith((";", "{", ",")):
            continue
        # function-pointer variable: `void (*LastState)(DVDCommandBlock*);`
        m = re.match(r"^([A-Za-z_]\w*)\s*\(\s*\*\s*([A-Za-z_]\w*)\s*\)\s*\(([^)]*)\)\s*;", line)
        if m:
            data[m.group(2)] = f"{m.group(1)} (*{m.group(2)})({m.group(3)});"
            continue
        # function definition or prototype: `type name(args)` at column 0
        m = re.match(r"^([A-Za-z_][\w \t\*]*?)\b([A-Za-z_]\w*)\s*\(([^;{]*)\)", line)
        if m and "(" in line:
            funcs[m.group(2)] = f"{m.group(1).strip()} {m.group(2)}({m.group(3)});"
            continue
        m = DECL_RE.match(line)
        if m:
            # `volatile`/`const` stay: they decide how the object is read, so dropping
            # them would change the code around the load, not just its spelling.
            keep = " ".join(q for q in seen_quals if q in ("const", "volatile"))
            decl = (keep + " " if keep else "") + \
                f"{m.group('type')} {m.group('stars')}{m.group('name')}{m.group('arr')}"
            # `extern` is not decoration here: without it the line is a *tentative
            # definition*, so the candidate object would define a symbol that retail
            # only references, and the link would see two definitions of it.
            data[m.group("name")] = "extern " + decl + ";"
    return data, funcs


ATTR = re.compile(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)")
TYPEREF = re.compile(r"(?m)^(typedef\s+)?(?:static\s+)?(?:const\s+)?(?:volatile\s+)?"
                     r"(struct|union|enum)\s*\w*\s*\{")


def aggregate_blocks(path: Path) -> list[tuple[list[str], str]]:
    """[(declarator names, snippet)] for file-scope aggregate decls and typedefs.

    `static struct { ... } WaitingQueue[4];` cannot be reduced to a bare `extern` line:
    the anonymous struct's body *is* the type, and the offsets the function uses come
    from it. The block is re-emitted with `static` and any initialiser removed, which is
    a legal declaration that keeps the layout. `typedef struct ... {...} T;` blocks are
    types the body casts through, so they are copied verbatim.
    """
    text = path.read_text(errors="replace")
    out = []
    for m in TYPEREF.finditer(text):
        if m.start() != 0 and text[m.start() - 1] not in "\n;}" and \
                text[text.rfind("\n", 0, m.start()) + 1:m.start()].strip():
            continue
        depth, j = 0, m.end() - 1
        while j < len(text):
            if text[j] == "{":
                depth += 1
            elif text[j] == "}":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        semi = text.find(";", j)
        if semi < 0:
            continue
        tail = text[j + 1:semi]
        snippet = text[m.start():semi + 1]
        names = re.findall(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*(?=[,;]|$)", tail)
        if m.group(1):  # typedef: keep as-is, it defines a type
            names = [n for n in names if n]
        else:
            snippet = re.sub(r"^\s*static\s+", "", snippet)
            snippet = re.sub(r"\s*=\s*\{.*\}", "", snippet, flags=re.S)
            snippet = re.sub(r"\s*=\s*[^;]*;", ";", snippet)
            snippet = "extern " + snippet
        if names:
            out.append((names, snippet))
    return out


def header_variants(base: list[str]) -> list[list[str]]:
    """The file's own includes first, then progressively narrower sets."""
    out = [base]
    priv = [l for l in base if re.search(r'"[^"]+"', l)]
    if priv and priv != base:
        out.append(priv)
    if base[:1] != base:
        out.append(base[:1])
    seen, uniq = set(), []
    for v in out:
        k = tuple(v)
        if k not in seen:
            seen.add(k)
            uniq.append(v)
    return uniq


def compile_once(cpath: Path, built: Path, retail: bytes, compiler: str,
                 flags: list[str]) -> tuple[bool, str, bytes]:
    ok, log = M.build(cpath, built, compiler, list(flags))
    got = M.section_bytes(built).get(".text", b"") if ok else b""
    return ok, log, got


def autodeclare(body: str, src: Path, externs: dict[str, str],
                blocks: list[tuple[list[str], str]] | None = None) -> bool:
    """Add an `extern` declaration for each file-scope name the body needs. Returns changed."""
    data, funcs = file_scope(src)
    changed = False
    for m in re.finditer(r"\b([A-Za-z_]\w*)\b", body):
        n = m.group(1)
        if n in externs:
            continue
        if n in data:
            externs[n] = data[n]
            changed = True
        elif n in funcs:
            # a sibling function of the same SDK file: retail records it under its own
            # symbol, so it is declared here and renamed by reloc_map like the data.
            externs[n] = funcs[n]
            changed = True
    for names, snippet in (blocks or []):
        key = "block:" + names[0]
        if key in externs or not any(n in body for n in names):
            continue
        externs[key] = snippet
        changed = True
    return changed


def rename(text: str, pairs: dict[str, str]) -> str:
    for a, b in sorted(pairs.items(), key=lambda kv: -len(kv[0])):
        if a == b:
            continue
        text = re.sub(rf"\b{re.escape(a)}\b", b, text)
    return text


def reloc_map(cand: Path, retail: Path) -> tuple[dict[str, str], list[str]]:
    """Pair candidate relocations with retail's by (offset, type); return the renames."""
    def split(line: str) -> tuple[str, str, str, str]:
        parts = line.split()
        sym, _, add = parts[2].partition("+")
        if len(parts) > 3:
            add = parts[3]
        return parts[0], parts[1], sym, add

    cr = M.relocations(cand).get(".text", [])
    tr = M.relocations(retail).get(".text", [])
    by_off_t: dict[tuple[str, str], list[tuple[str, str]]] = {}
    for line in tr:
        off, rtype, sym, add = split(line)
        by_off_t.setdefault((off, rtype), []).append((sym, add))
    pairs: dict[str, str] = {}
    missing: list[str] = []
    for line in cr:
        off, rtype, sym, add = split(line)
        want = by_off_t.get((off, rtype))
        if not want:
            missing.append(line)
            continue
        target, tadd = want.pop(0)
        if add != tadd:
            missing.append(f"{off}: addend {add} != {tadd}")
        if sym != target:
            prev = pairs.get(sym)
            if prev is not None and prev != target:
                missing.append(f"{sym}: {prev} != {target} at {off}")
            pairs[sym] = target
    leftovers = [f"{o} {t} {s}{a}" for (o, t), v in by_off_t.items() for s, a in v]
    return pairs, missing + leftovers


def carve(unit: str, out: Path, idx: dict[str, list[Path]],
          override: tuple[Path, str] | None = None) -> dict:
    module, _, stem = unit.rpartition(":")
    module = module or "main"
    paths = M.unit_paths(module, stem)
    if not paths["retail"].is_file():
        return {"unit": unit, "error": "no retail object"}
    retail = M.section_bytes(paths["retail"])
    rtext = retail.get(".text", b"")
    if not rtext:
        return {"unit": unit, "error": "no retail text"}
    if override is not None:
        src, funcname = override[0], override[1]
    else:
        if stem not in idx:
            return {"unit": unit, "error": "unit name is not an SDK symbol"}
        src, funcname = idx[stem][0], stem
    # A bytes-derived carve already knows which recipe produced the retail bytes, so that
    # recipe is tried first: every other recipe is a guaranteed miss and costs a compile.
    recipes = list(RECIPES)
    if override is not None and len(override) >= 4:
        # The bytes already came from this recipe; any other one is a guaranteed miss.
        recipes = [(override[2], list(override[3]))]
    body = extract(src, funcname)
    if body is None:
        return {"unit": unit, "error": f"{funcname} not found in {src}"}
    if funcname != stem:
        # the split's symbol for this unit is a stripped name; the shipped function is
        # the same code under its own name, so only the definition's spelling changes.
        body = re.sub(rf"\b{re.escape(funcname)}\b", stem, body)
    out.mkdir(parents=True, exist_ok=True)
    dest = out / f"{module}__{stem}.c"
    extra = ["-i", f"src/sdk/{src.parent.name}"]
    blocks = aggregate_blocks(src)
    attempts = []
    for vno, hdrs in enumerate(header_variants(includes(src))):
        externs: dict[str, str] = {}
        texts: dict[tuple[str, tuple[str, ...]], str] = {}
        for _round in range(5):
            autodeclare(body, src, externs, blocks)
            text = "\n".join(hdrs) + "\n\n"
            if externs:
                text += "\n".join(externs[n] for n in sorted(externs)) + "\n\n"
            text += body + "\n"
            dest.write_text(text)
            hit = None
            for compiler, rflags in recipes:
                built = dest.with_name(f"{module}__{stem}.v{vno}.o")
                ok, log, got = compile_once(dest, built, rtext, compiler, extra + rflags)
                if not ok:
                    ids = UNDEF_RE.findall(log)
                    added = False
                    data, _f = file_scope(src)
                    for n in ids:
                        if n in data and n not in externs:
                            externs[n] = data[n]
                            added = True
                    for names, snippet in blocks:
                        key = "block:" + names[0]
                        if key in externs:
                            continue
                        if any(n in ids for n in names):
                            externs[key] = snippet
                            added = True
                    attempts.append({"v": vno, "compiler": compiler,
                                     "error": (ids or [log.strip()[-300:]])})
                    if added:
                        break
                    continue
                if got == rtext:
                    hit = (compiler, rflags, built)
                    break
                attempts.append({"v": vno, "compiler": compiler, "flags": rflags,
                                 "error": "text differs", "len": [len(rtext), len(got)]})
            if hit is None:
                continue
            compiler, rflags, built = hit
            pairs, miss = reloc_map(built, paths["retail"])
            attempts.append({"v": vno, "compiler": compiler, "flags": rflags,
                             "pairs": len(pairs), "miss": miss[:4]})
            if pairs:
                renamed = rename(text, pairs)
                dest.write_text(renamed)
                ok2, log2, got2 = compile_once(dest, built, rtext, compiler, extra + rflags)
                if not ok2 or got2 != rtext:
                    attempts.append({"v": vno, "renamed": "text broke", "log": log2[-300:]})
                    dest.write_text(text)
                    continue
            if miss:
                # the recipe is right; what is left is a naming/structure difference
                return {"unit": unit, "module": module, "error": "reloc mismatch",
                        "sdk_src": str(src.relative_to(ROOT)), "src": str(dest),
                        "compiler": compiler, "flags": rflags, "miss": miss[:8],
                        "renamed": pairs}
            sc = M.score(module, stem, built)
            return {"unit": unit, "module": module, "sdk_src": str(src.relative_to(ROOT)),
                    "src": str(dest), "compiler": compiler, "flags": rflags,
                    "extra_flags": extra, "bytes": len(rtext),
                    "text_equal": True, "reloc_equal": sc.get("reloc_equal"),
                    "sections": sc.get("sections"), "pct": sc.get("pct"),
                    "promotable": sc.get("promotable"),
                    "renamed": pairs if pairs else None}
    return {"unit": unit, "module": module, "error": "no exact recipe",
            "sdk_src": str(src.relative_to(ROOT)),
            "tried": [a for a in attempts if a.get("error") in ("text differs",)][:6]
            or attempts[:4]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--from-db", action="store_true")
    ap.add_argument("--from-search", default="",
                    help="w_sdkcarve_search.py JSON: carve stripped-name units by bytes")
    ap.add_argument("--module", default="main")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=1)
    ap.add_argument("--out", default="/var/tmp/w_sdkcarve/src")
    ap.add_argument("--json", default="/var/tmp/w_sdkcarve/carve.json")
    a = ap.parse_args(argv)
    idx = sdk_index()
    units = list(a.unit)
    if a.from_db:
        conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
        rows = conn.execute(
            "select name, text_size from unit where status!='matched' and module=? "
            "order by text_size desc", (a.module,)).fetchall()
        conn.close()
        for name, _sz in rows:
            if name in idx:
                units.append(f"{a.module}:{name}")
    if a.limit:
        units = units[:a.limit]
    overrides: dict[str, tuple[Path, str]] = {}
    if a.from_search:
        for h in json.loads(Path(a.from_search).read_text()):
            u = f"{h['module']}:{h['unit']}"
            overrides[u] = (ROOT / h["file"], h["func"], h["compiler"], list(h.get("flags") or []))
            units.append(u)
    rows: list[dict] = []
    if a.jobs > 1:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(max_workers=a.jobs) as pool:
            futs = [pool.submit(carve, u, Path(a.out), idx, overrides.get(u)) for u in units]
            for f in futs:
                r = f.result()
                rows.append(r)
                print(json.dumps(r)[:700], flush=True)
    else:
        for u in units:
            r = carve(u, Path(a.out), idx, overrides.get(u))
            rows.append(r)
            print(json.dumps(r)[:700], flush=True)
    Path(a.json).parent.mkdir(parents=True, exist_ok=True)
    Path(a.json).write_text(json.dumps(rows, indent=1) + "\n")
    good = [r for r in rows if r.get("reloc_equal")]
    print(f"{sum(1 for r in rows if r.get('text_equal'))}/{len(rows)} text-exact, "
          f"{len(good)} fully scoring, {sum(r['bytes'] for r in good)} B", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
