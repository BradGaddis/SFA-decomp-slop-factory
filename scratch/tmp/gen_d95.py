#!/usr/bin/env python3
"""gen 801D95B8 spelling variants"""
import pathlib
ROOT = pathlib.Path(__file__).resolve().parents[2]
out = ROOT / "scratch/work/w_lane127"
LOOP = {
 "L1": "M2C_FIELD((u8 *) temp_r31 + 0xA04, u32 *, temp_r28) = arg2;",
 "L2": "M2C_FIELD(temp_r31 + temp_r28, u32 *, 0xA04) = arg2;",
 "L3": "*(u32 *) ((u8 *) temp_r31 + 0xA04 + temp_r28) = arg2;",
}
A = {
 "A1": "M2C_FIELD((u8 *) arg0 + arg1 * 4, u32 *, 0xA04) = arg2;",
 "A2": "M2C_FIELD(arg0 + arg1 * 4, u32 *, 0xA04) = arg2;",
 "A3": "*(u32 *) ((u8 *) arg0 + arg1 * 4 + 0xA04) = arg2;",
}
base = (ROOT / "scratch/work/w_lane127/fn_801D95B8_a.c").read_text()
loop_cur = LOOP["L1"]
a_cur = A["A1"]
for lk, lv in LOOP.items():
    for ak, av in A.items():
        t = base.replace(loop_cur, lv)
        t = t.replace(a_cur, av)
        t = t.replace(a_cur.replace("0xA04", "0xB94"), av.replace("0xA04", "0xB94"))
        # return-value variant
        t2 = t.replace("void fn_801D95B8", "s32 fn_801D95B8").replace("block_40:\n    return;", "block_40:\n    return 0;")
        (out / f"d95_{lk}_{ak}.c").write_text(t)
        (out / f"d95_{lk}_{ak}_r.c").write_text(t2)
print("ok")
