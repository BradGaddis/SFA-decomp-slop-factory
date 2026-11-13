#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C1B0;
__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

u32 fn_801CAF1C(u32 arg0) {
    s32 *temp_r5;
    u32 temp_r30;
    void **temp_r29;
    void *temp_r4;
    u32 b0;

    temp_r5 = M2C_FIELD(arg0, s32 **, 0x1FFC);
    temp_r30 = M2C_FIELD(temp_r5, u32 *, 0);
    temp_r29 = M2C_FIELD(temp_r5, void ***, 4);
    if (temp_r30 == 0) {
        return 0U;
    }
    M2C_FIELD(&lbl_8036C1B0, s32 *, 0) = (s32) M2C_FIELD(temp_r5, s32 *, 8);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 4) = (s32) M2C_FIELD(temp_r5, s32 *, 0xC);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 8) = (s32) M2C_FIELD(temp_r5, s32 *, 0x10);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 0xC) = (s32) M2C_FIELD(temp_r5, s32 *, 0x14);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 0x10) = (s32) M2C_FIELD(temp_r5, s32 *, 0x18);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 0x14) = (s32) M2C_FIELD(temp_r5, s32 *, 0x1C);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 0x18) = (s32) M2C_FIELD(temp_r5, s32 *, 0x20);
    if (fn_801D7024() != 1) {
        fn_801A3310(temp_r30);
    } else {
        fn_801A2E68(*M2C_FIELD(arg0, s32 **, 0x1FFC));
        M2C_FIELD(&lbl_8036C3E8, u32 *, 0x200) = temp_r30;
    }
    temp_r4 = *temp_r29;
    M2C_FIELD(temp_r4, M2C_UNK (**)(void **, void *), 0xC)(temp_r29, temp_r4);
    fn_801DF868();
    return 0U;
}
