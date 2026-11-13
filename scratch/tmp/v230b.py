import subprocess, pathlib, sys, re
BASE = pathlib.Path("scratch/work/w_lane260")
base = (BASE/"fn_11_2C230_A.c").read_text()
base = base.replace("void fn_8008ABF4(void *, void *, void *, f32, f32, f32, f32);","void fn_8008ABF4(void *, f32, f32, f32, f32);")
base = base.replace("""fn_8008ABF4(arg0 + 0x148, &lbl_11_rodata_13B8, lbl_11_rodata_1378,
                    lbl_11_rodata_1378[0], lbl_11_rodata_1378[0], lbl_11_rodata_1378[0],
                    lbl_11_rodata_13B8);""","""fn_8008ABF4(arg0 + 0x148, lbl_11_rodata_1378[0], lbl_11_rodata_1378[0],
                    lbl_11_rodata_1378[0], lbl_11_rodata_13B8);""")
for size in ["f32 sp10[4];","f32 sp10[8];","f32 sp10[12];","f32 sp10[16];","u8 sp10[0x40];","u8 sp10[0x30];","M2C_UNK sp10;"]:
    src = base.replace("f32 sp10[4];", size).replace("fn_800139B8(sp10,", "fn_800139B8(&sp10," ).replace("fn_800134B4(sp10, sp10,", "fn_800134B4(&sp10, &sp10,").replace("fn_80016D70(0x15AB, sp10,", "fn_80016D70(0x15AB, &sp10,")
    p = BASE/"fn_11_2C230_V.c"; p.write_text(src)
    r = subprocess.run([sys.executable,"tools/asm_side.py","m8:fn_11_2C230",str(p),"--compiler","GC/1.3","--flags","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off","--context","0"],capture_output=True,text=True)
    head = r.stdout.splitlines()[0] if r.stdout else r.stderr[-200:]
    fr = [l for l in r.stdout.splitlines() if l.strip().startswith("! 0000")]
    print(size, "|", head, "|", fr[0][:80] if fr else "")
