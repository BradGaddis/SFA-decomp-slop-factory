#!/usr/bin/env python3
"""Match a multi-function unit that is a *subset* of a shipped SDK translation unit.

`tools/sdk_run_sweep.py` looks a unit's whole .text up as a contiguous run of functions
from one compiled SDK source. Most of the large unmatched units are not runs: the retail
build's TU inlined some functions away (so their bodies never appear) and kept others in
source order, and the split then cut the address range into units. The unit's .text is
therefore an in-order *subsequence* of the compiled TU's function bodies.

Two facts make this cheap to prove and to reproduce:

  * the subsequence can be found greedily against one compile per source, and
  * the functions that retail inlined away are exactly the ones missing from the
    subsequence: marking them `__inline` in a copy of the shipped source reproduces the
    retail .text byte for byte (mwcc then inlines their bodies where they are called and
    emits no standalone copy), with no hand editing of any body.

`--rename` closes the last gap automatically: when a candidate's relocation at retail's
offset has retail's type but our symbol name, the name is ours to choose, so a `#define`
of our name to retail's is added and the unit is re-scored. Worked example: GXSetMisc is
GXSetMisc.c's 33 functions reduced to the 22 retail kept, exact at GC/1.2.5n/-O4,p.

    python3 tools/sdk_tu.py --reach /var/tmp/w_big2/reach_all.json \\
        --out /var/tmp/w_big2/tu --manifest /var/tmp/w_big2/tu.json
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sdk_match as S  # noqa: E402
import sdk_statics  # noqa: E402

COMPILERS = ["GC/1.2.5n", "GC/1.0", "GC/1.3", "GC/2.6", "GC/2.0"]
FLAGSETS = [["-O4,p"], ["-O4,p", "-schedule", "off"]]
DEF = re.compile(r"^(?P<pre>(?:static\s+|__inline\s+|inline\s+|asm\s+)*)"
                 r"(?P<ret>(?:[A-Za-z_]\w*[\s\*]+)+?)\b(?P<name>[A-Za-z_]\w*)\s*\("
                 r"(?P<args>[^;{]*)\)\s*\{", re.M)


def top_level_defs(text: str) -> list[tuple[str, int, int]]:
    """[(name, start, end)] for every top-level function definition, in file order."""
    out = []
    for m in DEF.finditer(text):
        i = m.end() - 1
        depth = 0
        while i < len(text):
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        out.append((m.group("name"), m.start(), i + 1))
    return out


def compile_source(src: Path, compiler: str, flags: list[str], objdir: Path):
    # The object name must not contain a comma: wibo re-parses the command line and splits
    # `-o .../GC_1.2.5n-O4,p.o` at the comma, failing with "Unexpected additional argument".
    tag = re.sub(r"[^A-Za-z0-9_.]", "_", compiler + "-" + "-".join(flags))
    obj = objdir / tag / (src.name + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    if not obj.is_file():
        ok, _log = M.build(src, obj, compiler, flags)
        if not ok:
            return None
    data = M.section_bytes(obj).get(".text", b"")
    return [(n, data[o:o + s], o, s) for n, o, s in S.func_ranges(obj)] or None


def subsequence(funcs: list[tuple], retail: bytes) -> list[str] | None:
    """Greedy in-order cover of `retail` by whole function bodies; None if it does not fit."""
    pos, i, keep = 0, 0, []
    while pos < len(retail):
        hit = None
        for j in range(i, len(funcs)):
            body = funcs[j][1]
            if body and retail.find(body, pos, pos + len(body)) == pos:
                hit = j
                break
        if hit is None:
            return None
        keep.append(funcs[hit][0])
        pos += len(funcs[hit][1])
        i = hit + 1
    return keep if pos == len(retail) else None


def retail_symbols(module: str, unit: str) -> list[tuple[str, str]]:
    """[(name, type)] for the retail unit's function symbols, in address order."""
    retail = M.unit_paths(module, unit)["retail"]
    out = subprocess.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only",
                          str(retail)], capture_output=True, text=True).stdout
    rows = []
    for line in out.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in ("T", "t"):
            rows.append((int(p[0], 16), p[3], p[2]))
    return [(n, t) for _, n, t in sorted(rows)]


