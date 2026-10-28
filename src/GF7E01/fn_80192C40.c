#include "types.h"

typedef struct {
    u8 pad0[4];
    u32 field04;
    u8 pad1[8];
    u32 field10;
    u8 pad2[0x54];
} Item;

typedef struct {
    u8 pad0[0x18];
    u32 idx;
} Arg;

__declspec(section ".data") extern Item lbl_80333EE8[];
extern u32 lbl_80386B40;

void fn_80192C40(Arg *arg0, u32 arg1) {
    Item *p;
    if (lbl_80386B40 == 3U) {
        return;
    }
    p = &lbl_80333EE8[arg0->idx];
    p->field10 = arg1;
    p->field04 |= 0x40000000;
}
