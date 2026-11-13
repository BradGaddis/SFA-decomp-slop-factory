#include "types.h"

M2C_UNK fn_11_381A0(M2C_UNK, f32 *, f32 *, f32 *, f32 *, f32, f32, f32, f32); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_14B0;
__declspec(section ".data") extern f32 lbl_11_rodata_14B8;
__declspec(section ".data") extern f32 lbl_11_rodata_14C8;
__declspec(section ".data") extern f32 lbl_11_rodata_14CC;
__declspec(section ".data") extern f32 lbl_11_rodata_14D0;
__declspec(section ".data") extern f32 lbl_11_rodata_14D4;
extern f32 lbl_80385B08;

void fn_11_373D8(void * __restrict arg0) {
    void *self = arg0;
    f32 temp_f4;

    temp_f4 = M2C_FIELD(self, f32 *, 0x10C);
    fn_11_381A0(2, &lbl_11_rodata_14D0, &lbl_11_rodata_14C8, &lbl_11_rodata_14B8, &lbl_11_rodata_14CC, lbl_11_rodata_14CC, lbl_11_rodata_14B8 * temp_f4, lbl_11_rodata_14C8 * temp_f4, lbl_11_rodata_14D0 * temp_f4);
    M2C_FIELD(self, f32 *, 0x114) = (f32) ((lbl_80385B08 * (lbl_11_rodata_14D4 * (f32) (fn_80015AB8(0) % 100))) + M2C_FIELD(self, f32 *, 0x114));
    M2C_FIELD(self, f32 *, 0x110) = (f32) (M2C_FIELD(self, f32 *, 0x110) + lbl_80385B08);
    if (M2C_FIELD(self, f32 *, 0x110) > lbl_11_rodata_14B0) {
        M2C_FIELD(self, f32 *, 0x110) = (f32) lbl_11_rodata_14B0;
        M2C_FIELD(self, s16 *, 0x100) = (s16) (M2C_FIELD(self, s16 *, 0x100) + 1);
    }
}
