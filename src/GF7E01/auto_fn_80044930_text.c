#include "types.h"

u32 fn_80044C18(void *);                            /* extern */
extern const f32 lbl_803876A8;

s32 fn_80044930(void *arg0) {
    s32 temp_r6;
    u8 *temp_r31;
    void *temp_r3;

    temp_r6 = M2C_FIELD(arg0, s32 *, 0xE4);
    temp_r31 = M2C_FIELD(arg0, void **, 0x10);
    if (((s16 *) (temp_r31 + 0x264))[temp_r6] <= 0) {
        return 0;
    }
    if (((f32 *) (temp_r31 + 0x274))[temp_r6] > lbl_803876A8) {
        return 0;
    }
    if (fn_80044C18(temp_r31) != 0U) {
        ((f32 *) (temp_r31 + 0x274))[M2C_FIELD(arg0, s32 *, 0xE4)] = (f32) M2C_FIELD(temp_r31, f32 *, 0x280);
        if ((u8) M2C_FIELD(temp_r31, u8 *, 0x100) == 1) {
            temp_r3 = M2C_FIELD(arg0, void **, 0x10);
            M2C_FIELD(temp_r3, s8 *, 0x2ED) = 1;
            M2C_FIELD(temp_r3, f32 *, 0x2F0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2F4);
        }
    }
    return 0;
}
