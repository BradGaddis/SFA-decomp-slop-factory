import io

base = io.open('scratch/work/w_lane107/fn_801D544C_j.c', encoding='utf-8').read()

U64_OLD = """        temp64 = fn_801CC744(*(s32 *) (arg0 + 0x998), *(s32 *) (arg0 + 0x99C), sp10);
        *(u32 *) (arg0 + 0x99C) = (u32) (temp64 >> 32);
        *(u32 *) (arg0 + 0x998) = (u32) temp64;"""
U64_NEW = """        temp64 = fn_801CC744(*(s32 *) (arg0 + 0x998), *(s32 *) (arg0 + 0x99C), sp10);
        *(u32 *) (arg0 + 0x99C) = (u32) temp64;
        *(u32 *) (arg0 + 0x998) = (u32) (temp64 >> 32);"""

VAR_OLD = """                if (var_r0_2 != 0) {
                    var_r0 = 1;
                } else {
                    var_r0 = 0;
                }
            } else {
                var_r0 = 0;
            }"""
VAR_NEW = """                if (var_r0_2 != 0) {
                    var_r0 = 1;
                }
            }"""

def w(name, s):
    io.open('scratch/work/w_lane107/%s.c' % name, 'w', encoding='utf-8').write(s)

s = base
assert s.count(U64_OLD) == 1
s = s.replace(U64_OLD, U64_NEW)
w('fn_801D544C_k', s)

s2 = s
assert s2.count(VAR_OLD) == 1
s2 = s2.replace(VAR_OLD, VAR_NEW)
s2 = s2.replace("""            if (fn_801D64BC(arg0) >= var_r30) {
                temp_r27 = *(u32 **) (arg0 + 0x1FB8);""",
"""            var_r0 = 0;
            if (fn_801D64BC(arg0) >= var_r30) {
                temp_r27 = *(u32 **) (arg0 + 0x1FB8);""")
w('fn_801D544C_l', s2)
print('ok')
