#include "types.h"

s32 fn_11_3B674(void *, s32);                       /* extern */
f32 fn_11_3C7F8(s32, void *, f32 *, f32);           /* extern */
f32 fn_11_3E4E8(f32);                               /* extern */
M2C_UNK fn_8015D214(s32);                           /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_9E8;
__declspec(section ".data") extern f32 lbl_11_rodata_9EC;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_9F0;
__declspec(section ".data") extern f32 lbl_11_rodata_9FC;
__declspec(section ".data") extern f32 lbl_11_rodata_A00;
__declspec(section ".data") extern f32 lbl_11_rodata_A04;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_A08;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_A14;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_A20;
__declspec(section ".data") extern f32 lbl_11_rodata_A2C;
__declspec(section ".data") extern f32 lbl_11_rodata_A30;
__declspec(section ".data") extern f32 lbl_11_rodata_A34;
__declspec(section ".data") extern f32 lbl_11_rodata_A38;
extern M2C_UNK lbl_80223480;
extern const f32 lbl_80385B08;

void fn_11_D3A8(u8 * __restrict arg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 *self = arg0;
    M2C_UNK sp34;
    M2C_UNK sp28;
    M2C_UNK sp1C;
    M2C_UNK sp10;
    f32 sp8;
    f32 temp_f1;
    f32 var_f1;
    f32 var_f30;
    f32 var_f31;
    s32 temp_r0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    void *temp_r4;
    u32 b0;
    u32 temp_ret_2;

    u32 saved_reg_f30;
    u32 saved_reg_f31;
    var_f30 = saved_reg_f30;
    var_f31 = saved_reg_f31;
    temp_f1 = M2C_FIELD(self, f32 *, 0x17C);
    temp_r4 = self + 0x120;
    M2C_FIELD(self, f32 *, 0x17C) = (f32) (temp_f1 - lbl_80385B08);
    fn_800208FC((u32) self, (u32) temp_r4, (u32) temp_r4, (u32) &sp8, temp_f1, farg1, farg2, farg3, farg4);
    fn_8003B000((u32) &lbl_11_rodata_9F0, sp8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    switch (temp_r0) {                              /* irregular */
    case 0:
        M2C_FIELD(self, f32 *, 0x138) = (f32) lbl_11_rodata_9FC;
        M2C_FIELD(self, f32 *, 0x134) = (f32) lbl_11_rodata_A00;
        fn_11_3C7F8(M2C_FIELD(self, s32 *, 0x180), self + 0x120, &lbl_11_rodata_9FC, lbl_11_rodata_9FC);
        M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        /* fallthrough */
    case 1:
        if (M2C_FIELD(self, f32 *, 0x17C) < lbl_11_rodata_9EC) {
            M2C_FIELD(self, f32 *, 0x17C) = (f32) lbl_11_rodata_A04;
            temp_ret = fn_8001DB04(0U);
            temp_r3 = temp_ret;
            var_f1 = M2C_BITWISE(f32, fn_8003B000((u32) &lbl_11_rodata_A08, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
            if ((temp_r3) && ((u8) M2C_FIELD(temp_r3, u8 *, 4) == 6)) {
                fn_8015E8A8(&sp28, self + 0x80, temp_r3 + 0x80);
                var_f31 = M2C_BITWISE(f32, fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                fn_8015D214(temp_r3 + 0x40);
                fn_8015EAE8(&sp34, &lbl_80223480);
  var_f30 = var_f1 / var_f31;
                 var_f1 = fn_8015ECBC(&sp34, &sp28);
            }
            fn_8003B000((u32) &lbl_11_rodata_A08, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            if (temp_r3) {
                fn_8003B000((u32) &lbl_11_rodata_A14, var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                fn_8003B000((u32) &lbl_11_rodata_A20, var_f30, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                if ((var_f31 < lbl_11_rodata_A2C) && (var_f30 > lbl_11_rodata_A30)) {
                    M2C_FIELD(self, s32 *, 0x34) = 2;
                }
            }
        } else {
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (sp8 == lbl_11_rodata_A34) {
                M2C_FIELD(self, s32 *, 0x34) = 0;
            }
        }
        break;
    case 2:
        M2C_FIELD(self, f32 *, 0x138) = (f32) lbl_11_rodata_A00;
        M2C_FIELD(self, f32 *, 0x134) = (f32) lbl_11_rodata_A38;
        M2C_FIELD(self, f32 *, 0x17C) = (f32) (lbl_11_rodata_A04 + ((f32) fn_800203E4(0xAU, fn_11_3C7F8(M2C_FIELD(self, s32 *, 0x180), self + 0x120, &lbl_11_rodata_A00, lbl_11_rodata_A00), M2C_ERROR(/* Read from unset register $f2 */)) / lbl_11_rodata_A34));
        M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        break;
    case 3:
        if (M2C_FIELD(self, f32 *, 0x17C) < lbl_11_rodata_9EC) {
            temp_ret_2 = fn_8001DB04(0U);
            temp_r3_2 = temp_ret_2;
            fn_8003B000((u32) &lbl_11_rodata_A08, M2C_BITWISE(f32, temp_ret_2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            if ((temp_r3_2) && ((u8) M2C_FIELD(temp_r3_2, u8 *, 4) == 6)) {
                fn_8015E8A8(&sp10, self + 0x80, temp_r3_2 + 0x80);
                var_f30 = M2C_BITWISE(f32, fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                fn_8015D214(temp_r3_2 + 0x40);
                fn_8015EAE8(&sp1C, &lbl_80223480);
                /* add `extern f32 fn_8015ECBC(s32);` at file scope if retail shows a bare `bl` with no conversion */
                var_f31 = fn_8015ECBC(&sp1C, &sp10) / var_f30;
            }
            M2C_FIELD(self, s32 *, 0x34) = 2;
            if ((temp_r3_2 != 0) && (var_f30 > lbl_11_rodata_A2C) && (var_f31 < lbl_11_rodata_A30)) {
                M2C_FIELD(self, s32 *, 0x34) = 0;
            }
        }
        break;
    }
    if (fn_11_3B674(self, M2C_FIELD(self, s32 *, 0x180)) == 0) {
        fn_8001F770((u32) self);
        M2C_FIELD(self, f32 *, 0x184) = fn_11_3E4E8(M2C_FIELD(self, f32 *, 0x184));
        if ((u16) M2C_FIELD(self, u16 *, 0xE2) != 0) {
            fn_8009145C(0x36U, (u32) (self + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_9E8, lbl_11_rodata_9EC);
            M2C_FIELD(self, u16 *, 0xE2) = 0U;
            M2C_FIELD(self, f32 *, 0x170) = (f32) lbl_11_rodata_A04;
            M2C_FIELD(self, f32 *, 0x184) = (f32) lbl_11_rodata_9E8;
        }
    }
}
