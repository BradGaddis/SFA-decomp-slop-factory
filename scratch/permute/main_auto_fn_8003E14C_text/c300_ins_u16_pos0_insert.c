#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80226928;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802B2B00;
extern f32 lbl_80385B08;
extern u8 lbl_80385D44[];
extern s32 lbl_80385D48;
extern const f32 lbl_80387540;
extern const f32 lbl_80387544;
extern const f32 lbl_80387548;
extern const f32 lbl_8038754C;

void fn_8003E14C(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    u16 s0;
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r3_3;
    s32 temp_r5;
    s32 var_r26;
    s32 var_r8;
    u32 temp_r3_2;
    u32 var_r28;
    u8 *temp_r3;
    u8 *var_r27;
    u8 *var_r7;

    if (((s32) arg0 < 5) && ((s32) M2C_FIELD(arg1, s32 *, 0) > 0) && ((s32 *) M2C_FIELD(arg2, s32 **, 0) != NULL) && ((u32) M2C_FIELD(arg2, u32 *, 4) != 0U) && ((u32) M2C_FIELD(arg2, u32 *, 8) != 0U)) {
        temp_r3 = (unsigned char *) (*((u8 *)&lbl_802B2B00 + (arg0 * 4)));
        if (temp_r3 != NULL) {
            if (((s32) arg0 < 5) && (temp_r3 != NULL)) {
                M2C_FIELD(temp_r3, s8 *, 0x68) = 4;
            }
            var_r7 = temp_r3;
            M2C_FIELD(temp_r3, s32 *, 0x110) = 0;
            var_r8 = 0;
loop_11:
            if (var_r8 < (s32) M2C_FIELD(temp_r3, s32 *, 0x170)) {
                var_r8 += 1;
                temp_r5 = M2C_FIELD(var_r7, s32 *, 0x1D4);
                var_r7 += 4;
                M2C_FIELD(lbl_80385D44 + ((lbl_80385D48 * 4) + 0x38), M2C_UNK *, 0) = temp_r5;
                lbl_80385D48 += 1;
                goto loop_11;
            }
            M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(temp_r3, f32 *, 0x210);
            M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) M2C_FIELD(temp_r3, f32 *, 0x214);
            M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) M2C_FIELD(temp_r3, f32 *, 0x218);
            M2C_FIELD(temp_r3, s32 *, 0x130) = (s32) M2C_FIELD(temp_r3, s32 *, 0x220);
            M2C_FIELD(temp_r3, s32 *, 0x134) = (s32) M2C_FIELD(temp_r3, s32 *, 0x224);
            M2C_FIELD(temp_r3, s32 *, 0x138) = (s32) M2C_FIELD(temp_r3, s32 *, 0x228);
            M2C_FIELD(temp_r3, f32 *, 0x13C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x22C);
            M2C_FIELD(temp_r3, f32 *, 0x140) = (f32) M2C_FIELD(temp_r3, f32 *, 0x230);
            M2C_FIELD(temp_r3, s32 **, 0x150) = (s32 *) M2C_FIELD(arg2, s32 **, 0);
            M2C_FIELD(temp_r3, u32 *, 0x154) = (u32) M2C_FIELD(arg2, u32 *, 4);
            M2C_FIELD(temp_r3, u32 *, 0x158) = (u32) M2C_FIELD(arg2, u32 *, 8);
            ((s32)0);
            if (lbl_80385B08 == farg0) {
                var_f1 = lbl_80387540;
            } else {
                var_f1 = lbl_80385B08 / farg0;
            }
            M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_80387544;
            var_r28 = arg1;
            var_r27 = temp_r3;
            M2C_FIELD(temp_r3, f32 *, 0x160) = var_f1;
            var_r26 = 0;
            M2C_FIELD(temp_r3, s32 *, 0x164) = (s32) ((s32)0);
loop_22:
            temp_r0 = M2C_FIELD(arg1, s32 *, 0);
            if (var_r26 < temp_r0) {
                temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
                if (temp_r3_2 != 0) {
                    M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 0x8000);
                    M2C_FIELD(temp_r3_2, f32 *, 0x48) = (f32) lbl_80387544;
                    M2C_FIELD(temp_r3_2, f32 *, 0x44) = (f32) lbl_80387544;
                    M2C_FIELD(temp_r3_2, f32 *, 0x40) = (f32) lbl_80387544;
                    M2C_FIELD(temp_r3_2, s32 *, 0x58) = 0;
                    M2C_FIELD(temp_r3_2, s32 *, 0x54) = 0;
                    M2C_FIELD(temp_r3_2, s32 *, 0x50) = 0;
                    M2C_FIELD(temp_r3_2, f32 *, 0x5C) = (f32) lbl_80387548;
                    M2C_FIELD(temp_r3_2, f32 *, 0x60) = (f32) lbl_80387540;
                    M2C_FIELD(temp_r3_2, s32 *, 0x70) = 0;
                    M2C_FIELD(temp_r3_2, u32 *, 0x78) = arg0;
                    M2C_FIELD(temp_r3_2, s32 *, 0x7C) = var_r26;
                    M2C_FIELD(temp_r3_2, s32 **, 0x80) = (s32 *) M2C_FIELD(arg2, s32 **, 0);
                    M2C_FIELD(temp_r3_2, u32 *, 0x84) = (u32) M2C_FIELD(arg2, u32 *, 4);
                    M2C_FIELD(temp_r3_2, u32 *, 0x88) = (u32) M2C_FIELD(arg2, u32 *, 8);
                    M2C_FIELD(temp_r3_2, s32 *, 0x8C) = (s32) *M2C_FIELD(arg2, s32 **, 0);
                    M2C_FIELD(temp_r3_2, s32 *, 0x90) = (s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 2);
                    M2C_FIELD(temp_r3_2, f32 *, 0xC0) = (f32) lbl_80387544;
                    M2C_FIELD(temp_r3_2, f32 *, 0xC4) = (f32) lbl_80387544;
                    M2C_FIELD(temp_r3_2, s32 *, 0x94) = (s32) M2C_FIELD(&lbl_80226928, s32 *, 0);
                    M2C_FIELD(temp_r3_2, f32 *, 0x98) = (f32) M2C_FIELD(&lbl_80226928, f32 *, 4);
                    M2C_FIELD(temp_r3_2, f32 *, 0x9C) = (f32) M2C_FIELD(&lbl_80226928, f32 *, 8);
                    M2C_FIELD(temp_r3_2, f32 *, 0xA0) = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0xC);
                    M2C_FIELD(temp_r3_2, f32 *, 0xA4) = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x10);
                    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x90) == 1) {
                        M2C_FIELD(temp_r3_2, f32 *, 0xA8) = (f32) lbl_80387540;
                        M2C_FIELD(temp_r3_2, f32 *, 0xAC) = (f32) lbl_80387540;
                        M2C_FIELD(temp_r3_2, f32 *, 0xB0) = (f32) lbl_80387544;
                        M2C_FIELD(temp_r3_2, f32 *, 0xB4) = (f32) lbl_80387540;
                        M2C_FIELD(temp_r3_2, f32 *, 0xB8) = (f32) lbl_80387544;
                        M2C_FIELD(temp_r3_2, f32 *, 0xBC) = (f32) lbl_80387544;
                    } else {
                        M2C_FIELD(temp_r3_2, f32 *, 0xA8) = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x14);
                        M2C_FIELD(temp_r3_2, f32 *, 0xAC) = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x18);
                        M2C_FIELD(temp_r3_2, f32 *, 0xB0) = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x1C);
                        M2C_FIELD(temp_r3_2, f32 *, 0xB4) = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x20);
                        M2C_FIELD(temp_r3_2, f32 *, 0xB8) = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x24);
                        M2C_FIELD(temp_r3_2, f32 *, 0xBC) = (f32) M2C_FIELD(&lbl_80226928, f32 *, 0x28);
                    }
                    M2C_FIELD(temp_r3_2, f32 *, 0xC8) = (f32) lbl_8038754C;
                    M2C_FIELD(temp_r3_2, f32 *, 0xD4) = (f32) lbl_80387540;
                    M2C_FIELD(temp_r3_2, s16 *, 0xD8) = -1;
                    M2C_FIELD(var_r28, M2C_UNK (**)(u32, f32), 8)(temp_r3_2, lbl_8038754C);
                }
                M2C_FIELD(var_r27, u32 *, 0x1D4) = temp_r3_2;
                var_r28 += 4;
                var_r27 += 4;
                var_r26 += 1;
                goto loop_22;
            }
            M2C_FIELD(temp_r3, s32 *, 0x170) = temp_r0;
            M2C_FIELD(temp_r3, f32 *, 0x1B4) = (f32) lbl_80387540;
            M2C_FIELD(temp_r3, f32 *, 0x1B8) = (f32) lbl_80387544;
            temp_r3_3 = M2C_FIELD(arg1, s32 *, 4);
            M2C_FIELD(temp_r3, s32 *, 0x1C4) = temp_r3_3;
            M2C_FIELD(temp_r3, s32 *, 0x1B0) = temp_r3_3;
            M2C_FIELD(M2C_FIELD((temp_r3 + (M2C_FIELD(temp_r3, s32 *, 0x1B0) * 4)), void **, 0x1D4), s32 *, 0x74) = 1;
            M2C_FIELD(temp_r3, s32 *, 0x1F4) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x1C0) = 0;
        }
    }
}
