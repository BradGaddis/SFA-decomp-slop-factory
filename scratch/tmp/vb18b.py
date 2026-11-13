import pathlib, subprocess, sys
base=pathlib.Path("scratch/work/w_lane260/auto_fn_80126B18_text_f.c").read_text()
def mk(repl_decl, repl_body):
    v=base
    for a,b in repl_decl: v=v.replace(a,b)
    for a,b in repl_body: v=v.replace(a,b)
    return v
cases={
 "a": ([("    f32 var_f4;","    f32 limit = sp10[1];\n    f32 var_f4;")], [("> sp10[1]","> limit")]),
 "b": ([("    f32 var_f4;","    register f32 limit;\n    f32 var_f4;"),("    var_f4 = sp10[0];","    var_f4 = sp10[0];\n    limit = sp10[1];")], [("> sp10[1]","> limit")]),
 "c": ([("    f32 var_f4;","    register f32 limit = sp10[1];\n    f32 var_f4;")], [("> sp10[1]","> limit")]),
}
for k,(d,b) in cases.items():
    p=pathlib.Path("scratch/work/w_lane260/auto_fn_80126B18_text_V.c"); p.write_text(mk(d,b))
    r=subprocess.run([sys.executable,"tools/asm_side.py","main:auto_fn_80126B18_text",str(p),"--compiler","GC/2.6","--flags","-O4,p -Cpp_exceptions on","--context","0"],capture_output=True,text=True)
    lines=r.stdout.splitlines() if r.stdout else []
    print(k,"|",(lines[0].split("/")[-1].strip()[:60] if lines else "FAIL"))
    print("   ", " ; ".join(l[:70] for l in lines if "subfic" in l or "stw r31,-" in l))
