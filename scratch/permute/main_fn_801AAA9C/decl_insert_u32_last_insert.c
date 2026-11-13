#include "types.h"

M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_803632C0;

void fn_801AAA9C(void) {
    void *temp_r3;
    u32 b0;

    if ((s32) M2C_FIELD(&lbl_803632C0, s32 *, 0) == 0) {
        memset((u8 *)&lbl_803632C0 + 0x298, 0, 0x20);
        memset((u8 *)&lbl_803632C0 + 0xD0, 0, 8);
        memset((u8 *)&lbl_803632C0 + 0xC8, 0, 8);
        memset((u8 *)&lbl_803632C0 + 0x34, 0, 8);
        memset((u8 *)&lbl_803632C0 + 0x2C, 0, 8);
        temp_r3 = (u8 *)&lbl_803632C0 + 0x2B8;
        M2C_FIELD(&lbl_803632C0, s32 *, 0x2B8) = 0;
        M2C_FIELD(temp_r3, s32 *, 4) = 0;
        M2C_FIELD(temp_r3, s32 *, 8) = 0;
        M2C_FIELD(temp_r3, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x10) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x14) = 0;
        M2C_FIELD(&lbl_803632C0, s32 *, 0x3C) = 0;
    }
    M2C_FIELD(&lbl_803632C0, s32 *, 0) = (s32) (M2C_FIELD(&lbl_803632C0, s32 *, 0) + 1);
}
