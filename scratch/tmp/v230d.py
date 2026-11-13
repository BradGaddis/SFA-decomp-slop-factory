import subprocess, sys
SRC="scratch/work/w_lane260/fn_11_2C230_B.c"
combos=[("GC/1.3","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off"),
        ("GC/1.3","-O3,s -sdata 0 -sdata2 0 -Cpp_exceptions off"),
        ("GC/1.3","-O4,p -sdata 0 -sdata2 0 -Cpp_exceptions off"),
        ("GC/1.3","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off -opt nopropagation"),
        ("GC/1.2.5n","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off"),
        ("GC/2.0","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off"),
        ("GC/2.6","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off"),
        ("GC/1.3.2","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off")]
for c,f in combos:
    r=subprocess.run([sys.executable,"tools/asm_side.py","m8:fn_11_2C230",SRC,"--compiler",c,"--flags",f,"--context","0"],capture_output=True,text=True)
    print(c,"|",f,"|",(r.stdout.splitlines()[0] if r.stdout else r.stderr[-150:]))
