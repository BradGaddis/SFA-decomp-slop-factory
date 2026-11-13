#include "types.h"

M2C_UNK memset(); /* extern */
extern const f32 lbl_80386EF8;
extern volatile f32 lbl_80386EFC;

u32 fn_8001F548(u32 arg0, u32 arg1) {
    s8 sp56;
    s16 sp54;
    s32 sp50;
    u8 sp4C;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    u32 sp2C;
    s8 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    u32 sp8;
    f32 temp_f1;
    s16 var_r30;
    u32 temp_r3;
    u32 b0;

    switch ((s32) arg1) {                           /* irregular */
    case 0:
        var_r30 = 0x61;
        break;
    case 1:
        var_r30 = 0x62;
        break;
    default:
        var_r30 = 0x63;
        break;
    }
    /* add `extern f32 fn_8001DB04(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8001DB04(0U);
    if (temp_r3 != 0) {
        memset(&sp2C, 0, 0x2C);
        sp50 = 0x70;
        sp2C = arg0;
        sp4C = 1;
        sp30 = M2C_FIELD(arg0, f32 *, 0x70);
        sp34 = M2C_FIELD(arg0, f32 *, 0x74);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x78);
        sp38 = temp_f1;
        sp3C = lbl_80386EF8;
        sp54 = var_r30;
        sp56 = 5;
        memset(&sp8, 0, 0x24, 1, temp_f1);
        sp8 = temp_r3;
        spC = lbl_80386EF8;
        sp10 = M2C_FIELD(arg0, f32 *, 0x70);
        sp14 = M2C_FIELD(arg0, f32 *, 0x74);
        sp18 = M2C_FIELD(arg0, f32 *, 0x78);
        sp1C = lbl_80386EFC;
        sp20 = lbl_80386EF8;
        sp24 = lbl_80386EFC;
        sp28 = 0x1E;
        fn_80025960((s32) &sp2C, (s32) &sp8);
        return 1U;
    }
    return 0U;
}
