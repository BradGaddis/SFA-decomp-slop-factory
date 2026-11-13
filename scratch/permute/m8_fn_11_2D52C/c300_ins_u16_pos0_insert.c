#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_1368;
__declspec(section ".data") extern f32 lbl_11_rodata_1404;

s32 fn_11_2D52C(u8 * __restrict arg0, void * __restrict arg1, s32 arg2) {
    u16 s0;
    u8 *self = arg0;
    s16 temp_r3_2;
    s16 temp_r4;
    u32 temp_r3;

    if ((u8) M2C_FIELD(arg1, u8 *, 0x2A) != 0) {
        return 0;
    }
    if ((u16) M2C_FIELD(arg1, u16 *, 0x28) != 0x17) {
        M2C_FIELD(self, s16 *, 0x3A0) = 0;
        if ((s16) M2C_FIELD(self, s16 *, 0x192) != 0) {
            temp_r3 = fn_8001EEC0((u32) arg1, (u32) arg1);
            M2C_FIELD(self, s16 *, 0x18C) = 4;
            M2C_FIELD(self, u16 *, 0xE2) = (u16) (M2C_FIELD(self, u16 *, 0xE2) + temp_r3);
            M2C_FIELD(self, s16 *, 0xDE) = (s16) (M2C_FIELD(self, s16 *, 0xDE) - temp_r3);
            M2C_FIELD(self, s16 *, 0x3A0) = 0;
            temp_r4 = M2C_FIELD(self, s16 *, 0xDE);
            if (temp_r4 <= 0) {
                M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) & 0xFFFFFFFD);
                M2C_FIELD(self, s16 *, 0x172) = 7;
                M2C_FIELD(self, s32 *, 0x178) = 0x12C00;
                fn_8001D1FC();
                fn_80020FD4((u32) self);
            } else {
                temp_r3_2 = M2C_FIELD(self, s16 *, 0x232);
                if (temp_r4 <= temp_r3_2) {
                    M2C_FIELD(self, s16 *, 0x232) = (s16) (temp_r3_2 - 0x4B0);
                    M2C_FIELD(self, s16 *, 0x172) = 6;
                    M2C_FIELD(self, s32 *, 0x178) = 0xB400;
                }
            }
            fn_8009145C(0x36U, (u32) (self + 0x104), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_1404, lbl_11_rodata_1368);
            fn_800EB088(arg2 + 8, (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U);
        }
    }
    return 0;
}
