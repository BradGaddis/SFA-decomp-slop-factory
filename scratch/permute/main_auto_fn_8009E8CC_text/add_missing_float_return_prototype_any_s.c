extern unsigned int fn_8009DCD8();
extern unsigned int fn_8009DCDC();
extern unsigned int fn_8009DD8C();
extern unsigned int fn_8009DD90();
extern unsigned int fn_8009E28C();
extern unsigned int fn_8009E290();
extern unsigned int fn_8009E374();
extern unsigned int fn_8009E378();
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020B8D0;
__declspec(section ".data") extern M2C_UNK lbl_80234F00;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80385FB8;
extern const f32 lbl_803889DC;
extern const M2C_UNK lbl_80388A3C;
extern const M2C_UNK lbl_80388A44;

u32 fn_8009E8CC(u32 arg0) {
extern u32 fn_8009E8B4();
extern u32 fn_8009E8C0();
extern u32 fn_8009E8C4();
extern u32 fn_8009E8C8();
    M2C_UNK *var_r23;
    f32 temp_f31;
    s16 temp_r24;
    s16 temp_r26;
    s16 temp_r27;
    s16 temp_r28;
    s32 var_r19;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 var_r20;
    u32 var_r23_2;
    void *temp_r22;
    u8 *var_r22;

    if ((u32) lbl_80385FB8 != 0) {
        fn_8003CFD0((u32) &lbl_802B2900, lbl_80385FB8);
        lbl_80385FB8 = 0;
    }
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x38U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x38;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B8D0;
        M2C_FIELD(temp_r3, u32 *, 0x20) = (u32) fn_8009E8C8;
        M2C_FIELD(temp_r3, u32 *, 0x24) = (u32) fn_8009E8C4;
        var_r23 = &lbl_80234F00;
        temp_r22 = (u8 *)&lbl_80234F00 + 0x140;
        var_r20 = 0U;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u32 *, 0x2C) = (u32) fn_8009E8C0;
        M2C_FIELD(temp_r3, u32 *, 0x28) = (u32) fn_8009E8B4;
        do {
            var_r19 = 0;
loop_5:
            /* add `extern f32 fn_80015AFC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r28 = fn_80015AFC(0) << 8;
            temp_r27 = fn_80015AFC(0) << 8;
            temp_r26 = fn_80015AFC(0) << 8;
            temp_r3_2 = fn_8003D1D4((u32) &lbl_802B2900, temp_r3, -1U, 0x150U);
            if (temp_r3_2 != 0) {
                M2C_FIELD(temp_r3_2, s16 *, 0xE) = 0x150;
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x1C) =  (int *) (&lbl_80388A44);
                M2C_FIELD(temp_r3_2, u32 *, 0x20) = (u32) fn_8009E378;
                M2C_FIELD(temp_r3_2, u32 *, 0x24) = (u32) fn_8009E374;
                M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
                M2C_FIELD(temp_r3_2, u32 *, 0x2C) = (u32) fn_8009E290;
                M2C_FIELD(temp_r3_2, u32 *, 0x28) = (u32) fn_8009E28C;
                M2C_FIELD(temp_r3_2, f32 *, 0xC0) = (f32) M2C_FIELD(var_r23, f32 *, 0);
                M2C_FIELD(temp_r3_2, f32 *, 0xC4) = (f32) M2C_FIELD(var_r23, f32 *, 4);
                M2C_FIELD(temp_r3_2, f32 *, 0xC8) = (f32) M2C_FIELD(var_r23, f32 *, 8);
                M2C_FIELD(temp_r3_2, s16 *, 0xD8) = temp_r28;
                M2C_FIELD(temp_r3_2, s16 *, 0xDA) = temp_r27;
                M2C_FIELD(temp_r3_2, s16 *, 0xDC) = temp_r26;
                M2C_FIELD(temp_r3_2, f32 *, 0x12C) = (f32) M2C_FIELD(var_r23, f32 *, 0);
                M2C_FIELD(temp_r3_2, f32 *, 0x130) = (f32) M2C_FIELD(var_r23, f32 *, 4);
                M2C_FIELD(temp_r3_2, f32 *, 0x134) = (f32) M2C_FIELD(var_r23, f32 *, 8);
                M2C_FIELD(temp_r3_2, f32 *, 0x114) = (f32) M2C_FIELD(var_r23, f32 *, 0);
                M2C_FIELD(temp_r3_2, f32 *, 0x118) = (f32) M2C_FIELD(var_r23, f32 *, 4);
                M2C_FIELD(temp_r3_2, f32 *, 0x11C) = (f32) M2C_FIELD(var_r23, f32 *, 8);
                M2C_FIELD(temp_r3_2, f32 *, 0x120) = (f32) M2C_FIELD(&lbl_80234F00, f32 *, 0x140);
                M2C_FIELD(temp_r3_2, f32 *, 0x124) = (f32) M2C_FIELD(temp_r22, f32 *, 4);
                M2C_FIELD(temp_r3_2, f32 *, 0x128) = (f32) M2C_FIELD(temp_r22, f32 *, 8);
                M2C_FIELD(temp_r3_2, f32 *, 0xCC) = (f32) lbl_803889DC;
                M2C_FIELD(temp_r3_2, f32 *, 0xD0) = (f32) lbl_803889DC;
                M2C_FIELD(temp_r3_2, f32 *, 0xD4) = (f32) lbl_803889DC;
                M2C_FIELD(temp_r3_2, s16 *, 0xDE) = 0;
                M2C_FIELD(temp_r3_2, s16 *, 0xE0) = 0;
                M2C_FIELD(temp_r3_2, s16 *, 0xE2) = 0;
                M2C_FIELD(temp_r3_2, s16 *, 0x13C) = (s16) (fn_80015AFC(0) << 8);
                M2C_FIELD(temp_r3_2, s32 *, 0x140) = (s32) (fn_80015AFC(0) << 8);
                M2C_FIELD(temp_r3_2, s16 *, 0x13E) = 0;
                M2C_FIELD(temp_r3_2, s32 *, 0x148) = (s32) (fn_80015AFC(0) << 8);
                fn_800139B8(temp_r3_2 + 0xE4, temp_r3_2 + 0xD8, 4, temp_r3_2 + 0xC0);
            }
            var_r19 += 1;
            if (var_r19 < 2) {
                goto loop_5;
            }
            var_r20 += 1;
            var_r23 += 0xC;
        } while (var_r20 < 0xAU);
        var_r22 = (u8 *)&lbl_80234F00 + 0x78;
        var_r23_2 = 0U;
        do {
            temp_r24 = M2C_FIELD(var_r22, s16 *, 0x10);
            temp_f31 = M2C_FIELD(var_r22, f32 *, 0xC);
            temp_r3_3 = fn_8003D1D4((u32) &lbl_802B2900, temp_r3, -1U, 0x160U);
            if (temp_r3_3 != 0) {
                M2C_FIELD(temp_r3_3, s16 *, 0xE) = 0x160;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x1C) =  (int *) (&lbl_80388A3C);
                M2C_FIELD(temp_r3_3, u32 *, 0x20) = (u32) fn_8009DD90;
                M2C_FIELD(temp_r3_3, u32 *, 0x24) = (u32) fn_8009DD8C;
                M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) | 1);
                M2C_FIELD(temp_r3_3, u32 *, 0x2C) = (u32) fn_8009DCDC;
                M2C_FIELD(temp_r3_3, u32 *, 0x28) = (u32) fn_8009DCD8;
                M2C_FIELD(temp_r3_3, f32 *, 0xC0) = (f32) M2C_FIELD(var_r22, f32 *, 0);
                M2C_FIELD(temp_r3_3, f32 *, 0xC4) = (f32) M2C_FIELD(var_r22, f32 *, 4);
                M2C_FIELD(temp_r3_3, f32 *, 0xC8) = (f32) M2C_FIELD(var_r22, f32 *, 8);
                M2C_FIELD(temp_r3_3, s16 *, 0xD8) = 0;
                M2C_FIELD(temp_r3_3, s16 *, 0xDA) = temp_r24;
                M2C_FIELD(temp_r3_3, s16 *, 0xDC) = 0;
                M2C_FIELD(temp_r3_3, f32 *, 0x12C) = (f32) M2C_FIELD(var_r22, f32 *, 0);
                M2C_FIELD(temp_r3_3, f32 *, 0x130) = (f32) M2C_FIELD(var_r22, f32 *, 4);
                M2C_FIELD(temp_r3_3, f32 *, 0x134) = (f32) M2C_FIELD(var_r22, f32 *, 8);
                M2C_FIELD(temp_r3_3, s16 *, 0x138) = temp_r24;
                M2C_FIELD(temp_r3_3, f32 *, 0x114) = (f32) M2C_FIELD(var_r22, f32 *, 0);
                M2C_FIELD(temp_r3_3, f32 *, 0x118) = (f32) M2C_FIELD(var_r22, f32 *, 4);
                M2C_FIELD(temp_r3_3, f32 *, 0x11C) = (f32) M2C_FIELD(var_r22, f32 *, 8);
                M2C_FIELD(temp_r3_3, f32 *, 0x120) = temp_f31;
                M2C_FIELD(temp_r3_3, f32 *, 0x124) = (f32) lbl_803889DC;
                M2C_FIELD(temp_r3_3, f32 *, 0x128) = temp_f31;
                M2C_FIELD(temp_r3_3, f32 *, 0xCC) = (f32) lbl_803889DC;
                M2C_FIELD(temp_r3_3, f32 *, 0xD0) = (f32) lbl_803889DC;
                M2C_FIELD(temp_r3_3, f32 *, 0xD4) = (f32) lbl_803889DC;
                M2C_FIELD(temp_r3_3, s16 *, 0xDE) = 0;
                M2C_FIELD(temp_r3_3, s16 *, 0xE0) = 0;
                M2C_FIELD(temp_r3_3, s16 *, 0xE2) = 0;
                M2C_FIELD(temp_r3_3, s16 *, 0x13A) = 0;
                M2C_FIELD(temp_r3_3, s32 *, 0x14C) = (s32) ((fn_80015AFC(0) << 9) + 0x3C00);
                M2C_FIELD(temp_r3_3, s32 *, 0x13C) = (s32) (fn_80015AFC(0) << 8);
                M2C_FIELD(temp_r3_3, s32 *, 0x150) = (s32) (fn_80015AFC(0) << 8);
                M2C_FIELD(temp_r3_3, s16 *, 0x140) = (s16) (fn_80015AFC(0) << 8);
                M2C_FIELD(temp_r3_3, f32 *, 0x148) = (f32) lbl_803889DC;
                fn_800139B8(temp_r3_3 + 0xE4, temp_r3_3 + 0xD8, 4, temp_r3_3 + 0xC0);
            }
            var_r23_2 += 1;
            var_r22 += 0x14;
        } while (var_r23_2 < 0xAU);
        lbl_80385FB8 = temp_r3;
    }
    return temp_r3;
}
