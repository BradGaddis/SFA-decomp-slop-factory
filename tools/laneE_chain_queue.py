#!/usr/bin/env python3
"""Materialise the highest-evidence recorded-chain body for laneE units.

For each unit: newest body_measure row with seq_exact>=100, size_equal=1,
source_kind != 'asm', size_cand==size_retail. Resolve the source (candidate.path
or w_cand_src.src text), write it under scratch/work/wave3_laneE/chain/, flag
inline asm and the known transcription units, and emit a verification queue.
Read-only against the DB; writes only under scratch.
"""
import json
import re
import sqlite3
from pathlib import Path

ROOT = Path("/var/home/brad/Projects/starfox-decomp-v5")
LANE = ROOT / "scratch/work/wave3_laneE"
CHAIN = LANE / "chain"
OUT = LANE / "chain_queue.json"
TRANS = {
    "main:auto_fn_800EA180_text", "main:auto_fn_800F9FC0_text",
    "main:auto_fn_8011E0B8_text", "main:fn_8016BCEC", "main:fn_80171B50",
}
ASM_RE = re.compile(r"(?m)^\s*(?:__asm|_asm|asm)\b|\b__asm__\s*\(")


def main():
    wl = json.loads((ROOT / "scratch/work/dispatch/wave3_laneE_worklist.json").read_text())
    units = [e["unit"] for e in wl]
    db = sqlite3.connect(str(ROOT / "scratch/data/project.db"))
    db.row_factory = sqlite3.Row
    CHAIN.mkdir(parents=True, exist_ok=True)
    queue, skipped = [], []
    for u in units:
        rows = db.execute(
            "select sha1,compiler,flags,post,size_equal,seq_exact,folded_exact,"
            "multiset_equal,size_cand,size_retail,section_gap,source_kind,ts,tool "
            "from body_measure where unit=? and coalesce(seq_exact,-1)>=100 "
            "and size_equal=1 and coalesce(source_kind,'c')<>'asm' and size_cand=size_retail "
            "order by ts desc", (u,)).fetchall()
        if not rows:
            continue
        seen = {}
        for r in rows:
            seen.setdefault(r["sha1"], dict(r))
        r = next(iter(seen.values()))
        mod, name = u.split(":", 1)
        if u in TRANS:
            skipped.append({"unit": u, "why": "known asm transcription (unproven-asm)"})
            continue
        cand = db.execute("select path,suffix from candidate where unit=? and sha1=? "
                          "and path is not null and path<>'' limit 1", (u, r["sha1"])).fetchone()
        text = None
        if cand and cand["path"] and (ROOT / cand["path"]).exists():
            src_path = cand["path"]
            text = (ROOT / src_path).read_text(errors="replace")
            suffix = Path(src_path).suffix
        else:
            w = db.execute("select src,suffix from w_cand_src where unit=? and sha1=? limit 1",
                           (u, r["sha1"])).fetchone()
            if not w or not w["src"]:
                skipped.append({"unit": u, "why": "no source path and no stored text"})
                continue
            text = w["src"]
            suffix = w["suffix"] or ".c"
            src_path = f"scratch/work/wave3_laneE/chain/{name}{suffix}"
            (ROOT / src_path).write_text(text)
        if ASM_RE.search(text):
            skipped.append({"unit": u, "why": "inline asm in source (transcription)"})
            continue
        if not r["post"]:
            skipped.append({"unit": u, "why": "recorded post is empty; chain cannot add exactness"})
            continue
        queue.append({
            "unit": u, "src": src_path, "compiler": r["compiler"], "flags": r["flags"],
            "post": r["post"], "sha1": r["sha1"], "section_gap": r["section_gap"],
            "measured_by": r["tool"], "ts": r["ts"], "klass": "adoption",
            "note": f"prior-wave body sha {r['sha1'][:12]} measured seq100 with its recorded post; verified by laneE",
        })
    OUT.write_text(json.dumps({"queue": queue, "skipped": skipped}, indent=1))
    print(f"queue {len(queue)}  skipped {len(skipped)}")
    for q in queue:
        print(" OK", q["unit"], q["compiler"], "gap", q["section_gap"], q["src"])
    for s in skipped:
        print(" --", s["unit"], s["why"])


if __name__ == "__main__":
    main()
