#!/usr/bin/env python3
"""Census of tools/*.py into `scratch/data/project.db` (table `tool_audit`).

One row per Python tool: size, lines, sha256, first docstring line, whether it
is registered in `tool`, which sibling tools it imports, which CLI switches it
declares, how many other files in the tree mention it, and a proposed
disposition.  Two extra fingerprints separate real duplicates from cosmetic
ones:

    sha256       raw bytes
    norm_sha256  AST with docstrings removed and every literal replaced by its
                 type, so "same code, different docstring/constant" collides

Clusters are written to `tool_cluster`; the behaviour signature is
(local imports, argparse switches, which shared helper calls appear).

    python3 tools/tool_audit.py                 # rescan + print summary
    python3 tools/tool_audit.py --top 30
    python3 tools/tool_audit.py --clusters
    python3 tools/tool_audit.py --path tools/w_s10x_try.py
"""
from __future__ import annotations

import argparse
import ast
import hashlib
import json
import os
import re
import sqlite3
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch/data/project.db"

# Text-ish files that can name a tool.  Build output and the .git store are not
# evidence of an owner: they are regenerated.
TEXT_SUFFIX = {
    ".py", ".sh", ".bash", ".json", ".yml", ".yaml", ".toml", ".cfg", ".ini",
    ".mak", ".mk", ".c", ".h", ".cpp", ".hpp", ".rs", ".js", ".ts",
}
TEXT_NAME = {"Makefile", "makefile", "GNUmakefile", "Justfile", "ninja.build"}
SKIP_DIRS = {".git", "build", "orig", "tools/bin", "tools/compilers",
             "tools/binutils", "node_modules", "__pycache__"}

# Modules imported by a tool that are themselves tools/*.py.
LOCAL_MODS: set[str] = set()


