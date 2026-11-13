import subprocess, sys
cases=[("main:auto_fn_8002C8E4_text","scratch/work/w_lane260/auto_fn_8002C8E4_text.c"),
       ("main:auto_fn_8003536C_text","scratch/work/w_lane260/auto_fn_8003536C_text.c"),
       ("main:auto_fn_80027C58_text","scratch/work/w_lane260/auto_fn_80027C58_text_b.c")]
flags=["-O4,p -Cpp_exceptions on","-O4,s -Cpp_exceptions on","-O3,p -Cpp_exceptions on","-O2,p -Cpp_exceptions on","-O4,p -sdata 0 -sdata2 0 -Cpp_exceptions on"]
for unit,src in cases:
    for f in flags:
        r=subprocess.run([sys.executable,"tools/asm_side.py",unit,src,"--compiler","GC/2.6","--flags",f,"--context","0"],capture_output=True,text=True)
        h=r.stdout.splitlines()[0] if r.stdout else "FAIL"
        # extract counts
        import re
        m=re.search(r"retail (\d+) insns / candidate (\d+) insns / (\d+) differing",h)
        print(unit, "|", f, "|", (m.groups() if m else h[-80:]))
