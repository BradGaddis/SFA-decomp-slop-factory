#!/usr/bin/env python3
"""Reconstruct translation units and write them into splits.txt.

Auto splits cut the DOL at function granularity, but the original compiler
emitted one literal pool, one jump table and one extab per TU. Reconstructing
TUs is therefore a prerequisite for compiling a unit from C++ and matching it.

The reconstruction is conservative and evidence-driven:
  * two units are joined when they reference the same per-TU data symbol
    (.sdata2 literal, .rodata string/jump table);
  * a group's unit is the convex hull of its members' text addresses, because
    the linker keeps one object's .text contiguous;
  * groups containing an already-matched unit are skipped, so the work that is
    already verified is never thrown away.

    python3 tools/tu_build.py --dry-run     # report the groups it would write
    python3 tools/tu_build.py --write       # append them to splits.txt
    python3 tools/tu_build.py --write --validate   # ... then split+link+hash

Validation is dtk split --no-update + ninja + dtk shasum: if the reconstruction
is wrong the hashes change, and the run is aborted without keeping the file.
"""
from __future__ import annotations

import argparse
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import tu_groups as T  # noqa: E402
import tu_join as TJ  # noqa: E402 - has_source(module, stem): is this unit built from src/

SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
DTK = ROOT / "build" / "tools" / "bin" / "dtk"
MATCHED_DIR = ROOT / "src" / "GF7E01"


def matched_units() -> set[str]:
    out = set()
    if MATCHED_DIR.is_dir():
        for p in MATCHED_DIR.iterdir():
            if p.suffix in (".c", ".cp") and p.is_file():
                out.add(p.stem)
    return out


_UNIT_HEAD = re.compile(r"^(\S+):\s*$")
_SECTION = re.compile(r"^\s*\.?(\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)")


def joined_tu_units() -> set[str]:
    """Units that are ALREADY a reconstructed translation unit.

    dtk refuses a split whose extabindex entry and its function belong to different units:

        Mismatched splits for extabindex 2:0x80008CE0 (tu_c16)
                         and function 3:0x8000ECC8 (auto_tu_8000ECC8)

    A hull that swallows an existing TU drops that TU's `extab`/`extabindex` ranges, because
    the entry this tool generates carries only `.text` and `.sdata2`. The split then fails and
    `--write --validate` rolls the WHOLE run back, so one overlapping group cost all 16 joins.
    An already-joined TU is recognised by carrying those per-TU sections, or by the `tu_`/
    `auto_tu_` name the joiners give it - and re-joining it would buy nothing anyway.
    """
    out: set[str] = set()
    if not SPLITS.is_file():
        return out
    cur = None
    sections: set[str] = set()
    for line in SPLITS.read_text(errors="replace").splitlines():
        head = _UNIT_HEAD.match(line)
        if head:
            if cur and (sections & {"extab", "extabindex"}
                        or cur.startswith(("tu_", "auto_tu_"))):
                out.add(cur)
            cur, sections = head.group(1), set()
            continue
        sec = _SECTION.match(line)
        if sec and cur:
            sections.add(sec.group(1))
    if cur and (sections & {"extab", "extabindex"} or cur.startswith(("tu_", "auto_tu_"))):
        out.add(cur)
    return out


def build_entries() -> list[str]:
    groups, units = T.build_groups()
    matched = matched_units()
    joined = joined_tu_units()

    # Candidate groups: at least two code units, none of them already matched, and none of
    # them an already-reconstructed TU (re-joining one drops its extab/extabindex ranges and
    # makes dtk refuse the whole split - see joined_tu_units()).
    candidates = []
    for g in groups.values():
        members = [m for m in g["members"] if units.get(m, {}).get("code")]
        if len(members) < 2 or any(m in matched for m in members):
            continue
        if any(m in joined for m in members):
            continue
        candidates.append((min(units[m]["start"] for m in members),
                           max(units[m]["end"] for m in members)))

    # Hulls can overlap when two pools interleave; merge them until disjoint.
    candidates.sort()
    merged: list[list[int]] = []
    for start, end in candidates:
        if merged and start <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], end)
        else:
            merged.append([start, end])

    joins: list[tuple[str, list[str]]] = []
    for start, end in merged:
        # Every unit inside the hull belongs to this object, including members
        # of other groups swallowed by the merge.
        inside = [name for name, u in units.items()
                  if u["code"] and u["start"] >= start and u["end"] <= end]
        # A merged hull can swallow an already-joined TU even when no seed member was one
        # (two pools interleaving across a tu_c16-style unit). Emitting this hull would drop
        # that TU's extab/extabindex ranges and dtk would refuse the entire split, so skip it.
        swallowed = [n for n in inside if n in joined]
        if swallowed:
            print(f"skip auto_tu_{start:08X}: hull would swallow already-joined "
                  f"{', '.join(sorted(swallowed)[:4])}", file=sys.stderr)
            continue
        if len(inside) < 2:
            continue
        # The hull swallows EVERY unit inside its range, not just the seed members, so the
        # matched check above (seeds only) is not enough: a verified unit sitting between two
        # open seeds gets merged away, its source orphaned and the board drops. Joining across
        # an installed unit also re-opens verified work, which this tool must never do.
        # Measured: 5 hulls swallowed fn_8016779C/fn_801728B4/fn_80172958/fn_8018BCEC/
        # fn_8018BDE8 (all matched, sources dated Nov 7-9) and cost 800 B of verified board.
        swallowed_matched = [n for n in inside
                             if n in matched or TJ.has_source("main", n)]
        if swallowed_matched:
            print(f"skip auto_tu_{start:08X}: hull would swallow matched unit(s) "
                  f"{', '.join(sorted(swallowed_matched)[:4])}", file=sys.stderr)
            continue
        # tu_join owns the actual rewrite: it drops every unit the union swallows and takes
        # the members' shared pool literals (take_foreign), so every byte is described exactly
        # once. Appending a hand-built block here instead left the swallowed units in place and
        # dtk refused the split with "overlaps with previous split".
        joins.append((f"auto_tu_{start:08X}", [f"main:{n}" for n in
                                                sorted(inside, key=lambda n: units[n]["start"])]))
    return joins


