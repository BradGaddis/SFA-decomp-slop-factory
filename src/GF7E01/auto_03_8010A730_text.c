#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802DC610;
extern void *__restrict lbl_803863B8;

s32 fn_8010A730(void *__restrict arg0, f32 farg0) {
    s32 temp_r0;
    s32 temp_r3;
    void *__restrict temp_r6;

    if ((void *) lbl_803863B8 == NULL) {
        return 0;
    }
    M2C_FIELD(lbl_803863B8, s32 *, 0x9C) = (s32) (M2C_FIELD(lbl_803863B8, s32 *, 0x9C) + 1);
    if ((s32) M2C_FIELD(lbl_803863B8, s32 *, 0x90) != 0) {
        M2C_FIELD(lbl_803863B8, s32 *, 0x90) = 0;
        M2C_FIELD(lbl_803863B8, s32 *, 0x94) = 0;
    }
    temp_r0 = M2C_FIELD(lbl_803863B8, s32 *, 0x94);
    if (temp_r0 == 0x20) {
        return -1;
    }
    temp_r6 = (u8 *)&lbl_802DC610 + (temp_r0 << 5);
    M2C_FIELD(temp_r6, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(temp_r6, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(temp_r6, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(((u8 *)&lbl_802DC610 + (M2C_FIELD(lbl_803863B8, s32 *, 0x94) << 5)), f32 *, 0x1C) = farg0;
    temp_r3 = M2C_FIELD(lbl_803863B8, s32 *, 0x94);
    M2C_FIELD(lbl_803863B8, s32 *, 0x94) = (s32) (temp_r3 + 1);
    return temp_r3;
}
