import pathlib, subprocess, sys
base=pathlib.Path("scratch/work/w_lane260/auto_fn_80126B18_text_g.c").read_text()
arr="    f32 sp10[19] __attribute__((aligned(16)));\n"
cases={
 "first": ("    f32 limit;\n"+arr, base.replace(arr, "    f32 limit;\n"+arr)),
 "last":  (arr+"    f32 limit;\n", base.replace(arr, arr+"    f32 limit;\n")),
}
combos=[("GC/2.6","-O4,p -Cpp_exceptions on"),("GC/1.3","-O4,p -Cpp_exceptions on"),("GC/2.0p1","-O4,p -Cpp_exceptions on")]
for k,(_,v) in cases.items():
    p=pathlib.Path("scratch/work/w_lane260/auto_fn_80126B18_text_V.c"); p.write_text(v)
    for c,f in combos:
        r=subprocess.run([sys.executable,"tools/asm_side.py","main:auto_fn_80126B18_text",str(p),"--compiler",c,"--flags",f,"--context","0"],capture_output=True,text=True)
        lines=r.stdout.splitlines() if r.stdout else []
        if not lines: print(k,c,"FAIL",r.stderr[-150:]); continue
        sub=[l for l in lines if "subfic" in l]
        print(k,c,"|",lines[0].split("/")[-1].strip()[:40],"|",sub[0][:80] if sub else "frame ok")