def sha(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


class Norm(ast.NodeTransformer):
    """Erase docstrings and literal values, keep structure."""

    def visit_Expr(self, node):  # noqa: N802
        if isinstance(node.value, ast.Constant) and isinstance(node.value.value, str):
            return None
        return self.generic_visit(node)

    def visit_Constant(self, node):  # noqa: N802
        if isinstance(node.value, str):
            return ast.copy_location(ast.Constant("S"), node)
        if isinstance(node.value, (int, float)) and not isinstance(node.value, bool):
            return ast.copy_location(ast.Constant(0), node)
        return node


def normalise(tree: ast.AST) -> str:
    import copy
    tree = Norm().visit(copy.deepcopy(tree))
    return ast.dump(tree, annotate_fields=False)


def doc_first(tree: ast.AST) -> str:
    d = ast.get_docstring(tree) or ""
    return d.strip().splitlines()[0].strip() if d.strip() else ""


def imports_of(tree: ast.AST) -> list[str]:
    out: list[str] = []
    for n in ast.walk(tree):
        if isinstance(n, ast.Import):
            out += [a.name.split(".")[0] for a in n.names]
        elif isinstance(n, ast.ImportFrom):
            if n.module and n.level == 0:
                out.append(n.module.split(".")[0])
            elif n.level:
                out.append("." * n.level + (n.module or ""))
    return sorted(set(out))


def cli_of(tree: ast.AST) -> list[str]:
    out: list[str] = []
    for n in ast.walk(tree):
        if isinstance(n, ast.Call):
            f = n.func
            name = getattr(f, "attr", None) or getattr(f, "id", None)
            if name == "add_argument":
                for a in n.args[:1]:
                    if isinstance(a, ast.Constant) and isinstance(a.value, str):
                        out.append(a.value)
    return out


def output_shape(tree: ast.AST) -> list[str]:
    """Top-level literal paths the tool writes/reads, for behaviour grouping."""
    out: list[str] = []
    for n in ast.walk(tree):
        if isinstance(n, ast.Constant) and isinstance(n.value, str):
            v = n.value
            if "/" in v and not v.startswith("-") and len(v) < 120:
                out.append(re.sub(r"[0-9]+", "N", v))
    return sorted(set(out))


def is_main(tree: ast.AST) -> bool:
    for n in ast.walk(tree):
        if isinstance(n, ast.If):
            t = ast.dump(n.test)
            if "__name__" in t and "__main__" in t:
                return True
    return False


def read_text(p: Path) -> str | None:
    try:
        if p.stat().st_size > 1_000_000:
            return None
        data = p.read_bytes()
    except OSError:
        return None
    if b"\0" in data[:4096]:
        return None
    try:
        return data.decode("utf-8", "replace")
    except Exception:
        return None


def reference_index(stems: set[str]) -> dict[str, list[str]]:
    """Which files name each tool in a way that implies ownership.

    Two signals only, because a bare word is not a caller: a literal
    ``tools/<stem>.py`` path (config, manifest, shell, docstring command line),
    or a Python import of the module.  Prose that happens to use the word
    "unit" or "match" is not evidence.
    """
    refs: dict[str, list[str]] = defaultdict(list)
    alts = "|".join(re.escape(s) for s in sorted(stems, key=len, reverse=True))
    path_re = re.compile(rf"tools/({alts})\.py\b")
    import_re = re.compile(rf"(?m)^\s*(?:from\s+({alts})\s+import|import\s+({alts})\b)")
    for base, dirs, files in os.walk(ROOT):
        dirs[:] = [d for d in dirs if d not in SKIP_DIRS]
        for fn in files:
            p = Path(base) / fn
            if fn.endswith(".pyc") or (p.suffix not in TEXT_SUFFIX and fn not in TEXT_NAME):
                continue
            rel = str(p.relative_to(ROOT))
            if rel.startswith("scratch/data/"):
                continue
            txt = read_text(p)
            if txt is None:
                continue
            seen = set()
            for m in path_re.finditer(txt):
                seen.add(m.group(1))
            for m in import_re.finditer(txt):
                seen.add(m.group(1) or m.group(2))
            for s in seen:
                refs[s].append(rel)
    return refs


def wave_group(name: str) -> str:
    if name.startswith("w_"):
        parts = name.split("_")
        return "_".join(parts[:2]) if len(parts) > 1 else name
    return ""


def classify(row: dict, registered: set[str], refs: list[str]) -> tuple[str, str]:
    """Propose keep / merge-into / delete / unknown-needs-owner + reason."""
    name = row["stem"]
    other = [r for r in refs if r != row["path"]]
    if name in registered:
        return "keep", "registered in tool"
    if other:
        return "keep", f"unregistered but referenced by {len(other)} file(s)"
    return "unknown-needs-owner", "unregistered, no caller"


CHECKS = [
    ("compileall", [sys.executable, "-m", "compileall", "-q", "tools"], 600),
    ("compileall_tool_py", [sys.executable, "-m", "compileall", "-q", "-x",
                            r"(^|/)(ghidra[^/]*|bin|compilers|binutils)(/|$)", "tools"], 600),
    ("unit_sections_help", [sys.executable, "tools/unit_sections.py", "--help"], 120),
    ("integrate_help", [sys.executable, "tools/integrate.py", "--help"], 120),
    ("install_units_help", [sys.executable, "tools/install_units.py", "--help"], 120),
    ("scoreboard", [sys.executable, "tools/scoreboard.py"], 300),
    ("git_status", ["git", "status", "--porcelain", "src/", "config/"], 120),
    ("gate", [str(ROOT / "build/tools/bin/dtk"), "shasum", "-q", "-c",
              "config/GF7E01/build.sha1"], 600),
]


def record_check(conn: sqlite3.Connection, phase: str) -> int:
    """Run the behaviour-preservation checks and store their exact output hash.

    The hash is what makes before/after comparable: if the text is identical the
    tool behaved identically, and a mismatch names the check that moved.
    """
    conn.executescript("""
        create table if not exists tool_audit_check (
            phase text not null,
            check_name text not null,
            rc integer not null,
            out_sha256 text not null,
            out_bytes integer not null,
            head text,
            ts text not null,
            primary key (phase, check_name)
        );
    """)
    import subprocess
    import datetime
    bad = 0
    for name, cmd, tmo in CHECKS:
        p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=tmo)
        out = p.stdout if name != "compileall" else (p.stdout + p.stderr)
        if name == "scoreboard":
            out = "\n".join(out.splitlines()[:3])
        if name == "git_status":
            out = out.strip()
        h = sha(out.encode())
        head = out.strip().splitlines()[:3]
        conn.execute("insert or replace into tool_audit_check values (?,?,?,?,?,?,?)",
                     (phase, name, p.returncode, h, len(out.encode()),
                      json.dumps(head), datetime.datetime.now().isoformat(timespec="seconds")))
        ok = p.returncode == 0
        if name == "git_status":
            ok = not out.strip()
        if not ok:
            bad += 1
        print(f"  {name:22s} rc={p.returncode:<3} sha={h[:12]} {'ok' if ok else 'FAIL'}"
              + (f"  {head}" if not ok else ""))
    conn.commit()
    return bad


