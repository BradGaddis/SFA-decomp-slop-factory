#!/usr/bin/env python3
"""Sweep loop spellings for the two 32-element zero blocks of main:fn_801DAD94."""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402
from elftools.elf.elffile import ELFFile  # noqa: E402

BASE = (ROOT / "scratch/work/w_lane160/fn_801DAD94.c").read_text()
LINES = BASE.splitlines()

blocks = []
i = 0
while i < len(LINES):
    if LINES[i].strip().startswith("if (0 < 0x20)"):
        j = i
        while LINES[j].strip() != "}":
            j += 1
        blocks.append((i, j))
        i = j
    i += 1
assert len(blocks) == 2, blocks
OFFS = [int(re.search(r", 0x([0-9A-Fa-f]+)\) = 0;$", LINES[a + 1]).group(1), 16)
        for a, b in blocks]

TEMPLATES = {
    "for_field": lambda o: f"""    for (i = 0; i < 0x20; i++) {{
        M2C_FIELD(arg1, s32 *, {hex(o)} + i * 4) = 0;
    }}""",
    "for_ptr": lambda o: f"""    {{
        s32 *p = (s32 *) ((u8 *) arg1 + {hex(o)});
        for (i = 0; i < 0x20; i++) {{
            p[i] = 0;
        }}
    }}""",
    "for_ptr_inc": lambda o: f"""    {{
        s32 *p = (s32 *) ((u8 *) arg1 + {hex(o)});
        for (i = 0; i < 0x20; i++) {{
            *p = 0;
            p++;
        }}
    }}""",
    "while": lambda o: f"""    i = 0;
    while (i < 0x20) {{
        M2C_FIELD(arg1, s32 *, {hex(o)} + i * 4) = 0;
        i++;
    }}""",
    "dowhile": lambda o: f"""    i = 0;
    do {{
        M2C_FIELD(arg1, s32 *, {hex(o)} + i * 4) = 0;
        i++;
    }} while (i < 0x20);""",
    "for_u8": lambda o: f"""    for (j = 0; j < 0x20; j++) {{
        M2C_FIELD(arg1, s32 *, {hex(o)} + j * 4) = 0;
    }}""",
    "for_n": lambda o: f"""    for (i = 0; i < n; i++) {{
        M2C_FIELD(arg1, s32 *, {hex(o)} + i * 4) = 0;
    }}""",
    "for_rev": lambda o: f"""    for (i = 0x20; i > 0; i--) {{
        M2C_FIELD(arg1, s32 *, {hex(o)} + (i - 1) * 4) = 0;
    }}""",
    "for_lt_lit": lambda o: f"""    for (i = 0; i < 32; i++) {{
        M2C_FIELD(arg1, s32 *, {hex(o)} + i * 4) = 0;
    }}""",
    "pragma32": lambda o: f"""#pragma unroll 32
    for (i = 0; i < 0x20; i++) {{
        M2C_FIELD(arg1, s32 *, {hex(o)} + i * 4) = 0;
    }}""",
    "pragma16": lambda o: f"""#pragma unroll 16
    for (i = 0; i < 0x20; i++) {{
        M2C_FIELD(arg1, s32 *, {hex(o)} + i * 4) = 0;
    }}""",
    "pragma_n": lambda o: f"""#pragma unroll
    for (i = 0; i < 0x20; i++) {{
        M2C_FIELD(arg1, s32 *, {hex(o)} + i * 4) = 0;
    }}""",
}

DECLS = {
    "for_u8": "    s32 i;\n    u8 j;\n",
    "for_n": "    s32 i;\n    s32 n = 0x20;\n",
}


def build_text(tmpl):
    out = list(LINES)
    for (a, b), off in reversed(list(zip(blocks, OFFS))):
        out[a:b + 1] = tmpl(off).splitlines()
    text = "\n".join(out) + "\n"
    decls = DECLS.get(name, "    s32 i;\n")
    return text.replace("void fn_801DAD94(void *arg0, void *arg1) {",
                        "void fn_801DAD94(void *arg0, void *arg1) {\n" + decls, 1)


def main():
    global name
    comp = sys.argv[1] if len(sys.argv) > 1 else "GC/1.3.2"
    flags = ["-O4,p"]
    only = sys.argv[2] if len(sys.argv) > 2 else None
    for name, tmpl in TEMPLATES.items():
        if only and only != name:
            continue
        text = build_text(tmpl)
        src = ROOT / "scratch/tmp" / f"l160_{name}.c"
        src.write_text(text)
        obj = Path(f"/tmp/opencode/l160_{name}.o")
        ok, log = M.build(src, obj, comp, flags)
        if not ok:
            tail = [l for l in log.splitlines() if "Error" in l][:2]
            print(f"{name:14s} BUILD FAIL {tail}")
            continue
        f = open(obj, "rb")
        e = ELFFile(f)
        sz = e.get_section_by_name(".text")["sh_size"]
        print(f"{name:14s} words={sz//4}")


if __name__ == "__main__":
    main()
