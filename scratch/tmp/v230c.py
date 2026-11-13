import subprocess, pathlib, sys
BASE = pathlib.Path("scratch/work/w_lane260")
base = (BASE/"fn_11_2C230_A.c").read_text()
base = base.replace("""    s16 spC;
    s16 spA;
    s16 sp8;
""","""    s16 sp8[3];
""").replace("""    sp8 = *(s16 *) (arg0 + 0x17E);
    spA = *(s16 *) (arg0 + 0x17C);
    spC = 0;""","""    sp8[0] = *(s16 *) (arg0 + 0x17E);
    sp8[1] = *(s16 *) (arg0 + 0x17C);
    sp8[2] = 0;""")
for size in ["f32 sp10[4];","f32 sp10[8];","f32 sp10[10];","f32 sp10[11];","f32 sp10[12];","f32 sp10[13];","f32 sp10[14];","f32 sp10[15];","f32 sp10[16];","u8 sp10[0x30];","u8 sp10[0x40];","u8 sp10[0x3C];"]:
    src = base.replace("f32 sp10[12];", size)
    p = BASE/"fn_11_2C230_V.c"; p.write_text(src)
    r = subprocess.run([sys.executable,"tools/asm_side.py","m8:fn_11_2C230",str(p),"--compiler","GC/1.3","--flags","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off","--context","0"],capture_output=True,text=True)
    head = r.stdout.splitlines()[0] if r.stdout else r.stderr[-200:]
    frame = [l for l in r.stdout.splitlines() if l.strip().startswith("! 0000") or l.strip().startswith("! 0034")]
    print(size, "|", head.split(")")[0].split("/")[-1].strip(), "|", frame[0][:90] if frame else "frame-ok")
