#include "types.h"

extern "C" {
extern u8 *lbl_803861DC;
extern u8 *lbl_803861E0;
extern const f32 lbl_803894F0;
void fn_800D92A4(void *, s32, s32);
}

void fn_800D9D58(u8 *a) {
    u8 cond;
    u8 n;
    u32 k;
    s32 count;
    s32 i;

    if (!(a[4] & 1)) {
        return;
    }
    cond = 0;
    if (lbl_803861E0[0x70] != 0 && *(f32 *)(lbl_803861E0 + 0x6C) != lbl_803894F0) {
        cond = 1;
    }
    if (cond != 0) {
        u32 k = lbl_803861DC[0x55] + 9;
        n = a[k];
    } else {
        n = 0;
    }
    count = n + 1;
    for (i = 0; i < count; i++) {
        fn_800D92A4(a, i, count);
    }
}
