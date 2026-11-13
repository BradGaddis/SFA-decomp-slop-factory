#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern "C" s16 lbl_80385D80;

typedef struct {
    s16 pad0;
    u32 f04;
    void *f08;
    u8 pad1[0xC];
    s16 f18;
    s16 f1A;
    s16 pad2;
    s16 f1E;
} Entry;

extern "C" void fn_80013454(f32 *, u8 *, u32);
extern "C" void fn_80015884(f32 *, u8 *, void *);

extern "C" u32 fn_80067828(f32 arg0, f32 arg1, f32 arg2)
{
    f32 v[3];
    f32 d;
    f32 t;
    f32 r;
    s16 *cur;
    u32 *tab;
    u32 n;
    s32 i;
    Entry *e;
    u8 *q;

    cur = (s16 *) ((u8 *) &lbl_802B2CD0 + 0x55A0);
    tab = (u32 *) ((u8 *) &lbl_802B2CD0 + 0x260);
    n = 0;
    i = 0;
    while (i < lbl_80385D80) {
        e = (Entry *) ((u8 *) &lbl_802B2CD0 + 0xDA0);
        e = (Entry *) ((u8 *) e + (*cur * 0x24));
        q = (u8 *) tab[e->f18];
        if (q == NULL) {
            goto next;
        }
        if (e->f04 != 0U) {
            fn_80013454(v, q + 0x3C, e->f04);
        } else if (e->f08 != NULL) {
            fn_80015884(v,q + 0x3C,(void *)(e->f08));
        } else {
            v[0] = *(f32 *) (q + 0x3C);
            v[1] = *(f32 *) (q + 0x40);
            v[2] = *(f32 *) (q + 0x44);
        }
        *v = v[0] - arg0;
        v[2] = v[2] - arg1;
        d = v[0] * v[0];
        t = v[2] * v[2];
        d = d + t;
        r = arg2 + *(f32 *) (q + 0x48);
        if (d > r * r) {
            e->f1E = e->f1A;
            e->f1A = (s16) (e->f1A & 0xFFFFF000);
        } else {
            n += 1;
        }
    next:
        cur += 1;
        i += 1;
    }
    return n;
}
