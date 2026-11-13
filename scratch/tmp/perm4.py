import itertools, subprocess, re
base=open('scratch/work/w_lane135/u3_b.c').read()
ST={
 'F20':"    *(u32 *) (arg0 + 0x20) = (u32) fn_11_A75C;",
 'F2C':"    *(u32 *) (arg0 + 0x2C) = (u32) fn_11_B1DC;",
 'A':"    *(f32 *) (arg0 + 0x130) = lbl_11_rodata_918[0];",
 'D':"    *(s32 *) (arg0 + 0xC4) = 0;",
 'B0':"    *(f32 *) (arg0 + 0x80) = *(f32 *) (arg1 + 0);",
 'B1':"    *(f32 *) (arg0 + 0x84) = *(f32 *) (arg1 + 4);",
 'B2':"    *(f32 *) (arg0 + 0x88) = *(f32 *) (arg1 + 8);",
 'C':"    *(f32 *) (arg0 + 0xEC) = *(f32 *) (&lbl_11_rodata_91C[0]);",
}
for k,v in ST.items():
    assert v in base, k
rem=base
for v in ST.values(): rem=rem.replace(v+"\n","",1)
marker="    fn_11_3C238(arg0, *(s32 *) (arg0 + 0x100));"
assert marker in rem
# groups: F (F20,F2C), A, B (B0,B1,B2), D, C
G={'F':['F20','F2C'],'A':['A'],'B':['B0','B1','B2'],'D':['D'],'C':['C']}
res=[]
for order in itertools.permutations("FABCD"):
    lines=[]
    for k in order: lines += [ST[x] for x in G[k]]
    s=rem.replace(marker,"\n".join(lines)+"\n"+marker,1)
    fn="p4"+"".join(order)
    open("scratch/tmp/"+fn+".c","w").write(s)
    subprocess.run(["./scratch/tmp/cc_m8b.sh","scratch/tmp/"+fn+".c","scratch/tmp/"+fn,"-O4,p","-opt","noloop"],capture_output=True)
    try:
        out=subprocess.run(["python3","scratch/tmp/folddiff.py","scratch/tmp/"+fn+".s","scratch/tmp/r_u3.s"],capture_output=True,text=True).stdout
        n=int(re.search(r"folded mismatches: (\d+)",out).group(1))
    except Exception: n=999
    res.append((n,"".join(order)))
res.sort()
for r in res[:8]: print(r)
