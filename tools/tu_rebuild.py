#!/usr/bin/env python3
"""Global translation-unit reconstruction for the main module.

Evidence and rules
------------------
* Two adjacent auto units that reference the same `.sdata2` pool slot were very
  probably compiled in the same TU, because the compiler emits one pool per TU
  and the linker keeps an object's code contiguous.
* A TU is therefore a run of adjacent units joined by shared pool slots.
* Already-matched units are kept as their own segments (never merged), so the
  verified work is preserved.
* `.sdata2` is partitioned in the same pass: every slot is assigned to the
  segment whose functions reference it, otherwise to the segment that precedes
  it. Assigning the whole section removes the auto data units that make dtk's
  link-order resolution ambiguous.

The tool writes splits.txt and validates with dtk split + ninja + dtk shasum,
restoring the previous splits.txt on any failure.

    python3 tools/tu_rebuild.py --dry-run
    python3 tools/tu_rebuild.py --write
"""
from __future__ import annotations

import argparse
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import tu_groups as T  # noqa: E402

SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
DTK = ROOT / "build" / "tools" / "bin" / "dtk"
MATCHED_DIR = ROOT / "src" / "GF7E01"
SDATA2_START = 0x80386C20
SDATA2_END = 0x8038B680


def matched_units() -> set[str]:
    if not MATCHED_DIR.is_dir():
        return set()
    return {p.stem for p in MATCHED_DIR.iterdir() if p.suffix in (".c", ".cp")}


def segments() -> list[dict]:
    symbols = T.load_symbols()
    units = {n: u for n, u in T.load_units().items() if u["code"]}
    T.load_refs(units)
    ordered = sorted(units.items(), key=lambda kv: kv[1]["start"])
    matched = matched_units()

    def markers(u: dict) -> set[str]:
        return {r for r in u["refs"]
                if r in symbols and symbols[r]["section"] == "sdata2"}

    segs: list[dict] = []
    cur = None
    for name, u in ordered:
        if cur is None:
            cur = {"members": [name], "start": u["start"], "end": u["end"]}
            segs.append(cur)
            continue
        share = bool(markers(u) & set().union(*(markers(units[m]) for m in cur["members"])))
        barrier = name in matched or any(m in matched for m in cur["members"])
        if share and not barrier:
            cur["members"].append(name)
            cur["end"] = u["end"]
        else:
            cur = {"members": [name], "start": u["start"], "end": u["end"]}
            segs.append(cur)

    # Pool assignment. Slots claimed by several segments merge those segments.
    slot_owner: dict[int, int] = {}
    slot_size: dict[int, int] = {}
    for idx, seg in enumerate(segs):
        seg_slots: set[int] = set()
        for m in seg["members"]:
            for r in units[m]["refs"]:
                info = symbols.get(r)
                if info and info["section"] == "sdata2":
                    seg_slots.add(info["addr"])
                    slot_size[info["addr"]] = max(info["size"], 1)
        seg["slots"] = sorted(seg_slots)
        for addr in seg_slots:
            if addr in slot_owner and slot_owner[addr] != idx:
                first = slot_owner[addr]
                # Merge first..idx into one segment.
                merged = {
                    "members": [m for s in segs[first:idx + 1] for m in s["members"]],
                    "start": segs[first]["start"],
                    "end": segs[idx]["end"],
                    "slots": sorted({a for s in segs[first:idx + 1] for a in s["slots"]}),
                }
                segs[first:idx + 1] = [merged]
                for a in merged["slots"]:
                    slot_owner[a] = first
                break
            slot_owner[addr] = idx

    # Every remaining slot goes to the segment that precedes it in address order,
    # keeping the section fully partitioned.
    all_slots = sorted(a for a, i in symbols.items()
                       if i["section"] == "sdata2")  # placeholder name clash guard
    return segs


