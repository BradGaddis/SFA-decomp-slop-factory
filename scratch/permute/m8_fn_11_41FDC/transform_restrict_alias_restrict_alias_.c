#include "types.h"

extern const f32 lbl_11_rodata_1680;
extern const f32 lbl_11_rodata_168C;

extern f32 fn_8015EFD0(s32);
extern f32 fn_8015F068(s32);

void fn_11_41FDC(f32 * __restrict m, const f32 * __restrict v, s32 arg2) {
    f32 *self = m;
    f32 c = fn_8015EFD0(arg2);
    f32 s = fn_8015F068(arg2);
    f32 x = v[8];
    f32 z = v[2];
    f32 y = v[1];
    f32 k = lbl_11_rodata_168C - c;

    self[0] = c + k * x * x;
    self[1] = k * x * y + s * z;
    self[2] = k * x * z - s * y;
    self[3] = lbl_11_rodata_1680;
    self[4] = k * x * y - s * z;
    self[5] = c + k * y * y;
    self[6] = k * y * s + z * x;
    self[7] = lbl_11_rodata_1680;
    self[8] = k * x * z + s * y;
    self[9] = k * y * z - s * x;
    self[10] = c + k * z * z;
    self[11] = lbl_11_rodata_1680;
    self[12] = lbl_11_rodata_1680;
    self[13] = lbl_11_rodata_1680;
    self[14] = lbl_11_rodata_1680;
    self[15] = lbl_11_rodata_168C;
}
