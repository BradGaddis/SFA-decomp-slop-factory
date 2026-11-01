#include "types.h"

typedef struct {
    u8 pad0[0x34];
    s32 f_34;
    u8 pad1[0x40 - 0x38];
    f32 f_40;
    u8 pad2[0x80 - 0x44];
    f32 f_80;
    u8 pad3[0x90 - 0x84];
    u32 f_90;
    u32 f_94;
    u32 f_98;
    u8 pad4[0xAC - 0x9C];
    u8 f_AC;
    u8 pad5[0xB1 - 0xAD];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad6[0xC0 - 0xB2];
} Item;

typedef struct {
    u8 pad0[0xC0];
    Item *arr;
    s8 f_C4;
} Obj;

void fn_801216F8(Obj *o) {
    Item *p;
    s32 i;
    u16 buf[3];

    if (o->f_C4 < 0) {
        return;
    }
    p = o->arr;
    for (i = 0; i < o->f_C4; i++, p++) {
        buf[0] = p->f_90;
        buf[1] = p->f_94;
        buf[2] = p->f_98;
        fn_80014E84(&p->f_40, buf, p->f_AC, &p->f_80);
        if (p->b5) {
            if (p->f_34 >= 0) {
                fn_800679D4(p->f_34);
            }
        } else {
            if (p->f_34 >= 0) {
                fn_80067A14(p->f_34);
            }
        }
    }
}