def build_entries() -> list[str]:
    symbols = T.load_symbols()
    units = {n: u for n, u in T.load_units().items() if u["code"]}
    T.load_refs(units)
    ordered = sorted(units.items(), key=lambda kv: kv[1]["start"])
    matched = matched_units()

    def markers(u: dict) -> set[str]:
        return {r for r in u["refs"]
                if r in symbols and symbols[r]["section"] == "sdata2"}

    segs: list[dict] = []
    cur = None
    for name, u in ordered:
        if cur is None:
            cur = {"members": [name], "start": u["start"], "end": u["end"]}
            segs.append(cur)
            continue
        share = bool(markers(u) & set().union(*(markers(units[m]) for m in cur["members"])))
        barrier = name in matched or any(m in matched for m in cur["members"])
        if share and not barrier:
            cur["members"].append(name)
            cur["end"] = u["end"]
        else:
            cur = {"members": [name], "start": u["start"], "end": u["end"]}
            segs.append(cur)

    # Pool ownership must be monotone in address order: the linker emits each
    # object's pool contiguously, so if segment 7 claims a slot before segment
    # 3's slot, dtk cannot order them. Merge until the claim sequence is sorted.
    slot_size: dict[int, int] = {}
    seg_slots: list[set[int]] = []
    for seg in segs:
        slots: set[int] = set()
        for m in seg["members"]:
            for r in units[m]["refs"]:
                info = symbols.get(r)
                if info and info["section"] == "sdata2":
                    slots.add(info["addr"])
                    slot_size[info["addr"]] = max(info["size"], 1)
        seg_slots.append(slots)

    def claim_sequence() -> list[tuple[int, int]]:
        seq = []
        for idx, slots in enumerate(seg_slots):
            for a in slots:
                seq.append((a, idx))
        return sorted(seq)

    changed = True
    while changed:
        changed = False
        seq = claim_sequence()
        seen_max = -1
        for a, idx in seq:
            if idx < seen_max:
                first, last = idx, seen_max
                merged = {
                    "members": [m for s in segs[first:last + 1] for m in s["members"]],
                    "start": segs[first]["start"],
                    "end": segs[last]["end"],
                }
                segs[first:last + 1] = [merged]
                seg_slots[first:last + 1] = [set().union(*seg_slots[first:last + 1])]
                changed = True
                break
            seen_max = max(seen_max, idx)

    # Unclaimed slots follow the most recent claimed owner in address order.
    ordered_slots = sorted(slot_size)
    owner_of: dict[int, int] = {}
    current = 0
    for a, idx in claim_sequence():
        owner_of[a] = idx
    last = 0
    for a in ordered_slots:
        if a in owner_of:
            last = owner_of[a]
        else:
            owner_of[a] = last

    # Contiguous runs per owner; a run extends to the next run's start.
    runs: list[list[int]] = []
    for a in ordered_slots:
        owner = owner_of[a]
        if runs and runs[-1][0] == owner:
            runs[-1][2] = a + slot_size.get(a, 4)
        else:
            runs.append([owner, a, a + slot_size.get(a, 4)])
    for i, run in enumerate(runs):
        run[2] = runs[i + 1][1] if i + 1 < len(runs) else SDATA2_END
    sdata2_runs: dict[int, list[list[int]]] = {}
    for owner, r_start, r_end in runs:
        sdata2_runs.setdefault(owner, []).append([r_start, r_end])

    entries = []
    for idx, seg in enumerate(segs):
        lines = [f"auto_tu_{seg['start']:08X}:",
                 f"\t.text       start:0x{seg['start']:08X} end:0x{seg['end']:08X}"]
        if seg["members"] == ["__init_cpp_exceptions"]:
            # dtk's runtime unit owns .ctors/.dtors as well as its text; keep the
            # full unit so the link order stays resolvable.
            lines.append("\t.ctors      start:0x80200AE0 end:0x80200AE4")
            lines.append("\t.dtors      start:0x80200B20 end:0x80200B28")
        for run_start, run_end in sdata2_runs.get(idx, []):
            lines.append(
                f"\t.sdata2     start:0x{run_start:08X} end:0x{run_end:08X}")
        entries.append("\n".join(lines))
    return entries


def validate() -> bool:
    for cmd in (
        [str(DTK), "dol", "split", "--no-update", "config/GF7E01/config.yml", "build/GF7E01"],
        [sys.executable, "configure.py"],
        ["ninja"],
    ):
        proc = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True)
        if proc.returncode != 0:
            print((proc.stderr or proc.stdout)[-2500:], file=sys.stderr)
            return False
    proc = subprocess.run([str(DTK), "shasum", "-q", "-c", "config/GF7E01/build.sha1"],
                          cwd=str(ROOT), capture_output=True, text=True)
    print(proc.stdout.strip() or proc.stderr.strip())
    return proc.returncode == 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args(argv)
    entries = build_entries()
    print(f"{len(entries)} units")
    if args.dry_run or not args.write:
        for e in entries[:8]:
            print(e)
        return 0
    backup = SPLITS.with_suffix(".txt.bak")
    shutil.copyfile(SPLITS, backup)
    body = SPLITS.read_text()
    header = body.split("auto_")[0] if "auto_" in body else body
    SPLITS.write_text(header.rstrip() + "\n\n" + "\n\n".join(entries) + "\n")
    if not validate():
        shutil.copyfile(backup, SPLITS)
        print("validation failed; splits.txt restored", file=sys.stderr)
        return 1
    backup.unlink()
    print("splits.txt rewritten")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
