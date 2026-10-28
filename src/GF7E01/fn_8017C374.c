#include "types.h"

extern u32 fn_8017C4E4(u8 *);

void *fn_8017C374(u8 *self, u32 key)
{
    u32 idx = fn_8017C4E4(self);
    u8 *node;

    *(u32 *)(self + 0x18) = key;
    node = *(u8 **)(self + 0x20 + idx * 4);
    while (key != *(u32 *)(node + 8)) {
        if (key > *(u32 *)(node + 8)) {
            node = *(u8 **)node;
        } else {
            node = *(u8 **)(node + 4);
        }
    }
    if (node == self + 0x10) {
        return NULL;
    }
    return node;
}
