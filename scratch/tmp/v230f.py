import subprocess, sys, pathlib
BASE=pathlib.Path("scratch/work/w_lane260")
base=(BASE/"fn_11_2C230_B.c").read_text()
variants={
 "const": base.replace("extern f32 lbl_11_rodata_13B8;","extern const f32 lbl_11_rodata_13B8;"),
 "rodata": base.replace("extern f32 lbl_11_rodata_13B8;",'extern f32 lbl_11_rodata_13B8 __attribute__((section(".rodata")));'),
 "volatile": base.replace("extern f32 lbl_11_rodata_13B8;","extern volatile f32 lbl_11_rodata_13B8;"),
}
for k,v in variants.items():
    p=BASE/"fn_11_2C230_V.c"; p.write_text(v)
    r=subprocess.run([sys.executable,"tools/asm_side.py","m8:fn_11_2C230",str(p),"--compiler","GC/1.3","--flags","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off","--context","0"],capture_output=True,text=True)
    print(k,"|",(r.stdout.splitlines()[0] if r.stdout else r.stderr[-200:]))
    for l in r.stdout.splitlines():
        if l.startswith("!"): print("   ",l[:110])
