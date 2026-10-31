#include "types.h"

extern void fn_801A665C(void);
extern void *memset(void *, int, u32);
__declspec(section ".data") extern u8 lbl_80358BF8[];

void fn_801A5DF8(void) {
    u8 *p = lbl_80358BF8;
    s32 temp_r0;

    temp_r0 = M2C_FIELD(p, s32 *, 0) - 1;
    M2C_FIELD(p, s32 *, 0) = temp_r0;
    if (temp_r0 == 0) {
        fn_801A665C();
        M2C_FIELD(p, s32 *, 4) = -1;
        M2C_FIELD(p, s32 *, 8) = 0;
        M2C_FIELD(p, s32 *, 0xC) = 0;
        M2C_FIELD(p, s32 *, 0x134) = 0;
        M2C_FIELD(p, s32 *, 0x10) = 0;
        memset(p + 0x14, 0, 0x20);
        memset(p + 0x34, 0xFF, 0x100);
        memset(p + 0x138, 0, 0x400);
        memset(p + 0x538, 0, 0x440);
    }
}
