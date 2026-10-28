#include "types.h"

extern s32 fn_8017C50C();

u32 *fn_8017C468(u8 *self, u32 key) {
    s32 idx = fn_8017C50C(self, key);
    u32 *p;

    *(u32 *)(self + 0x18) = key;
    p = *(u32 **)(self + idx * 4 + 0x20);
    while (key != p[2]) {
        if (key > p[2]) {
            p = (u32 *)p[0];
        } else {
            p = (u32 *)p[1];
        }
    }
    if (p == (u32 *)(self + 0x10)) {
        return NULL;
    }
    return p;
}
