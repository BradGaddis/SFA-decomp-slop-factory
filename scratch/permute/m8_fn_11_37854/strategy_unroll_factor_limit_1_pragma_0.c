#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_11_381A0(M2C_UNK, f32 *, f32 *, f32 *, f32 *, f32, f32, f32, f32); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_14B0;
__declspec(section ".data") extern f32 lbl_11_rodata_14B4;
__declspec(section ".data") extern f32 lbl_11_rodata_14B8;
__declspec(section ".data") extern f32 lbl_11_rodata_14C0;
__declspec(section ".data") extern f32 lbl_11_rodata_14CC;
__declspec(section ".data") extern f32 lbl_11_rodata_14E0;
__declspec(section ".data") extern f32 lbl_11_rodata_14E4;
__declspec(section ".data") extern f32 lbl_11_rodata_14F0;
extern f32 lbl_80385B08;

void fn_11_37854(u8 * __restrict arg0) {
    u8 *self = arg0;
    if (M2C_FIELD(self, f32 *, 0x110) > lbl_11_rodata_14E0) {
        fn_11_381A0(0, &lbl_11_rodata_14E4, &lbl_11_rodata_14F0, &lbl_11_rodata_14B0, &lbl_11_rodata_14CC, lbl_11_rodata_14CC, lbl_11_rodata_14B0, lbl_11_rodata_14F0, lbl_11_rodata_14E4);
    }
    M2C_FIELD(self, f32 *, 0x118) = (f32) (M2C_FIELD(self, f32 *, 0x118) + lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(self, f32 *, 0x118) == lbl_11_rodata_14E0) {
        M2C_FIELD(self, f32 *, 0x118) = (f32) lbl_11_rodata_14C0;
        fn_8009145C(0x39U, (u32) (self + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_14B8, lbl_11_rodata_14C0);
    }
    M2C_FIELD(self, f32 *, 0x110) = (f32) (M2C_FIELD(self, f32 *, 0x110) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(self, f32 *, 0x110) == lbl_11_rodata_14C0) {
        M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_11_rodata_14B4;
        M2C_FIELD(self, s16 *, 0x100) = (s16) (M2C_FIELD(self, s16 *, 0x100) + 1);
    }
}
