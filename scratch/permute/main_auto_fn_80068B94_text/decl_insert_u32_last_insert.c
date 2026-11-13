#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
extern s32 lbl_80385194;
extern f32 lbl_80385B00;
extern u8 *lbl_80385DD0;
extern f32 lbl_80385DE0;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DFC;
extern f32 lbl_80387E14;
extern f32 lbl_80387E28;
extern const f64 lbl_80387E30;
extern const f64 lbl_80387E38;

u32 fn_80068B94(u32 arg0, f32 farg0) {
    f32 temp_f30;
    f32 temp_f31;
    s32 var_r0;
    u32 b0;

    if (((s32) arg0 >= 0) && ((s32) arg0 < 4)) {
        var_r0 = lbl_80385194 - 1;
    } else {
        var_r0 = 0;
    }
    temp_f31 = M2C_FIELD(lbl_80385DD0, f32 *, 0x2C) * M2C_FIELD((lbl_80385DD0 + ((var_r0 * 4) & 0xC)), f32 *, 0x40) * ((lbl_80387E28 * (lbl_80385B00 - lbl_80387DE8)) + lbl_80387DE8) * lbl_80385DE0;
    temp_f30 = __fres((f32) ((lbl_80387E38 * fabs(fn_8015F068((s16) M2C_FIELD(((u8 *)&lbl_8029B2F0 + (arg0 * 0xBC)), s16 *, 0x14) >> 1))) + lbl_80387E30));
    return M2C_BITWISE(u32, (temp_f31 * (temp_f30 * ((lbl_80387E14 * fn_8015F068(0xE38)) + lbl_80387DFC))));
}
