#include "types.h"

M2C_UNK memset(); /* extern */
extern const f32 lbl_80386EF8;
extern f32 lbl_80386EFC;

u32 fn_8001F670(u32 arg0, u32 arg1) {
    u16 s0;
    s8 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    u32 sp34;
    s8 sp32;
    s16 sp30;
    s32 sp2C;
    s8 sp28;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    u32 sp8;
    f32 temp_f1;
    u32 temp_r3;

    temp_r3 = fn_8001DB04(0U);
    if (temp_r3 != 0) {
        memset(&sp8, 0, 0x2C);
        sp2C = 0x70;
        sp8 = arg0;
        sp28 = 1;
        spC = M2C_FIELD(arg0, f32 *, 0x70);
        sp10 = M2C_FIELD(arg0, f32 *, 0x74);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x78);
        sp14 = temp_f1;
        sp18 = lbl_80386EF8;
        sp30 = (s16) arg1;
        sp32 = 5;
        memset(&sp34, 0, 0x24, 1, temp_f1);
        sp34 = temp_r3;
        sp38 = lbl_80386EF8;
        sp3C = M2C_FIELD(arg0, f32 *, 0x70);
        sp40 = M2C_FIELD(arg0, f32 *, 0x74);
        sp44 = M2C_FIELD(arg0, f32 *, 0x78);
        sp48 = lbl_80386EFC;
        sp4C = lbl_80386EF8;
        sp50 = lbl_80386EFC;
        sp54 = 0x1E;
        fn_80025960((s32) &sp8, (s32) &sp34);
        return 1U;
    }
    return 0U;
}
