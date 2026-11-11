#include "types.h"

extern u8 *lbl_80386070;
u32 fn_801EFB1C(f32);

u32 fn_800AFF00(u32 arg0, u32 arg1) {
    u8 *p = (u8 *) arg0;
    u32 w;
    u32 f;

    do {
        w = *(u32 *) p;
        p += 4;
        f = w >> 16;
        if (f & 1) {
            *(f32 *) arg1 = *(f32 *) p;
            p += 4;
        }
        if (f & 2) {
            *(f32 *) (arg1 + 4) = *(f32 *) p;
            p += 4;
        }
        if (f & 4) {
            *(f32 *) (arg1 + 8) = *(f32 *) p;
            p += 4;
        }
        if (f & 8) {
            *(f32 *) (arg1 + 0xC) = *(f32 *) p;
            p += 4;
        }
        if (f & 0x10) {
            *(f32 *) (arg1 + 0x10) = *(f32 *) p;
            p += 4;
        }
        if (f & 0x20) {
            *(f32 *) (arg1 + 0x14) = *(f32 *) p;
            p += 4;
        }
        if (f & 0x40) {
            *(u16 *) (arg1 + 0x18) = *(u16 *) p;
            p += 2;
        }
        if (f & 0x80) {
            *(u16 *) (arg1 + 0x1A) = *(u16 *) p;
            p += 2;
        }
        if (f & 0x100) {
            *(u16 *) (arg1 + 0x1C) = *(u16 *) p;
            p += 2;
        }
        if (f & 0x200) {
            *(u16 *) (arg1 + 0x1E) = *(u16 *) p;
            p += 2;
        }
        if (f & 0x400) {
            *(u8 *) (arg1 + 0x20) = *p;
            p += 1;
        }
        if (f & 0x800) {
            *(u8 *) (arg1 + 0x21) = *p;
            p += 1;
        }
        if (f & 0x1000) {
            *(u8 *) (arg1 + 0x22) = *p;
            p += 1;
        }
        if (((u32) p & 3) != 0) {
            p = (u8 *) (((u32) p + 4) - ((u32) p & 3));
        }
    } while ((u16) *(u32 *) p <= fn_801EFB1C(*(f32 *) (lbl_80386070 + 0x98)));

    return (u32) (p + 4);
}
