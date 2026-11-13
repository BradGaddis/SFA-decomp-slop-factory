#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80299748;
extern u32 lbl_80385BA8;
extern M2C_UNK lbl_80385BAC;
extern M2C_UNK lbl_80385BB4;
extern M2C_UNK lbl_80385BBC;
extern const s32 lbl_80386CE0;
extern const s32 lbl_80386CE4;

void fn_80016744(void) {
    u32 unkspA;
    s32 spC;
    s32 sp8;
    void *temp_r3;
    void *temp_r8;
    u32 b0;

    sp8 = lbl_80386CE0;
    spC = lbl_80386CE4;
    temp_r8 = (u8 *)&lbl_80299748 + 0x2F0;
    temp_r3 = (u8 *)&lbl_80299748 + 0x290;
    lbl_80385BA8 = (u32) (u64) fn_80135BAC((u32) ((u8 *)&lbl_80299748 + 0x260), (u32) &lbl_80299748);
    M2C_FIELD(&lbl_80385BAC, s16 *, 0) = 0;
    M2C_FIELD(&lbl_80299748, s16 *, 0x2F0) = 0;
    M2C_FIELD(temp_r8, s16 *, 2) = (s16) sp8;
    M2C_FIELD(&lbl_80385BBC, s16 *, 0) = 1;
    M2C_FIELD(&lbl_80385BB4, s16 *, 0) = 0;
    M2C_FIELD(&lbl_80299748, s16 *, 0x290) = (s16) sp8;
    M2C_FIELD(&lbl_80385BAC, s16 *, 2) = 0;
    M2C_FIELD(temp_r8, s16 *, 0x400) = 0;
    M2C_FIELD(temp_r8, s16 *, 0x402) = unkspA;
    M2C_FIELD(&lbl_80385BBC, s16 *, 2) = 1;
    M2C_FIELD(&lbl_80385BB4, s16 *, 2) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x20) = unkspA;
    M2C_FIELD(&lbl_80385BAC, s16 *, 4) = 0;
    M2C_FIELD(temp_r8, s16 *, 0x800) = 0;
    M2C_FIELD(temp_r8, s16 *, 0x802) = (s16) spC;
    M2C_FIELD(&lbl_80385BBC, s16 *, 4) = 1;
    M2C_FIELD(&lbl_80385BB4, s16 *, 4) = 0;
    M2C_FIELD(temp_r3, s16 *, 0x40) = (s16) spC;
}
