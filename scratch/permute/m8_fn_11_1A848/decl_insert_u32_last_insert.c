#include "types.h"

M2C_UNK fn_11_3C2E4(M2C_UNK);                       /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_E90;
__declspec(section ".data") extern f32 lbl_11_rodata_E98;

s32 fn_11_1A848(u8 * __restrict arg0, u32 arg1, s32 arg2) {
    u8 *self = arg0;
    s16 temp_r0;
    u32 temp_r3;
    void *temp_r7;
    u32 b0;

    if (M2C_FIELD(self, u16 *, 0x122) & 0x1000) {
        fn_11_3C2E4(0x23);
        return 0;
    }
    temp_r3 = fn_8001EEC0(arg1, arg1);
    temp_r0 = M2C_FIELD(self, s16 *, 0xDE);
    if (temp_r0 > 0) {
        M2C_FIELD(self, s16 *, 0xDE) = (s16) (temp_r0 - temp_r3);
        M2C_FIELD(self, f32 *, 0xE8) = (f32) lbl_11_rodata_E90;
        fn_800EB088(arg2 + 8, (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U);
        if ((s16) M2C_FIELD(self, s16 *, 0xDE) <= 0) {
            M2C_FIELD(self, s16 *, 0xDE) = 0;
            M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) & 0xFFFFFFFD);
            temp_r7 = M2C_FIELD(self, void **, 0x1A0);
            M2C_FIELD(temp_r7, u16 *, 6) = (u16) (M2C_FIELD(temp_r7, u16 *, 6) & 0xFFFFFFFD);
            fn_80020FD4((u32) self);
            return 1;
        }
        fn_8009145C(0x36U, (u32) (self + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_E90, lbl_11_rodata_E98);
        goto block_6;
    }
block_6:
    return 0;
}
