#!/usr/bin/env python3
"""Signature evidence and signature rewrite.

39 open-unit findings say the real signature/arity is what is blocking a lift. The two
facts needed to repair one already exist in separate calls:

  callee_signature  observed argument-register writes at every call site, plus how installed
                    siblings DECLARE the target, verbatim with file:line;
  lift_context      the unit's measured gpr/fpr/stack/varargs/ret signature, the derived
                    signature from retail reads-before-writes, and each callee's audited arity.

  signature_pack     joins them into one declaration block, marks each declaration proven or
                     inferred, and lists the callees that still have no proof.
  signature_rewrite  rewrites the unit's own definition signature (and optionally its callee
                     externs), writes only to `scratch/sigrewrite/`, never to src/.

Neither tool compiles. `signature_rewrite` writes a scratch body for a later measurement; it
never installs and never touches the tree.
"""
from __future__ import annotations

import hashlib
import re
import time

import paths

ROOT = paths.ROOT
_MAP_RET = {"int": "s32", "unsigned": "u32", "void": "void", "float": "f32",
            "double": "f64", "?": "u32"}
_DEF = re.compile(r"\b([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*\{", re.M)


def _resolve(unit: str):
    resolved = paths.resolve_unit(unit)
    return resolved["module"], resolved["unit"], f"{resolved['module']}:{resolved['unit']}"


def _norm(text: str) -> str:
    return re.sub(r"\s+", " ", (text or "").strip())


def _parse_decl(text: str) -> dict | None:
    text = _norm(text)
    match = re.match(r"extern\s+(.+?)\s+([A-Za-z_]\w*)\s*\(([^;]*)\)\s*;", text)
    if not match:
        return None
    return {"ret": _norm(match.group(1)), "symbol": match.group(2),
            "params": _norm(match.group(3)), "text": text}


def _param_names(params: str) -> list[str]:
    if _norm(params) in ("", "void"):
        return []
    return [p.strip() for p in params.split(",")]


def _infer_params(gpr: int | None, fpr: int | None, varargs: bool) -> list[str]:
    """Name only what the retail registers prove. Types stay integer/float, not invented."""
    gpr = max(0, int(gpr or 0))
    fpr = max(0, int(fpr or 0))
    params = [f"u32 arg{i}" for i in range(gpr)] + [f"f32 farg{i}" for i in range(fpr)]
    if varargs:
        params.append("...")
    return params


def _callee_rows(unit: str, target: str | None, limit: int) -> tuple[dict, dict]:
    """(callee_signature, lift_context) - each failure is reported, not fatal."""
    diag: dict = {"errors": {}}
    sig = {"targets": []}
    lift = {}
    try:
        from handlers.prototyping import callee_signature  # noqa: PLC0415
        sig = callee_signature(unit, target=target, max_each=4)
    except Exception as exc:  # noqa: BLE001
        diag["errors"]["callee_signature"] = f"{type(exc).__name__}: {exc}"[:240]
    try:
        from handlers.lane_tools import lift_context  # noqa: PLC0415
        lift = lift_context(unit, callers_limit=3)
    except Exception as exc:  # noqa: BLE001
        diag["errors"]["lift_context"] = f"{type(exc).__name__}: {exc}"[:240]
    diag["limit"] = limit
    return {"callees": sig, "lift": lift}, diag


