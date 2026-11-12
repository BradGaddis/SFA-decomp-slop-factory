#include "types.h"

extern M2C_UNK fn_8001475C(); /* extern */
extern void fn_12_20BCC();
extern void fn_12_20BD0();
extern void fn_12_20C00();
__declspec(section ".data") extern f32 lbl_12_rodata_D4C;
__declspec(section ".data") extern const f32 lbl_12_rodata_D54;
__declspec(section ".data") extern const f32 lbl_12_rodata_D58;
__declspec(section ".data") extern f32 lbl_12_rodata_D98;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_E74;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;

void fn_12_256C4(u8 * __restrict arg0) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    u32 temp_r3;
    s32 n;
    void *temp_r30;
    u8 *temp_r28;

    temp_r28 = M2C_FIELD(self, void **, 0x10);
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100) {
        return;
    }
    if (temp_r28 == NULL) {
        return;
    }
    if ((u32) M2C_FIELD(temp_r28, u32 *, 0x170) != 0U) {
        M2C_FIELD(self, f32 *, 0x80) = (f32) M2C_FIELD(temp_r28, f32 *, 0x80);
        M2C_FIELD(self, f32 *, 0x84) = (f32) M2C_FIELD(temp_r28, f32 *, 0x84);
        M2C_FIELD(self, f32 *, 0x88) = (f32) M2C_FIELD(temp_r28, f32 *, 0x88);
        M2C_FIELD(self, s32 *, 0x90) = (s32) M2C_FIELD(temp_r28, s32 *, 0x90);
        M2C_FIELD(self, s32 *, 0x94) = (s32) M2C_FIELD(temp_r28, s32 *, 0x94);
        M2C_FIELD(self, s32 *, 0x98) = (s32) M2C_FIELD(temp_r28, s32 *, 0x98);
        fn_800159AC(self + 0x40, temp_r28 + 0x40);
        if (M2C_FIELD(temp_r28, s16 *, 0x19A) != 0) {
            M2C_FIELD(self, s16 *, 0xC8) = 0x4820;
            M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) | 2);
            if (M2C_FIELD(self, s16 *, 0x106) == 0) {
                fn_800679D4((u32) M2C_FIELD(self, s16 *, 0x104));
                M2C_FIELD(self, s16 *, 0x106) = 1;
            }
        } else {
            M2C_FIELD(self, s16 *, 0xC8) = 0;
            M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) & 0xFFFFFFFD);
            if (M2C_FIELD(self, s16 *, 0x106) != 0) {
                fn_80067A14((u32) M2C_FIELD(self, s16 *, 0x104));
                M2C_FIELD(self, s16 *, 0x106) = 0;
            }
        }
        fn_8001FDE0(self);
        if (M2C_FIELD(self, s16 *, 0xDE) <= 0) {
            temp_r30 = (void *) (M2C_FIELD(temp_r28, u32 *, 0x170) + 0x278);
            temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) M2C_FIELD(self, void **, 0x10), -1, 0x400);
            if (temp_r3 != 0) {
                n = 0x7800;
                M2C_FIELD(temp_r3, s16 *, 0xE) = 0x110;
                M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_12_rodata_E74;
                M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_20C00);
                M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
                M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_20BD0);
                M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_20BCC);
                M2C_FIELD(temp_r3, s32 *, 0x104) = n;
                M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) lbl_12_rodata_D54;
                M2C_FIELD(temp_r3, s16 *, 0x102) = 0x1655;
                fn_8001475C(temp_r3 + 0xCC, temp_r30, n);
                temp_f31 = M2C_FIELD(temp_r30, f32 *, 0x28) - M2C_FIELD(temp_r28, f32 *, 0x104);
                temp_f29 = M2C_FIELD(temp_r30, f32 *, 0x24) - M2C_FIELD(temp_r28, f32 *, 0x100);
                temp_f30 = M2C_FIELD(temp_r30, f32 *, 0x2C) - M2C_FIELD(temp_r28, f32 *, 0x108);
                temp_f1 = (temp_f30 * temp_f30) + ((temp_f29 * temp_f29) + (temp_f31 * temp_f31));
                if (temp_f1 > lbl_12_rodata_D58) {
                    temp_f1_2 = (f32) __frsqrte(temp_f1) * lbl_12_rodata_D4C;
                    temp_f29_2 = temp_f1_2 * temp_f29;
                    temp_f31_2 = temp_f31 * temp_f1_2;
                    temp_f30_2 = temp_f30 * temp_f1_2;
                    M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f29_2);
                    M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f31_2);
                    M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f30_2);
                } else {
                    M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_12_rodata_D58;
                    M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_12_rodata_D58;
                    M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_12_rodata_D58;
                }
                M2C_FIELD(temp_r3, s16 *, 0xFC) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                M2C_FIELD(temp_r3, s16 *, 0xFE) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                M2C_FIELD(temp_r3, s16 *, 0x100) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
            }
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        }
    }
}
