#!/usr/bin/env python3
"""Declaration context and header lint: what a body must declare, and what it declares wrong.

WHY THIS EXISTS
---------------
5,220 findings reference declarations, arity and signatures; 4,931 matched sources include
`types.h` but 1,265 still declare their own typedefs and 3,268 their own externs. The
project's real header mechanism is the TU prelude: declarations proven by matched siblings.
`tu_decls` reconciles them, but only 47 of 5,776 clusters have a reconciled row, and the
consumer side (`reuse_tu_decls`, `callee_signature`, `lift_prelude`) is split across three
calls plus a CLI.

  decl_context  one call: cluster, peer declarations with provenance, callee targets with
                observed arity and any proven declaration, conflicts, a ready-to-paste
                prelude built ONLY from proven declarations, and a `needs` list for callees
                that have no proof (observed arity, never an invented type).
  header_lint   compile-free checks: local prototypes that duplicate a system/libc/SDK
                declaration, duplicate local prototypes with different signatures,
                prelude-unsafe constructs (__declspec, directives, split typedefs) that
                silently kill an m2c lift, and redundant typedefs of types.h.

Neither tool compiles; neither writes source. `decl_context` reads the split assembly through
callee_signature (read-only).
"""
from __future__ import annotations

import re
import time
from functools import lru_cache
from pathlib import Path

import paths

ROOT = paths.ROOT
_TYPE_NAMES = {"u8", "u16", "u32", "u64", "s8", "s16", "s32", "s64",
               "f32", "f64", "BOOL", "TRUE", "FALSE"}
_PROTO = re.compile(r"^[ \t]*(?:extern[ \t]+)?(?:[A-Za-z_][\w \t\*]*?)[ \t\*]"
                    r"([A-Za-z_]\w*)[ \t]*\(([^;{}]*)\)[ \t]*;", re.M)
_EXTERN = re.compile(r"^[ \t]*extern[ \t]+([^;]+);", re.M)
_TYPEDEF = re.compile(r"^[ \t]*typedef[ \t]+([^;]+);", re.M)
_LOCAL_FN = re.compile(r"^[ \t]*(?:static[ \t]+)?(?:[A-Za-z_][\w \t\*]*?)[ \t\*]"
                       r"([A-Za-z_]\w*)[ \t]*\(([^;{}]*)\)[ \t]*\{", re.M)


def _resolve(unit: str):
    from paths import resolve_unit  # noqa: PLC0415
    resolved = resolve_unit(unit)
    return resolved["module"], resolved["unit"], f"{resolved['module']}:{resolved['unit']}"


def _norm(text: str) -> str:
    return re.sub(r"\s+", " ", (text or "").strip())


def _signature_key(params: str) -> tuple:
    """Parameter count plus a name-stripped normal form, for a cheap signature compare."""
    params = _norm(params)
    if params in ("", "void"):
        return (0, "")
    parts = [p.strip() for p in params.split(",")]
    shapes = []
    for part in parts:
        words = re.findall(r"[A-Za-z_]\w*|\*", part)
        # Last identifier is usually the parameter name; keep type-looking words.
        if len(words) > 1 and words[-1] not in ("void", "int", "char", "short", "long",
                                                "float", "double", "unsigned", "signed"):
            words = words[:-1]
        shapes.append(" ".join(words))
    return (len(parts), "|".join(shapes))


def _header_files() -> list[Path]:
    files: list[Path] = []
    for base in (ROOT / "include", ROOT / "src" / "sdk"):
        if base.is_dir():
            files.extend(base.rglob("*.h"))
    return files


def _system_prototypes() -> dict[str, list[dict]]:
    stamps = tuple(sorted((str(p), p.stat().st_mtime_ns, p.stat().st_size)
                          for p in _header_files()))
    return _system_prototypes_cached(stamps)


@lru_cache(maxsize=2)
def _system_prototypes_cached(stamps: tuple) -> dict[str, list[dict]]:
    out: dict[str, list[dict]] = {}
    for name, _mtime, _size in stamps:
        path = Path(name)
        try:
            text = path.read_text(errors="replace")
        except OSError:
            continue
        for match in _PROTO.finditer(text):
            symbol, params = match.group(1), _norm(match.group(2))
            if symbol in ("if", "for", "while", "switch", "return", "sizeof"):
                continue
            out.setdefault(symbol, []).append(
                {"header": str(path.relative_to(ROOT)), "params": params,
                 "key": _signature_key(params)})
    return out


