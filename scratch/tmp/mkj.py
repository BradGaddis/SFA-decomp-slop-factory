import io
p = 'scratch/work/w_lane107/fn_801D544C_f.c'
s = io.open(p, encoding='utf-8').read()

def rep(old, new, count=1):
    global s
    assert s.count(old) == count, (old[:70], s.count(old))
    s = s.replace(old, new)

rep("                if (fn_801CC9E8(arg0, temp_r30_2) == 1) {",
    "                if (fn_801CC9E8(arg0, *(s32 *) (arg0 + 0x1FC0)) == 1) {")

io.open('scratch/work/w_lane107/fn_801D544C_j.c', 'w', encoding='utf-8').write(s)
print('ok')
