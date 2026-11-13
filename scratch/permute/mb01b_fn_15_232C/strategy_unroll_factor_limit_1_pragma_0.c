#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_15_bss_0;
__declspec(section ".data") extern f32 lbl_15_rodata_120;
__declspec(section ".data") extern f32 lbl_15_rodata_130;
__declspec(section ".data") extern f32 lbl_15_rodata_C0;
__declspec(section ".data") extern f32 lbl_15_rodata_EC;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385B04;
extern f32 lbl_80385B08;

void fn_15_232C(u8 * __restrict arg0, s32 arg4) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f31;
    s32 temp_r0;

    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 < 0) {

            } else {
                M2C_FIELD(self, f32 *, 0x12C) = (f32) (M2C_FIELD(self, f32 *, 0x12C) - lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(self, f32 *, 0x12C) == lbl_15_rodata_C0) {
                    M2C_FIELD(self, f32 *, 0x128) = (f32) lbl_15_rodata_C0;
                    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
                }
            }
            goto block_17;
        }
        if (temp_r0 < 3) {
            M2C_FIELD(self, f32 *, 0x128) = (f32) ((lbl_80385B08 * lbl_15_rodata_130) + M2C_FIELD(self, f32 *, 0x128));
            if (M2C_FIELD(self, f32 *, 0x128) > lbl_15_rodata_EC) {
                fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
                return;
            }
            fn_8003B898(self + 0x80, self + 0x10C, self + 0x118, 0, arg4);
            temp_f31 = M2C_FIELD(self, f32 *, 0x124);
            temp_f1 = memset(&lbl_15_bss_0, 0, 0x2C);
            M2C_FIELD(&lbl_15_bss_0, void **, 0) = self;
            M2C_FIELD(&lbl_15_bss_0, s32 *, 0x24) = 0x2F0;
            M2C_FIELD(&lbl_15_bss_0, s8 *, 0x20) = 1;
            M2C_FIELD(&lbl_15_bss_0, f32 *, 4) = (f32) M2C_FIELD(self, f32 *, 0x80);
            M2C_FIELD(&lbl_15_bss_0, f32 *, 8) = (f32) M2C_FIELD(self, f32 *, 0x84);
            M2C_FIELD(&lbl_15_bss_0, f32 *, 0xC) = (f32) M2C_FIELD(self, f32 *, 0x88);
            M2C_FIELD(&lbl_15_bss_0, f32 *, 0x10) = temp_f31;
            M2C_FIELD(&lbl_15_bss_0, s16 *, 0x28) = 0x3F;
            M2C_FIELD(&lbl_15_bss_0, s8 *, 0x2A) = 5;
            fn_80025494((u32) &lbl_15_bss_0, temp_f1);
            if (((s8) M2C_FIELD(self, u8 *, 0x138) == 0) && (M2C_FIELD(self, f32 *, 0x88) < lbl_15_rodata_120)) {
                M2C_FIELD(self, u8 *, 0x138) = 1U;
                fn_800911D4(0x59U, (u32) (self + 0x80), 0U, (u32) self, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_15_rodata_EC, lbl_15_rodata_EC);
            }
            goto block_17;
        }
        goto block_17;
    }
    M2C_FIELD(self, f32 *, 0x128) = (f32) (M2C_FIELD(self, f32 *, 0x128) + (lbl_80385B08 / M2C_FIELD(self, f32 *, 0x130)));
    if (M2C_FIELD(self, f32 *, 0x128) > lbl_15_rodata_EC) {
        M2C_FIELD(self, f32 *, 0x128) = (f32) lbl_15_rodata_EC;
    }
    fn_8003B898(self + 0x80, self + 0x100, self + 0x10C, 6, arg4);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(self, f32 *, 0x128) == lbl_15_rodata_EC) {
        M2C_FIELD(self, f32 *, 0x128) = (f32) lbl_15_rodata_C0;
        M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
    }
block_17:
    M2C_FIELD(self, s32 *, 0x90) = (s32) (M2C_FIELD(self, s32 *, 0x90) + ((s32) (M2C_FIELD(self, s32 *, 0x134) * lbl_80385B04) >> 8));
}
