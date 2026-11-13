#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_14B0;
__declspec(section ".data") extern const f32 lbl_11_rodata_14C0;
extern f32 lbl_80385B08;

void fn_11_37C60(void * __restrict arg0) {
    void *self = arg0;
    f32 temp_f1;
    s32 phi_r6;
    u8 *phi_r7;
    u8 *phi_r8;
    u8 *phi_r9;

    temp_f1 = M2C_FIELD(self, f32 *, 0x110);
    if (temp_f1 < lbl_11_rodata_14B0) {
        M2C_FIELD(self, f32 *, 0x108) = temp_f1;
        if (M2C_FIELD(self, f32 *, 0x108) < lbl_11_rodata_14C0) {
            M2C_FIELD(self, f32 *, 0x108) = (f32) lbl_11_rodata_14C0;
        }
    } else {
        M2C_FIELD(self, f32 *, 0x108) = (f32) lbl_11_rodata_14B0;
    }
    phi_r6 = 0;
    phi_r7 = self;
    phi_r8 = self;
    phi_r9 = self;
loop_6:
    if (phi_r6 < (s16) M2C_FIELD(self, s16 *, 0x126)) {
        M2C_FIELD(phi_r7, f32 *, 0x268) = (f32) -((M2C_FIELD(self, f32 *, 0x11C) * lbl_80385B08) - M2C_FIELD(phi_r7, f32 *, 0x268));
        M2C_FIELD(phi_r8, f32 *, 0x148) = (f32) (M2C_FIELD(phi_r8, f32 *, 0x148) + (M2C_FIELD(phi_r7, f32 *, 0x264) * lbl_80385B08));
        M2C_FIELD(phi_r8, f32 *, 0x14C) = (f32) (M2C_FIELD(phi_r8, f32 *, 0x14C) + (M2C_FIELD(phi_r7, f32 *, 0x268) * lbl_80385B08));
        M2C_FIELD(phi_r8, f32 *, 0x150) = (f32) (M2C_FIELD(phi_r8, f32 *, 0x150) + (M2C_FIELD(phi_r7, f32 *, 0x26C) * lbl_80385B08));
        M2C_FIELD(phi_r7, f32 *, 0x264) = (f32) (M2C_FIELD(phi_r7, f32 *, 0x264) + (M2C_FIELD(phi_r7, f32 *, 0x2F4) * lbl_80385B08));
        M2C_FIELD(phi_r7, f32 *, 0x268) = (f32) (M2C_FIELD(phi_r7, f32 *, 0x268) + (M2C_FIELD(phi_r7, f32 *, 0x2F8) * lbl_80385B08));
        M2C_FIELD(phi_r7, f32 *, 0x26C) = (f32) (M2C_FIELD(phi_r7, f32 *, 0x26C) + (M2C_FIELD(phi_r7, f32 *, 0x2FC) * lbl_80385B08));
        M2C_FIELD(phi_r8, s16 *, 0x154) = (s16) (M2C_FIELD(phi_r8, s16 *, 0x154) + M2C_FIELD(phi_r9, s16 *, 0x384));
        M2C_FIELD(phi_r8, s16 *, 0x156) = (s16) (M2C_FIELD(phi_r8, s16 *, 0x156) + M2C_FIELD(phi_r9, s16 *, 0x386));
        M2C_FIELD(phi_r8, s16 *, 0x158) = (s16) (M2C_FIELD(phi_r8, s16 *, 0x158) + M2C_FIELD(phi_r9, s16 *, 0x388));
        phi_r6 += 1;
        phi_r7 += 0xC;
        phi_r8 += 0x18;
        phi_r9 += 6;
        goto loop_6;
    }
    M2C_FIELD(self, f32 *, 0x110) = (f32) (M2C_FIELD(self, f32 *, 0x110) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(self, f32 *, 0x110) == lbl_11_rodata_14C0) {
        M2C_FIELD(self, s16 *, 0x100) = (s16) (M2C_FIELD(self, s16 *, 0x100) + 1);
    }
}
