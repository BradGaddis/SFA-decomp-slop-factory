#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802DCB90;
extern void *lbl_803863C8;

void fn_8010B120(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x94) = 1;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x9C) == (s32) M2C_FIELD(arg0, s32 *, 0x98)) {
        M2C_FIELD(arg0, s32 *, 0x94) = 0;
        M2C_FIELD(arg0, s32 *, 0x90) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x9C);
}

s32 fn_8010B150(void *arg0, s32 arg1) {
    s32 temp_r0;
    void *temp_r7;

    if ((void *) lbl_803863C8 == NULL) {
        return -1;
    }
    M2C_FIELD(lbl_803863C8, s32 *, 0x9C) = (s32) (M2C_FIELD(lbl_803863C8, s32 *, 0x9C) + 1);
    if ((s32) M2C_FIELD(lbl_803863C8, s32 *, 0x94) != 0) {
        M2C_FIELD(lbl_803863C8, s32 *, 0x94) = 0;
        M2C_FIELD(lbl_803863C8, s32 *, 0x90) = 0;
    }
    temp_r0 = M2C_FIELD(lbl_803863C8, s32 *, 0x90);
    if (temp_r0 == 6) {
        return -1;
    }
    temp_r7 = (u8 *)&lbl_802DCB90 + (temp_r0 << 5);
    M2C_FIELD(temp_r7, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(temp_r7, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(temp_r7, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(((u8 *)&lbl_802DCB90 + (M2C_FIELD(lbl_803863C8, s32 *, 0x90) << 5)), s32 *, 0x1C) = arg1;
    M2C_FIELD(lbl_803863C8, s32 *, 0x90) = (s32) (M2C_FIELD(lbl_803863C8, s32 *, 0x90) + 1);
    return M2C_FIELD(lbl_803863C8, s32 *, 0x90);
}