def validate() -> bool:
    steps = [
        [str(DTK), "dol", "split", "--no-update", "config/GF7E01/config.yml", "build/GF7E01"],
        [sys.executable, "configure.py"],
        ["ninja"],
    ]
    for cmd in steps:
        proc = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True)
        if proc.returncode != 0:
            text = (proc.stderr or "") + (proc.stdout or "")
            # The tail is NOT the diagnosis: mwldeppc ends with a bare "Link failed." alert
            # after dozens of ignorable FORCEACTIVE warnings, so printing the last 3000 chars
            # hid the actual error and left a failed join undiagnosable. Keep the whole output
            # on disk and surface only the lines that name a failure.
            log = ROOT / "build" / "scratch" / "tu_build_validate.log"
            log.parent.mkdir(parents=True, exist_ok=True)
            log.write_text(text)
            keys = ("Error:", "error:", "undefined", "multiply", "not found",
                    "Missing", "missing", "Caused by", "Mismatched", "overlaps")
            hits = [ln.strip() for ln in text.splitlines()
                    if any(k in ln for k in keys) and "Ignored" not in ln]
            print(f"validate: {' '.join(cmd[:2])} failed (rc={proc.returncode}); "
                  f"full output in {log.relative_to(ROOT)}", file=sys.stderr)
            for ln in (hits[:25] or text.splitlines()[-25:]):
                print("  " + ln, file=sys.stderr)
            return False
    proc = subprocess.run([str(DTK), "shasum", "-q", "-c", "config/GF7E01/build.sha1"],
                          cwd=str(ROOT), capture_output=True, text=True)
    print(proc.stdout.strip() or proc.stderr.strip())
    return proc.returncode == 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--validate", action="store_true")
    args = ap.parse_args(argv)

    joins = build_entries()
    print(f"{len(joins)} reconstructed TUs")
    if args.dry_run or not args.write:
        for name, members in joins[:10]:
            print(f"{name}: {len(members)} members  {', '.join(m.split(':')[-1] for m in members[:6])}"
                  + (" ..." if len(members) > 6 else ""))
        return 0

    import tu_join  # noqa: PLC0415 - the proven, byte-neutral-or-refused joiner
    backup = SPLITS.with_suffix(".txt.bak")
    shutil.copyfile(SPLITS, backup)
    # Restoring `backup` after a refusal would also undo the joins that already succeeded,
    # so each attempt is snapshotted against the last GOOD state, not the original file.
    last_good = SPLITS.with_suffix(".txt.good")
    shutil.copyfile(SPLITS, last_good)
    done, failed = [], []
    for name, members in joins:
        # take_foreign: the members share a literal pool they reference but do not own; the
        # join must claim it so one source can reproduce the shared constant.
        rc = tu_join.join(members, name, True, True)
        if rc != 0:
            failed.append(name)
            print(f"  join refused: {name}", file=sys.stderr)
            shutil.copyfile(last_good, SPLITS)   # drop this join, keep the earlier ones
            continue
        done.append(name)
        shutil.copyfile(SPLITS, last_good)
    if args.validate and not validate():
        shutil.copyfile(backup, SPLITS)
        print("validation failed; splits.txt restored", file=sys.stderr)
        # Restoring splits.txt is not enough: validate() already ran `dtk dol split`, so
        # config.json/obj/ describe the JOINED tree while splits.txt now describes the
        # original. Re-split + reconfigure from the restored splits or the tree is left
        # inconsistent (a later build links the wrong object set).
        for cmd in ([str(DTK), "dol", "split", "config/GF7E01/config.yml", "build/GF7E01"],
                    [sys.executable, "configure.py"]):
            subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True)
        try:
            import install_units as IU  # noqa: PLC0415
            IU.mark_split()
        except Exception:  # noqa: BLE001
            pass
        backup.unlink()
        last_good.unlink(missing_ok=True)
        return 1
    backup.unlink()
    last_good.unlink(missing_ok=True)
    print(f"splits.txt updated: {len(done)} TU(s) joined"
          + (f", {len(failed)} refused ({', '.join(failed[:4])})" if failed else ""))
    return 0 if done else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
