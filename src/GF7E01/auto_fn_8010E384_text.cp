#include "types.h"

extern "C" {
extern u8 *lbl_803863F0;
extern void *fn_80108CD8(s32 arg0, s32 arg1);

u32 fn_8010E384(s32 arg0, f32 *arg1) {
    u8 *base;
    u8 *p;
    s32 n;
    s32 i;
    u32 found = 0;

    base = lbl_803863F0;
    if ((arg0 < 0) || (arg0 >= 0xFF)) {
        return 0;
    }
    n = *(s32 *)(base + 0x80);
    p = base;
    for (i = 0; i < n; i++) {
        if (*(s32 *)(p + 0x104) == arg0) {
            u8 *r = (u8 *)fn_80108CD8(arg0, 0);
            found = 1;
            arg1[0] = *(f32 *)(r + 0);
            arg1[1] = *(f32 *)(r + 4);
            arg1[2] = *(f32 *)(r + 8);
            break;
        }
        p += 0x14;
    }
    return found;
}
}