def retail_names(module: str, unit: str) -> list[str]:
    """Function symbols of the retail unit, in address order."""
    return [n for n, _t in retail_symbols(module, unit)]


def emit(src: Path, keep: list[str], names: list[str], defines: dict[str, str],
         globalise: set[str] | None = None, inline_dropped: bool = False) -> str:
    """A copy of the shipped source holding only the retail unit's functions.

    `globalise` names the functions retail exports but the shipped source declares
    `static` (dvd.c's state machine, EXIBios.c's __EXIProbe): the split unit's symbol is
    global, and a local definition leaves every other unit that calls it unresolved.
    """
    globalise = globalise or set()
    text = src.read_text(errors="replace")
    # A `static` prototype above a globalised definition still gives it internal linkage
    # (EXIBios.c forward-declares `static int __EXIProbe(s32);`), so the prototype has to
    # lose the qualifier as well.
    for name in globalise:
        text = re.sub(r"(?m)^(static\s+)(?=[\w \*]*?\b" + re.escape(name) + r"\s*\()", "", text)
    kept = set(keep)
    out, pos = [], 0
    for name, s, e in top_level_defs(text):
        out.append(text[pos:s])
        if name in kept:
            body = text[s:e]
            if name in globalise:
                body = re.sub(r"^(?:(?:static)\s+)+", "", body)
            out.append(body)
        elif inline_dropped:
            # A function retail does not keep as its own body but whose body retail *did*
            # inline into a retained caller (GXDrawDone carries GXSetDrawDone's and
            # GXWaitDrawDone's code). The definition has to stay visible or the caller
            # compiles to a call instead. `static` would leave a local marker symbol that
            # the linker binds this object's other references to (every call in main.dol
            # then lands 0x40 bytes early while the object still scores 100%), so the
            # definition is emitted as a weak non-static `__inline` and trim_dead turns it
            # into a plain undefined reference afterwards.
            body = re.sub(r"^(?:(?:static|inline|__inline)\s+)+", "", text[s:e])
            out.append("static __inline " + body)
        pos = e
    out.append(text[pos:])
    head = []
    for old, new in defines.items():
        head.append(f"#define {old} {new}")
    for old, new in zip(keep, names):
        if old != new:
            head.append(f"#define {old} {new}")
    return "\n".join(head) + "\n" + "".join(out)


def rename_from(got: Path, retail: Path, ours: set[str]) -> dict[str, str]:
    """`{our symbol: retail symbol}` for relocations that differ only in the name.

    The type and offset must already agree: that is what makes the rename a naming fact
    rather than a guess. `ours` is accepted for symmetry with the caller but not required -
    a *call* to an SDK function we do not define is renamed just the same, and the build
    then links against the retail symbol directly.
    """
    a, b = M.relocations(got), M.relocations(retail)
    fix = {}
    for sec in b:
        if len(a.get(sec, [])) != len(b[sec]):
            continue  # a length mismatch is a structural difference, not a rename
        for x, y in zip(a.get(sec, []), b[sec]):
            px, py = x.split(), y.split()
            if len(px) == 3 and len(py) == 3 and px[0] == py[0] and px[1] == py[1]:
                name = px[2].split("+")[0]
                if name != py[2].split("+")[0]:
                    fix[name] = py[2].split("+")[0]
    return fix


def ours_defined(obj: Path) -> set[str]:
    out = subprocess.run([str(M.BIN / "powerpc-eabi-nm"), "--defined-only", str(obj)],
                         capture_output=True, text=True).stdout
    return {l.split()[-1] for l in out.splitlines() if l.split()}


def extern_args(obj: Path, retail: Path) -> list[str]:
    """`data_extern.py` arguments that give up storage the retail unit does not own.

    `sdk_statics.externize_args` covers sections whose symbols carry real names. A section
    whose only symbols are the compiler's own pool entries (`@8`, `...data.0`) is skipped
    there, which is right for a *referenced* pool constant (pool_sym retargets those) but
    wrong for a table left behind by a function that has since been trimmed: nothing
    references it, it only occupies bytes, and the linker would shift every later symbol in
    that section. Those sections are dropped here by name.
    """
    args = sdk_statics.externize_args(obj, retail)
    covered = {a.split("=", 1)[0] for a in args if a.startswith(".")}
    have = set(M.section_bytes(retail)) | set(M.nobits_symbols(retail))
    for sec, syms in sorted(sdk_statics.section_symbols(obj).items()):
        if sec == ".text" or sec in have or sec in covered or not syms:
            continue
        name = [n for _v, n in sorted(syms) if not n.startswith("...")][0]
        args += ["--section", f"{sec}={name}"]
        args += ["--sym", f"{name}={name}"]
    return args


