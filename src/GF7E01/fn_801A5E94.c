#include "types.h"

extern void *memset(void *, int, u32);
__declspec(section ".rodata") extern u8 *volatile lbl_80217BB8[];
__declspec(section ".data") extern u8 lbl_80358BF8[];

void fn_801A5E94(void) {
    u8 *p = lbl_80358BF8;

    (void)lbl_80217BB8[0];
    if (M2C_FIELD(p, s32 *, 0) == 0) {
        memset(p + 0x538, 0, 0x440);
        memset(p + 0x138, 0, 0x400);
        memset(p + 0x34, 0xFF, 0x100);
        memset(p + 0x14, 0, 0x20);
        M2C_FIELD(p, s32 *, 0x10) = 0;
        M2C_FIELD(p, s32 *, 0x134) = 0;
        M2C_FIELD(p, s32 *, 0xC) = 0;
        M2C_FIELD(p, s32 *, 8) = 0;
        M2C_FIELD(p, s32 *, 4) = -1;
    }
    M2C_FIELD(p, s32 *, 0) = M2C_FIELD(p, s32 *, 0) + 1;
}
