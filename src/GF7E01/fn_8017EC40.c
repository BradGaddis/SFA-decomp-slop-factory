#include "types.h"

extern u32 fn_8017C4E4(u8 *);

u32 fn_8017EC40(u8 *self, u32 key)
{
    u32 idx = fn_8017C4E4(self);
    u8 **link;
    u8 *node;
    u8 **p;
    u8 *succ;
    u32 k;

    *(u32 *)(self + 0x18) = key;
    link = (u8 **)(self + 0x20 + idx * 4);
while (node = *link, key != (k = *(u32 *)(node + 8))) {
        if (key > k) {
            link = (u8 **)node;
        } else {
            link = (u8 **)(node + 4);
        }
    }
    if (node == self + 0x10) {
        return 0;
    }
    if (*(u8 **)node == self + 0x10) {
        *link = *(u8 **)(node + 4);
    } else if (*(u8 **)(node + 4) == self + 0x10) {
        *link = *(u8 **)node;
    } else {
        p = (u8 **)(node + 4);
        while (*(u8 **)(succ = *p) != self + 0x10) {
            p = (u8 **)succ;
        }
        *p = *(u8 **)(succ + 4);
        *(u8 **)succ = *(u8 **)node;
        *(u8 **)(succ + 4) = *(u8 **)(node + 4);
        *link = succ;
    }
    *(u32 *)node = *(u32 *)(self + 4);
    *(u32 *)(self + 4) = (u32)node;
    *(u32 *)(self + 0xC) = *(u32 *)(self + 0xC) - 1;
    return 1;
}