def extra_functions(obj: Path, retail: Path) -> list[str]:
    """Symbols this object defines whose body the retail unit does not contain.

    The shipped SDK sources are a later revision than the one the game was built from:
    they carry helpers and public entry points that exist nowhere in this unit's address
    range. mwcc emits them anyway, so the object is longer than the retail .text; every
    later unit would then move. tools/trim_dead.py drops them from the object without
    moving anything else.
    """
    rt = M.section_bytes(retail).get(".text", b"")
    out = subprocess.run([str(M.BIN / "powerpc-eabi-nm"), "-S", "--defined-only",
                          str(obj)], capture_output=True, text=True).stdout
    mine = M.section_bytes(obj).get(".text", b"")
    names = []
    for line in out.splitlines():
        p = line.split()
        if len(p) != 4 or p[2] not in ("T", "t", "W"):
            continue
        off, size, name = int(p[0], 16), int(p[1], 16), p[3]
        body = mine[off:off + size]
        if body and body not in rt:
            names.append(name)
    return names


def post_chain(obj: Path, retail: Path) -> None:
    for tool in ("link_alias.py", "reloc_offset_alias.py", "autopost.py"):
        t = ROOT / "tools" / tool
        if t.is_file():
            subprocess.run([sys.executable, str(t), str(obj), str(retail)],
                           capture_output=True, check=False)


