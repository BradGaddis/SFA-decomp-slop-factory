#!/usr/bin/env python3
"""Verify candidate bodies against the retail split object without touching any ledger.

WHY THIS EXISTS
---------------
The orchestrator's intake was starving, and the reason was never the compiler: every layer of
`prepare_candidate` writes to a shared store before it answers.

  * `cand_store.save`   -> SQLite candidate ledger, retried on lock (observed 7+ min)
  * `object_cache.put`  -> SQLite object index, blocks behind twelve lanes writing the same file
  * `match.build`       -> a GLOBAL `tools/.wibo.lock` unless MWCC_TMP is set

None of those writes is needed to answer the only question the intake asks: *does this source
compile to the retail .text, word for word, with no post chain?* So this compiles with
`match.build` (MWCC_TMP honoured), compares the sections directly, and records nothing.

    python3 tools/ready_verify.py /tmp/opencode/ready.raw.json --out /tmp/opencode/ready.clean.json

Also usable by any lane that wants a fast, side-effect-free check of a candidate before it
writes a manifest row.
"""
from __future__ import annotations

import argparse
import json
import os
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def sections(path: Path) -> dict[str, bytes]:
    """Section name -> bytes, from a big-endian ELF32 object."""
    data = Path(path).read_bytes()
    if data[:4] != b"\x7fELF":
        raise ValueError(f"{path}: not an ELF object")
    shoff = struct.unpack_from(">I", data, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    headers = [struct.unpack_from(">10I", data, shoff + i * shentsize) for i in range(shnum)]
    strtab = headers[shstrndx]
    blob = data[strtab[4]:strtab[4] + strtab[5]]
    out = {}
    for h in headers:
        end = blob.find(b"\0", h[0])
        name = blob[h[0]:end].decode("ascii", "replace")
        out[name] = data[h[4]:h[4] + h[5]]
    return out


def verify(unit: str, src: str, compiler: str | None, flags, post: str = "true") -> dict:
    import match as M  # noqa: PLC0415

    module, _, name = unit.partition(":")
    if not name:
        module, name = "main", module
    if str(post).strip() not in ("true", "True"):
        return {"unit": unit, "ok": False, "reasons": [
            f"post is {post!r}: a close must be measured with the no-op chain"]}
    retail_path = M.retail_obj(name, module)
    if not Path(retail_path).is_file():
        return {"unit": unit, "ok": False, "reasons": [f"no retail object at {retail_path}"]}
    out_obj = ROOT / "build" / "scratch" / "ready_verify" / f"{name}.o"
    out_obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(Path(ROOT / src), out_obj, compiler or "GC/1.3.2",
                      list(flags or []) + ["-g"])
    if not ok:
        return {"unit": unit, "ok": False, "reasons": [f"compile failed: {log[-400:]}"]}
    cand, retail = sections(out_obj), sections(Path(retail_path))
    reasons = []
    for sec in (".text", ".data", ".rodata", ".sdata", ".sdata2", ".bss"):
        want, got = retail.get(sec), cand.get(sec)
        if want is None and got is None:
            continue
        if want != got:
            if sec == ".text" and want and got:
                wc = [struct.unpack_from(">I", want, i)[0] for i in range(0, len(want) - 3, 4)]
                gc = [struct.unpack_from(">I", got, i)[0] for i in range(0, len(got) - 3, 4)]
                diff = sum(1 for i in range(min(len(wc), len(gc))) if wc[i] != gc[i])
                diff += abs(len(wc) - len(gc))
                reasons.append(f".text differs: {diff} word(s), candidate {len(got)} B "
                               f"retail {len(want)} B")
            else:
                reasons.append(f"{sec} differs: candidate "
                               f"{0 if got is None else len(got)} B vs retail "
                               f"{0 if want is None else len(want)} B")
    return {"unit": unit, "ok": not reasons, "reasons": reasons,
            "size": {"cand": len(cand.get(".text") or b""),
                     "retail": len(retail.get(".text") or b"")}}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest")
    ap.add_argument("--out", required=True)
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv)
    data = json.loads(Path(a.manifest).read_text())
    rows = data if isinstance(data, list) else (data.get("rows") or data.get("units") or [])
    os.environ.setdefault("MWCC_TMP", "/tmp/opencode/mwcctmp")
    clean, bad = [], []
    for r in rows:
        unit = r["unit"]
        res = verify(unit, r["src"], r.get("compiler"), r.get("flags"), r.get("post", "true"))
        if res["ok"]:
            clean.append(r)
            if not a.quiet:
                print(f"OK   {unit}")
        else:
            bad.append(res)
            print(f"BAD  {unit} | {str(res['reasons'])[:140]}")
    Path(a.out).write_text(json.dumps(clean, indent=1))
    print(json.dumps({"checked": len(rows), "clean": len(clean), "bad": len(bad),
                      "out": a.out}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
