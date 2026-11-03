#include "types.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct { f32 m[9]; } Mtx33;
typedef struct { u8 pad[7]; u8 n; } Hdr;

typedef struct {
    u8 pad0[0x47];
    u8 f_47;
    u8 pad1[0x6C - 0x48];
    Hdr *hdr;
    u8 pad2[0x104 - 0x70];
    f32 f_11C;
    f32 f_120;
    f32 f_124;
    f32 f_128;
    f32 f_12C;
    f32 f_130;
} Obj;

extern Vec lbl_802D2700;

void fn_800D5D08(Obj *o, Vec *pos, u32 a, u32 b) {
    Vec *p = pos;
    Vec out;
    Vec v;
    f32 *ptr;

    if (p == NULL) {
        p = &lbl_802D2700;
    }
    if (a) {
        o->f_47 |= 0x80;
    } else {
        o->f_47 &= ~0x80;
    }
    if (b) {
        o->f_47 |= 1;
    } else {
        o->f_47 &= ~1;
    }
    o->f_11C = p->x;
    o->f_120 = p->y;
    o->f_124 = p->z;
    if (b) {
        Hdr *h = o->hdr;
        u8 *dst;
        Mtx33 *m;

        if (h->n != 0) {
            dst = (u8 *)o + h->n;
            dst += 0x6C;
        } else {
            dst = NULL;
        }
        m = (Mtx33 *)dst;
        v.z = o->f_11C * m->m[2] + o->f_120 * m->m[5] + o->f_124 * m->m[8];
        v.x = o->f_11C * m->m[0] + o->f_120 * m->m[3] + o->f_124 * m->m[6];
        v.y = o->f_11C * m->m[1] + o->f_120 * m->m[4] + o->f_124 * m->m[7];
        out = v;
        ptr = &out.x;
    } else {
        ptr = &o->f_11C;
    }
    o->f_128 = ptr[0];
    o->f_12C = ptr[1];
    o->f_130 = ptr[2];
}
