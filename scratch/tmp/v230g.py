import subprocess, sys
SRC="scratch/work/w_lane260/fn_11_2C230_B.c"
comps=["GC/1.0","GC/1.1","GC/1.1p1","GC/1.2.5","GC/1.2.5n","GC/1.3","GC/1.3.2","GC/2.0","GC/2.0p1","GC/2.5","GC/2.6","GC/3.0a3"]
opt=["-O4,s","-O4,p","-O3,p","-O2,p","-O4,s -opt off"]
for c in comps:
    for o in opt:
        f=f"{o} -sdata 0 -sdata2 0 -Cpp_exceptions off"
        r=subprocess.run([sys.executable,"tools/asm_side.py","m8:fn_11_2C230",SRC,"--compiler",c,"--flags",f,"--context","0"],capture_output=True,text=True)
        h=(r.stdout.splitlines()[0] if r.stdout else "FAIL")
        if " 0 differing" in h or "1 differing" in h:
            print(c,"|",o,"|",h.split("/")[-1].strip()[:60])
