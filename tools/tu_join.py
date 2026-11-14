#!/usr/bin/env python3
"""Reconstruct the original translation-unit boundaries from an address split.

dtk cut the image by address, so one retail object arrives as many units. That
lost the only fact that prices them: which functions the compiler compiled
*together*. The bytes still carry that fact, because everything a translation
unit shares lives in one place:

  * a `.sdata2`/`.rodata` literal pool: MWCC emits one pool blob per TU, so two
    functions that load the *same* pool entry were compiled together. When the
    entries of two units interleave in address order they cannot be in different
    TUs at all - a TU's `.rodata` is contiguous by construction.
  * a jump table: `jumptable_*` is emitted into the TU of the switch that indexes
    it, so a reference to another unit's table proves that unit a TU member.
  * an exception table: `extab`/`extabindex` is emitted per TU; dtk hands each
    entry to the unit it precedes, so a run of units whose entries line up is one
    TU. (`-Cpp_exceptions on` regenerates the tables, so this matters for the
    *range*, not the bytes.)

`--index` reads every split object once; `--rebuild` clusters the project on those
relations; `--census` reports what a join would cover. `--join` writes one merged
splits.txt block covering the cluster's address range - byte-neutral, so the hash
gate proves the edit before any source exists. `--score` compiles one source
against the concatenation of the members' retail `.text`, which is the only way to
price a reconstruction that needs the whole TU's pool.

    python3 tools/tu_join.py --index
    python3 tools/tu_join.py --rebuild --census
    python3 tools/tu_join.py --cluster fn_80157B00
    python3 tools/tu_join.py --join m4:fn_8_2C88,m4:fn_8_2E58 --name tu_8_2C88 --write
    python3 tools/tu_join.py --score --units m4:fn_8_2C88,m4:fn_8_2E58 --source x.c
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import struct
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"
CONF = ROOT / "config" / "GF7E01"
BUILD = ROOT / "build" / "GF7E01"
BIN = ROOT / "build" / "tools" / "binutils"
SRC = ROOT / "src" / "GF7E01"
VERSION = "GF7E01"
SOURCE_EXTS = (".c", ".cp", ".cpp", ".cc", ".cxx", ".c++", ".s")


def has_source(module: str, stem: str) -> bool:
    """True when this unit is built from a source in the tree (i.e. it is installed).

    `take_foreign` must never claim pool literals from such a unit: its committed source
    still emits those `lbl_*` symbols, so the joined block and the installed data unit both
    define them and the link dies with `multiply-defined: 'lbl_8038AC60' in
    auto_tu_801626CC.o`. Leaving the pool with its installed owner is also the correct
    arrangement - the TU source references those symbols as externs.
    """
    d = SRC if module == "main" else SRC / module
    return any((d / f"{stem}{ext}").is_file() for ext in SOURCE_EXTS)

# Sections that hold a translation unit's own literals. A global that many TUs
# legitimately reference (a header-declared table) lives in .data/.sdata/.bss and
# is excluded there: it would merge unrelated TUs.
POOL_SECTIONS = {".rodata", ".sdata2"}
# A compiler pool entry is anonymous, so the splitter named it by address. That is
# the discriminator: `lbl_8021A310` in `.rodata` is one TU's literal, `__GXData` is
# a shared global and proves nothing.
POOL_NAME = re.compile(r"^(?:@\d+|lbl_[0-9A-Fa-f]{8}"
                       r"|lbl_\d+_(?:rodata|data|sdata2|sdata)_[0-9A-Fa-f]+"
                       r"|gap_\d+_[0-9A-Fa-f]+_\w+)$")
JUMPTABLE_NAME = re.compile(r"^jumptable_")

SCHEMA = """
CREATE TABLE IF NOT EXISTS tu_index (
    module TEXT NOT NULL, unit TEXT NOT NULL,
    text_start INTEGER NOT NULL, text_end INTEGER NOT NULL,
    sections TEXT NOT NULL, defined TEXT NOT NULL, refs TEXT NOT NULL,
    PRIMARY KEY (module, unit)
);
CREATE TABLE IF NOT EXISTS tu_cluster (
    cluster TEXT PRIMARY KEY,
    module TEXT NOT NULL,
    text_start INTEGER NOT NULL, text_end INTEGER NOT NULL,
    units TEXT NOT NULL, owned TEXT NOT NULL, foreign_data TEXT NOT NULL,
    pool_edges INTEGER NOT NULL, jt_edges INTEGER NOT NULL,
    extab_edges INTEGER NOT NULL, gaps INTEGER NOT NULL,
    text_bytes INTEGER NOT NULL, unmatched INTEGER NOT NULL,
    unmatched_bytes INTEGER NOT NULL, magic INTEGER NOT NULL
);
CREATE TABLE IF NOT EXISTS tu_edge (
    module TEXT NOT NULL, a TEXT NOT NULL, b TEXT NOT NULL,
    kind TEXT NOT NULL, symbol TEXT NOT NULL,
    PRIMARY KEY (module, a, b, kind, symbol)
);
"""


# --------------------------------------------------------------------------- ELF
def elf(path: Path):
    """(data, section headers, {name: info}) without running readelf.

    7291 objects parse in a couple of seconds this way, which is what makes a
    project-wide census cheap enough to run before every join.
    """
    d = path.read_bytes()
    if d[:4] != b"\x7fELF":
        raise ValueError("not ELF")
    e_shoff, = struct.unpack_from(">I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(">HHH", d, 0x2E)
    if e_shnum == 0:                      # extended numbering: count lives in sh_size[0]
        e_shnum = struct.unpack_from(">I", d, e_shoff + 5 * e_shentsize)[0]
    sh = [struct.unpack_from(">IIIIIIIIII", d, e_shoff + i * e_shentsize)
          for i in range(e_shnum)]
    if e_shstrndx == 0xFFFF:
        e_shstrndx = sh[0][6]
    stroff = sh[e_shstrndx][4]

    def name(tab, off):
        return d[tab + off:d.index(b"\0", tab + off)].decode("latin-1")

    secs = {}
    for i, s in enumerate(sh):
        secs[name(stroff, s[0])] = {"index": i, "type": s[1], "flags": s[2],
                                    "addr": s[3], "offset": s[4], "size": s[5],
                                    "link": s[6], "entsize": s[9]}
    return d, sh, secs


def elf_symbols(path: Path) -> list[tuple[str, int, int, int, int, int]]:
    """[(name, bind, type, shndx, value, size)] - bind 0=local 1=global."""
    d, sh, secs = elf(path)
    sym = secs.get(".symtab")
    if not sym or not sym["entsize"]:
        return []
    tab = sh[sym["link"]][4]
    out = []
    for i in range(sym["size"] // sym["entsize"]):
        nameoff, val, size, info, _other, shndx = struct.unpack_from(
            ">IIIBBH", d, sym["offset"] + i * sym["entsize"])
        end = d.index(b"\0", tab + nameoff)
        out.append((d[tab + nameoff:end].decode("latin-1"),
                    info >> 4, info & 0xF, shndx, val, size))
    return out


def elf_relocs(path: Path) -> list[str]:
    """Every symbol named by a relocation in the object."""
    d, sh, secs = elf(path)
    sym = secs.get(".symtab")
    if not sym or not sym["entsize"]:
        return []
    tab = sh[sym["link"]][4]
    syms = []
    for i in range(sym["size"] // sym["entsize"]):
        nameoff, _v, _s, _i, _o, _x = struct.unpack_from(
            ">IIIBBH", d, sym["offset"] + i * sym["entsize"])
        syms.append(d[tab + nameoff:d.index(b"\0", tab + nameoff)].decode("latin-1"))
    out = []
    for sname, s in secs.items():
        if not sname.startswith(".rela") or s["entsize"] != 12:
            continue
        for i in range(s["size"] // 12):
            _off, info, _addend = struct.unpack_from(">IIi", d, s["offset"] + i * 12)
            idx = info >> 8
            if idx and idx < len(syms) and syms[idx]:
                out.append(syms[idx])
    return out


# ------------------------------------------------------------------------ splits
HEADER = re.compile(r"^(\S+):$")
# `extab`/`extabindex` are written without a leading dot in dtk's splits.txt, so
# the dot has to be optional or every exception table is silently dropped.
SECTION = re.compile(r"^\t(\.?)(\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)")
# The order dtk writes blocks in is the section table's order, so a parse/render
# round trip has to use it or every re-write churns the file.
SECTION_ORDER = (".init", "extab", "extabindex", ".text", ".ctors", ".dtors",
                 ".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2")


def split_file(module: str) -> Path:
    return CONF / "splits.txt" if module == "main" else CONF / module / "splits.txt"


def parse_splits(path: Path):
    """(preamble lines, [(unit, {section: [(start, end), ...]})]) in file order.

    The file opens with a `Sections:` block whose body declares section types; that
    header matches the unit grammar, so a block only counts as a unit when it
    carries at least one `start:`/`end:` range. A unit may own several disjoint
    ranges of one section (two `.data` runs are common), so ranges are a list.
    """
    pre: list[str] = []
    chunks: list[tuple[str | None, list[str]]] = [(None, [])]
    for line in path.read_text().splitlines():
        m = HEADER.match(line)
        if m:
            chunks.append((m.group(1), []))
        else:
            chunks[-1][1].append(line)
    blocks = []
    for name, body in chunks:
        secs: dict[str, list[tuple[int, int]]] = {}
        for line in body:
            m = SECTION.match(line)
            if m:
                secs.setdefault(m.group(1) + m.group(2), []).append(
                    (int(m.group(3), 16), int(m.group(4), 16)))
        if name is None or not secs:
            if name is not None:
                pre.append(f"{name}:")
            pre.extend(body)
            continue
        blocks.append((name, secs))
    while pre and not pre[-1].strip():
        pre.pop()
    return pre, blocks


def render_splits(pre: list[str], blocks) -> str:
    out = list(pre)
    for name, secs in blocks:
        out.append("")
        out.append(f"{name}:")
        for sec in SECTION_ORDER:
            for a, b in secs.get(sec, []):
                out.append(f"\t{sec:<11s} start:0x{a:08X} end:0x{b:08X}")
        for sec in sorted(set(secs) - set(SECTION_ORDER)):
            for a, b in secs[sec]:
                out.append(f"\t{sec:<11s} start:0x{a:08X} end:0x{b:08X}")
    return "\n".join(out) + "\n"


def split_ranges() -> dict[tuple[str, str], dict]:
    out = {}
    for module in ["main"] + sorted(p.name for p in CONF.iterdir()
                                    if p.is_dir() and (p / "splits.txt").is_file()):
        _pre, blocks = parse_splits(split_file(module))
        for name, secs in blocks:
            out[(module, name)] = secs
    return out


def retail_obj(module: str, unit: str) -> Path:
    return (BUILD / "obj" if module == "main" else BUILD / module / "obj") / f"{unit}.o"


# ------------------------------------------------------------------------ index
def units_from_config() -> list[tuple[str, str]]:
    """Every (module, unit) the build actually produces, from config.json.

    splits.txt is only the *claimed* part of the image: dtk autogenerates a unit for
    every section range no block covers (2089 autogenerated text units in main
    alone), and those are units like any other, so the inventory has to come from
    the split.
    """
    data = json.loads((BUILD / "config.json").read_text())
    out = [(u.get("module") or "main", u["name"]) for u in data["units"]]
    for m in data["modules"]:
        out += [(m["name"], u["name"]) for u in m["units"]]
    return out


def config_objects() -> dict[tuple[str, str], Path]:
    data = json.loads((BUILD / "config.json").read_text())
    out = {(u.get("module") or "main", u["name"]): ROOT / u["object"]
           for u in data["units"]}
    for m in data["modules"]:
        for u in m["units"]:
            out[(m["name"], u["name"])] = ROOT / u["object"]
    return out


ADDR_IN_NAME = (re.compile(r"^auto_\d+_([0-9A-Fa-f]{8})_text$"),
                re.compile(r"^(?:auto_)?fn_(\d+)_([0-9A-Fa-f]+)$"),
                re.compile(r"^(?:auto_)?fn_([0-9A-Fa-f]{8})$"))


def address_from_name(unit: str) -> int | None:
    for i, rx in enumerate(ADDR_IN_NAME):
        m = rx.match(unit)
        if m:
            return int(m.group(2) if i == 1 else m.group(1), 16)
    return None


def build_index(verbose: bool = True) -> None:
    """One row per unit in the build: what it owns, what it references, where it is."""
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    con.execute("DROP TABLE IF EXISTS tu_index")
    con.executescript(SCHEMA)
    ranges = split_ranges()
    objs = config_objects()
    starts: dict[tuple[str, str], int] = {}
    try:  # the function table's address is the fallback for a renamed unit
        for module, unit, addr in con.execute(
                "select module, unit, min(address) from function group by module, unit"):
            starts[(module, unit)] = addr
    except sqlite3.Error:
        pass
    missing = []
    for module, unit in units_from_config():
        obj = objs.get((module, unit)) or retail_obj(module, unit)
        if not obj.is_file():
            missing.append(f"{module}:{unit}")
            continue
        try:
            syms = elf_symbols(obj)
            rels = elf_relocs(obj)
            _d, _sh, secs = elf(obj)
        except Exception as exc:
            missing.append(f"{module}:{unit} ({exc})")
            continue
        by_index = {v["index"]: k for k, v in secs.items()}
        defined, refs = {}, set()
        for name, bind, typ, shndx, val, size in syms:
            if not name:
                continue
            if shndx == 0:
                refs.add(name)
            elif bind == 1:
                defined[name] = [typ, by_index.get(shndx, ""), val, size]
        rng = ranges.get((module, unit), {})
        text_size = secs.get(".text", {}).get("size", 0)
        start = rng.get(".text", [(None, None)])[0][0]
        if start is None:
            start = address_from_name(unit)
        if start is None:
            start = starts.get((module, unit), 0)
        owned = {k: v for k, v in rng.items() if k != ".text"}
        con.execute("INSERT OR REPLACE INTO tu_index VALUES (?,?,?,?,?,?,?)",
                    (module, unit, start or 0, (start or 0) + text_size,
                     json.dumps(owned), json.dumps(defined),
                     json.dumps(sorted(refs | set(rels)))))
    con.commit()
    n = con.execute("select count(*) from tu_index").fetchone()[0]
    if verbose:
        print(f"indexed {n} units ({len(missing)} without an object)")
        for m in missing[:5]:
            print("   missing:", m)


def load_index() -> dict[tuple[str, str], dict]:
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    out = {}
    for module, unit, ts, te, secs, defined, refs in con.execute(
            "select * from tu_index"):
        out[(module, unit)] = {"text": (ts, te), "sections": json.loads(secs),
                               "defined": json.loads(defined),
                               "refs": json.loads(refs)}
    return out


# --------------------------------------------------------------------- clustering
class UF:
    def __init__(self):
        self.p: dict = {}

    def find(self, x):
        self.p.setdefault(x, x)
        while self.p[x] != x:
            self.p[x] = self.p[self.p[x]]
            x = self.p[x]
        return x

    def union(self, a, b):
        ra, rb = self.find(a), self.find(b)
        if ra != rb:
            self.p[rb] = ra


LOOKUP_KIND: dict[tuple[str, str], str] = {}


def relations(index: dict) -> tuple[list[tuple], dict, dict]:
    """[(module, unit, other, kind, symbol)] - what makes two units one TU.

    The relation is *co-reference*, not ownership: in this split one data unit can
    own a whole section (a REL module's `.rodata` is a single unit), so "A owns the
    blob B uses" says nothing. What does hold is that MWCC emits one pool blob per
    TU and the linker merges them without deduplicating, so two functions loading
    the *same anonymous literal* were compiled together - a second TU would have
    its own copy at its own address.
    """
    owner: dict[tuple[str, str], str] = {}
    users: dict[tuple[str, str], set[str]] = defaultdict(set)
    for (module, unit), info in index.items():
        for name in info["defined"]:
            owner.setdefault((module, name), unit)
        for name in info["refs"]:
            users[(module, name)].add(unit)
    edges = []
    LOOKUP_KIND.clear()
    for (module, sym), refs in users.items():
        other = owner.get((module, sym))
        if other is None:
            continue
        _typ, sec, _val, _size = index[(module, other)]["defined"][sym]
        if JUMPTABLE_NAME.match(sym):
            kind = "jumptable"
            if len(refs) < 2:
                continue
        elif sec in POOL_SECTIONS and POOL_NAME.match(sym):
            kind = "pool"
            if len(refs) < 2:
                continue
        else:
            continue
        LOOKUP_KIND[(module, sym)] = kind
        ordered = sorted(refs)
        for u in ordered[1:]:
            edges.append((module, u, ordered[0], kind, sym))
    return edges, owner, users


#: Components that the pool relation chained past MAX_TU_UNITS / MAX_TU_BYTES, with the
#: reason, so a census can report "this many units are not in a TU" instead of printing a
#: cluster that cannot exist.
OVERSIZED: list[dict] = []


def segments(members: list[tuple[str, str]], index: dict, max_gap: int = 16):
    """Split one component into runs whose `.text` ranges actually touch.

    A translation unit's `.text` is one contiguous run in the image, so a component
    that spans a gap is several TUs - the pool relation joined them by accident, or
    an interleaving unit sits in between. Gaps are counted, never hidden.
    """
    code = sorted((index[m]["text"][0], index[m]["text"][1], m) for m in members
                  if index[m]["text"][1] > index[m]["text"][0])
    loose = [m for m in members if index[m]["text"][1] <= index[m]["text"][0]]
    runs, gaps = [], 0
    for start, end, m in code:
        if runs and start <= runs[-1]["prev_end"] + max_gap:
            if start > runs[-1]["prev_end"]:
                gaps += 1
            runs[-1]["end"] = max(runs[-1]["end"], end)
            runs[-1]["prev_end"] = max(runs[-1]["prev_end"], end)
            runs[-1]["members"].append(m)
        else:
            runs.append({"start": start, "end": end, "members": [m],
                         "prev_end": end})
    return runs, loose, gaps


#: A translation unit is a BOUNDED thing, and this is the bound that keeps the pool
#: relation honest. `segments()` splits a component only on address GAPS, but in a linked
#: image every function is adjacent to the next - contiguity is not evidence of a shared
#: TU, co-reference is. So one shared literal pool chained across unrelated functions
#: produced `main:ARAlloc`: 4,804 members, 1,952 open, 2,037,308 B of .text, one 6,829-entry
#: pool. Every lane and the factory then read "1,952 open units are one join" (defect #846).
#: The largest genuine TU in this tree is 26,456 B (the four-unit tu_d10 cluster), so a cap
#: five times that, and 64 members, cannot split a real TU - it only refuses to invent one.
MAX_TU_UNITS = 64
MAX_TU_BYTES = 0x20000


def oversized(run: dict) -> bool:
    """Is this run too big to be one translation unit?

    Kept as a predicate so the bound is testable without rebuilding the database: the
    failure it prevents (a 4,804-member `main:ARAlloc`) took a lane to notice, and a
    regression check that has to write the live table would never be run.
    """
    return (len(run.get("members") or []) > MAX_TU_UNITS
            or (run["end"] - run["start"]) > MAX_TU_BYTES)


def rebuild_clusters(index: dict) -> dict[str, dict]:
    edges, owner, users = relations(index)
    uf = UF()
    for (module, unit), info in index.items():
        uf.find((module, unit))
    for (module, unit, other, _kind, _sym) in edges:
        uf.union((module, unit), (module, other))
    groups: dict[tuple, list] = defaultdict(list)
    for key in index:
        groups[uf.find(key)].append(key)
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    con.execute("DROP TABLE IF EXISTS tu_cluster")
    con.execute("DROP TABLE IF EXISTS tu_edge")
    con.executescript(SCHEMA)
    for (module, unit, other, kind, sym) in edges:
        con.execute("INSERT OR IGNORE INTO tu_edge VALUES (?,?,?,?,?)",
                    (module, unit, other, kind, sym))
    state = {(m, n): (s, t) for m, n, s, t in con.execute(
        "select module,name,status,text_size from unit")}
    out = {}
    for root, members in groups.items():
        runs, loose, gaps = segments(members, index)
        for run in runs:
            if oversized(run):
                # Not one TU. Leave the members unclustered rather than publish a cluster
                # that says a third of the image is a single join.
                OVERSIZED.append({"module": run["members"][0][0],
                                  "units": len(run["members"]),
                                  "text_start": run["start"], "text_end": run["end"],
                                  "bytes": run["end"] - run["start"]})
                continue
            keys = set(run["members"])
            # Support for the grouping: literals (or tables) at least two members
            # load. One shared anonymous literal is already proof of one TU.
            mod = run["members"][0][0]
            pool = sum(1 for (m, sym), refs in users.items()
                       if m == mod and [(m, u) for u in refs if (m, u) in keys]
                       and len([u for u in refs if (m, u) in keys]) >= 2
                       and LOOKUP_KIND.get((m, sym)) == "pool")
            jt = sum(1 for (m, sym), refs in users.items()
                     if m == mod and len([u for u in refs if (m, u) in keys]) >= 2
                     and LOOKUP_KIND.get((m, sym)) == "jumptable")
            statuses = [state.get(m, ("asm", 0))[0] for m in run["members"]]
            text_bytes = sum(max(0, index[m]["text"][1] - index[m]["text"][0])
                             for m in run["members"])
            um_bytes = sum(max(0, index[m]["text"][1] - index[m]["text"][0])
                           for m, st in zip(run["members"], statuses) if st != "matched")
            owned: dict[str, list] = defaultdict(list)
            foreign: dict[str, list] = defaultdict(list)
            for m in run["members"]:
                for sec, rs in index[m]["sections"].items():
                    owned[sec].extend(rs)
            # pool literals the members reference but do not own: the blob a join
            # has to take over from another unit (this is the magic-double case).
            for m in run["members"]:
                for sym in index[m]["refs"]:
                    other = owner.get((m[0], sym))
                    if other is None or other in keys:
                        continue
                    _t, sec, val, size = index[(m[0], other)]["defined"][sym]
                    if sec in POOL_SECTIONS and POOL_NAME.match(sym) and size:
                        foreign[sec].append([val, val + size])
            name = f"{mod}:{run['members'][0][1]}"
            row = {"cluster": name, "module": mod,
                   "text_start": run["start"], "text_end": run["end"],
                   "units": [f"{mo}:{u}" for mo, u in run["members"]],
                   "owned": {k: v for k, v in owned.items()},
                   "foreign": {k: merge_ranges([tuple(x) for x in v])
                               for k, v in foreign.items()},
                   "pool_edges": pool, "jt_edges": jt, "extab_edges": 0,
                   "gaps": gaps, "text_bytes": text_bytes,
                   "unmatched": sum(1 for st in statuses if st != "matched"),
                   "unmatched_bytes": um_bytes, "magic": 0}
            out[name] = row
            con.execute("INSERT OR REPLACE INTO tu_cluster VALUES "
                        "(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                        (name, mod, run["start"], run["end"],
                         json.dumps(row["units"]), json.dumps(row["owned"]),
                         json.dumps(row["foreign"]), pool, jt, 0, gaps,
                         text_bytes, row["unmatched"], um_bytes, 0))
    con.commit()
    return out


# ------------------------------------------------------------------------ census
def cluster_members(cluster: str) -> list[str]:
    """The units a `tu_cluster` row says were compiled together (empty if none)."""
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    row = con.execute("select units, module from tu_cluster where cluster=?",
                      (cluster,)).fetchone()
    if not row:
        # a bare stem is also accepted
        row = con.execute("select units, module from tu_cluster where cluster like ?",
                          (f"%:{cluster}",)).fetchone()
    if not row:
        return []
    return json.loads(row[0])


def census(show: int = 20, module: str = "") -> None:
    con = sqlite3.connect(DB)
    con.executescript(SCHEMA)
    sql = ("select cluster,module,text_start,text_end,units,owned,foreign_data,"
           "pool_edges,jt_edges,gaps,text_bytes,unmatched,unmatched_bytes "
           "from tu_cluster")
    args: tuple = ()
    if module:
        sql += " where module=?"
        args = (module,)
    rows = con.execute(sql + " order by text_bytes desc", args).fetchall()
    multi = [r for r in rows if len(json.loads(r[4])) > 1]
    print(f"clusters={len(rows)} units={sum(len(json.loads(r[4])) for r in rows)} "
          f"text={sum(r[10] for r in rows)} B")
    print(f"multi-unit TUs={len(multi)} units={sum(len(json.loads(r[4])) for r in multi)} "
          f"text={sum(r[10] for r in multi)} B")
    print(f"  unmatched in multi-unit TUs: {sum(r[11] for r in multi)} units / "
          f"{sum(r[12] for r in multi)} B")
    whole = sum(1 for r in multi if r[11] == len(json.loads(r[4])))
    print(f"  TUs entirely unmatched: {whole}; TUs with a foreign pool blob: "
          f"{sum(1 for r in multi if json.loads(r[6]))}")
    by: dict[str, list[int]] = {}
    for r in multi:
        b = by.setdefault(r[1], [0, 0, 0])
        b[0] += 1
        b[1] += len(json.loads(r[4]))
        b[2] += r[10]
    for mod, (n, u, byt) in sorted(by.items(), key=lambda kv: -kv[1][2])[:12]:
        print(f"  {mod:7s} {n:4d} TUs {u:5d} units {byt:8d} B")
    print(f"\nlargest {show} multi-unit TUs (units, bytes, pool edges, unmatched):")
    for r in multi[:show]:
        print(f"  {r[0]:30s} {len(json.loads(r[4])):3d}u {r[10]:6d}B "
              f"pool={r[7]:4d} jt={r[8]:2d} un={r[11]:3d}")


# ---------------------------------------------------------------------- join/emit
def merge_ranges(items: list[tuple[int, int]]) -> list[tuple[int, int]]:
    out: list[list[int]] = []
    for a, b in sorted(items):
        if b <= a:
            continue
        if out and a <= out[-1][1]:
            out[-1][1] = max(out[-1][1], b)
        else:
            out.append([a, b])
    return [(a, b) for a, b in out]


def unit_sections_from_asm(module: str, unit: str) -> dict[str, list[tuple[int, int]]]:
    """A unit's real section ranges, including units dtk generated.

    `splits.txt` only describes the units a wave declared; every other range
    belongs to an `auto_*` unit dtk invented. Those units are the majority of an
    original translation unit's members (dtk cuts text at function boundaries), so
    a join that can only read splits.txt can only ever join units someone already
    declared - which is almost never the TU.
    """
    from tu_ranges import unit_ranges
    return unit_ranges(module, unit)


def join(units: list[str], name: str, write: bool, take_foreign: bool) -> int:
    """Merge a cluster's split blocks into one unit covering the same addresses.

    Byte-neutral by construction: the merged block declares the union of the
    members' ranges, and any unit the union swallows is dropped, so every byte of
    the image is still described exactly once. `--foreign` additionally takes the
    pool literals the members reference but do not own, which is what lets one
    source reproduce a shared constant instead of emitting a private copy.

    A member need not be a splits.txt block: an autogenerated unit is described by
    its generated asm instead, and the merged block simply claims its ranges (dtk
    then has nothing left to generate). If a *non-member* unit owns a byte inside
    the merged ranges the join is refused: that byte would move, which is the one
    thing a join must not do.
    """
    module = units[0].rpartition(":")[0] or "main"
    if any((u.rpartition(":")[0] or "main") != module for u in units):
        print("a join is per module: every member must share one")
        return 1
    path = split_file(module)
    pre, blocks = parse_splits(path)
    names = [n for n, _s in blocks]
    stems = [u.rpartition(":")[2] for u in units]
    sections_of: dict[str, dict[str, list[tuple[int, int]]]] = {}
    for stem in stems:
        if stem in names:
            sections_of[stem] = blocks[names.index(stem)][1]
        else:
            rs = unit_sections_from_asm(module, stem)
            if not rs:
                print(f"not in {path.relative_to(ROOT)} and no generated asm: {stem}")
                return 1
            sections_of[stem] = rs
    index = load_index()
    merged: dict[str, list[tuple[int, int]]] = defaultdict(list)
    for stem in stems:
        for sec, rs in sections_of[stem].items():
            merged[sec].extend(rs)
    text = merge_ranges(merged.get(".text", []))
    if not text:
        print("cluster has no .text")
        return 1
    lo, hi = text[0][0], text[-1][1]
    if len(text) > 1:
        print(f"  warning: members' .text is not contiguous ({len(text)} runs)")
    taken: dict[str, list[str]] = defaultdict(list)
    taken_ranges: dict[str, set[tuple[int, int]]] = defaultdict(set)
    if take_foreign:
        # owner map built once: `symbol -> unit` across the module
        owner: dict[tuple[str, str], str] = {}
        for (m2, u2), i2 in index.items():
            for sym_name in i2["defined"]:
                owner.setdefault((m2, sym_name), u2)
        # A translation unit's pool is one contiguous blob, so the bytes *between*
        # two of its own literals are its own: an 8-byte constant is 8-byte aligned
        # and the pad in front of it belongs to the TU that needed the alignment.
        # Taking only the symbol ranges leaves the pad behind, which makes the
        # joined block shorter than the compiler's own .sdata2/.rodata and drops the
        # unit at the section check. Claim the whole span per owner, but only across
        # a gap no other symbol of that owner already occupies.
        # A symbol's st_value is an offset into its object's section, not an address;
        # a pool literal's absolute address is the owner's range start plus that
        # offset (walking the owner's ranges, since an autogenerated unit owns the
        # complement of every claimed range and its section is their concatenation).
        owner_ranges: dict[str, dict] = {}

        def ranges_of(other: str) -> dict:
            if other not in owner_ranges:
                rs = index.get((module, other), {}).get("sections") or {}
                if not rs:
                    try:
                        rs = unit_sections_from_asm(module, other)
                    except Exception:
                        rs = {}
                owner_ranges[other] = rs
            return owner_ranges[other]

        def absolute(other: str, sec: str, off: int) -> int | None:
            o = off
            for a, b in sorted(ranges_of(other).get(sec, [])):
                if o < b - a:
                    return a + o
                o -= b - a
            return None

        spans: dict[tuple[str, str], list[tuple[int, int]]] = defaultdict(list)
        for stem in stems:
            info = index.get((module, stem))
            if not info:
                continue
            for sym in info["refs"]:
                other = owner.get((module, sym))
                if other is None:
                    continue
                # An installed unit's source still defines its pool symbols; taking them
                # here would put a second definition in the link (defect: multiply-defined
                # lbl_8038AC60 in auto_tu_801626CC.o). The pool stays with its owner and the
                # joined TU source references it as an extern.
                if has_source(module, other):
                    continue
                _t, sec, val, size = index[(module, other)]["defined"][sym]
                if sec in POOL_SECTIONS and POOL_NAME.match(sym) and size:
                    a0 = absolute(other, sec, val)
                    if a0 is None:
                        continue
                    spans[(sec, other)].append((a0, a0 + size))
                    taken[other].append(sym)
        for (sec, other), rs in spans.items():
            rs.sort()
            # every symbol the owner defines in this section, so a pad is never
            # confused with somebody else's data
            # `busy` has to be in the same address space as `rs`, which is absolute: a
            # section-relative symbol value compared against absolute spans silently matches
            # nothing, so the pad check would approve a gap that another symbol already owns.
            busy = sorted(
                (a0, a0 + s2)
                for _n, (t2, sec2, v, s2) in index.get((module, other), {}).get("defined", {}).items()
                if sec2 == sec and s2 and (a0 := absolute(other, sec2, v)) is not None)
            cur: list | None = None
            for a, b in rs:
                if cur is not None and a >= cur[1] and a - cur[1] <= 8:
                    pad_lo, pad_hi = cur[1], a
                    if not any(x < pad_hi and y > pad_lo for x, y in busy):
                        cur[1] = b
                        continue
                if cur is not None:
                    merged[sec].append((cur[0], cur[1]))
                cur = [a, b]
            if cur is not None:
                merged[sec].append((cur[0], cur[1]))
        for (sec, _other), rs in spans.items():
            for a, b in merge_ranges(rs):
                taken_ranges[sec].add((a, b))
    # Nothing outside the member set may own a byte inside the merged ranges: a
    # section is emitted in the order the objects reach the linker, so a foreign
    # range inside the union would be pulled out of its own position in the output
    # section and every byte after it would move. Refuse before writing.
    owners: dict[str, list[tuple[int, int, str]]] = defaultdict(list)
    for stem, rs in sections_of.items():
        for sec, ranges in rs.items():
            owners[sec].extend((a, b, stem) for a, b in ranges)
    if index:
        for (m2, u2), info in index.items():
            if m2 != module or u2 in stems:
                continue
            for sec, ranges in info["sections"].items():
                owners[sec].extend((a, b, u2) for a, b in ranges)
    for sec, ranges in merged.items():
        for ma, mb in merge_ranges(ranges):
            for a, b, who in owners.get(sec, []):
                if who in stems:
                    continue
                if (a, b) in taken_ranges.get(sec, set()):
                    continue
                if a < mb and b > ma:
                    print(f"refused: {sec} 0x{a:08X}..0x{b:08X} belongs to {who}, "
                          f"inside the merged range 0x{ma:08X}..0x{mb:08X}; "
                          f"joining {name} would move those bytes")
                    return 1
    # A unit whose range the merged block swallows must go, or the split would
    # describe the same bytes twice (dtk rejects the overlap outright).
    swallowed, shrink = [], {}
    for stem, secs in blocks:
        if stem in stems:
            continue
        for sec, rs in secs.items():
            for a, b in rs:
                for ma, mb in merged.get(sec, []):
                    if a < mb and b > ma:
                        if sec == ".text":
                            swallowed.append(stem)
                        else:
                            # Data units are big shared blobs: cutting a pool range
                            # out of one leaves its neighbours in place.
                            if (ma, mb) == (a, b):
                                swallowed.append(stem)
                            else:
                                shrink.setdefault(stem, dict(secs))
                                shrink[stem][sec] = [(x, y) for x, y in
                                                     shrink[stem][sec]
                                                     if not (x < mb and y > ma)]
                        break
                if stem in swallowed or stem in shrink:
                    break
            if stem in swallowed or stem in shrink:
                break
    dropped = set(stems) | set(swallowed) | set(shrink)
    kept = []
    for stem, secs in blocks:
        if stem in dropped:
            continue
        kept.append((stem, secs))
    for stem, secs in shrink.items():
        secs = {k: v for k, v in secs.items() if v}
        if secs:
            kept.append((stem, secs))
    newsecs = {sec: merge_ranges(rs) for sec, rs in merged.items()}
    order = [i for i, (n, _s) in enumerate(blocks) if n in dropped]
    pos = min(order) if order else len(blocks)
    kept.insert(min(pos, len(kept)), (name, newsecs))
    print(f"{name}: {len(stems)} member(s) -> one block "
          f"({len(swallowed)} swallowed, {len(shrink)} shrunk"
          + (f", {sum(len(v) for v in taken.values())} pool literals taken from "
             f"{len(taken)} unit(s)" if taken else "") + ")")
    for sec in SECTION_ORDER:
        for a, b in newsecs.get(sec, []):
            print(f"  {sec:<10s} 0x{a:08X}..0x{b:08X}  ({b - a} B)")
    if write:
        path.write_text(render_splits(pre, kept))
        print(f"wrote {path.relative_to(ROOT)}")
    return 0


# ------------------------------------------------------------------------ score
def score(units: list[str], source: Path, compiler: str, flags: list[str]) -> int:
    """Compile one source for a whole cluster and report the per-member split.

    This is the TU-join reference check: retail's bytes for the cluster are the
    concatenation of its members' `.text`, and a joined source must reproduce all
    of it in one object.
    """
    import match as M
    module = units[0].rpartition(":")[0] or "main"
    stems = [u.rpartition(":")[2] for u in units]
    texts = []
    for stem in stems:
        obj = retail_obj(module, stem)
        if not obj.is_file():
            print(f"missing retail object for {stem}")
            return 2
        texts.append(M.section_bytes(obj).get(".text", b""))
    want = b"".join(texts)
    obj = ROOT / "build" / "scratch" / "tujoin" / f"{module}__{stems[0]}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(source, obj, compiler, flags)
    if not ok:
        print("COMPILE FAIL\n" + (log or "")[-2000:])
        return 1
    got = M.section_bytes(obj).get(".text", b"")
    exact, off = 0, 0
    for stem, want_t in zip(stems, texts):
        mine = got[off:off + len(want_t)]
        n = sum(1 for x, y in zip(mine, want_t) if x == y)
        pct = 100.0 if want_t == mine else 100.0 * n / max(1, len(want_t))
        print(f"  {stem:28s} {len(want_t):5d}B  {pct:6.2f}%")
        exact += 1 if want_t == mine else 0
        off += len(want_t)
    print(f"  cluster .text {len(got)}B vs retail {len(want)}B; "
          f"{exact}/{len(stems)} members byte-exact")
    mine = M.section_bytes(obj)
    for sec in (".rodata", ".sdata2", ".data", ".sdata", ".bss", ".sbss"):
        if mine.get(sec):
            print(f"  candidate emits {sec} ({len(mine[sec])} B)")
    return 0 if exact == len(stems) else 1


# ------------------------------------------------------------------------- main
def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--index", action="store_true", help="index every split object")
    ap.add_argument("--rebuild", action="store_true", help="recompute clusters from the index")
    ap.add_argument("--census", action="store_true")
    ap.add_argument("--cluster", help="show the cluster holding this unit")
    ap.add_argument("--join", help="comma-separated members of one cluster")
    ap.add_argument("--name", default="", help="name for the joined unit")
    ap.add_argument("--write", action="store_true", help="write splits.txt")
    ap.add_argument("--foreign", action="store_true",
                    help="a joined unit also takes the pool literals its members reference")
    ap.add_argument("--score", action="store_true")
    ap.add_argument("--units", default="", help="cluster members for --score")
    ap.add_argument("--source")
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="-O4,p")

    ap.add_argument("--module", default="", help="restrict --census to one module")
    ap.add_argument("--limit", type=int, default=20)
    a = ap.parse_args(argv)

    if a.index:
        build_index()
    if a.rebuild:
        rebuild_clusters(load_index())
    if a.census:
        census(a.limit, a.module)
    if a.cluster:
        con = sqlite3.connect(DB)
        cols = [c[0] for c in con.execute("select * from tu_cluster limit 0").description]
        for row in con.execute("select * from tu_cluster"):
            if any(a.cluster in u for u in json.loads(row[4])):
                print(json.dumps(dict(zip(cols, row)), indent=1))
                return 0
        print("not in any cluster")
        return 1
    if a.join:
        units = [u if ":" in u else f"{a.module or 'main'}:{u}"
                 for u in a.join.split(",")]
        name = a.name
        if len(units) == 1:
            # A cluster name expands to its members: the verified joins live in
            # `tu_cluster`, and naming the cluster is how a wave refers to them.
            members = cluster_members(a.join if ":" in a.join
                                      else f"{a.module or 'main'}:{a.join}")
            if members:
                units = members
                name = name or a.join if ":" in a.join else name or f"{a.module or 'main'}:{a.join}"
        return join(units, name or f"tu_{units[0].rpartition(':')[2]}",
                    a.write, a.foreign)
    if a.score:
        units = [u if ":" in u else f"{a.module or 'main'}:{u}"
                 for u in a.units.split(",")]
        return score(units, Path(a.source), a.compiler, a.flags.split())
    if not (a.index or a.rebuild or a.census):
        ap.print_help()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
