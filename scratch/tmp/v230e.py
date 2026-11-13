import subprocess, sys, pathlib
BASE=pathlib.Path("scratch/work/w_lane260")
base=(BASE/"fn_11_2C230_B.c").read_text()
CALL_OLD="""fn_8008ABF4(arg0 + 0x148, lbl_11_rodata_1378[0], lbl_11_rodata_1378[0],
                    lbl_11_rodata_1378[0], lbl_11_rodata_13B8);"""
variants={
 "temp": base.replace(CALL_OLD,"""f32 t = lbl_11_rodata_13B8;
        fn_8008ABF4(arg0 + 0x148, lbl_11_rodata_1378[0], lbl_11_rodata_1378[0],
                    lbl_11_rodata_1378[0], t);"""),
 "arr": base.replace("extern f32 lbl_11_rodata_13B8;","extern f32 lbl_11_rodata_13B8[1];").replace(CALL_OLD,"""fn_8008ABF4(arg0 + 0x148, lbl_11_rodata_1378[0], lbl_11_rodata_1378[0],
                    lbl_11_rodata_1378[0], lbl_11_rodata_13B8[0]);"""),
 "field": base.replace(CALL_OLD,"""fn_8008ABF4(arg0 + 0x148, lbl_11_rodata_1378[0], lbl_11_rodata_1378[0],
                    lbl_11_rodata_1378[0], *(f32 *)((u8 *)&lbl_11_rodata_13B8));"""),
}
for k,v in variants.items():
    p=BASE/"fn_11_2C230_V.c"; p.write_text(v)
    r=subprocess.run([sys.executable,"tools/asm_side.py","m8:fn_11_2C230",str(p),"--compiler","GC/1.3","--flags","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off","--context","0"],capture_output=True,text=True)
    print(k,"|",(r.stdout.splitlines()[0] if r.stdout else r.stderr[-200:]))
    for l in r.stdout.splitlines():
        if l.startswith("!"): print("   ",l[:110])
