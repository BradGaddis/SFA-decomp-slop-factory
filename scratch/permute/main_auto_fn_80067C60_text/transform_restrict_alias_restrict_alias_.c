#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    s16 f18;
    s16 f1A;
    s16 f1C;
    s16 f1E;
    s16 f20;
    u8 pad22[2];
} Entry;

__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s16 lbl_80385D80;

s16 fn_80067C60(s32 arg0, u32 * __restrict arg1, u32 arg2, u32 arg3, u32 arg4, s16 arg5) {
    u32 *self = arg1;
    u8 *base;
    Entry *e;
    s16 idx;
    u32 p;
    u32 t;
    s16 n;

    base = (u8 *)&lbl_802B2CD0;
    if (lbl_80385D80 >= 0x200) goto fail;
    if (arg0 < 0) goto fail;
    if (arg0 >= 0x2D0) goto fail;
    p = *(u32 *)(base + 0x260 + arg0 * 4);
    if (p == 0) goto fail;
    t = *self;
    if (t == (u32)-1) goto fail;
    idx = *(s16 *)(base + 0x55A0 + lbl_80385D80 * 2);
    lbl_80385D80++;
    e = (Entry *)(base + 0xDA0 + idx * 0x24);
    e->f4 = arg2;
    e->f8 = arg3;
    e->f14 = arg4;
    e->f18 = arg0;
    e->f20++;
    e->f0 = p;
    e->fC = (u32) self;
    e->f10 = t;
    e->f1A = arg5;
    e->f1C = e->f1A;
    e->f1E = e->f1A;
    return idx;
fail:
    return -1;
}
