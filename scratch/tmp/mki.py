import io
p = 'scratch/work/w_lane107/fn_801D544C_f.c'
s = io.open(p, encoding='utf-8').read()

def rep(old, new, count=1):
    global s
    assert s.count(old) == count, (old[:70], s.count(old))
    s = s.replace(old, new)

rep("                if (fn_801CC9E8(arg0, temp_r30_2) == 1) {",
    "                if (fn_801CC9E8(arg0, *(s32 *) (arg0 + 0x1FC0)) == 1) {")

rep("""            if (fn_801D64BC(arg0) >= var_r30) {
                temp_r27 = *(u32 **) (arg0 + 0x1FB8);""",
"""            var_r0 = 0;
            if (fn_801D64BC(arg0) >= var_r30) {
                temp_r27 = *(u32 **) (arg0 + 0x1FB8);""")

rep("""                if (var_r0_2 != 0) {
                    var_r0 = 1;
                } else {
                    var_r0 = 0;
                }
            } else {
                var_r0 = 0;
            }""",
"""                if (var_r0_2 != 0) {
                    var_r0 = 1;
                }
            }""")

rep("""        temp64 = fn_801CC744(*(s32 *) (arg0 + 0x998), *(s32 *) (arg0 + 0x99C), sp10);
        *(s32 *) (arg0 + 0x99C) = (s32) (temp64 >> 32);
        *(s32 *) (arg0 + 0x998) = (s32) temp64;""",
"""        temp64 = fn_801CC744(*(s32 *) (arg0 + 0x998), *(s32 *) (arg0 + 0x99C), sp10);
        *(u32 *) (arg0 + 0x99C) = (u32) (temp64 >> 32);
        *(u32 *) (arg0 + 0x998) = (u32) temp64;""")

io.open('scratch/work/w_lane107/fn_801D544C_i.c', 'w', encoding='utf-8').write(s)
print('ok')
