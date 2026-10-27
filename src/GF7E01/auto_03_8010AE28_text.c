#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802DCB10;
extern const f32 lbl_80385B08;
extern void *lbl_803863C0;
extern const f32 lbl_8038A0E8;
extern const f32 lbl_8038A130;
extern const f32 lbl_8038A134;

void fn_8010AE28(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA0) != 0) {
        M2C_FIELD(arg0, f32 *, 0xA4) = (f32) (M2C_FIELD(arg0, f32 *, 0xA4) + lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0xA4) > lbl_8038A130) {
            M2C_FIELD(arg0, s32 *, 0xA0) = 0;
            M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A0E8;
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0xA4) = (f32) (M2C_FIELD(arg0, f32 *, 0xA4) + lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0xA4) > lbl_8038A134) {
            M2C_FIELD(arg0, s32 *, 0xA0) = 1;
            M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A0E8;
        }
    }
    M2C_FIELD(arg0, s32 *, 0x94) = 1;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x9C) == (s32) M2C_FIELD(arg0, s32 *, 0x98)) {
        M2C_FIELD(arg0, s32 *, 0x94) = 0;
        M2C_FIELD(arg0, s32 *, 0x90) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x9C);
}

s32 fn_8010AEC8(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r3;
    void *temp_r7;

    if ((void *) lbl_803863C0 == NULL) {
        return -1;
    }
    M2C_FIELD(lbl_803863C0, s32 *, 0x9C) = (s32) (M2C_FIELD(lbl_803863C0, s32 *, 0x9C) + 1);
    if ((s32) M2C_FIELD(lbl_803863C0, s32 *, 0x94) != 0) {
        M2C_FIELD(lbl_803863C0, s32 *, 0x94) = 0;
        M2C_FIELD(lbl_803863C0, s32 *, 0x90) = 0;
    }
    temp_r0 = M2C_FIELD(lbl_803863C0, s32 *, 0x90);
    if (temp_r0 >= 4) {
        return -1;
    }
    temp_r7 = (u8 *)&lbl_802DCB10 + (temp_r0 << 5);
    M2C_FIELD(temp_r7, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(temp_r7, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(temp_r7, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(((u8 *)&lbl_802DCB10 + (M2C_FIELD(lbl_803863C0, s32 *, 0x90) << 5)), s32 *, 0x1C) = arg1;
    temp_r3 = M2C_FIELD(lbl_803863C0, s32 *, 0x90);
    M2C_FIELD(lbl_803863C0, s32 *, 0x90) = (s32) (temp_r3 + 1);
    return temp_r3;
}
