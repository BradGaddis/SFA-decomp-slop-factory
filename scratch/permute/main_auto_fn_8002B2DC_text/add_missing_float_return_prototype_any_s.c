#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A214;
__declspec(section ".data") extern M2C_UNK lbl_8020A220;
extern f32 lbl_80387220;
extern const f32 lbl_80387228;

void fn_8002B2DC(u32 arg0) {
    u16 s0;
    s32 spA4;
    s32 spA0;
    f32 sp9C;
    s32 sp98;
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    M2C_UNK sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    M2C_UNK sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    M2C_UNK sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r5_6;
    u32 temp_r3;

    /* add `extern f32 fn_8002B934(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8002B934(arg0);
    if (temp_r3 != 0) {
        if ((s8) M2C_FIELD(temp_r3, u8 *, 0x30F) != 0) {
            temp_r5 = M2C_FIELD(arg0, s32 *, 0x140);
            sp88 = temp_r5;
            sp8C = M2C_FIELD(arg0, s32 *, 0x144);
            fn_800D32DC(&sp88, 0, temp_r5, M2C_ERROR(/* Read from unset register $r6 */));
            temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x148);
            sp80 = temp_r5_2;
            sp84 = M2C_FIELD(arg0, s32 *, 0x14C);
            fn_800D32DC(&sp80, 0, temp_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
            temp_r5_3 = M2C_FIELD(arg0, s32 *, 0x150);
            sp78 = temp_r5_3;
            sp7C = M2C_FIELD(arg0, s32 *, 0x154);
            fn_800D32DC(&sp78, 0, temp_r5_3, M2C_ERROR(/* Read from unset register $r6 */));
        }
        if ((s32) M2C_FIELD(temp_r3, u8 *, 0x30F) == 1) {
            sp9C = M2C_FIELD(&lbl_8020A214, f32 *, 0);
            spA0 = M2C_FIELD(&lbl_8020A214, s32 *, 4);
            spA4 = M2C_FIELD(&lbl_8020A214, s32 *, 8);
            fn_800D335C((u32) &sp70, arg0 + 0x140, arg0, 0x2EU, (u32) &sp9C, 0U, 0U, 1U, lbl_80387220);
            sp68 = M2C_FIELD(arg0, s32 *, 0x140);
            sp6C = M2C_FIELD(arg0, s32 *, 0x144);
            fn_800D2EF8(&sp68, arg0 + 0x40);
            sp60 = M2C_FIELD(arg0, s32 *, 0x140);
            sp64 = M2C_FIELD(arg0, s32 *, 0x144);
            fn_800D245C(&sp60);
            temp_r5_4 = M2C_FIELD(arg0, s32 *, 0x140);
            sp58 = temp_r5_4;
            sp5C = M2C_FIELD(arg0, s32 *, 0x144);
            fn_800D32DC(&sp58, 0, temp_r5_4, M2C_ERROR(/* Read from unset register $r6 */));
            sp50 = M2C_FIELD(arg0, s32 *, 0x140);
            sp54 = M2C_FIELD(arg0, s32 *, 0x144);
            fn_800D1D54((u32) &sp50, 4U);
            sp9C *= lbl_80387228;
            fn_800D335C((u32) &sp48, arg0 + 0x148, arg0, 0x2EU, (u32) &sp9C, 0U, 0U, 1U, lbl_80387220);
            sp40 = M2C_FIELD(arg0, s32 *, 0x148);
            sp44 = M2C_FIELD(arg0, s32 *, 0x14C);
            fn_800D2EF8(&sp40, arg0 + 0x40);
            sp38 = M2C_FIELD(arg0, s32 *, 0x148);
            sp3C = M2C_FIELD(arg0, s32 *, 0x14C);
            fn_800D245C(&sp38);
            temp_r5_5 = M2C_FIELD(arg0, s32 *, 0x148);
            sp30 = temp_r5_5;
            sp34 = M2C_FIELD(arg0, s32 *, 0x14C);
            fn_800D32DC(&sp30, 0, temp_r5_5, M2C_ERROR(/* Read from unset register $r6 */));
            sp28 = M2C_FIELD(arg0, s32 *, 0x148);
            sp2C = M2C_FIELD(arg0, s32 *, 0x14C);
            fn_800D1D54((u32) &sp28, 4U);
            sp90 = M2C_FIELD(&lbl_8020A220, s32 *, 0);
            sp94 = M2C_FIELD(&lbl_8020A220, s32 *, 4);
            sp98 = M2C_FIELD(&lbl_8020A220, s32 *, 8);
            fn_800D335C((u32) &sp20, arg0 + 0x150, arg0, 0x2FU, (u32) &sp90, 0U, 0U, 1U, lbl_80387220);
            sp18 = M2C_FIELD(arg0, s32 *, 0x150);
            sp1C = M2C_FIELD(arg0, s32 *, 0x154);
            fn_800D2EF8(&sp18, arg0 + 0x40);
            temp_r5_6 = M2C_FIELD(arg0, s32 *, 0x150);
            sp10 = temp_r5_6;
            sp14 = M2C_FIELD(arg0, s32 *, 0x154);
            fn_800D32DC(&sp10, 0, temp_r5_6, M2C_ERROR(/* Read from unset register $r6 */));
            sp8 = M2C_FIELD(arg0, s32 *, 0x150);
            spC = M2C_FIELD(arg0, s32 *, 0x154);
            fn_800D1D54((u32) &sp8, 4U);
        }
    }
}
