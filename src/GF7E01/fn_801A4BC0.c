#include "types.h"

void *memset(void *, int, u32);
void fn_8019E244(s32, u32, u8 *, u8 *);
__declspec(section ".data") extern u8 lbl_80350B84;

u8 *fn_801A4BC0(void)
{
    u8 *p;
    s32 n;
    u8 *q;

    p = &lbl_80350B84;
    for (n = 0; n < 16; n++) {
        if (*(s32 *)(p + 0x0) == 0) {
            break;
        }
        p += 0x3C;
    }
    if (n == 0x10) {
        return NULL;
    }
    q = &lbl_80350B84 + n * 0x3C;
    memset(q, 0, 0x3C);
    *(s32 *)(q + 0x0) = 1;
    *(s32 *)(q + 0x4) = n;
    *(s32 *)(q + 0x8) = 0;
    *(s32 *)(q + 0xC) = 0;
    fn_8019E244(0x1F4, 0xAC44, q + 0x30, q + 0x32);
    memset(q + 0x28, 0, 8);
    return q;
}