def compare_check(conn: sqlite3.Connection) -> int:
    rows = {r["check_name"]: r for r in conn.execute(
        "select * from tool_audit_check where phase='before'")}
    bad = 0
    for r in conn.execute("select * from tool_audit_check where phase='after' order by check_name"):
        b = rows.get(r["check_name"])
        same = b is not None and b["out_sha256"] == r["out_sha256"] and b["rc"] == r["rc"]
        print(f"  {r['check_name']:22s} {'identical' if same else 'CHANGED'}"
              f"  before={b['out_sha256'][:12] if b else 'missing'}"
              f" after={r['out_sha256'][:12]}")
        if not same:
            bad += 1
    return bad


def calls_of(tree: ast.AST) -> list[str]:
    """Function names invoked, sorted.  This is the behaviour fingerprint: a
    wave tool that calls ``build_like_install`` + ``score`` + ``diff`` does one
    job no matter what its argument parser is called."""
    out: set[str] = set()
    for n in ast.walk(tree):
        if isinstance(n, ast.Call):
            f = n.func
            name = getattr(f, "attr", None) or getattr(f, "id", None)
            if name:
                out.add(name)
    # boilerplate that says nothing about what the tool does
    for junk in ("main", "print", "str", "int", "len", "Path", "open", "join",
                 "format", "append", "items", "get", "add_argument", "parse_args",
                 "mkdir", "exists", "read_text", "write_text", "resolve", "loads",
                 "dumps", "split", "strip", "replace", "glob", "sorted", "set",
                 "list", "dict", "range", "enumerate", "zip", "f-string"):
        out.discard(junk)
    return sorted(out)


def api_calls(tree: ast.AST) -> list[str]:
    """Qualified calls into sibling tools: ``match.score``, ``insn_diff.diff``.

    This is the behaviour fingerprint that survives renaming a local variable or
    retyping an argument parser: the wave tools differ in wording, not in which
    engine they drive.
    """
    alias: dict[str, str] = {}
    frm: dict[str, str] = {}
    for n in ast.walk(tree):
        if isinstance(n, ast.Import):
            for a in n.names:
                alias[a.asname or a.name.split(".")[0]] = a.name.split(".")[0]
        elif isinstance(n, ast.ImportFrom) and n.module and n.level == 0:
            mod = n.module.split(".")[0]
            for a in n.names:
                frm[a.asname or a.name] = f"{mod}.{a.name}"
    out: set[str] = set()
    for n in ast.walk(tree):
        if not isinstance(n, ast.Call):
            continue
        f = n.func
        if isinstance(f, ast.Attribute) and isinstance(f.value, ast.Name):
            root = f.value.id
            if root in alias:
                out.add(f"{alias[root]}.{f.attr}")
        elif isinstance(f, ast.Name) and f.id in frm:
            out.add(frm[f.id])
    return sorted(out)


