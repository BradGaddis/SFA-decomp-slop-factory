#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C1B0;

void fn_801CBF9C(void *arg0) {
    M2C_FIELD(&lbl_8036C1B0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 0);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 8) = (s32) ((M2C_FIELD(arg0, s32 *, 8) + 0x1F) & 0xFFFFFFE0);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0x10);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(&lbl_8036C1B0, s32 *, 0x18) = (s32) ((M2C_FIELD(arg0, s32 *, 0x18) + 0x1F) & 0xFFFFFFE0);
}
