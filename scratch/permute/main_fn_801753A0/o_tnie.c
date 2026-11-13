#include "types.h"

extern u8 lbl_802FB050[];
extern u32 lbl_80386920;

typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u8 **table;
    /* 0x24 */ u32 unk24;
    /* 0x28 */ u32 slots[1];
} Mgr;

u32 fn_801753A0(u32 arg0, u32 arg1, u32 arg2) {
    Mgr *mgr;
    u8 *tail;
    u8 **entry;
    u32 idx;
    u8 *node;

    mgr = (Mgr *) lbl_802FB050;
    tail = entry[1];
    node = (u8 *) (mgr->slots[idx] - 0xC);
    idx = lbl_80386920;
    entry = mgr->table + arg2 * 2;
    if (tail == 0) {
        entry[0] = node;
    } else {
        *(u8 **) (tail + 4) = node;
    }
    *(u32 *) (node + 4) = 0;
    *(u32 *) (node + 0) = arg0;
    *(u32 *) (node + 8) = arg1;
    entry[1] = node;
    mgr->slots[idx] = (u32) node;
    return arg0;
}