def token_shingles(tree: ast.AST, k: int = 5) -> set[int]:
    """k-gram shingles over the literal-erased AST, for near-duplicate search."""
    toks = re.findall(r"[A-Za-z_][A-Za-z0-9_]*|\S",
                      ast.dump(Norm().visit(tree), annotate_fields=False))
    return {hash(tuple(toks[i:i + k])) for i in range(max(0, len(toks) - k + 1))}


def near_duplicates(rows: list[dict], shingles: dict[str, set[int]],
                    threshold: float = 0.70) -> list[tuple[str, str, float]]:
    """Jaccard similarity via an inverted shingle index.

    Only pairs that already share a shingle are scored, which keeps this linear
    in the number of shingles rather than quadratic in the number of tools.
    """
    index: dict[int, list[str]] = defaultdict(list)
    for stem, sh in shingles.items():
        for s in sh:
            index[s].append(stem)
    hits: Counter[tuple[str, str]] = Counter()
    for stems in index.values():
        if len(stems) > 120:      # a shingle this common carries no signal
            continue
        for i, x in enumerate(stems):
            for y in stems[i + 1:]:
                hits[(x, y) if x < y else (y, x)] += 1
    out = []
    for (x, y), shared in hits.items():
        # cheap upper bound before the exact Jaccard
        cap = min(len(shingles[x]), len(shingles[y]))
        if cap == 0 or shared / cap < threshold:
            continue
        j = shared / len(shingles[x] | shingles[y])
        if j >= threshold:
            out.append((x, y, round(j, 4)))
    return sorted(out, key=lambda t: -t[2])


def func_dups(trees: dict[str, ast.AST], min_stmts: int = 3) -> list[dict]:
    """Group function bodies that are structurally identical across files.

    Docstrings and literal values are erased, so ``retail_path`` copied from one
    wave to the next with a different hard-coded module name still collides.
    Only bodies of three statements or more are counted: one-line getters are
    noise, not a helper worth extracting.
    """
    groups: dict[str, dict] = {}
    for stem, tree in trees.items():
        for n in ast.walk(tree):
            if not isinstance(n, (ast.FunctionDef, ast.AsyncFunctionDef)):
                continue
            body = [x for x in n.body
                    if not (isinstance(x, ast.Expr) and isinstance(x.value, ast.Constant))]
            if len(body) < min_stmts:
                continue
            key = sha(ast.dump(Norm().visit(ast.Module(body=body, type_ignores=[])),
                               annotate_fields=False).encode())
            g = groups.setdefault(key, {"hash": key, "func": n.name, "files": [],
                                        "lines": (n.end_lineno or n.lineno) - n.lineno + 1})
            if stem not in g["files"]:
                g["files"].append(stem)
    return [g for g in groups.values() if len(g["files"]) >= 2]


PROJECT_MODS = {"match", "insn_diff", "unit_sections", "faithful", "db",
                "integrate", "sweep_par", "sweep", "install_units"}


def primitives(api: str) -> str:
    """The shared engine calls this tool makes, sorted; the real behaviour.

    Args:
        api: comma-joined qualified calls from ``api_calls``.
    """
    return ",".join(sorted(x for x in api.split(",")
                           if x and x.split(".")[0] in PROJECT_MODS))


def register_used(conn: sqlite3.Connection) -> int:
    """Put every unregistered tool that something else actually calls in `tool`.

    "Used" means another file imports it or names its path; a wave script an
    agent ran once from a shell prompt leaves no trace in the tree and is not
    claimed here.  The row is additive: no existing name is overwritten.
    """
    existing = {r[0] for r in conn.execute("select name from tool")}
    rows = conn.execute("""
        select stem, path, doc1, ref_count, refs from tool_audit
        where registered=0 and ref_count>0
        order by ref_count desc, stem""").fetchall()
    added = 0
    for r in rows:
        stem, path, doc1, _n, refs = r
        name = stem if stem not in existing else f"{stem}_py"
        if name in existing:
            continue
        kind = "module" if any(x.endswith(".py") for x in refs.split(",")) else "script"
        conn.execute("""insert into tool (name, kind, path, version, purpose, status, notes)
            values (?,?,?,?,?,?,?)""",
                     (name, kind, f"tools/{stem}.py", None, doc1 or stem,
                      "ready", f"auto-registered by tool_audit: {_n} referencing file(s)"))
        existing.add(name)
        added += 1
    conn.commit()
    return added


