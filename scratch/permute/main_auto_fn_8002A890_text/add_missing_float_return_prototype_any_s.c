#include "types.h"
extern u32 fn_800A4B9C();
extern u32 fn_8002A234();
extern u32 fn_8002A2FC();

M2C_UNK fn_800D1834(s32 *, s32 *, M2C_UNK, s32);    /* extern */
extern void fn_8002A14C();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u16 lbl_80385CE0;
extern u8 lbl_80385CE2;
extern const s32 lbl_80387180;
extern f32 lbl_803871B4;
extern f32 lbl_803871D0;
extern f32 lbl_803871D4;

u32 fn_8002A890(u32 arg0, u32 arg1) {
    M2C_UNK sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    M2C_UNK sp28;
    s32 sp24;
    u32 temp_r30;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    s32 temp_r5;
    s32 temp_r6;
    s32 sp20;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r29;
    void *__restrict temp_r6_2;
    u8 temp_r0;

    var_r29 = arg1;
    if ((s8) lbl_80385CE2 == 0) {
        lbl_80385CE0 = 0;
        lbl_80385CE2 = 1;
    }
    temp_r30 = M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C);
    if (temp_r30 == 0) {
        return 0U;
    }
    if (var_r29 >= 4U) {
        var_r29 = 4;
    }
    if ((u8) M2C_FIELD((u8 *) temp_r30, u8 *, var_r29 + 0x38) >= 0xAU) {
        return 0U;
    }
    temp_f1 = lbl_803871D0 + M2C_FIELD(arg0, f32 *, 4);
    sp30 = M2C_FIELD(arg0, f32 *, 0);
    *((s32 *) &sp34) = temp_f1;
    sp38 = M2C_FIELD(arg0, f32 *, 8);
    sp34 = M2C_BITWISE(f32, fn_80066520((u32) &sp30, (u32) &sp3C, 0U, 1U, temp_f1));
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, temp_r30, -1U, 0x140U);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 2U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float))(fn_8002A2FC);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_8002A14C);
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x5CF;
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x4200;
        M2C_FIELD(temp_r3, u32 (**)(u32, u32), 0xC4) = fn_8002A234;
        M2C_FIELD(temp_r3, f32 *, 0x80) = sp30;
        M2C_FIELD(temp_r3, f32 *, 0x84) = sp34;
        M2C_FIELD(temp_r3, f32 *, 0x88) = sp38;
        M2C_FIELD(temp_r3, s16 *, 0x100) = (s16) var_r29;
        M2C_FIELD(temp_r3, s16 *, 0xFE) = (s16) var_r29;
        M2C_FIELD(temp_r3, s8 *, 0x130) = 1;
        spC = lbl_80387180;
        fn_800D335C((u32) &sp28, temp_r3 + 0x134, temp_r3, 0x187U, 0U, 0U, 0U, 1U, lbl_803871B4);
        sp20 = M2C_FIELD(temp_r3, s32 *, 0x134);
        sp24 = M2C_FIELD(temp_r3, s32 *, 0x138);
        fn_800D2EF8(&sp20, temp_r3 + 0x40);
        sp8 = spC;
        temp_r6 = M2C_FIELD(temp_r3, s32 *, 0x134);
        sp18 = temp_r6;
        sp1C = M2C_FIELD(temp_r3, s32 *, 0x138);
        fn_800D1834(&sp18, &sp8, -1, temp_r6);
        temp_r5 = M2C_FIELD(temp_r3, s32 *, 0x134);
        sp10 = temp_r5;
        sp14 = M2C_FIELD(temp_r3, s32 *, 0x138);
        fn_800D1680(&sp10, -1, temp_r5);
        M2C_FIELD(temp_r3, f32 *, 0x13C) = (f32) lbl_803871D4;
        fn_80026448((s32) temp_r3, (s32) (var_r29 & 0xFF), 7);
        M2C_FIELD(temp_r3, u16 *, 0x102) = (u16) lbl_80385CE0;
        if ((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) != 0) {
            temp_r6_2 = (void *)(M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) + var_r29);
            temp_r0 = M2C_FIELD(temp_r6_2, u8 *, 0x38);
            if (temp_r0 < 0xAU) {
                M2C_FIELD((M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) + (var_r29 * 0x14) + ((temp_r0 * 2) & 0x1FE)), u16 *, 0x3E) = (u16) lbl_80385CE0;
                M2C_FIELD(temp_r6_2, u8 *, 0x38) = (u8) (M2C_FIELD(temp_r6_2, u8 *, 0x38) + 1);
            }
        }
        lbl_80385CE0 += 1;
    }
    return temp_r3;
}
