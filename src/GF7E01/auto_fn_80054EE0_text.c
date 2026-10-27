#include "types.h"

u32 fn_80044C18(void *, s32, s32, s32);                           /* extern */
extern const f32 lbl_80387918;

s32 fn_80054EE0(void *arg0, s32 arg1, s32 arg2) {
    if (M2C_FIELD(arg0, s16 *, 0x268) <= 0) {
        return 0;
    }
    if (M2C_FIELD(arg0, f32 *, 0x27C) > lbl_80387918) {
        return 0;
    }
    if (fn_80044C18(arg0, arg1, arg2, 2) != 0U) {
        M2C_FIELD(arg0, f32 *, 0x27C) = (f32) M2C_FIELD(arg0, f32 *, 0x280);
        M2C_FIELD(arg0, f32 *, 0x30C) = (f32) lbl_80387918;
        M2C_FIELD(arg0, f32 *, 0x308) = (f32) lbl_80387918;
        M2C_FIELD(arg0, f32 *, 0x2E8) = (f32) lbl_80387918;
        M2C_FIELD(arg0, u8 *, 0x2EC) = (u8) (M2C_FIELD(arg0, u8 *, 0x2EC) + 1);
        M2C_FIELD(arg0, s8 *, 0x2ED) = 1;
        M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) M2C_FIELD(arg0, f32 *, 0x2F4);
    }
    return 0;
}