def signature_pack(unit: str, target: str | None = None, limit: int = 20) -> dict:
    """Every callee's observed arity, the exact declaration a sibling uses, and a paste-ready
    extern block. Proven declarations are separated from inferred ones; nothing is guessed
    silently. Read-only and compile-free."""
    started = time.time()
    module, name, full = _resolve(unit)
    data, diag = _callee_rows(full, target, limit)
    sig, lift = data["callees"], data["lift"]
    lift_calls = {row.get("callee"): row for row in (lift.get("calls") or [])}
    callees: list[dict] = []
    seen: set = set()
    for row in sig.get("targets") or []:
        symbol = row.get("target")
        if not symbol or symbol in seen:
            continue
        seen.add(symbol)
        decls = [d for d in (row.get("declarations") or []) if d]
        parsed = []
        for decl in decls:
            # declarations are "file:line: text"; split the location off the C text.
            loc, _, text = decl.partition(": ")
            if not text:
                text, loc = decl, ""
            item = _parse_decl(text)
            if item:
                item["source"] = loc
                parsed.append(item)
        texts = {p["text"] for p in parsed}
        chosen = parsed[0] if parsed else None
        observed = row.get("callsites") or []
        arg_regs: set[str] = set()
        for call in observed:
            arg_regs.update((call.get("arg_writes") or {}).keys())
        gpr = sum(1 for r in arg_regs if r.startswith("r") and 3 <= int(r[1:]) <= 10)
        fpr = sum(1 for r in arg_regs if r.startswith("f") and 1 <= int(r[1:]) <= 8)
        lift_row = lift_calls.get(symbol) or {}
        entry = {
            "symbol": symbol,
            "callsites": len(observed),
            "observed_arg_regs": sorted(arg_regs),
            "observed_gpr": gpr or (lift_row.get("gpr") or 0),
            "observed_fpr": fpr or (lift_row.get("fpr") or 0),
            "varargs": bool(lift_row.get("varargs")),
            "ret": lift_row.get("ret"),
            "declarations": parsed[:4],
            "declaration_conflict": len(texts) > 1,
            "proven": bool(chosen),
        }
        if chosen:
            entry["prototype"] = chosen["text"]
            entry["confidence"] = "high" if not entry["declaration_conflict"] else "medium"
            entry["provenance"] = chosen.get("source") or "installed sibling source"
        else:
            ret = _MAP_RET.get((lift_row.get("ret") or "?").lower(), "u32")
            params = _infer_params(entry["observed_gpr"], entry["observed_fpr"],
                                   entry["varargs"])
            proto = f"extern {ret} {symbol}({', '.join(params) if params else 'void'});"
            entry["prototype"] = proto
            entry["confidence"] = "inferred"
            entry["provenance"] = (f"observed at {len(observed)} call site(s); no matched "
                                   "member declares it")
        callees.append(entry)

    callees.sort(key=lambda c: (c["proven"], c["callsites"]), reverse=True)
    proven = [c for c in callees if c["proven"]]
    inferred = [c for c in callees if not c["proven"]]
    block = "\n".join(c["prototype"] for c in proven)
    needs = [{"symbol": c["symbol"], "observed_gpr": c["observed_gpr"],
              "observed_fpr": c["observed_fpr"], "varargs": c["varargs"],
              "prototype_inferred": c["prototype"],
              "why": c["provenance"]} for c in inferred]
    return {
        "tool": "signature_pack", "unit": full,
        "summary": {
            "callees": len(callees), "proven": len(proven), "inferred": len(inferred),
            "conflicts": sum(1 for c in callees if c["declaration_conflict"]),
            "unit_gpr": (lift.get("signature") or {}).get("gpr"),
            "unit_fpr": (lift.get("signature") or {}).get("fpr"),
            "unit_ret": (lift.get("signature") or {}).get("ret"),
            "signature_agrees": lift.get("signature_agrees"),
        },
        "unit_signature": lift.get("signature"),
        "derived_signature": lift.get("derived_signature"),
        "signature_advice": lift.get("advice") or [],
        "callees": callees[:max(1, min(int(limit), 60))],
        "proven_block": block,
        "needs": needs[:max(1, min(int(limit), 60))],
        "phantoms": lift.get("phantoms") or [],
        "diagnostics": {**diag, "elapsed_ms": round((time.time() - started) * 1000.0, 1)},
        "next": ("paste `proven_block`; everything in `needs` has observed arity and no "
                 "proof, so it must be confirmed before it is trusted" if proven or needs
                 else "this unit makes no direct calls; its own signature is in "
                      "`unit_signature`"),
    }


def _source_text(unit: str, module: str, name: str, source: str | None,
                 text: str | None) -> tuple[str | None, str | None]:
    if text is not None:
        return text, source
    if source:
        try:
            return paths.input_path(source).read_text(errors="replace"), source
        except (OSError, ValueError):
            return None, source
    try:
        import db  # noqa: PLC0415
        con = db.connect()
        try:
            row = con.execute("SELECT c_path FROM unit WHERE module=? AND name=?",
                              (module, name)).fetchone()
        finally:
            con.close()
        if row and row["c_path"]:
            path = ROOT / row["c_path"]
            if path.is_file():
                return path.read_text(errors="replace"), row["c_path"]
    except Exception:  # noqa: BLE001
        pass
    return None, None


