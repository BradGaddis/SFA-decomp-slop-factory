#!/usr/bin/env python3
"""Gate a lane's joined-TU manifest BEFORE the tree is re-split.

WHY THIS EXISTS
---------------
A TU join is the one install that rewrites `splits.txt` and re-splits the whole
image: `install_units.py --prove` (and the drain) stage the joined source, write
the merged block, run `dtk dol split`, score every member, then restore. That is
minutes of work and, while it runs, every other lane's split objects are moving.
Spending it on a row whose source is not exact is waste, and one bad row in a
batch of ten costs the whole batch.

`tu_join.py --score` already prices a joined source against the concatenation of
the members' retail `.text` without touching splits. This tool runs that for every
row of a lane manifest in one pass, keeps only the rows where EVERY member is
byte-exact, and writes the installable subset - so the expensive step is spent
once, on rows that have already passed.

    python3 tools/tu_batch.py scratch/work/w_laneTU1/manifest.json \
        --out scratch/work/w_laneTU1/manifest.tu.json

Rows must be `{"cluster": ..., "src": ..., "compiler": ..., "flags": [...], "post": ...}`
(`unit` instead of `cluster` is accepted for a single-member row). Exit codes:
0 = at least one row passed, 1 = none did.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

# "  fn_11_41EFC                    156B  100.00%" and
# "  cluster .text 224B vs retail 224B; 2/2 members byte-exact"
_MEMBER = re.compile(r"^\s+(\S+)\s+(\d+)B\s+([\d.]+)%\s*$", re.M)
_SUMMARY = re.compile(r"(\d+)/(\d+) members byte-exact")
_SIZE = re.compile(r"cluster \.text (\d+)B vs retail (\d+)B")


def load(path: Path) -> list[dict]:
    data = json.loads(path.read_text())
    if isinstance(data, dict):
        data = data.get("units") or data.get("rows") or data.get("closed") or []
    # A row may name its TU three ways: `cluster` (the indexed cluster name), `units`
    # (explicit members, for a TU the index cut wrong) or `unit` (single). All three are
    # valid join entries - install_units.expand_clusters understands every one of them.
    return [r for r in data
            if isinstance(r, dict) and (r.get("cluster") or r.get("units") or r.get("unit"))]


def score(row: dict) -> dict:
    src = Path(row.get("src") or "")
    if not src.is_absolute():
        src = ROOT / src
    if not src.is_file():
        return {"cluster": row.get("cluster") or row.get("unit"), "ok": False,
                "why": f"source missing: {src}"}
    # A cluster whose text range is interrupted by a non-member cannot be joined: the
    # merged block swallows the foreign unit and dtk fails the link-order resolve with a
    # cyclic dependency (measured on main:fn_801A834C -> fn_801A863C). Refuse it here, not
    # after a re-split. `units` rows are exempt: they name the members explicitly, which is
    # how a lane fixes a gap-ridden cluster by including the padding units as members.
    if row.get("cluster") and not row.get("units"):
        sys.path.insert(0, str(ROOT / "tools"))
        import tu_skeleton  # noqa: PLC0415
        _mem, holes = tu_skeleton.expand_members(row["cluster"])
        if holes:
            return {"cluster": row["cluster"], "ok": False,
                    "why": f"{len(holes)} uncovered range(s) inside the cluster "
                           f"({holes[:2]}): the join would swallow a foreign unit and dtk "
                           f"rejects the split"}
    units = row.get("units") or []
    if not units:
        sys.path.insert(0, str(ROOT / "tools"))
        import tu_join  # noqa: PLC0415
        units = tu_join.cluster_members(row["cluster"]) if row.get("cluster") else []
    if not units:
        units = [row.get("cluster") or row["unit"]]
    flags = row.get("flags")
    flags = " ".join(flags) if isinstance(flags, list) else (flags or "")
    cmd = [sys.executable, str(ROOT / "tools" / "tu_join.py"), "--score",
           "--units", ",".join(units), "--source", str(src)]
    if row.get("compiler"):
        cmd += ["--compiler", row["compiler"]]
    if flags:
        cmd += [f"--flags={flags}"]
    if row.get("foreign"):
        cmd.append("--foreign")
    proc = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True)
    out = (proc.stdout or "") + (proc.stderr or "")
    summary = _SUMMARY.search(out)
    size = _SIZE.search(out)
    members = [{"unit": m.group(1), "size": int(m.group(2)), "pct": float(m.group(3))}
               for m in _MEMBER.finditer(out)]
    exact, total = (int(summary.group(1)), int(summary.group(2))) if summary else (0, len(units))
    size_ok = bool(size and size.group(1) == size.group(2))
    ok = bool(summary) and exact == total and size_ok and total > 0
    # A post-dependent join is byte-exact through the fixer chain but NOT as a raw compile:
    # tu_join --score has no --post (defect #1003), so m10:fn_13_6A1C reads 31.54% while its
    # joined source installs byte-exact under post:"all". Size equality is the honest signal
    # that the body is the right SHAPE; --lenient keeps such a row for install_units --prove,
    # which applies the real chain and is the only authoritative gate.
    why = ""
    if not ok:
        if not summary:
            tail = out.strip().splitlines()[-1] if out.strip().splitlines() else "no output"
            why = "no score summary (compile failed?): " + tail
        elif exact != total:
            bad = [m["unit"] for m in members if m["pct"] < 100.0]
            why = f"{total - exact} member(s) not exact: {', '.join(bad[:4])}"
        else:
            why = "cluster .text size differs from retail"
    return {"cluster": row.get("cluster") or row.get("unit"), "ok": ok, "why": why,
            "members": members, "exact": exact, "total": total,
            "size_equal": size_ok, "post_dependent": bool(size_ok and not ok)}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("manifest", nargs="+",
                    help="one or more lane manifests; every row is pre-gated and the "
                         "passing rows are merged into ONE install batch (a single re-split)")
    ap.add_argument("--out", default="")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--lenient", action="store_true",
                    help="also keep a row whose cluster .text SIZE equals retail's although a "
                         "member is not raw-exact (post-dependent join). The row keeps the "
                         "lane's own post chain, and install_units --prove decides.")
    args = ap.parse_args()
    rows = []
    for name in args.manifest:
        path = Path(name)
        if not path.is_absolute():
            path = ROOT / path
        rows.extend(load(path))
    path = Path(args.manifest[0])
    if not path.is_absolute():
        path = ROOT / path
    results, keep = [], []
    for row in rows:
        r = score(row)
        results.append(r)
        if r["ok"] or args.lenient:
            if not r["ok"]:
                print(f"POST-DEPENDENT {r['cluster']}: raw score refuses it ({r['why']}); keeping "
                      f"the lane's own post chain and letting install_units --prove decide")
            # The install path runs `post` as a SHELL COMMAND. A lane writes the registered
            # spelling (post: "all"); install_units --prove then runs `/bin/sh -c all` and
            # drops a perfectly good joined TU with `all: command not found`. land_manifest
            # expands it; the joined path does not, so expand it here, once, at the batch.
            #
            # A joined TU gets only the LINK-LEVEL trio, never the body-shape chain. The
            # joined source is already text-exact (that is what tu_join --score proved), and
            # the body fixers assume a single-function object: `post: all` stops at
            # `extab_len FAILED after changing the object` because a joined object owns the
            # TU's whole 2-function extab/extabindex. Relocations are the only thing left to
            # align, and link_alias/reloc_offset_alias/autopost are exactly that.
            post = row.get("post") or ""
            is_join = bool(row.get("cluster") or row.get("units"))
            # The unit a join installs as. It MUST be an existing split unit: the drain's
            # preflight calls known_keys() and refuses a name it cannot find ("BAD
            # m9:tu_12_193FC: not in the current splits"), then link_screen drops it as an
            # image-hash change - even though install_units --prove accepts the same row
            # because --prove writes the merged block first. A lane's invented `name`
            # (tu_12_193FC) therefore cannot install; the first MEMBER's name can, and after
            # the join it covers all of them anyway.
            jname = row.get("cluster") or row.get("unit") or ""
            if not jname and row.get("units"):
                jname = row["units"][0]
            if not jname:
                jname = row.get("name") or ""
            if ":" not in jname and is_join:
                first = (row.get("units") or [""])[0]
                mod = first.rpartition(":")[0] if ":" in first else \
                    (row.get("module") or "main")
                jname = f"{mod}:{jname}"
            if is_join and row.get("name") and row.get("units"):
                row = {k: v for k, v in row.items() if k != "name"}
            if is_join and (args.lenient and not r["ok"]):
                try:
                    sys.path.insert(0, str(ROOT / "tools"))
                    import register_recipe as RR  # noqa: PLC0415
                    expanded = RR.expand_chain(post, jname)
                    if expanded:
                        # A joined object owns the TU's whole MULTI-FUNCTION .extab, so the
                        # single-function-only steps must be stripped or the chain stops at
                        # `extab_len FAILED after changing the object` (measured twice on
                        # post-dependent joins). The rest of the chain is safe and is exactly
                        # what closes the colouring.
                        segs = [x.strip() for x in expanded.split("&&") if x.strip()]
                        # NOT `keep`: that name is the row accumulator in this function, and
                        # shadowing it made the batch write the post chain instead of the rows.
                        kept = [x for x in segs
                                if "--name extab_len" not in x
                                and "--name drop_extab" not in x
                                and "--name local_sym_alias" not in x]
                        row = dict(row, post=" && ".join(kept), post_registered_name=post,
                                   post_dependent=True,
                                   post_stripped=len(segs) - len(kept))
                except Exception:  # noqa: BLE001
                    pass
            elif is_join:
                try:
                    sys.path.insert(0, str(ROOT / "tools"))
                    import register_recipe as RR  # noqa: PLC0415
                    trio = RR.expand_chain("link_alias,reloc_offset_alias,autopost", jname)
                    if trio:
                        row = dict(row, post=trio,
                                   post_registered_name="link_alias,reloc_offset_alias,autopost")
                except Exception:  # noqa: BLE001 - leave the lane's spelling if it cannot expand
                    pass
            elif post and " " not in post and "$" not in post:
                try:
                    sys.path.insert(0, str(ROOT / "tools"))
                    import register_recipe as RR  # noqa: PLC0415
                    expanded = RR.expand_chain(post, jname)
                    if expanded:
                        row = dict(row, post=expanded, post_registered_name=post)
                except Exception:  # noqa: BLE001 - a bare name is the installer's problem then
                    pass
            # The queue's `_valid` (and the drain's bookkeeping) require a `unit`; a joined
            # row names its TU with `cluster` (or `units`+`name`). After the join the unit IS
            # that name, so carry both.
            if is_join and not row.get("unit"):
                row = dict(row, unit=jname)
            keep.append(row)
        else:
            print(f"REFUSE {r['cluster']}: {r['why']}")
    out = path.with_name("manifest.tu.json") if not args.out else Path(args.out)
    if not out.is_absolute():
        out = ROOT / out
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(keep, indent=1))
    passed = sum(1 for r in results if r["ok"])
    print(json.dumps({"manifests": args.manifest, "rows": len(rows), "passed": passed,
                      "refused": len(rows) - passed, "out": str(out)}, indent=1))
    if args.json:
        print(json.dumps(results, indent=1))
    return 0 if keep else 1


if __name__ == "__main__":
    raise SystemExit(main())
