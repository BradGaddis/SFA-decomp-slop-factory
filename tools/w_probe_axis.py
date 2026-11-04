#!/usr/bin/env python3
"""w_probe: sweep pragma names x values over one minimal probe.

The pragma table is not documented in the SDK notes; it is in the compiler binary.
Everything in NAMES was extracted from mwcceppc.exe's own name table, so a sweep over
it is the complete pragma axis for that compiler generation, not a guess:

    python3 tools/w_probe_axis.py PROBE.c [--compilers GC/1.3,GC/2.6] [--flags -O4,p]
                                          [--show]

Reports, per variant, the instruction stream fingerprint and how it differs from the
baseline compile. A variant that changes the one word under study while leaving the rest
is the hit.
"""
from __future__ import annotations

import argparse
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as ID  # noqa: E402

WORK = Path("/var/tmp/w_probe")

# every name in the compiler's pragma table that can plausibly have a codegen effect
NAMES = """
optimization_level optimize_for_size global_optimizer peephole defer_codegen
opt_common_subs opt_propagation opt_unroll_loops opt_lifetimes opt_strength_reduction
opt_strength_reduction_strict opt_dead_code opt_dead_assignments opt_vectorize_loops
opt_pointer_analysis opt_loop_invariants side_effects block_assign scheduling
ppc_unroll_speculative ppc_unroll_instructions_limit ppc_unroll_factor_limit
ppc_opt_bclr_bcctr gen_fsel gen_isel gecko_float_typecons altivec_model
disable_registers use_lmw_stmw no_register_save_helpers ibm_stackframe
unsafe_global_reg_vars ignore_global_reg_vars misaligned_mem_access switch_tables
pool_data pool_strings const_strings readonly_strings dont_reuse_strings
explicit_zero_data float_constants fp_contract stdc_fp_contract stdc_fenv_access
auto_inline inline_bottom_up dont_inline always_inline nosyminline
inline_depth inline_max_size inline_max_total_size
optimizewithasm force_active sym internal import export lib_export
has8bytebitfields reverse_bitfields oldalignment strict align_array_members
min_struct_alignment unsigned_char multibyteaware c9x gcc_extensions
pointercast_lvalue old_enum_mangler longlong_enums cpp_extensions dollar_identifiers
simple_class_byval no_tfuncinline def_inline_tfuncs template_patch template_friends
create_file_object debug_listing profile exceptions optEH optEH2
""".split()

VALUES = ["off", "on"]


def flags_from(s: str) -> list[str]:
    out: list[str] = []
    for chunk in re.split(r",(?=-)", s):
        out += chunk.split()
    return out


def compile_text(text: str, comp: str, flags: list[str], tag: str, suffix: str):
    tag = re.sub(r"[^A-Za-z0-9_.+-]", "_", tag)
    d = WORK / "axis"
    d.mkdir(parents=True, exist_ok=True)
    src = d / f"{tag}{suffix}"
    src.write_text(text)
    obj = WORK / "axisobj" / f"{tag}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok, log = M.build(src, obj, comp, flags)
    return (obj if ok else None), log


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("probe")
    ap.add_argument("--compilers", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--only", default="")   # comma list of pragmas to restrict to
    ap.add_argument("--show", action="store_true")
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    flags = flags_from(a.flags)
    text = Path(a.probe).read_text()
    suffix = Path(a.probe).suffix
    names = a.only.split(",") if a.only else NAMES

    for comp in a.compilers.split(","):
        base, log = compile_text(text, comp, flags, f"{Path(a.probe).stem}__base__{comp.replace('/','_')}", suffix)
        if base is None:
            print(f"baseline does not compile: {log[-400:]}")
            return 1
        bidx = ID.instructions(base)
        print(f"== {comp} baseline {len(bidx)} words")
        for i, s in enumerate(bidx):
            print(f"   {i:3d} {s}")
        if a.show:
            print()
        count = 0
        for name in names:
            for val in VALUES:
                variant = f"#pragma {name} {val}\n" + text
                tag = f"{Path(a.probe).stem}__{name}_{val}__{comp.replace('/','_')}"
                obj, log = compile_text(variant, comp, flags, tag, suffix)
                if obj is None:
                    continue
                ins = ID.instructions(obj)
                if ins == bidx:
                    continue
                count += 1
                # first divergence
                d = next((i for i in range(min(len(ins), len(bidx))) if ins[i] != bidx[i]), min(len(ins), len(bidx)))
                print(f"  {name:32s} {val:3s} words={len(ins):3d} firstdiff={d:3d} "
                      f"{bidx[d] if d < len(bidx) else '-'} -> {ins[d] if d < len(ins) else '-'}")
                if a.show:
                    for i in range(max(0, d - 1), min(len(ins), d + 8)):
                        print(f"        {i:3d} {ins[i]}")
        print(f"  ({count} variants changed the stream)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
