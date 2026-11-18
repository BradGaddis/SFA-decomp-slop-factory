#include "types.h"

extern void fn_13_3BC0();
extern void fn_13_3E00();
__declspec(section ".data") extern M2C_UNK lbl_13_data_B8;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_240;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_2C8;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_2F8;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_328;
__declspec(section ".data") extern f32 lbl_13_rodata_35C;
__declspec(section ".data") extern const f32 lbl_13_rodata_360;
__declspec(section ".data") extern f32 lbl_13_rodata_398;
__declspec(section ".data") extern const f32 lbl_13_rodata_3A8;
__declspec(section ".data") extern f32 lbl_13_rodata_3B8;
__declspec(section ".data") extern f32 lbl_13_rodata_3C4;
__declspec(section ".data") extern f32 lbl_13_rodata_3C8;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;

u32 fn_13_4E14(s32 arg0, void *arg1, s32 arg2) {
    s32 sp1C;
    u16 __attribute__((aligned(16))) spC;
    M2C_UNK sp10;
    s32 sp18;
    s32 sp8;
    M2C_UNK *var_r29;
    M2C_UNK *var_r3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 var_r28;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    u32 temp_r3;
    u32 var_r30;
    u32 temp_ret;
    void *temp_r30;

    temp_r30 = (u8 *)&lbl_13_data_B8 + (arg2 * 0x28);
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), ((s32)0));
        M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(temp_r30, s16 *, 0x10);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_13_3E00);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_13_3BC0);
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        if (fn_8001DB04(0U) == 0) {
            fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
            return 0U;
        }
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
        M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) ((f32) M2C_FIELD(arg1, s16 *, 0x14) / lbl_13_rodata_398);
        M2C_FIELD(temp_r3, s16 *, 0x12C) = (s16) ((lbl_13_rodata_3C4 * (f32) M2C_FIELD(arg1, s16 *, 0x16)) / lbl_13_rodata_3C8);
        M2C_FIELD(temp_r3, s16 *, 0x12E) = (s16) ((lbl_13_rodata_3C4 * (f32) M2C_FIELD(arg1, s16 *, 0x18)) / lbl_13_rodata_3C8);
        M2C_FIELD(temp_r3, f32 *, 0x130) = (f32) M2C_FIELD(arg1, s16 *, 0x1A);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
        M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
        M2C_FIELD(temp_r3, f32 *, 0x164) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
        M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) M2C_FIELD(temp_r3, f32 *, 0x88);
        /* add `extern f32 fn_800203E4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_800203E4(0xC8);
        temp_r0 = temp_r3_2 + 0x1F4;
        var_r5 = -temp_r0;
        if (temp_r3_2 & 1) {
            var_r5 = temp_r0;
        }
        M2C_FIELD(temp_r3, s16 *, 0x13A) = (s16) ((s32) (var_r5 * 0x1E) / (s32) lbl_80385AF4);
        temp_r3_3 = fn_800203E4(0xC8);
        temp_r0_2 = temp_r3_3 + 0x1F4;
        var_r5_2 = -temp_r0_2;
        if (temp_r3_3 & 1) {
            var_r5_2 = temp_r0_2;
        }
        M2C_FIELD(temp_r3, s16 *, 0x13C) = (s16) ((s32) (var_r5_2 * 0x1E) / (s32) lbl_80385AF4);
        temp_r3_4 = fn_800203E4(0x32);
        temp_r0_3 = temp_r3_4 + 0x64;
        var_r6 = -temp_r0_3;
        if (1 & temp_r3_4) {
            var_r6 = temp_r0_3;
        }
        M2C_FIELD(temp_r3, s16 *, 0x13E) = (s16) ((s32) (var_r6 * 0x1E) / (s32) lbl_80385AF4);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
        M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(temp_r3, f32 *, 0x88);
        M2C_FIELD(temp_r3, s32 *, 0x170) = arg2;
        M2C_FIELD(temp_r3, f32 *, 0x16C) = (f32) M2C_FIELD(temp_r30, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) lbl_13_rodata_3A8;
        M2C_FIELD(temp_r3, s16 *, 0xF6) = (s16) M2C_FIELD(temp_r30, s16 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x158) = (s16) M2C_FIELD(temp_r30, s16 *, 0xA);
        M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) M2C_FIELD(temp_r30, f32 *, 4);
        fn_8001F4C0((void *) temp_r3, (s32) (u16) M2C_FIELD(temp_r30, s16 *, 0xC));
        M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) M2C_FIELD(temp_r30, s16 *, 0xE);
        M2C_FIELD(temp_r3, f32 *, 0x178) = (f32) lbl_13_rodata_360;
        M2C_FIELD(temp_r3, f32 *, 0x17C) = (f32) lbl_13_rodata_360;
        M2C_FIELD(temp_r3, f32 *, 0x180) = (f32) M2C_FIELD(temp_r30, f32 *, 0x24);
        M2C_FIELD(temp_r3, f32 *, 0x194) = (f32) M2C_FIELD(temp_r30, f32 *, 0x18);
        M2C_FIELD(temp_r3, f32 *, 0x198) = (f32) M2C_FIELD(temp_r30, f32 *, 0x1C);
        M2C_FIELD(temp_r3, f32 *, 0x19C) = (f32) M2C_FIELD(temp_r30, f32 *, 0x20);
        M2C_FIELD(temp_r3, s16 *, 0x190) = (s16) M2C_FIELD(temp_r30, s16 *, 0x14);
        temp_r0_4 = M2C_FIELD(temp_r3, s32 *, 0x170);
        if (temp_r0_4 != 2) {
            if (temp_r0_4 < 2) {
                if (1 > temp_r0_4) {

                } else {
                    var_r3 = &lbl_13_rodata_2C8;
                    var_r29 = &lbl_13_rodata_2F8;
                    var_r30 = temp_r3;
                    var_r28 = 0;
                    do {
                        M2C_FIELD(var_r30, f32 *, 0x1B0) = (f32) M2C_FIELD(var_r29, f32 *, 0);
                        M2C_FIELD(var_r30, f32 *, 0x1B4) = (f32) M2C_FIELD(var_r29, f32 *, 4);
                        M2C_FIELD(var_r30, f32 *, 0x1B8) = (f32) M2C_FIELD(var_r29, f32 *, 8);
                        temp_r3_5 = fn_80030E00((s32) var_r3);
                        M2C_FIELD(var_r30, s32 *, 0x1E0) = temp_r3_5;
                        temp_r3_6 = fn_80030E00(temp_r3_5);
                        M2C_FIELD(var_r30, s32 *, 0x1E4) = temp_r3_6;
                        var_r3 = (int *) (fn_80030E00(temp_r3_6));
                        var_r28 += 1;
                        M2C_FIELD(var_r30, M2C_UNK **, 0x1E8) = var_r3;
                        var_r29 += 0xC;
                        var_r30 += 0xC;
                    } while (var_r28 < 4);
                }
            }
        } else {
            M2C_FIELD(temp_r3, f32 *, 0x1B0) = (f32) M2C_FIELD(&lbl_13_rodata_328, f32 *, 0);
            M2C_FIELD(temp_r3, f32 *, 0x1B4) = (f32) M2C_FIELD(&lbl_13_rodata_328, f32 *, 4);
            M2C_FIELD(temp_r3, f32 *, 0x1B8) = (f32) M2C_FIELD(&lbl_13_rodata_328, f32 *, 8);
            M2C_FIELD(temp_r3, s32 *, 0x1D0) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x1D4) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x1D8) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x1BC) = (f32) M2C_FIELD(&lbl_13_rodata_328, f32 *, 0xC);
            M2C_FIELD(temp_r3, f32 *, 0x1C0) = (f32) M2C_FIELD(&lbl_13_rodata_328, f32 *, 0x10);
            M2C_FIELD(temp_r3, f32 *, 0x1C4) = (f32) M2C_FIELD(&lbl_13_rodata_328, f32 *, 0x14);
            M2C_FIELD(temp_r3, s32 *, 0x1DC) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x1E0) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x1E4) = 0;
        }
        sp8 = M2C_FIELD(&lbl_13_rodata_240, s32 *, 0);
        spC = M2C_FIELD(&lbl_13_rodata_240, u16 *, 4);
        fn_800D335C((u32) &sp10, temp_r3 + 0x188, temp_r3, (u32) M2C_FIELD(temp_r3, s16 *, 0x190), temp_r3 + 0x194, (u32) &sp8, 2U, 1U, lbl_13_rodata_3B8);
        sp18 = M2C_FIELD(temp_r3, s32 *, 0x188);
        sp1C = M2C_FIELD(temp_r3, s32 *, 0x18C);
        fn_800D2EF8(&sp18, temp_r3 + 0x40);
        M2C_FIELD(temp_r3, f32 *, 0x1A0) = (f32) lbl_13_rodata_35C;
        goto block_18;
    }
block_18:
    return temp_r3;
}
