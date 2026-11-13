#include "types.h"

__declspec(section ".data") extern u8 lbl_803632C0;

extern void memset[0](void *, int, u32);

void fn_801AA9D4(void)
{
    u8 *p = &lbl_803632C0;

    *(s32 *)p = *(s32 *)p - 1;
    if (*(s32 *)p == 0) {
        memset(p + 0x298, 0, 0x20);
        memset(p + 0xD0, 0, 8);
        memset(p + 0xC8, 0, 8);
        memset(p + 0x34, 0, 8);
        memset(p + 0x2C, 0, 8);
        *(s32 *)(p + 0x2B8) = 0;
        *(s32 *)(p + 0x2BC) = 0;
        *(s32 *)(p + 0x2C0) = 0;
        *(s32 *)(p + 0x2C4) = 0;
        *(s32 *)(p + 0x2C8) = 0;
        *(s32 *)(p + 0x2CC) = 0;
        *(s32 *)(p + 0x3C) = 0;
        memset(p + 0xC0, 0, 8);
    }
}
