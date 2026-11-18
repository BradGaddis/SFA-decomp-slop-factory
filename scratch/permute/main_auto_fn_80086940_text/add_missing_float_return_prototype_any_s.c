#include "types.h"

typedef struct Ent {
    /* 0x00 */ u32 unk00;
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 pad05[0x13];
    /* 0x18 */ struct Ent *next;
    /* 0x1C */ u8 pad1C[0x64];
    /* 0x80 */ f32 v[3];
    /* 0x8C */ u8 pad8C[0x52];
    /* 0xDE */ s16 fDE;
    /* 0xE0 */ u8 padE0[4];
    /* 0xE4 */ u16 fE4;
} Ent;

typedef struct Obj {
    /* 0x00 */ u8 pad00[0x3C];
    /* 0x3C */ f32 v[3];
} Obj;

extern u8 lbl_802B2900[];
extern f32 lbl_80388398;
extern f32 lbl_8038839C;
extern f32 lbl_803883A0;
extern f32 lbl_803883A4;

s32 fn_800612E4(f32 *, f32 *, s32, s32, s32, f32, f32);
s32 fn_80015AFC(s32);

u32 *fn_80086940(Obj *a, f32 radius) {
    Ent *e;
    s32 i;
    s32 n;
    s32 count;
    f32 r2;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 sc;
    f32 d2;
    f32 l2;
    f32 len;
    f32 inv;
    u32 ok;
    u32 buf[32];
    f32 vec[3];
                len = lbl_8038839C;

    r2 = radius * radius;
    count = *(s32 *)(lbl_802B2900 + 0x20) + *(s32 *)(lbl_802B2900 + 0x3C)
          + *(s32 *)(lbl_802B2900 + 0x58) + *(s32 *)(lbl_802B2900 + 0x74);
    e = *(Ent **)lbl_802B2900;
    n = 0;
    for (i = 0; i < count; i++) {
        if (e->type != 4) {
            goto next;
        }
        if (e->fE4 == 0) {
            goto next;
        }
        if (e->fDE <= 0) {
            goto next;
        }
        dy = e->v[1] - a->v[1];
        dx = e->v[0] - a->v[0];
        dz = e->v[2] - a->v[2];
        sc = dy * lbl_80388398;
        d2 = sc * sc;
        d2 += dx * dx;
        d2 += dz * dz;
        if (d2 >= r2) {
            goto next;
        }
        ok = 0;
        if (e->v != NULL) {
            vec[0] = dx;
            vec[1] = dy;
            vec[2] = dz;
            l2 = dx * dx + dy * dy + dz * dz;
            if (l2 > lbl_8038839C) {
                inv = __frsqrte(l2);
                inv = (f32)inv;
                *vec = dx * inv;
                vec[1] = dy * inv;
                vec[2] = dz * inv;
                len = l2 * inv;
            } else {
                vec[0] = lbl_8038839C;
                vec[1] = lbl_8038839C;
                vec[2] = lbl_803883A0;
            }
            /* add `extern f32 fn_800612E4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            ok = fn_800612E4(a->v, vec, 0, 0, 1, lbl_803883A4, len - lbl_803883A0) != 0;
        }
        if (ok != 0) {
            goto next;
        }
        buf[n++] = (u32)e;
        if (n >= 0x20) {
            break;
        }
    next:
        e = e->next;
    }
    if (n == 0) {
        return NULL;
    }
    return (u32 *)buf[((n * fn_80015AFC(0)) >> 8)];
}