def one(job, sources, out: Path, matrix) -> dict | None:
    row = job
    module, unit = row["module"], row["name"]
    retail = M.unit_paths(module, unit)["retail"]
    want = M.section_bytes(retail).get(".text", b"")
    if not want:
        return None
    head = want[:16]
    best = None
    for src in sources.get(head, []):
        for compiler, flags in matrix:
            funcs = compile_source(src, compiler, flags, out / "obj")
            if not funcs:
                continue
            keep = subsequence(funcs, want)
            if not keep:
                continue
            syms = retail_symbols(module, unit)
            names = [n for n, _t in syms]
            # globalise is keyed by the *shipped source* name, not retail's: emit() looks
            # the name up while rewriting the definition it found in the source.
            glob = {n for n, t in syms if t == "T"}
            globalise = {k for k, n in zip(keep, names) if n in glob}
            if len(names) != len(keep):
                # The retail unit's symbol table is the ground truth for which functions
                # survived; a count mismatch means the cover is a coincidence, not a proof.
                continue
            # Two shapes, cheapest first. Dropping every function the retail unit does not
            # keep is right when the retained bodies call them out of line (the usual case:
            # the caller's relocation names the dropped function). It is wrong when retail
            # inlined their bodies into a retained caller, which shows up as a text
            # mismatch and is retried with those definitions kept as weak `__inline`.
            for inline_dropped in (False, True):
                defines: dict[str, str] = {}
                for _round in range(4):
                    cand = out / f"{module}__{unit}.c"
                    cand.write_text(emit(src, keep, names, defines, globalise,
                                         inline_dropped))
                    obj = out / "obj" / f"{module}__{unit}.o"
                    ok, log = M.build(cand, obj, compiler, flags)
                    if not ok:
                        best = best or {
                            "unit": f"{module}:{unit}", "pct": 0.0, "src": str(src),
                            "compiler": compiler, "flags": flags,
                            "why": log.strip().splitlines()[-1][:160] if log else "build"}
                        break
                    sc = M.score(module, unit, obj, retail)
                    trim = extra_functions(obj, retail)
                    if trim:
                        # A later SDK revision's extra bodies: drop them so the object is
                        # exactly the retail .text length (this is also what keeps every
                        # later unit's address stable in the link).
                        subprocess.run([sys.executable, str(ROOT / "tools" / "trim_dead.py"),
                                        str(obj), *trim], capture_output=True, cwd=ROOT,
                                       check=False)
                        sc = M.score(module, unit, obj, retail)
                    if sc["pct"] == 100.0:
                        # Rename every symbol the object still calls by its shipped name
                        # *before* the post chain: the build applies only the post steps
                        # recorded in unit_post.json, so a rename that exists only in this
                        # scratch object's post chain comes back as an undefined symbol
                        # ("undefined: GXGetGPFifo") at the link gate.
                        fix = rename_from(obj, retail, ours_defined(obj))
                        if fix and not any(k in defines for k in fix):
                            defines.update(fix)
                            continue
                        post_chain(obj, retail)
                        sc = M.score(module, unit, obj, retail)
                        post = ""
                        # Storage this object owns but the retail unit does not: the
                        # shipped TU's file-scope statics. They must be given up, or the
                        # linker places a private copy and every later symbol in that
                        # section moves. Empty for a unit that owns no storage.
                        args = extern_args(obj, retail)
                        if args:
                            subprocess.run([sys.executable,
                                            str(ROOT / "tools" / "data_extern.py"),
                                            str(obj), *args], capture_output=True,
                                           cwd=ROOT, check=False)
                            sc = M.score(module, unit, obj, retail)
                        if trim or args:
                            post = sdk_statics.post_command(module, unit, trim, args)
                        hit = {"unit": f"{module}:{unit}", "pct": sc["pct"],
                               "src": str(cand), "compiler": compiler, "flags": flags,
                               "reloc_equal": sc["reloc_equal"],
                               "extra": sc["extra_sections"],
                               "hit": sc["pct"] == 100.0 and sc["reloc_equal"]
                               and not sc["extra_sections"]}
                        if hit["hit"]:
                            hit["post"] = post
                            return hit
                        best = best or hit
                    fix = rename_from(obj, retail, ours_defined(obj))
                    if not fix or any(k in defines for k in fix):
                        best = best or {"unit": f"{module}:{unit}", "pct": sc["pct"],
                                        "src": str(src), "compiler": compiler,
                                        "flags": flags}
                        break
                    defines.update(fix)
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--reach", required=True)
    ap.add_argument("--out", default="/var/tmp/w_tu")
    ap.add_argument("--manifest", default="")
    ap.add_argument("--json", default="")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args(argv)

    out = Path(a.out)
    (out / "obj").mkdir(parents=True, exist_ok=True)
    units = json.loads(Path(a.reach).read_text())["reachable"]
    if a.limit:
        units = units[: a.limit]
    matrix = [(cc, list(fl)) for cc in COMPILERS for fl in FLAGSETS]
    srcs = sorted((ROOT / "src" / "sdk").rglob("*.c"))

    # Which source can start this unit: index every source's first function bytes.
    sources: dict[bytes, list[Path]] = {}
    for src in srcs:
        funcs = compile_source(src, COMPILERS[0], FLAGSETS[0], out / "obj")
        if funcs:
            for body in {f[1][:16] for f in funcs if len(f[1]) >= 16}:
                sources.setdefault(body, []).append(src)
    print(f"{len(srcs)} sources, {len(sources)} first-body keys, {len(units)} units",
          flush=True)

    manifest, report = [], []
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for res in ex.map(lambda u: one(u, sources, out, matrix), units):
            if not res:
                continue
            report.append(res)
            print(f"  {res.get('pct',0):6.2f} {res['unit']:32s} {res.get('compiler','')} "
                  f"{' '.join(res.get('flags', []))}", flush=True)
            if res.get("hit"):
                # install_units.py keys unit_mw.json/unit_flags.json by the *bare* unit
                # name and configure.py looks the flags up that way; a "main:" prefix is
                # accepted by install's split check but silently loses the compiler and
                # flag override, so the object is rebuilt at the project default (GC/2.6)
                # and the unit stops matching. tools/manifest_resolve.py strips it for the
                # same reason.
                key = res["unit"].rpartition(":")[2] or res["unit"]
                manifest.append({"unit": key, "src": res["src"],
                                 "compiler": res["compiler"], "flags": res["flags"],
                                 "post": res.get("post", "")})
    report.sort(key=lambda r: -r.get("pct", 0))
    print(f"{len(manifest)} hits / {len(report)} candidates", flush=True)
    if a.manifest:
        Path(a.manifest).write_text(json.dumps(manifest, indent=1) + "\n")
    if a.json:
        Path(a.json).write_text(json.dumps(report, indent=1) + "\n")
    return 0 if manifest else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
