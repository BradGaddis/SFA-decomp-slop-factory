#include "types.h"
typedef struct Hdr { u32 f0; u32 f4; u32 f8; } Hdr;
typedef struct Obj {
    u8 pad0[4]; u32 f4; u8 pad8[4]; u32 fC; u32 f10; u32 f14; u32 f18; u32 f1C;
    u8 pad20[0xC]; u32 f2C; u32 f30; u32 f34;
} Obj;
extern u8 lbl_8_rodata_170[];
extern u8 lbl_8_rodata_17C[];
extern u8 lbl_8_rodata_190[];
extern s32 fn_8_36E0(s32 *, s32, void *);
void *fn_8_3FC8(Obj *o, u32 a1, s32 *a2, u32 a3, Hdr *h) {
    u32 end, p, q, z=0;
    u32 h0 = h->f0, h8 = h->f8, h4 = h->f4;
    u32 n0 = *a2;
    o->f4 = a1;
    o->fC = z;
    o->f10 = z;
    q = n0 + h0;
    o->f14 = z;
    o->f18 = a3;
    o->f1C = h8;
    p = o->fC;
    while (p != o->f10) p += 0x24;
    o->fC = q;
    o->f10 = q;
    o->f14 = h4;
    end = o->f10;
    o->f10 = o->fC + o->f14 * 0x24;
    p = o->f10;
    if (end > p) { while (p != end) p += 0x24; }
    o->f2C = fn_8_36E0(a2, 5, lbl_8_rodata_170);
    o->f30 = fn_8_36E0(a2, 5, lbl_8_rodata_17C);
    o->f34 = fn_8_36E0(a2, 5, lbl_8_rodata_190);
    return o;
}
