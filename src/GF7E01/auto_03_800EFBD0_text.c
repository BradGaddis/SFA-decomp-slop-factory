#include "types.h"

typedef struct Obj {
    u8 pad[0x10];
    f32 f10;
    f32 f14;
    f32 f18;
    u8 f1C[4];
    u8 f20;
    u8 f21;
} Obj;

extern const f32 lbl_80389914;
extern const f32 lbl_803898F0;

void fn_800EFBD0(Obj *o, u8 a, f32 x, f32 y)
{
    o->f14 = x;
    o->f21 = a;
    o->f18 = y * lbl_80389914;
    o->f10 = lbl_803898F0;
    o->f20 = 0xFF;
}
