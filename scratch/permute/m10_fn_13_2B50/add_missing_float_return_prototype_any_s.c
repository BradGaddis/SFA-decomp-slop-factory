#include "types.h"

extern s32 fn_13_2538();                                /* extern */
__declspec(section ".data") extern const f32 lbl_13_rodata_1C0;
__declspec(section ".data") extern f32 lbl_13_rodata_1C4;
__declspec(section ".data") extern f32 lbl_13_rodata_1C8;
__declspec(section ".data") extern f32 lbl_13_rodata_1CC;
__declspec(section ".data") extern f32 lbl_13_rodata_1D0;
__declspec(section ".data") extern f32 lbl_13_rodata_1D4;
__declspec(section ".data") extern f32 lbl_13_rodata_1D8;
__declspec(section ".data") extern f32 lbl_13_rodata_1DC;
extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_80385B08;

void fn_13_2B50(u8 * __restrict arg0) {
    u8 *self = arg0;
    M2C_UNK sp8;
    f32 temp_f1;
    s32 temp_r3;
    s32 temp_r29;
    u32 *temp_r3_2;
    void *temp_r4;
    u32 *phi_r3;
    s32 phi_r30;

    M2C_FIELD(self, f32 *, 0x164) = (f32) (M2C_FIELD(self, f32 *, 0x164) - lbl_80385B08);
    if ((s32) M2C_FIELD(self, s32 *, 0x34) != 0) {

    } else {
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(self, f32 *, 0x164) == lbl_13_rodata_1C0) {
            M2C_FIELD(self, f32 *, 0x164) = (f32) (lbl_13_rodata_1C4 + ((f32) fn_800203E4(0xBB8) / lbl_13_rodata_1C8));
            /* add `extern f32 fn_800203E4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r29 = fn_800203E4(0x1000) * 0x10;
            M2C_FIELD(self, f32 *, 0x100) = (f32) (M2C_FIELD(self, f32 *, 0x15C) * fn_8015EFD0(temp_r29));
            M2C_FIELD(self, f32 *, 0x108) = (f32) (M2C_FIELD(self, f32 *, 0x15C) * fn_8015F068(temp_r29));
            M2C_FIELD(self, f32 *, 0x104) = (f32) (M2C_FIELD(self, f32 *, 0x160) * ((f32) fn_800203E4(0x2710) / lbl_13_rodata_1CC));
            M2C_FIELD(self, f32 *, 0x100) = (f32) (M2C_FIELD(self, f32 *, 0x100) + M2C_FIELD(self, f32 *, 0x150));
            M2C_FIELD(self, f32 *, 0x104) = (f32) (M2C_FIELD(self, f32 *, 0x104) + M2C_FIELD(self, f32 *, 0x154));
            M2C_FIELD(self, f32 *, 0x108) = (f32) (M2C_FIELD(self, f32 *, 0x108) + M2C_FIELD(self, f32 *, 0x158));
        }
        if (fn_13_2538((s32) M2C_FIELD(self, f32 *, 0x168)) != 0) {
            M2C_FIELD(self, f32 *, 0x104) = (f32) lbl_13_rodata_1C8;
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        }
    }
    temp_f1 = M2C_FIELD(self, f32 *, 0x84);
    if (temp_f1 > lbl_13_rodata_1D0) {
        fn_8003CE84((u32) &lbl_802B2900, (u32) self);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        return;
    }
    temp_r4 = self + 0x100;
    fn_800208FC((u32) self, (u32) temp_r4, (u32) temp_r4, (u32) &sp8, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    M2C_FIELD(self, f32 *, 0x16C) = (f32) (M2C_FIELD(self, f32 *, 0x16C) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    phi_r30 = 0;
    if (M2C_FIELD(self, f32 *, 0x16C) == lbl_13_rodata_1C0) {
        M2C_FIELD(self, f32 *, 0x170) = (f32) (M2C_FIELD(self, f32 *, 0x170) - lbl_80385B08);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(self, f32 *, 0x170) == lbl_13_rodata_1C0) {
            temp_r3 = M2C_FIELD(self, s16 *, 0x174);
            if (temp_r3 > 0) {
                M2C_FIELD(self, s16 *, 0x174) = (s16) (temp_r3 - 1);
                M2C_FIELD(self, f32 *, 0x170) = (f32) (lbl_13_rodata_1D4 + ((f32) fn_800203E4(0xA) / lbl_13_rodata_1D8));
                phi_r30 = 1;
            } else {
                M2C_FIELD(self, s16 *, 0x174) = (s16) (fn_800203E4(2) + 3);
                M2C_FIELD(self, f32 *, 0x16C) = (f32) (lbl_13_rodata_1DC + ((f32) fn_800203E4(0x32) / lbl_13_rodata_1D8));
            }
        }
    }
    if (M2C_FIELD(self, s16 *, 0x178) == 0) {
  phi_r3 = temp_r3_2;
         temp_r3_2 = M2C_FIELD(self, u32 **, 0x17C);
        if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(self, u32 *, 0x180))) {

        } else {
            phi_r3 = NULL;
        }
        if (phi_r3 != NULL) {
            M2C_FIELD(phi_r3, f32 *, 0x80) = (f32) M2C_FIELD(self, f32 *, 0x80);
            M2C_FIELD(phi_r3, f32 *, 0x84) = (f32) M2C_FIELD(self, f32 *, 0x84);
            M2C_FIELD(phi_r3, f32 *, 0x88) = (f32) M2C_FIELD(self, f32 *, 0x88);
            M2C_FIELD(phi_r3, s32 *, 0x90) = (s32) M2C_FIELD(self, s32 *, 0x90);
            M2C_FIELD(phi_r3, s32 *, 0x94) = (s32) M2C_FIELD(self, s32 *, 0x94);
            M2C_FIELD(phi_r3, s32 *, 0x98) = (s32) M2C_FIELD(self, s32 *, 0x98);
            if (phi_r30 != 0) {
                fn_800469A8((u32) phi_r3);
            }
        }
        fn_8010B150(self + 0x80, (s32) M2C_FIELD(self, s16 *, 0x176));
    }
}
