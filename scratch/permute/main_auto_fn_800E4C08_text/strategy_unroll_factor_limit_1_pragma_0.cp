#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DB04(M2C_UNK);
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D1780(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D31D8(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D335C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800E9B08(M2C_UNK);
extern "C" M2C_UNK fn_801F9500();

__declspec(section ".data") extern M2C_UNK lbl_80213D60;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80385598;
extern "C" f32 lbl_8038559C;
extern "C" s32 lbl_803855A4;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_80389580;
extern "C" const s32 lbl_80389584;
extern "C" const f32 lbl_803895A8;
extern "C" const f32 lbl_803895B4;
extern "C" f32 lbl_80389640;
extern "C" const f32 lbl_80389644;

extern "C" void fn_800E4C08(u32 arg0) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    f32 sp20;
    u32 sp1C;
    u32 *sp18;
    M2C_UNK sp10;
    s32 spC;
    f32 sp8;
    f32 *var_r26;
    f32 *var_r28;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    s32 temp_r27;
    s32 var_r29;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 temp_r3;
    u32 temp_r5;
    u32 var_r27_2;
    u32 var_r31;
    u8 var_r4;
    u8 var_r4_2;
    void *var_r27;

    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 1) {
        var_r31 = fn_8001DB04(0U);
    } else {
        var_r31 = 0;
    }
    if (var_r31 != 0) {
        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x3C) < lbl_803895A8) {
            temp_f30 = lbl_8038559C;
            temp_f31 = lbl_80385598;
            M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (temp_f31 + (((temp_f30 - temp_f31) * (f32) fn_801F9500()) / lbl_803895B4));
            temp_r27 = lbl_803855A4 * 6;
            if ((s32) ((s32) ((temp_r27 + 0x3C) * fn_801F9500()) / 32768) < 0x3C) {
                var_r27 = (u8 *)&lbl_80213D60 + 0xA9C + (((s32) (fn_801F9500() * 0x3C) / 32768) * 0xC);
            } else {
                var_r27 = (u8 *)&lbl_80213D60 + 0xD6C + (((s32) (fn_801F9500() * 6) / 32768) * 0xC);
            }
            temp_f3 = M2C_FIELD(var_r27, f32 *, 8) - M2C_FIELD(var_r31, f32 *, 0x88);
            temp_f2 = M2C_FIELD(var_r27, f32 *, 0) - M2C_FIELD(var_r31, f32 *, 0x80);
            if (((temp_f2 * temp_f2) + (temp_f3 * temp_f3)) < lbl_80389640) {
                temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x110);
                if (temp_r3 != 0) {
                    fn_800E9B08(temp_r3);
                }
            }
        }
    }
    if (var_r31 != 0) {
        var_r27_2 = arg0;
        var_r28 = &sp20;
        var_r26 = &sp8;
        var_r29 = 0;
        sp20 = M2C_FIELD(&lbl_80213D60, f32 *, 0xDB4);
        temp_f31_2 = lbl_80389644;
        sp24 = M2C_FIELD(&lbl_80213D60, s32 *, 0xDB8);
        sp28 = M2C_FIELD(&lbl_80213D60, s32 *, 0xDBC);
        sp2C = M2C_FIELD(&lbl_80213D60, s32 *, 0xDC0);
        sp30 = M2C_FIELD(&lbl_80213D60, s32 *, 0xDC4);
        sp34 = M2C_FIELD(&lbl_80213D60, s32 *, 0xDC8);
        sp8 = lbl_80389580;
        spC = lbl_80389584;
        do {
            temp_r5 = (u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1FU;
            if (temp_r5 != 0) {
                temp_r3_2 = M2C_FIELD(var_r27_2, u32 **, 0x40);
                var_r4 = 0;
                if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(var_r27_2, u32 *, 0x44))) {
                    var_r4 = 1;
                }
                if (var_r4 == 0) {
                    fn_800D335C((u32) &sp10, var_r27_2 + 0x40, 0U, 0x1AEU, (u32) var_r28, 0U, 0U, 1U, *var_r26);
                    sp18 = M2C_FIELD(var_r27_2, u32 **, 0x40);
                    sp1C = M2C_FIELD(var_r27_2, u32 *, 0x44);
                    fn_800D1780((u32) &sp18, 0x52U, 0x7DU, 0xFFU, 0xFFU, -1U);
                } else {
                    goto block_19;
                }
            } else {
block_19:
                if (temp_r5 == 0) {
                    temp_r3_3 = M2C_FIELD(var_r27_2, u32 **, 0x40);
                    var_r4_2 = 0;
                    if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(var_r27_2, u32 *, 0x44))) {
                        var_r4_2 = 1;
                    }
                    if (var_r4_2 != 0) {
                        fn_800D31D8(var_r27_2 + 0x40, 1, (s32) temp_r5);
                    }
                }
            }
            var_r29 += 1;
            var_r27_2 += 8;
            var_r26 += 4;
            var_r28 += 0xC;
        } while (var_r29 < 2);
    }
}
