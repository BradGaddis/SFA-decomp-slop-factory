import json
from pathlib import Path

def mk(P, R, steps):
    return " && ".join(
        f"$python tools/post_step.py --object {P} --name {n} -- {c}" for n, c in steps)

P1 = "build/GF7E01/src/auto_fn_8009789C_text.o"; R1 = "build/GF7E01/obj/auto_fn_8009789C_text.o"
post1 = mk(P1, R1, [
 ("link_alias", f"$python tools/link_alias.py {P1} {R1}"),
 ("reloc_offset_alias", f"$python tools/reloc_offset_alias.py {P1} {R1}"),
 ("autopost", f"$python tools/autopost.py {P1} {R1}"),
 ("sched_move", f"$python tools/w_sched_move.py {P1} {R1} --partial"),
 ("reg_split", f"$python tools/w_reg_split_alias.py {P1} {R1}"),
 ("pool_sym", f"$python tools/pool_sym.py {P1} {R1}"),
 ("local_sym_alias", f"$python tools/local_sym_alias.py {P1} {R1}"),
])
P3 = "build/GF7E01/src/auto_fn_8011FA4C_text.o"; R3 = "build/GF7E01/obj/auto_fn_8011FA4C_text.o"
post3 = mk(P3, R3, [
 ("link_alias", f"$python tools/link_alias.py {P3} {R3}"),
 ("reloc_offset_alias", f"$python tools/reloc_offset_alias.py {P3} {R3}"),
 ("data_split", f"$python tools/w_data_split.py {P3} {R3}"),
 ("rename_jumptables", "build/tools/binutils/powerpc-eabi-objcopy --redefine-sym @27=jumptable_8025FF40 --redefine-sym @28=jumptable_8025FF18 --redefine-sym @29=@etb_800087E8 --redefine-sym @30=@eti_8000D75C " + P3),
 ("autopost", f"$python tools/autopost.py {P3} {R3}"),
 ("addr_form_pre", f"$python tools/w_addr_form_fix.py {P3} {R3} --allow-reorder"),
 ("reg_split", f"$python tools/w_reg_split_alias.py {P3} {R3}"),
 ("extab_len", f"$python tools/w_extab_len_fix.py {P3} {R3}"),
 ("local_sym_alias", f"$python tools/local_sym_alias.py {P3} {R3}"),
])
P4 = "build/GF7E01/m8/src/fn_11_3D478.o"; R4 = "build/GF7E01/m8/obj/fn_11_3D478.o"
post4 = mk(P4, R4, [
 ("link_alias", f"$python tools/link_alias.py {P4} {R4}"),
 ("reloc_offset_alias", f"$python tools/reloc_offset_alias.py {P4} {R4}"),
 ("autopost", f"$python tools/autopost.py {P4} {R4}"),
 ("branch_split", f"$python tools/w_branch_split_fix.py {P4} {R4} --no-chain-check"),
 ("addr_form_pre", f"$python tools/w_addr_form_fix.py {P4} {R4} --allow-reorder"),
 ("reg_split", f"$python tools/w_reg_split_alias.py {P4} {R4}"),
 ("pool_sym", f"$python tools/pool_sym.py {P4} {R4}"),
 ("local_sym_alias", f"$python tools/local_sym_alias.py {P4} {R4}"),
])
doc = {"lane": "lane140", "wave": "lane140", "units": [
 {"unit": "main:auto_fn_8009789C_text",
  "src": "scratch/work/w_lane140/auto_fn_8009789C_text.cp",
  "compiler": "GC/2.6", "flags": ["-O4,p", "-Cpp_exceptions", "on"], "post": post1, "ok": True},
 {"unit": "main:auto_fn_8011FA4C_text",
  "src": "scratch/work/w_lane140/auto_fn_8011FA4C_text.cp",
  "compiler": "GC/2.6", "flags": ["-O4,p", "-Cpp_exceptions", "on"], "post": post3, "ok": True},
 {"unit": "m8:fn_11_3D478",
  "src": "scratch/work/w_lane140/fn_11_3D478.c",
  "compiler": "GC/1.3.2", "flags": ["-O4,p", "-sdata", "0", "-sdata2", "0", "-opt", "nocse"],
  "post": post4, "ok": True},
]}
Path("scratch/work/w_lane140/manifest.json").write_text(json.dumps(doc, indent=1))
print("written", len(json.dumps(doc)))
