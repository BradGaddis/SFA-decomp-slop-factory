#include "types.h"

u64 memset(s32 *, M2C_UNK, M2C_UNK);                /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_16D0;
__declspec(section ".data") extern f32 lbl_11_rodata_16D4;
__declspec(section ".data") extern f64 lbl_11_rodata_16E8;
__declspec(section ".data") extern f32 lbl_11_rodata_16F8;
__declspec(section ".data") extern f32 lbl_11_rodata_16FC;

void fn_11_43248(s32 arg0, void * __restrict arg1, u16 arg2) {
    void *self = arg1;
    s8 sp32;
    u16 sp30;
    s32 sp2C;
    s8 sp28;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    s32 sp8;
    f32 temp_f2;
    u32 temp_r3;
    u32 temp_r4;

    temp_r4 = (u32) memset(&sp8, 0, 0x2C);
    sp30 = arg2;
    temp_r3 = fn_8001F194((u32) arg2, temp_r4);
    sp8 = arg0;
    sp2C = 0x670;
    sp28 = 1;
    spC = M2C_FIELD(self, f32 *, 0);
    sp10 = M2C_FIELD(self, f32 *, 4);
    sp14 = M2C_FIELD(self, f32 *, 8);
    sp32 = 4;
    temp_f2 = (f32) M2C_FIELD(temp_r3, s16 *, 6);
    sp18 = temp_f2 / lbl_11_rodata_16D4;
    fn_800CDEF4(0U, (u32) arg2, 0x1EU, (u32) self, 0U, 1U, lbl_11_rodata_16F8, temp_f2, (f32) lbl_11_rodata_16E8, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    fn_80025264((u32) &sp8, M2C_BITWISE(f32, fn_8009145C(0x81U, (u32) self, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_16FC, lbl_11_rodata_16D0)));
}
