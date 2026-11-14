#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D94D0;
extern s32 lbl_80385B14;
extern f32 lbl_803862F8;
extern f32 lbl_803862FC;
extern s32 lbl_80386330;
extern u8 lbl_80386334;
extern const f32 lbl_80389D5C;
extern const f32 lbl_80389D6C;
extern f32 lbl_80389DA8;
extern f32 lbl_80389DC0;
extern const f32 lbl_80389DC4;

u32 fn_800FED24(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f4;
    s32 temp_r5;
    void *temp_r30;

    temp_r30 = (u8 *)&lbl_802D94D0 + (lbl_80385B14 * 0x38);
    if ((s8) lbl_80386334 != 0) {
        goto block_2;
    }
    lbl_80386330 = 0;
    lbl_80386334 = 1;
block_2:
    if ((u16) M2C_FIELD(temp_r30, u16 *, 0x18) != 1) {
        goto block_25;
    }
    temp_f3 = M2C_FIELD(arg0, f32 *, 0);
    if (!(temp_f3 < lbl_803862F8)) {
        goto block_5;
    }
    var_f4 = (temp_f3 - (lbl_803862F8 - lbl_80389D6C)) / lbl_80389DC0;
    goto block_6;
block_5:
    var_f4 = ((lbl_803862F8 + lbl_80389D6C) - temp_f3) / lbl_80389DC0;
block_6:
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 4);
    if (!(temp_f3_2 < lbl_803862FC)) {
        goto block_8;
    }
    var_f1 = (temp_f3_2 - (lbl_803862FC - lbl_80389D6C)) / lbl_80389DC0;
    goto block_9;
block_8:
    var_f1 = ((lbl_803862FC + lbl_80389D6C) - temp_f3_2) / lbl_80389DC0;
block_9:
    if (!(var_f4 > lbl_80389D5C)) {
        goto block_12;
    }
    if (!(var_f1 > lbl_80389D5C)) {
        goto block_12;
    }
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80389D5C;
    goto block_25;
block_12:
    var_f0 = lbl_80389D5C;
    if (!(var_f4 < var_f0)) {
        goto block_18;
    }
    if (!(var_f1 >= var_f0)) {
        goto block_18;
    }
    if (!(var_f4 > var_f0)) {
        goto block_16;
    }
    goto block_17;
block_16:
    var_f0 = var_f4;
block_17:
    M2C_FIELD(arg0, f32 *, 0x3C) = var_f0;
    goto block_25;
block_18:
    var_f0_2 = lbl_80389D5C;
    if (!(var_f1 < var_f0_2)) {
        goto block_24;
    }
    if (!(var_f4 >= var_f0_2)) {
        goto block_24;
    }
    if (!(var_f1 > var_f0_2)) {
        goto block_22;
    }
    goto block_23;
block_22:
    var_f0_2 = var_f1;
block_23:
    M2C_FIELD(arg0, f32 *, 0x3C) = var_f0_2;
    goto block_25;
block_24:
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) ((var_f4 + var_f1) * lbl_80389DA8);
block_25:
    temp_r5 = lbl_80386330 + fn_8003C9A4(3, 6);
    lbl_80386330 = temp_r5;
    if ((u16) M2C_FIELD(temp_r30, u16 *, 0x18) != 1) {
        goto block_27;
    }
    M2C_FIELD(arg0, s32 *, 0x28) = temp_r5;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) * lbl_80389DC4);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) * lbl_80389DC4);
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) | 0x20000);
    M2C_FIELD(arg0, s32 *, 0x44) = 0x100039F7;
    fn_8016F89C(arg0);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) ((-lbl_80386330 / 3) + 0x4000);
    M2C_FIELD(arg0, s32 *, 0x44) = 0x100039F8;
    return fn_8016F89C(arg0);
block_27:
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) (temp_r5 + M2C_FIELD(temp_r30, s32 *, 0x14));
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) * lbl_80389DC4);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) * lbl_80389DC4);
    M2C_FIELD(arg0, s32 *, 0x44) = 0x100034CF;
    M2C_FIELD(arg0, s32 *, 0x40) = 0x05020094;
    fn_8016F89C(arg0);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) ((-lbl_80386330 / 3) + (M2C_FIELD(temp_r30, s32 *, 0x14) + 0x4000));
    M2C_FIELD(arg0, s32 *, 0x44) = 0x100034CF;
    return fn_8016F89C(arg0);
}