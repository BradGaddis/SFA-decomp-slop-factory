#include "types.h"

extern u32 lbl_80295B6C[];
extern u32 lbl_80295C34[];

typedef struct Obj {
    u8 pad[8];
    u32 f8;
    s32 fC;
    u8 pad2[4];
    u16 f14;
    u16 f16;
    u8 pad3[8];
    s32 f20;
    u32 f24;
    u16 f28;
    u8 pad4[2];
    u32 f2C;
    u32 f30;
    u32 f34;
} Obj;

void fn_8017F030(Obj *o)
{
    s32 m1 = -1;

    o->f8 = (u32) lbl_80295B6C;
    o->fC = m1;
    o->f14 = 0;
    o->f16 = 0;
    o->f20 = m1;
    o->f24 = 0;
    o->f28 = 0;
    o->f8 = (u32) lbl_80295C34;
    o->f2C = 0;
    o->f30 = 0;
    o->f34 = 0;
}
