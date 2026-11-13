#pragma ppc_unroll_factor_limit 1
#include "types.h"



extern "C" M2C_UNK memset(void *, M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u16 mask;
    u8 val;
    u8 pad;
} Entry;

extern "C" Entry lbl_80215128[8];

extern "C" const f32 lbl_803897F8;
extern "C" const f32 lbl_80389800;

extern "C" u32 fn_800EBD3C(u8 * __restrict a, u16 arg1, f32 f1, f32 f2) {
    u8 *self = a;
    u8 v;
    u8 *tbl;
    s32 i;
    s32 j;
    u32 bytes;
    s32 base;
    u32 lim;

    v = 0;
    *(u16 *)(self + 0x38) = arg1;
    if (lbl_80389800 != f1 || lbl_80389800 != f2) {
        v = 1;
    }
    self[0x3A] = v;
    if (self[0x3A] != 0) {
        *(u16 *)(self + 0x38) = *(u16 *)(self + 0x38) | 0x7B00;
    } else {
        *(u16 *)(self + 0x38) = *(u16 *)(self + 0x38) & 0xFFFFBFFF;
    }
    if (!(*(u16 *)(self + 0x38) & 0x7F00)) {
        return 0;
    }
    {
        f32 f3;
        f32 f0;

        f3 = lbl_80389800;
        if (f3 != f1) {
            f3 = lbl_803897F8 / f1;
        }
        *(f32 *)(self + 0x40) = f3;
        f0 = lbl_80389800;
        if (f0 != f2) {
            f0 = lbl_803897F8 / f2;
        }
        *(f32 *)(self + 0x44) = f0;
    }
    bytes = 0;
    for (i = 0; i < 8; i++) {
        if (*(u16 *)(self + 0x38) & lbl_80215128[i].mask) {
            bytes += lbl_80215128[i].val;
        }
    }
    lim = 0x400;
    if (*(u16 *)(self + 0xA) < 0x400) {
        lim = *(u16 *)(self + 0xA);
    }
    self[0x3B] = (u8)((lim - 0x50) / bytes);
    for (;;) {
        tbl = (u8 *)lbl_80215128;
        base = 0x50;
        for (j = 0; j < 8; j++) {
            if (*(u16 *)(self + 0x38) & ((Entry *)(tbl + j * 4))->mask) {
                self[0x48 + j] = (u8)(base >> 2);
                base = (base + (self[0x3B] * ((Entry *)(tbl + j * 4))->val + 3)) & 0xFFFFFFFC;
            } else {
                self[0x48 + j] = 0;
            }
        }
        if ((s32)base <= (s32)lim) {
            break;
        }
        self[0x3B] = self[0x3B] - 1;
    }
    self[0x3C] = 0;
    {
        u8 *p = 0;

        if (self[0x48] != 0) {
            p = self + ((self[0x48] * 4) & 0x3FC);
        }
        memset( (void *)(M2C_UNK)(p) , 0, self[0x3B]);
    }
    return self[0x3B];
}
