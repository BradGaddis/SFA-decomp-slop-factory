#include "types.h"

extern "C" {

extern u8 lbl_8029B2F0[];
extern u8 lbl_802A2B60[];
extern const f32 lbl_8038839C;
extern const f32 lbl_803883E8;
extern const f32 lbl_803883EC;
extern u32 fn_80015AFC(s32);
extern u32 fn_8001DBB8(s32);

u32 fn_80087D64(u8 * __restrict arg0) {
    u8 *self = arg0;
    u8 *p;
    u32 q;
    s32 n;

    p = *(u8 **)(self + 0x38);
    switch (*(s16 *)(self + 0x54)) {
    case 0:
        n = fn_80015AFC(0) & 3;
        if (n == *(s16 *)(self + 0x4E) || n >= *(u8 *)(lbl_802A2B60 + 0x153)) {
            n = *(s16 *)(lbl_8029B2F0 + (*(s8 *)(p + 0x1FA) * 0xBC) + 0xBA);
        }
        q = fn_8001DBB8(n);
        if (q != 0) {
            *(u32 *)(self + 0x88) = q + 0x13C;
            *(f32 *)(self + 0x8C) = lbl_8038839C;
            *(f32 *)(self + 0x90) = lbl_803883E8;
            *(f32 *)(self + 0x94) = lbl_8038839C;
            *(f32 *)(self + 0x98) = lbl_803883EC;
            *(s16 *)(self + 0x54) = 2;
            *(u8 *)(self + 0x109) = 1;
            *(u32 *)(self + 0x80) = 0;
            *(u32 *)(self + 0x84) = 0xFFFFFFFF;
            if (*(u32 *)((u8 *)q + 0x10000) != 0xFFFF) {
                *(u32 *)(self + 0x80) = q;
                *(u32 *)(self + 0x84) = *(u32 *)((u8 *)q);
            }
        }
        return q;
    case 2:
        break;
    case 3:
        return (u32)self;
    }

    q = *(u32 *)(self + 0x80);
    if (q == 0 || *(u32 *)((u8 *)q) != *(u32 *)(self + 0x84)) {
        *(s16 *)(self + 0x54) = 0;
    }
    n = fn_80015AFC(0);
    if (n < 8) {
        *(s16 *)(self + 0x54) = 0;
    }
    return (u32)n;
}

}
