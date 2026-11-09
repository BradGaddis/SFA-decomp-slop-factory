#include "types.h"
extern void *memset(void *, int, u32);
extern u8 lbl_803632C0[];

s32 fn_801AAA9C(void) {
    u8 *b = lbl_803632C0;
    u32 *p;
    if (*(s32 *)b == 0) {
        memset(b + 0x298, 0, 0x20);
        memset(b + 0xd0, 0, 8);
        memset(b + 0xc8, 0, 8);
        memset(b + 0x34, 0, 8);
        memset(b + 0x2c, 0, 8);
        p = (u32 *)(b + 0x2b8);
        p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0;
        *(u32 *)(b + 0x3c) = 0;
    }
    return (*(s32 *)b)++;
}
