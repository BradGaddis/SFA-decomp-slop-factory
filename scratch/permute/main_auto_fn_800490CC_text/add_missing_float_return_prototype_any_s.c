#include "types.h"

u32 fn_800D1834(u32 **, s32 *, M2C_UNK, u32 *);     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80227558;
extern const s32 lbl_80387750;
extern const f32 lbl_8038775C;
extern f32 lbl_80387764;
extern f32 lbl_8038776C;
extern const f32 lbl_80387798;

extern M2C_UNK unkspF;
u32 fn_800490CC(u32 arg0) {
    M2C_UNK sp28;
    u32 sp24;
    u32 *sp20;
    void *var_r6;
    s32 var_ctr_2;
    u32 sp14;
    u32 *sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    u8 *var_r7;
    f32 var_f1;
    f32 var_f2;
    s16 temp_r6_2;
    s16 temp_r6_3;
    s32 temp_r0_2;
    s32 temp_r0_3;
    u32 *sp18;
    s32 var_r31;
    s32 var_r5;
    u32 *temp_r3;
    u32 *temp_r5;
    u32 *temp_r5_2;
    u32 sp1C;
    u32 temp_r0;
    u32 var_ctr;
    u32 var_r0;
    f32 temp_f0_2;
    u32 var_r11;
    u32 var_r12;
    u32 var_r3;
    u32 var_r8;
    u8 temp_r6;
    u8 var_r4;
    void *temp_r4;
    u32 *temp_r6_4;
    u32 var_r10;
    u8 *var_r9;

    var_r3 = arg0;
    temp_r4 = M2C_FIELD(var_r3, void **, 0x10);
    temp_r6 = M2C_FIELD(temp_r4, u8 *, 0x154);
    if ((s32) temp_r6 == 2) {
        var_f1 = lbl_80387764;
        var_r31 = 3;
    } else {
        var_r31 = 4;
        var_f1 = lbl_80387798;
    }
    if ((s32) M2C_FIELD(var_r3, s32 *, 0x34) == 0) {
        if ((s32) temp_r6 == 2) {
            var_r6 = (u8 *)&lbl_80227558 + 0x290;
            var_r9 = (u8 *)&lbl_80227558 + 0x2B4;
        } else {
            var_r6 = (u8 *)&lbl_80227558 + 0x248;
            var_r9 = (u8 *)&lbl_80227558 + 0x278;
        }
        M2C_FIELD(var_r3, u32 **, 0x340) = NULL;
        temp_r5 = M2C_FIELD(var_r3, u32 **, 0x340);
        if (temp_r5 != NULL) {
            var_r0 = *temp_r5;
        } else {
            var_r0 = -1U;
        }
        M2C_FIELD(var_r3, u32 *, 0x344) = var_r0;
        var_r7 = var_r6;
        var_r8 = var_r3;
        var_r10 = var_r3;
        var_r11 = var_r3;
        var_r12 = var_r3;
        var_r5 = var_r31;
        if (var_r31 > 0) {
            temp_r0 = (u32) var_r31 >> 1U;
            var_ctr = temp_r0;
            if (temp_r0 != 0) {
                do {
                    M2C_FIELD(var_r8, f32 *, 0x348) = (f32) M2C_FIELD(var_r7, f32 *, 0);
                    M2C_FIELD(var_r8, f32 *, 0x34C) = (f32) M2C_FIELD(var_r7, f32 *, 4);
                    M2C_FIELD(var_r8, f32 *, 0x350) = (f32) M2C_FIELD(var_r7, f32 *, 8);
                    M2C_FIELD(var_r10, s16 *, 0x378) = (s16) M2C_FIELD(var_r9, s16 *, 0);
                    M2C_FIELD(var_r10, s16 *, 0x37A) = (s16) M2C_FIELD(var_r9, s16 *, 2);
                    M2C_FIELD(var_r10, s16 *, 0x37C) = (s16) M2C_FIELD(var_r9, s16 *, 4);
                    M2C_FIELD(var_r12, s32 *, 0x390) = (s32) (var_r11 + 0x40);
                    temp_r0_2 = var_r11 + 0xC0;
                    var_r11 += 0x100;
                    M2C_FIELD(var_r8, f32 *, 0x354) = (f32) M2C_FIELD(var_r7, f32 *, 0xC);
                    M2C_FIELD(var_r8, f32 *, 0x358) = (f32) M2C_FIELD(var_r7, f32 *, 0x10);
                    temp_f0 = M2C_FIELD(var_r7, f32 *, 0x14);
                    var_r7 += 0x18;
                    M2C_FIELD(var_r8, f32 *, 0x35C) = temp_f0;
                    var_r8 += 0x18;
                    M2C_FIELD(var_r10, s16 *, 0x37E) = (s16) M2C_FIELD(var_r9, s16 *, 6);
                    M2C_FIELD(var_r10, s16 *, 0x380) = (s16) M2C_FIELD(var_r9, s16 *, 8);
                    temp_r6_2 = M2C_FIELD(var_r9, s16 *, 0xA);
                    var_r9 += 0xC;
                    M2C_FIELD(var_r10, s16 *, 0x382) = temp_r6_2;
                    var_r10 += 0xC;
                    M2C_FIELD(var_r12, s32 *, 0x394) = temp_r0_2;
                    var_r12 += 8;
                    var_ctr -= 1;
                } while (var_ctr != 0);
                var_r5 &= 1;
                if (var_r5 != 0) {
                    goto block_14;
                }
            } else {
block_14:
                var_ctr_2 = var_r5;
                do {
                    temp_r0_3 = var_r11 + 0x40;
                    var_r11 += 0x80;
                    M2C_FIELD(var_r8, f32 *, 0x348) = (f32) M2C_FIELD(var_r7, f32 *, 0);
                    M2C_FIELD(var_r8, f32 *, 0x34C) = (f32) M2C_FIELD(var_r7, f32 *, 4);
                    temp_f0_2 = M2C_FIELD(var_r7, f32 *, 8);
                    var_r7 += 0xC;
                    M2C_FIELD(var_r8, f32 *, 0x350) = temp_f0_2;
                    var_r8 += 0xC;
                    M2C_FIELD(var_r10, s16 *, 0x378) = (s16) M2C_FIELD(var_r9, s16 *, 0);
                    M2C_FIELD(var_r10, s16 *, 0x37A) = (s16) M2C_FIELD(var_r9, s16 *, 2);
                    temp_r6_3 = M2C_FIELD(var_r9, s16 *, 4);
                    var_r9 += 6;
                    M2C_FIELD(var_r10, s16 *, 0x37C) = temp_r6_3;
                    var_r10 += 6;
                    M2C_FIELD(var_r12, s32 *, 0x390) = temp_r0_3;
                    var_r12 += 4;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        M2C_FIELD(var_r3, s32 *, 0x34) = (s32) (M2C_FIELD(var_r3, s32 *, 0x34) + 1);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0x10D) & 1) {
        var_f2 = M2C_FIELD(temp_r4, f32 *, 0x1A0) * M2C_FIELD(temp_r4, f32 *, 0x198);
        if ((u8) M2C_FIELD(temp_r4, u8 *, 0x156) == 0) {
            var_f2 = lbl_8038775C;
        }
        var_r4 = 0;
        temp_r3 = M2C_FIELD(var_r3, u32 **, 0x340);
        spC = lbl_80387750;
        unkspF = (s8) (lbl_8038776C * var_f2);
        if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(var_r3, u32 *, 0x344))) {
            var_r4 = 1;
        }
        if (var_r4 == 0) {
            fn_800D335C((u32) &sp28, var_r3 + 0x340, var_r3, 0x29U, 0U, 0U, 0U, 1U, var_f1);
            temp_r5_2 = M2C_FIELD(var_r3, u32 **, 0x340);
            sp20 = temp_r5_2;
            sp24 = M2C_FIELD(var_r3, u32 *, 0x344);
            fn_800D1680(&sp20, -1, (s32) temp_r5_2);
            sp18 = M2C_FIELD(var_r3, u32 **, 0x340);
            sp1C = M2C_FIELD(var_r3, u32 *, 0x344);
            fn_800D1AC8(&sp18, var_r31, var_r3 + 0x348, var_r3 + 0x378, 0, var_r3 + 0x390, 0, 0);
        }
        sp8 = spC;
        temp_r6_4 = M2C_FIELD(var_r3, u32 **, 0x340);
        sp10 = temp_r6_4;
        sp14 = M2C_FIELD(var_r3, u32 *, 0x344);
        /* add `extern f32 fn_800D1834(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_800D1834(&sp10, &sp8, -1, temp_r6_4);
    }
}
