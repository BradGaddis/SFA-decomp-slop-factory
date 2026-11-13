import pathlib, subprocess, sys, re
base=pathlib.Path("scratch/work/w_lane260/auto_fn_80126B18_text_f.c").read_text()
def variant(n, hoist):
    v=base.replace("f32 sp10[19] __attribute__((aligned(16)));", f"f32 sp10[{n}] __attribute__((aligned(16)));")
    if hoist:
        v=v.replace("""    var_f4 = sp10[0];""","""    var_f4 = sp10[0];
    limit = sp10[1];""")
        v=v.replace("    f32 var_f4;","    f32 var_f4;\n    f32 limit;")
        v=v.replace("if (fn_8015ECE4(&sp10[2]) > sp10[1])","if (fn_8015ECE4(&sp10[2]) > limit)")
    return v
for n in (18,19,20,21,22,23):
    for h in (False,True):
        p=pathlib.Path("scratch/work/w_lane260/auto_fn_80126B18_text_V.c"); p.write_text(variant(n,h))
        r=subprocess.run([sys.executable,"tools/asm_side.py","main:auto_fn_80126B18_text",str(p),"--compiler","GC/2.6","--flags","-O4,p -Cpp_exceptions on","--context","0"],capture_output=True,text=True)
        lines=r.stdout.splitlines() if r.stdout else []
        head=lines[0].split("/")[-1].strip()[:60] if lines else "FAIL"
        pro=[l for l in lines if "stw r31,-" in l or "stfd f31,-" in l]
        print(n,h,"|",head,"|", " ; ".join(x[:60] for x in pro[:3]))