def signature_rewrite(unit: str, source: str | None = None, text: str | None = None,
                      signature: str | None = None, write: bool = False) -> dict:
    """Rewrite the unit's own definition to its measured signature.

    `signature` is used verbatim when supplied (e.g. `s32 fn(u32, f32)`). Otherwise the
    parameters come from the retail register counts in `lift_context`, which prove arity but
    not a type: those parameters are named `u32 argN` / `f32 fargN` and marked inferred.
    The rewrite is returned as an edit list and, with write=true, as a scratch body under
    `scratch/sigrewrite/`; src/ is never written and nothing is compiled.
    """
    started = time.time()
    module, name, full = _resolve(unit)
    diag: dict = {"errors": {}, "compiled": 0}
    body, source_path = _source_text(full, module, name, source, text)
    if body is None:
        return {"tool": "signature_rewrite", "unit": full,
                "error": "no source: pass source= or text=, or the unit must have c_path"}
    try:
        from handlers.lane_tools import lift_context  # noqa: PLC0415
        lift = lift_context(full, callers_limit=2)
    except Exception as exc:  # noqa: BLE001
        lift = {}
        diag["errors"]["lift_context"] = f"{type(exc).__name__}: {exc}"[:240]
    measured = lift.get("signature") or {}
    derived = lift.get("derived_signature") or {}
    if signature:
        new_sig = _norm(signature)
        if "(" not in new_sig:
            new_sig = f"{new_sig}(" + ", ".join(
                _infer_params(derived.get("gpr") or measured.get("gpr"),
                              derived.get("fpr") or measured.get("fpr"),
                              bool(measured.get("varargs")))) + ")"
        if not new_sig.endswith(")"):
            return {"tool": "signature_rewrite", "unit": full,
                    "error": "signature must be a complete 'ret name(params)' string"}
        confidence = "explicit"
    else:
        new_sig = None
        confidence = "inferred-from-retail-registers"
    # Find the definition. Prefer the symbol this unit defines; otherwise the first function.
    matches = list(_DEF.finditer(body))
    chosen = None
    for match in matches:
        if match.group(1) == name:
            chosen = match
            break
    if chosen is None and matches:
        chosen = matches[0]
    if chosen is None:
        return {"tool": "signature_rewrite", "unit": full,
                "error": "no function definition found in the body",
                "diagnostics": diag}
    symbol = chosen.group(1)
    if not signature:
        # Keep the symbol the body already defines; renaming it is a different move.
        ret = _MAP_RET.get((measured.get("ret") or "?").lower(), "u32")
        params = _infer_params(derived.get("gpr") if derived else measured.get("gpr"),
                               derived.get("fpr") if derived else measured.get("fpr"),
                               bool(measured.get("varargs")))
        new_sig = f"{ret} {symbol}(" + (", ".join(params) if params else "void") + ")"
        confidence = "inferred-from-retail-registers"
    params_new = new_sig[new_sig.index("(") + 1:new_sig.rindex(")")]
    start = chosen.start()
    end = chosen.end() - 1  # keep the opening brace
    # The regex starts at the symbol, so the original return type sits before it. Replace
    # the whole line prefix (return type + qualifiers), or the result reads `void void fn`.
    line_start = body.rfind("\n", 0, start) + 1
    prefix = body[line_start:start]
    if re.fullmatch(r"[\w\s\*]*", prefix) and prefix.strip():
        start = line_start
    old_sig = _norm(body[start:end])
    rewritten = body[:start] + new_sig + " " + body[end:]
    edits = [] if old_sig == new_sig else [
        {"line": body[:start].count("\n") + 1,
         "before": old_sig, "after": new_sig,
         "why": "definition signature does not match the measured retail signature"}]
    out = {
        "tool": "signature_rewrite", "unit": full,
        "summary": {"old": old_sig, "new": new_sig, "confidence": confidence,
                    "measured": measured, "derived": derived, "edits": len(edits),
                    "source": source_path},
        "edits": edits,
        "rewritten_sha1": hashlib.sha1(rewritten.encode()).hexdigest(),
        "rewritten_bytes": len(rewritten),
        "head": rewritten[:1200],
        "diagnostics": {**diag, "elapsed_ms": round((time.time() - started) * 1000.0, 1)},
        "next": ("write=true puts the body in scratch/sigrewrite/; measure it with "
                 "unit_score before trusting the signature" if edits else
                 "the definition already matches the measured signature"),
    }
    if write:
        dest = ROOT / "scratch" / "sigrewrite" / module / f"{name}.c"
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(rewritten)
        out["scratch"] = str(dest.relative_to(ROOT))
    return out
