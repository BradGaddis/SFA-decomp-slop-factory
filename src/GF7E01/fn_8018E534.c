#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80328460;
extern s32 lbl_80386B30;
extern const f32 lbl_8038B048;

u32 fn_8018E534(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r5_2;
    void *temp_r3;
    void *temp_r5;

    if (((s32) arg0 >= (s32) lbl_80386B30) || ((s32) arg0 < 0)) {
        return 0x8000000AU;
    }
    temp_r5_2 = arg0 * 0x114;
    temp_r3 = (u8 *)&lbl_80328460 + temp_r5_2;
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x4C) != 0U) {
        M2C_FIELD(temp_r3, s16 *, 0x14) = (s16) (lbl_8038B048 * M2C_FIELD(temp_r3, f32 *, 0xDC));
    } else {
        M2C_FIELD(temp_r3, s16 *, 0x14) = 0;
    }
    temp_r5 = (u8 *)&lbl_80328460 + temp_r5_2;
    M2C_FIELD(arg1, s32 *, 0) = *(s32 *)((u8 *)&lbl_80328460 + temp_r5_2);
    M2C_FIELD(arg1, s32 *, 4) = (s32) M2C_FIELD(temp_r5, s32 *, 4);
    M2C_FIELD(arg1, u8 *, 8) = (u8) M2C_FIELD(temp_r5, u8 *, 8);
    M2C_FIELD(arg1, u8 *, 9) = (u8) M2C_FIELD(temp_r5, u8 *, 9);
    M2C_FIELD(arg1, s32 *, 0xC) = (s32) M2C_FIELD(temp_r5, s32 *, 0xC);
    M2C_FIELD(arg1, u16 *, 0x10) = (u16) M2C_FIELD(temp_r5, u16 *, 0x10);
    M2C_FIELD(arg1, s16 *, 0x12) = (s16) M2C_FIELD(temp_r5, s16 *, 0x12);
    M2C_FIELD(arg1, s16 *, 0x14) = (s16) M2C_FIELD(temp_r5, s16 *, 0x14);
    M2C_FIELD(arg1, s16 *, 0x16) = (s16) (M2C_FIELD(temp_r5, s16 *, 0x16) + M2C_FIELD(temp_r5, s32 *, 0xD8));
    M2C_FIELD(arg1, s32 *, 0x18) = (s32) M2C_FIELD(temp_r5, s32 *, 0x18);
    M2C_FIELD(arg1, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r5, s32 *, 0x1C);
    M2C_FIELD(arg1, s32 *, 0x20) = (s32) M2C_FIELD(temp_r5, s32 *, 0x20);
    M2C_FIELD(arg1, s32 *, 0x24) = (s32) M2C_FIELD(temp_r5, s32 *, 0x24);
    M2C_FIELD(arg1, s32 *, 0x28) = (s32) M2C_FIELD(temp_r5, s32 *, 0x28);
    return (u32) M2C_FIELD(temp_r5, u16 *, 0x10);
}
