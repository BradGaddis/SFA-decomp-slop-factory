import subprocess, pathlib, itertools, sys
BASE = pathlib.Path("scratch/work/w_lane260")
tmpl = open(BASE/"fn_11_2C230_b.c").read()
variants = {
 "A": tmpl.replace("void fn_800134B4(void *, void *, void *, f32);","void fn_800134B4(void *, void *, void *);").replace("fn_800134B4(sp10, sp10, arg0 + 0x124, var_f31);","fn_800134B4(sp10, sp10, arg0 + 0x124);"),
}
for k,v in variants.items():
    p = BASE/f"fn_11_2C230_{k}.c"
    p.write_text(v)
    r = subprocess.run([sys.executable,"tools/asm_side.py","m8:fn_11_2C230",str(p),"--compiler","GC/1.3","--flags","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off","--context","0"],capture_output=True,text=True)
    print(k, r.stdout.splitlines()[0] if r.stdout else r.stderr[-300:])
