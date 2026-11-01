#include "types.h"

u32 fn_8009FA0C(u32);
void fn_801958C4(u32);
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B00;
extern const f32 lbl_80389144;

u32 fn_800C3174(u8 *arg0) {
    s32 temp_r0;
    s32 temp_old;
    f32 temp_f0;
    f32 temp_f2;

    if (M2C_FIELD(arg0, s32 *, 0x34) != (temp_r0 = M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        M2C_FIELD(arg0, s32 *, 0x34) = temp_r0;
        if (temp_r0 == 0) {
            M2C_FIELD(arg0, f32 *, 0x7C) = (f32)(lbl_80385AF4 * 2);
        } else {
            M2C_FIELD(arg0, s8 *, 0x6A) = 1;
            fn_801958C4(1U);
        }
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x7C);
    if ((temp_f2 != lbl_80389144) && !(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        temp_f0 = temp_f2 - lbl_80385B00;
        M2C_FIELD(arg0, f32 *, 0x7C) = temp_f0;
        if (temp_f0 <= lbl_80389144) {
            M2C_FIELD(arg0, f32 *, 0x7C) = lbl_80389144;
            M2C_FIELD(arg0, s8 *, 0x6A) = 0;
            fn_801958C4(0U);
        }
    }
    return fn_8009FA0C((u32)arg0);
}
