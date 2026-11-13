import itertools, subprocess, re, sys
base=open('scratch/work/w_lane135/fn_11_A4F8.c').read()
start="    *(u32 *) (arg0 + 0x20) = (u32) fn_11_A75C;"
end="    fn_11_3C238(arg0, *(s32 *) (arg0 + 0x100));"
head, rest = base.split(start,1)
block, tail = rest.split(end,1)
G={
 'F':["    *(u32 *) (arg0 + 0x20) = (u32) fn_11_A75C;","    *(u32 *) (arg0 + 0x2C) = (u32) fn_11_B1DC;"],
 'A':["    *(f32 *) (arg0 + 0x130) = lbl_11_rodata_918[0];"],
 'B':["    *(f32 *) (arg0 + 0x80) = *(f32 *) (arg1 + 0);","    *(f32 *) (arg0 + 0x84) = *(f32 *) (arg1 + 4);","    *(f32 *) (arg0 + 0x88) = *(f32 *) (arg1 + 8);"],
 'C':["    *(f32 *) (arg0 + 0xEC) = *(f32 *) (&lbl_11_rodata_91C[0]);"],
 'D':["    *(s32 *) (arg0 + 0xC4) = 0;"],
}
# validate base block matches concatenation in some order
def build(order, opt):
    out=[]
    for k in order: out += G[k]
    s = head + "\n".join(out) + "\n" + end + tail
    return s
res=[]
for order in itertools.permutations("FABCD"):
    s=build(order,"")
    p="scratch/tmp/p3"
    open(p+".c","w").write(s)
    for opt in ([],["-opt","nopropagation"]):
        fn="p3"+"".join(order)+("n" if opt else "")
        subprocess.run(["./scratch/tmp/cc_m8b.sh",p+".c","scratch/tmp/"+fn]+["-O4,p"]+opt,capture_output=True)
        try:
            out=subprocess.run(["python3","scratch/tmp/folddiff.py","scratch/tmp/"+fn+".s","scratch/tmp/r_u3.s"],capture_output=True,text=True).stdout
            n=int(re.search(r"folded mismatches: (\d+)",out).group(1))
        except Exception: n=999
        res.append((n,"".join(order),tuple(opt)))
res.sort()
for r in res[:10]: print(r)