def _parse_declarations(text: str) -> dict:
    prototypes = [{"symbol": m.group(1), "params": _norm(m.group(2)),
                   "key": _signature_key(m.group(2)), "text": _norm(m.group(0))}
                  for m in _PROTO.finditer(text or "")]
    externs = [{"text": _norm(m.group(0)), "symbols": re.findall(r"([A-Za-z_]\w*)",
                                                                m.group(1))}
               for m in _EXTERN.finditer(text or "")]
    typedefs = [{"text": _norm(m.group(0)), "name": (_norm(m.group(1)).split()[-1]
                                                    if _norm(m.group(1)).split() else "")}
                for m in _TYPEDEF.finditer(text or "")]
    return {"prototypes": prototypes, "externs": externs, "typedefs": typedefs}


def _source_text(unit: str, module: str, name: str) -> tuple[str | None, str | None]:
    try:
        import db  # noqa: PLC0415
        con = db.connect()
        con.row_factory = __import__("sqlite3").Row
        try:
            row = con.execute("SELECT c_path FROM unit WHERE module=? AND name=?",
                              (module, name)).fetchone()
            if row and row["c_path"]:
                path = ROOT / row["c_path"]
                if path.is_file():
                    return path.read_text(errors="replace"), row["c_path"]
            row = con.execute(
                "SELECT path FROM candidate WHERE unit=? AND path IS NOT NULL "
                "ORDER BY ts DESC LIMIT 1", (unit,)).fetchone()
            if row and row["path"]:
                path = ROOT / row["path"]
                if path.is_file():
                    return path.read_text(errors="replace"), row["path"]
        finally:
            con.close()
    except Exception:  # noqa: BLE001
        return None, None
    return None, None


_DECL_START = re.compile(
    r"^(?:extern\b|typedef\b|static\b|const\b|volatile\b|"
    r"(?:unsigned|signed|void|char|short|int|long|float|double|"
    r"u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|BOOL|M2C_UNK|"
    r"[A-Za-z_]\w*)\s+(?:\*+\s*)?[A-Za-z_]\w*\s*[\(\[])")


def _decl_lines(text: str) -> list[str]:
    """Only the declaration lines of a blob: definitions, bodies and statements dropped."""
    clean = re.sub(r"/\*.*?\*/", "", text or "", flags=re.S)
    out = []
    for line in clean.splitlines():
        line = _norm(line)
        if not line or "{" in line or "}" in line or "=" in line:
            continue
        if not line.endswith(";") or not _DECL_START.match(line):
            continue
        if line.split("(", 1)[0].strip().split()[-1] in (
                "if", "for", "while", "switch", "return", "goto"):
            continue
        out.append(line)
    return out


def header_lint(unit: str | None = None, text: str | None = None,
                source: str | None = None) -> dict:
    """Compile-free declaration lint for one body or one unit's current source.

    Reports system-header collisions, conflicting local prototypes, prelude-unsafe
    constructs and redundant typedefs. Never compiles, never writes.
    """
    started = time.time()
    full = None
    if text is None and source:
        try:
            text = paths.input_path(source).read_text(errors="replace")
        except (OSError, ValueError) as exc:
            return {"tool": "header_lint", "error": f"source unreadable: {exc}"}
    if text is None and unit:
        module, name, full = _resolve(unit)
        text, source = _source_text(full, module, name)
    if text is None:
        return {"tool": "header_lint", "error": "pass unit=, source= or text="}
    declarations = _parse_declarations(text)
    system = _system_prototypes()
    items = []
    severity = {"error": 0, "warn": 0, "info": 0}

    for proto in declarations["prototypes"]:
        for known in system.get(proto["symbol"], []):
            if known["key"] != proto["key"]:
                items.append({
                    "kind": "system-redeclaration", "severity": "warn",
                    "symbol": proto["symbol"], "local": proto["params"],
                    "header": known["header"], "header_params": known["params"],
                    "why": ("a system header already declares this symbol with a different "
                            "parameter shape; the compiler will refuse or silently use the "
                            "header's prototype"),
                })
                severity["warn"] += 1
                break
    by_symbol: dict[str, list[dict]] = {}
    for proto in declarations["prototypes"]:
        by_symbol.setdefault(proto["symbol"], []).append(proto)
    for symbol, rows in by_symbol.items():
        keys = {row["key"] for row in rows}
        if len(keys) > 1:
            items.append({"kind": "conflicting-local-prototypes", "severity": "error",
                          "symbol": symbol,
                          "params": [row["params"] for row in rows],
                          "why": "one symbol is declared with two different signatures"})
            severity["error"] += 1
    if "__declspec" in text:
        items.append({"kind": "prelude-unsafe", "severity": "info",
                      "construct": "__declspec(...)",
                      "why": ("legal C but invalid in an m2c context header: an m2c lift "
                              "given it emits no body at all")})
        severity["info"] += 1
    split = re.search(r"typedef\s+struct\s*\{[^}]*\}\s*$", text, re.M) and \
        re.search(r"^\s*[A-Za-z_]\w*\s*;", text, re.M)
    if split:
        items.append({"kind": "prelude-unsafe", "severity": "info",
                      "construct": "typedef split across lines",
                      "why": "m2c parses its context with pycparser and asserts on a split "
                             "typedef; the prelude writer must keep it whole"})
        severity["info"] += 1
    local_typedefs = {t["name"] for t in declarations["typedefs"]}
    redundant = sorted(local_typedefs & _TYPE_NAMES)
    if redundant:
        items.append({"kind": "redundant-typedef", "severity": "info",
                      "names": redundant,
                      "why": "types.h already defines these; a local typedef is legal but "
                             "can hide a width difference"})
        severity["info"] += 1
    return {
        "tool": "header_lint", "unit": full, "source": source,
        "summary": {"items": len(items), "errors": severity["error"],
                    "warnings": severity["warn"], "info": severity["info"],
                    "prototypes": len(declarations["prototypes"]),
                    "externs": len(declarations["externs"]),
                    "typedefs": len(declarations["typedefs"])},
        "items": items[:80],
        "diagnostics": {"elapsed_ms": round((time.time() - started) * 1000.0, 1),
                        "system_headers": len(_header_files())},
        "next": ("drop the local prototype and use the header" if severity["error"]
                 else "declarations are consistent with the headers"
                 if not severity["warn"] else
                 "warnings name a system redeclaration; confirm the local prototype is "
                 "needed before keeping it"),
    }


