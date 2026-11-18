#include "types.h"
extern u32 fn_80107DA4();
extern u32 fn_80107DE4();

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80386378;
extern const f32 lbl_80389F9C;
extern const f32 lbl_80389FA0;
extern const f32 lbl_80389FA4;
extern const f32 lbl_80389FA8;
extern const f32 lbl_80389FAC;
extern const f32 lbl_80389FB0;
extern const f32 lbl_80389FB4;
extern const f32 lbl_80389FB8;
extern f32 lbl_80389FBC;

u32 fn_80107A70(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 temp_f31;
    s32 sp20;
    s32 sp1C;
    u32 var_r28;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *temp_r30;
    M2C_UNK *var_r3;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    s32 sp24;
    f32 var_f24;
    f32 var_f26;
    s32 temp_r22;
    s32 var_r23;
    s32 var_r24;
    u32 var_r27;
    s32 sp18;
    u32 var_r29;
    void *temp_r4;

    var_r3 = &lbl_802A2B60;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 2) {
            var_f26 = lbl_80389FA8;
            var_f24 = lbl_80389F9C;
        } else {
            var_f26 = lbl_80389FAC;
            var_f24 = lbl_80389FB0;
        }
        var_r3 = &lbl_802A2E54;
        var_r28 = arg0;
        var_r27 = arg0;
        var_r24 = 0;
        do {
            var_r23 = 0;
            var_r29 = var_r28;
loop_6:
            if ((s32) M2C_FIELD(var_r29, s32 *, 0x78) != 0) {
                temp_r4 = (void *)(arg0 + (M2C_FIELD(var_r29, s32 *, 0x88) * 0x10));
                temp_f29 = M2C_FIELD(var_r27, f32 *, 0x38) + lbl_80389FA4;
                temp_f28 = M2C_FIELD(var_r27, f32 *, 0x3C) + var_f26;
                temp_f31 = M2C_FIELD(temp_r4, f32 *, 0x38) + lbl_80389FA0;
                temp_f30 = M2C_FIELD(temp_r4, f32 *, 0x3C) + var_f24;
                var_r3 = (int *)(fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U));
                if (var_r3 != NULL) {
                    M2C_FIELD(var_r3, u32 (**)(u32), 0x20) = fn_80107DE4;
                    temp_r30 = var_r3;
                    M2C_FIELD(var_r3, void (**)(s32), 0x2C) = (void (*)(int))(fn_80107DA4);
                    M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
                    M2C_FIELD(temp_r30, f32 *, 0x160) = temp_f31;
                    M2C_FIELD(temp_r30, f32 *, 0x164) = temp_f30;
                    M2C_FIELD(temp_r30, f32 *, 0x168) = (f32) lbl_80389FB4;
                    M2C_FIELD(temp_r30, f32 *, 0x170) = temp_f29;
                    M2C_FIELD(temp_r30, f32 *, 0x174) = temp_f30;
                    M2C_FIELD(temp_r30, f32 *, 0x178) = (f32) lbl_80389FB4;
                    M2C_FIELD(temp_r30, f32 *, 0x180) = temp_f29;
                    M2C_FIELD(temp_r30, f32 *, 0x184) = temp_f28;
                    M2C_FIELD(temp_r30, f32 *, 0x188) = (f32) lbl_80389FB4;
                    M2C_FIELD(temp_r30, s32 *, 0x14C) = var_r24;
                    M2C_FIELD(temp_r30, f32 *, 0x18C) = (f32) lbl_80389FB8;
                    M2C_FIELD(temp_r30, s32 *, 0x190) = 0;
                    fn_800FADE0(temp_f31, temp_f30, lbl_80389FB4, lbl_80389FBC, lbl_80389FBC);
                    fn_800FADE0(temp_f31, temp_f30, lbl_80389FB4, lbl_80389FBC, lbl_80389FBC);
                    var_r3 = (int *)(fn_800FADE0(temp_f31, temp_f30, lbl_80389FB4, lbl_80389FBC, lbl_80389FBC));
                    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 7) {
                        /* add `extern f32 fn_800D35C0(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        temp_r22 = fn_800D35C0(lbl_80386378);
                        sp8 = 0;
                        spC = -1;
                        fn_800D335C((u32) &sp10, (u32) &sp8, (u32) temp_r30, 0x1C1U, 0U, 0U, 0U, 1U, lbl_80389FBC);
                        sp18 = sp8;
                        sp1C = spC;
                        fn_800D1DB8((u32) &sp18, 1U);
                        sp20 = sp8;
                        sp24 = spC;
                        fn_800D2D78(&sp20, (s32) (temp_r30 + 0x40));
                        var_r3 = (int *)(fn_800D35C0(temp_r22));
                    }
                }
                M2C_FIELD(var_r29, s32 *, 0x78) = 0;
            }
            var_r23 += 1;
            var_r29 += 4;
            if (var_r23 < 4) {
                goto loop_6;
            }
            var_r24 += 1;
            var_r27 += 0x10;
            var_r28 += 0x20;
        } while (var_r24 < 4);
    }
    return (u32) var_r3;
}