class Skeleton(ast.NodeTransformer):
    """Erase every identifier, keep only the program's shape.

    Two scripts that are the same code with renamed variables, a different
    docstring and different constants collide here; that is the strongest
    "copy" tell that survives normal editing.
    """

    def visit_Name(self, node):  # noqa: N802
        node.id = "_"
        return self.generic_visit(node)

    def visit_arg(self, node):  # noqa: N802
        node.arg = "_"
        return self.generic_visit(node)

    def visit_Attribute(self, node):  # noqa: N802
        node.attr = "_"
        return self.generic_visit(node)

    def visit_FunctionDef(self, node):  # noqa: N802
        node.name = "_"
        return self.generic_visit(node)

    visit_AsyncFunctionDef = visit_FunctionDef

    def visit_ClassDef(self, node):  # noqa: N802
        node.name = "_"
        return self.generic_visit(node)

    def visit_Constant(self, node):  # noqa: N802
        v = node.value
        kind = ("str" if isinstance(v, str) else "num" if isinstance(v, (int, float))
                else "bytes" if isinstance(v, bytes) else type(v).__name__)
        return ast.copy_location(ast.Constant(kind), node)


def skeleton(tree: ast.AST) -> str:
    import copy
    return ast.dump(Skeleton().visit(copy.deepcopy(tree)), annotate_fields=False)


