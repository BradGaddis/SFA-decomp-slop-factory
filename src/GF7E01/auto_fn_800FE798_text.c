#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad0[0x8];
    void *owner;
    u8 pad1[0x12];
    s16 f_2A;
    u8 pad2[0x8];
    s16 f_34;
} Entry;

extern Entry lbl_802D94D0[];
s16 fn_800FE83C(void *, s32, f32, f32, f32);

void fn_800FE798(s32 idx, void *arg1, f32 x, f32 y, f32 z) {
    Entry *e;
    s32 tbl[4] = { 7, 8, 9, 10 };
    if (idx < 0 || idx >= 4) {
        return;
    }
    e = &lbl_802D94D0[idx];
    e->x = x;
    e->y = y;
    e->z = z;
    e->owner = arg1;
    e->f_34 = fn_800FE83C(arg1, tbl[idx], x, y, z);
    e->f_2A = 0;
}
