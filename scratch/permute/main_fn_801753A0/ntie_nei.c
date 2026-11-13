#include "types.h"

extern u8 lbl_802FB050[];
extern u32 lbl_80386920;

u32 fn_801753A0(u32 arg0, u32 arg1, u32 arg2) {
    u8 *base;
    u8 *node;
    u8 *tail;
    u32 idx;
    u8 **entry;

    base = lbl_802FB050;
    node = (u8 *) (*(u32 *) (base + idx * 4 + 0x28) - 0xC);
    entry = *(u8 ***) (base + 0x20) + arg2 * 2;
    idx = lbl_80386920;
    tail = entry[1];
    if (tail == 0) {
        entry[0] = node;
    } else {
        *(u8 **) (tail + 4) = node;
    }
    *(u32 *) (node + 4) = 0;
    *(u32 *) (node + 0) = arg0;
    *(u32 *) (node + 8) = arg1;
    entry[1] = node;
    *(u32 *) (base + idx * 4 + 0x28) = (u32) node;
    return arg0;
}