def decl_context(unit: str, limit: int = 80, lint: bool = True) -> dict:
    """One call: the declarations this unit can rely on, and the ones it still needs.

    Reads the TU cluster, matched peers' declarations, the callees with their observed call
    arity and any proven declaration, conflicts, and the current source's lint. Emits a
    prelude containing only PROVEN declarations; anything else is listed under `needs` with
    the evidence (observed arity), never an invented type. No compiles.
    """
    started = time.time()
    module, name, full = _resolve(unit)
    diag = {"errors": {}, "windows": [], "coverage": None}
    peers: dict = {}
    try:
        import reuse  # noqa: PLC0415
        peers = reuse.tu_decls(full, limit=limit)
    except Exception as exc:  # noqa: BLE001
        diag["errors"]["tu_decls"] = f"{type(exc).__name__}: {exc}"[:240]
    declarations = peers.get("declarations") or []
    cluster = peers.get("cluster")
    conflicts = []
    coverage = False
    try:
        import db  # noqa: PLC0415
        con = db.connect()
        con.row_factory = __import__("sqlite3").Row
        try:
            if cluster:
                coverage = con.execute(
                    "SELECT 1 FROM tu_decl WHERE cluster=? LIMIT 1", (cluster,)).fetchone() \
                    is not None
                conflicts = [dict(r) for r in con.execute(
                    "SELECT cls, symbol, members, winner, resolution, sev FROM tu_decl_conflict "
                    "WHERE cluster=? ORDER BY sev DESC, symbol LIMIT 40", (cluster,))]
        finally:
            con.close()
    except Exception as exc:  # noqa: BLE001
        diag["errors"]["conflicts"] = f"{type(exc).__name__}: {exc}"[:240]
    callees: dict = {}
    try:
        from handlers.prototyping import callee_signature  # noqa: PLC0415
        callees = callee_signature(full)
    except Exception as exc:  # noqa: BLE001
        diag["errors"]["callee_signature"] = f"{type(exc).__name__}: {exc}"[:240]
    targets = []
    needs = []
    for target in callees.get("targets") or []:
        raw_decls = target.get("declarations") or []
        arg_regs = set()
        for call in target.get("callsites") or []:
            writes = call.get("arg_writes") or {}
            for reg in writes:
                if str(reg).startswith("r"):
                    try:
                        num = int(str(reg)[1:])
                    except (TypeError, ValueError):
                        continue
                    if 3 <= num <= 10:
                        arg_regs.add(num)
        observed_arity = len(arg_regs) if arg_regs else None
        parsed: list[dict] = []
        for raw in raw_decls:
            match = re.match(r"^(.*?):(\d+):\s*(.*)$", str(raw), re.S)
            body = match.group(3) if match else str(raw)
            src = f"{match.group(1)}:{match.group(2)}" if match else "installed source"
            for text in _decl_lines(body):
                params = re.search(r"\(([^;]*)\)\s*;", text)
                parsed.append({"text": text, "src": src,
                               "arity": _signature_key(params.group(1))[0]
                               if params else None})
        shapes = {p["arity"] for p in parsed}
        chosen = None
        if parsed:
            if observed_arity is not None and any(p["arity"] is not None for p in parsed):
                exact = [p for p in parsed if p["arity"] == observed_arity]
                pool = exact or parsed
            else:
                pool = parsed
            counts: dict[str, int] = {}
            for item in pool:
                counts[item["text"]] = counts.get(item["text"], 0) + 1
            # Majority declaration wins; equal-arity ties pick a deterministic text and
            # stay marked as a conflict. Different arities with no exact match are unsafe.
            best_text = sorted(counts, key=lambda t: -counts[t])[0]
            if len(counts) == 1:
                chosen = [p for p in pool if p["text"] == best_text][0]
            elif counts[best_text] > max(counts[t] for t in counts if t != best_text):
                chosen = [p for p in pool if p["text"] == best_text][0]
            elif len({p["arity"] for p in pool}) == 1:
                chosen = sorted(pool, key=lambda p: p["text"])[0]
        entry = {"target": target.get("target"), "declared": chosen is not None,
                 "declarations": [p["text"] for p in parsed][:3],
                 "prototype": chosen["text"] if chosen else None,
                 "provenance": chosen["src"] if chosen else None,
                 "declaration_conflict": (len(shapes) > 1 or
                                          (chosen is not None and observed_arity is not None
                                           and chosen["arity"] != observed_arity)),
                 "observed_arg_regs": sorted(arg_regs),
                 "observed_arity": observed_arity,
                 "callsites": len(target.get("callsites") or [])}
        targets.append(entry)
        if chosen is None:
            reason = ("declarations disagree and no arity resolves them"
                      if parsed else
                      f"no matched member declares it; arity observed at "
                      f"{entry['callsites']} call site(s)")
            needs.append({"symbol": target.get("target"),
                          "observed_arg_regs": sorted(arg_regs),
                          "observed_arity": observed_arity,
                          "seen_declarations": [p["text"] for p in parsed][:4],
                          "why": reason})
    # The prelude contains only proven declarations, one per text, with provenance comments.
    # Two proven sources feed it: the TU's reconciled declarations and the verbatim externs
    # installed siblings use for this unit's callees.
    seen = set()
    prelude_lines = []
    peer_count = 0
    callee_count = 0
    for decl in declarations:
        raw = decl.get("text") or ""
        # `tu_decls` can return a whole region of a source (declarations plus the function
        # definition). A prelude is declarations only; emitting the body would make the
        # block uncompilable and the provenance a lie.
        for text in _decl_lines(raw):
            if text in seen:
                continue
            seen.add(text)
            peer_count += 1
            prelude_lines.append(f"/* from {decl.get('from')} ({decl.get('src')}) */")
            prelude_lines.append(text)
    for target in targets:
        text = target.get("prototype")
        if not text or text in seen:
            continue
        seen.add(text)
        callee_count += 1
        prelude_lines.append(f"/* from {target.get('provenance')} "
                             f"(callee {target.get('target')}) */")
        prelude_lines.append(text)
    prelude = "\n".join(prelude_lines)
    source_text, source_path = _source_text(full, module, name)
    lint_result = None
    if lint and source_text is not None:
        lint_result = header_lint(unit=full, text=source_text, source=source_path)
    diag.update({"coverage": {"cluster_has_tu_decl": coverage,
                              "cluster": cluster},
                 "elapsed_ms": round((time.time() - started) * 1000.0, 1)})
    return {
        "tool": "decl_context", "unit": full,
        "summary": {"cluster": cluster,
                    "peers": len(peers.get("peers") or []),
                    "declarations": peer_count + callee_count,
                    "peer_declarations": peer_count,
                    "callee_declarations": callee_count,
                    "conflicts": len(conflicts),
                    "callees": len(targets),
                    "needs": len(needs),
                    "prelude_bytes": len(prelude),
                    "lint_errors": (lint_result or {}).get("summary", {}).get("errors"),
                    "lint_warnings": (lint_result or {}).get("summary", {}).get("warnings")},
        "cluster": cluster,
        "peers": peers.get("peers") or [],
        "declarations": declarations,
        "conflicts": conflicts,
        "callees": targets[:40],
        "needs": needs[:40],
        "prelude": prelude,
        "lint": lint_result,
        "diagnostics": diag,
        "next": ("paste `prelude` into the body before writing statements; `needs` lists "
                 "callees with no proven declaration" if prelude else
                 "this cluster has no reconciled declarations; a blind prelude is guesswork "
                 "- run tu_decls for the cluster first"),
    }
