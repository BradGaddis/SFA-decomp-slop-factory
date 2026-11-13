#include "types.h"

extern const s32 lbl_80389704;
extern f32 lbl_80389710;
extern const f32 lbl_80389714;
extern f32 lbl_80389718;
extern const f32 lbl_8038971C;

u32 fn_800E8940(u32 arg0) {
    u16 s0;
    u32 unkspB;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 var_f1;
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0xE4);
    if (temp_r3 != NULL) {
        temp_f0 = M2C_FIELD(temp_r3, f32 *, 8);
        var_f1 = lbl_80389710;
        if (temp_f0 < var_f1) {

        } else {
            var_f1 = lbl_80389714;
            if (temp_f0 > var_f1) {

            } else {
                var_f1 = temp_f0;
            }
        }
        sp8 = lbl_80389704;
        unkspB = (s8) (lbl_80389718 * ((var_f1 - lbl_80389710) / lbl_8038971C));
        spC = lbl_80389704;
        fn_800D5908(arg0, (u32) &spC, 2U);
    }
    return fn_800D4BA4(arg0, 0, 0, 0, 0, 0, 0);
}