def action_class(api: str) -> str:
    """Coarse job the tool performs, from the primitives it calls.

    This is the unit the operator cares about: two scripts in the same class are
    two attempts at one job, even when their text is different.
    """
    a = set(x for x in api.split(",") if x)
    build = any(x.startswith("match.build") or x == "match.build" for x in a)
    score = "match.score" in a
    diff = "insn_diff.diff" in a or "insn_diff.align" in a
    if build and score and diff:
        return "compile+score+word-diff"
    if build and score:
        return "compile+score"
    if score and diff:
        return "score+word-diff"
    if score:
        return "score-only"
    if diff:
        return "word-diff-only"
    if any(x.startswith("sqlite3.") or x.startswith("db.") for x in a):
        return "db/report"
    if any(x.startswith("capstone.") for x in a):
        return "disasm/scan"
    if a & {"struct.unpack", "re.compile", "re.findall", "zlib.decompress"}:
        return "binary/data-scan"
    return "other"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--top", type=int, default=20)
    ap.add_argument("--clusters", action="store_true")
    ap.add_argument("--path", default=None)
    ap.add_argument("--check", choices=["before", "after"], default=None)
    ap.add_argument("--compare", action="store_true")
    ap.add_argument("--register", action="store_true",
                    help="insert unregistered but referenced tools into `tool`")
    ap.add_argument("--db", default=str(DB))
    a = ap.parse_args()

    if a.check or a.compare or a.register:
        conn = sqlite3.connect(a.db, timeout=60)
        conn.row_factory = sqlite3.Row
        bad = 0
        if a.register:
            n = register_used(conn)
            print(f"registered {n} previously unregistered but referenced tool(s)")
        if a.check:
            print(f"checks [{a.check}]:")
            bad += record_check(conn, a.check)
        if a.compare:
            print("before/after:")
            bad += compare_check(conn)
        return 1 if bad else 0

    conn = sqlite3.connect(a.db, timeout=60)
    conn.row_factory = sqlite3.Row
    registered = {r["name"] for r in conn.execute("select name from tool")}
    registered_paths = {r["path"] for r in conn.execute("select path from tool where path is not null")}
    # a tool registered under another name (score_unit -> tools/match.py) still counts
    registered_path_stems = {Path(p).stem for p in registered_paths if p}

    files = sorted((ROOT / "tools").glob("*.py"))
    LOCAL_MODS.update(p.stem for p in files)

    rows: list[dict] = []
    shingles: dict[str, set[int]] = {}
    trees: dict[str, ast.AST] = {}
    for p in files:
        data = p.read_bytes()
        txt = data.decode("utf-8", "replace")
        tree = None
        try:
            tree = ast.parse(txt)
        except SyntaxError as e:
            rows.append({"path": str(p.relative_to(ROOT)), "stem": p.stem, "size": len(data),
                         "lines": txt.count("\n") + 1, "sha": sha(data), "norm": "", "skeleton": "",
                         "doc1": f"<syntax error: {e}>", "imports": "", "calls": "",
                         "cli": "", "out": "", "main": 0, "registered": 0,
                         "group": wave_group(p.stem)})
            continue
        imps = imports_of(tree)
        local = [m for m in imps if m in LOCAL_MODS and m != p.stem]
        rows.append({
            "path": str(p.relative_to(ROOT)),
            "stem": p.stem,
            "size": len(data),
            "lines": txt.count("\n") + 1,
            "sha": sha(data),
            "norm": sha(normalise(tree).encode()),
            "skeleton": sha(skeleton(tree).encode()),
            "doc1": doc_first(tree),
            "imports": ",".join(local),
            "calls": ",".join(calls_of(tree)),
            "api": ",".join(api_calls(tree)),
            "cli": ",".join(cli_of(tree)),
            "out": ",".join(output_shape(tree)),
            "main": int(is_main(tree)),
            "registered": int(p.stem in registered or p.stem in registered_path_stems
                              or str(p.relative_to(ROOT)) in registered_paths),
            "group": wave_group(p.stem),
        })
        shingles[p.stem] = token_shingles(tree)
        trees[p.stem] = tree

    refs = reference_index({r["stem"] for r in rows})

    conn.executescript("""
        drop table if exists tool_audit;
        create table tool_audit (
            path text primary key,
            stem text not null,
            size integer not null,
            lines integer not null,
            sha256 text not null,
            norm_sha256 text,
            skeleton_sha256 text,
            doc1 text,
            registered integer not null,
            local_imports text,
            calls text,
            api text,
            primitives text,
            action_class text,
            cli text,
            out_shape text,
            has_main integer,
            group_name text,
            refs text,
            ref_count integer,
            behaviour_key text,
            variant_key text,
            sim_max real,
            sim_peer text,
            cluster_id integer,
            disposition text,
            reason text
        );
        drop table if exists tool_cluster;
        create table tool_cluster (
            id integer primary key,
            kind text not null,          -- exact | structural | behaviour
            n integer not null,
            canonical text,
            members text,
            signature text
        );
    """)

    # behaviour signature: local imports + invoked helpers + CLI switches +
    # the shape of the paths it reads/writes.
    for r in rows:
        other = [x for x in refs.get(r["stem"], []) if x != r["path"]]
        r["refs_list"] = other
        r["ref_count"] = len(other)
        r["refs"] = ",".join(other[:12])
        sig = "|".join([r["imports"], r["api"]])
        r["behaviour_key"] = sha(sig.encode())[:16]
        r["variant_key"] = sha("|".join([sig, r["cli"], r["out"]]).encode())[:16]
        r["primitives"] = primitives(r["api"])
        r["action_class"] = action_class(r["api"])
        r["disposition"], r["reason"] = classify(r, registered, other)
        r["cluster_id"] = None
        r["sim_max"] = 0.0
        r["sim_peer"] = ""

    # clusters, strongest evidence first; each file lands in the strongest one.
    assigned: dict[str, int] = {}
    clusters: list[dict] = []
    cid = 0
    for kind, field in (("exact", "sha"), ("structural", "norm"), ("skeleton", "skeleton")):
        buckets: dict[str, list[str]] = defaultdict(list)
        for r in rows:
            if r["stem"] in assigned or not r.get(field):
                continue
            buckets[r[field]].append(r["stem"])
        for key, members in sorted(buckets.items(), key=lambda kv: -len(kv[1])):
            if len(members) < 2:
                continue
            cid += 1
            assigned.update({m: cid for m in members})
            for r in rows:
                if r["stem"] in members:
                    r["cluster_id"] = cid
            clusters.append({"id": cid, "kind": kind, "n": len(members),
                             "canonical": sorted(members)[0], "members": members,
                             "signature": key})

    sims = near_duplicates(rows, shingles, threshold=0.40)
    # record each tool's closest structural neighbour, even below clustering
    by_stem = {r["stem"]: r for r in rows}
    for a_, b_, j in sims:
        for x, y in ((a_, b_), (b_, a_)):
            if j > by_stem[x]["sim_max"]:
                by_stem[x]["sim_max"] = j
                by_stem[x]["sim_peer"] = y
    clusters_hi = near_duplicates(rows, shingles, threshold=0.70)
    conn.executescript("drop table if exists tool_similar;"
                       "create table tool_similar (a text, b text, jaccard real);")
    conn.executemany("insert into tool_similar values (?,?,?)", sims)
    # near-duplicate groups via union-find over the >=0.70 graph
    parent: dict[str, str] = {}

    def find(x: str) -> str:
        parent.setdefault(x, x)
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for a_, b_, _j in clusters_hi:
        ra, rb = find(a_), find(b_)
        if ra != rb:
            parent[rb] = ra
    groups: dict[str, list[str]] = defaultdict(list)
    for x in list(parent):
        groups[find(x)].append(x)
    for members in sorted(groups.values(), key=lambda m: -len(m)):
        if len(members) < 2:
            continue
        cid += 1
        assigned.update({m: cid for m in members})
        for r in rows:
            if r["stem"] in members:
                r["cluster_id"] = cid
        clusters.append({"id": cid, "kind": "near", "n": len(members),
                         "canonical": sorted(members)[0], "members": members,
                         "signature": "jaccard>=0.70"})

    # behaviour families: what is left, grouped by what they call and import.
    buckets = defaultdict(list)
    for r in rows:
        if r["stem"] not in assigned:
            buckets[r["behaviour_key"]].append(r["stem"])
    for key, members in sorted(buckets.items(), key=lambda kv: -len(kv[1])):
        if len(members) < 2:
            continue
        cid += 1
        assigned.update({m: cid for m in members})
        for r in rows:
            if r["stem"] in members:
                r["cluster_id"] = cid
        clusters.append({"id": cid, "kind": "behaviour", "n": len(members),
                         "canonical": sorted(members)[0], "members": members,
                         "signature": key})

    dups = func_dups(trees)
    conn.executescript("""drop table if exists tool_func_dup;
        create table tool_func_dup (
            norm_hash text, func_name text, n_files integer, lines integer,
            files text, sample text);""")
    for g in dups:
        conn.execute("insert into tool_func_dup values (?,?,?,?,?,?)",
                     (g["hash"], g["func"], len(g["files"]), g["lines"],
                      json.dumps(g["files"]), ""))
    conn.commit()

    for r in rows:
        r.setdefault("cluster_id", None)

    conn.executemany("""insert into tool_audit
        (path, stem, size, lines, sha256, norm_sha256, skeleton_sha256, doc1, registered, local_imports,
         calls, api, primitives, action_class, cli, out_shape, has_main, group_name, refs, ref_count,
         behaviour_key, variant_key, sim_max, sim_peer, cluster_id, disposition, reason)
        values (:path,:stem,:size,:lines,:sha,:norm,:skeleton,:doc1,:registered,:imports,:calls,:api,
                :primitives,:action_class,:cli,:out,:main,:group,:refs,:ref_count,:behaviour_key,
                :variant_key,:sim_max,:sim_peer,:cluster_id,:disposition,:reason)""", rows)
    conn.executescript("""drop table if exists tool_family;
        create table tool_family (
            primitives text primary key,
            n integer not null,
            n_wave integer not null,
            members text);""")
    fam = defaultdict(list)
    for r in rows:
        fam[r["primitives"]].append(r["stem"])
    conn.executemany("insert into tool_family values (?,?,?,?)",
                     [(k, len(v), sum(m.startswith("w_") for m in v), json.dumps(v))
                      for k, v in sorted(fam.items(), key=lambda kv: -len(kv[1]))])

    # Wave groups as the operator sees them: size, registered share, who calls
    # them.  This is the ranked list for deciding what a wave left behind.
    conn.executescript("""drop table if exists tool_group;
        create table tool_group (
            group_name text primary key, n integer, bytes integer,
            registered integer, referenced integer, members text);""")
    grp: dict[str, list[dict]] = defaultdict(list)
    for r in rows:
        grp[r["group"]].append(r)
    conn.executemany("insert into tool_group values (?,?,?,?,?,?)",
                     [(k, len(v), sum(x["size"] for x in v),
                       sum(x["registered"] for x in v),
                       sum(1 for x in v if x["ref_count"]),
                       json.dumps(sorted(x["stem"] for x in v)))
                      for k, v in sorted(grp.items(), key=lambda kv: -len(kv[1]))])
    conn.executemany("""insert into tool_cluster (id,kind,n,canonical,members,signature)
        values (:id,:kind,:n,:canonical,:members,:signature)""",
                     [{**c, "members": json.dumps(c["members"])} for c in clusters])
    conn.commit()

    total = len(rows)
    reg = sum(r["registered"] for r in rows)
    dispo = Counter(r["disposition"] for r in rows)
    print(f"tools/*.py       {total}")
    print(f"registered       {reg}")
    print(f"unregistered     {total - reg}")
    print(f"distinct sha     {len({r['sha'] for r in rows})}")
    print(f"distinct norm    {len({r['norm'] for r in rows if r['norm']})}")
    print(f"distinct skeleton {len({r['skeleton'] for r in rows if r['skeleton']})}")
    print(f"distinct behav   {len({r['behaviour_key'] for r in rows})}")
    print(f"clusters         {len(clusters)} (exact {sum(c['kind']=='exact' for c in clusters)},"
          f" skeleton {sum(c['kind']=='skeleton' for c in clusters)},"
          f" near {sum(c['kind']=='near' for c in clusters)},"
          f" behaviour {sum(c['kind']=='behaviour' for c in clusters)})")
    print(f"similar pairs    {len(sims)}  (jaccard>=0.40)")
    for k, v in dispo.most_common():
        print(f"  {k:22s} {v}")
    print("\nlargest clusters:")
    for c in sorted(clusters, key=lambda c: -c["n"])[:a.top]:
        print(f"  #{c['id']:<4} {c['kind']:11s} n={c['n']:<3} {c['canonical']}")
    print("\nbehaviour families (shared engine calls):")
    for k, v in sorted(fam.items(), key=lambda kv: -len(kv[1]))[:12]:
        print(f"  n={len(v):<3} w_={sum(m.startswith('w_') for m in v):<3} {k or '(no project calls)'}")
    print("\naction classes:")
    for k, v in Counter(r["action_class"] for r in rows).most_common():
        print(f"  {v:4d}  {k}")
    print("\nduplicated function bodies (>=3 statements, >=2 files):")
    for g in sorted(dups, key=lambda g: -len(g["files"]))[:15]:
        print(f"  n={len(g['files']):<3} {g['func']:<22} {g['lines']:>3} lines  "
              f"{', '.join(g['files'][:6])}")
    if a.clusters:
        for c in sorted(clusters, key=lambda c: -c["n"]):
            print(f"\n#{c['id']} {c['kind']} n={c['n']}: {', '.join(c['members'])}")
    if a.path:
        r = conn.execute("select * from tool_audit where path=?", (a.path,)).fetchone()
        print(dict(r) if r else "not found")
    return 0


if __name__ == "__main__":
    sys.exit(main())
