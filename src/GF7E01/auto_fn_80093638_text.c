#include "types.h"

typedef struct Node {
    f32 a;
    f32 b;
    f32 c;
    s16 x;
    s16 y;
    s16 z;
} Node;

typedef struct Entry {
    u8 pad_00[0xA];
    s16 flags;
} Entry;

typedef struct Src {
    Entry *unk0;
    s16 count;
    s16 idxA;
    s16 idxB;
    s16 kind;
    s16 idxC;
    u8 pad_0E[2];
    f32 t;
    u8 pad_14[4];
    f32 v18;
    f32 v1C;
} Src;

typedef struct Local {
    s16 x;
    s16 y;
    s16 z;
    f32 a;
    f32 b;
    f32 c;
} Local;

extern u32 lbl_802C9640[];
extern Node lbl_802CBFF0[];
extern Node lbl_802CC4F0[];
extern const f32 lbl_8038864C;
extern const f32 lbl_80388658;

void fn_80092630(Node *dst, s32 kind, s16 count, f32 v);
u32 fn_800139B8();
u32 fn_800134B4();
u32 fn_8001475C();

s32 fn_80093638(u8 *arg0) {
    Src *o = (Src *) arg0;
    Node *dst;
    Node *src;
    Entry *e;
    s16 kind;
    s16 i;
    s16 cnt;
    f32 t;
    u32 res;

    if (!arg0) {
        return -1;
    }

    kind = o->kind;
    if (lbl_802C9640[kind] == 0) {
        return -1;
    }

    t = o->t;
    if (t < lbl_80388658 || t >= lbl_8038864C) {
        fn_80092630(lbl_802CBFF0, kind, o->count, o->v18);

        if (o->idxA >= 0) {
            e = o->unk0 + o->idxA;
            if (!(e->flags & 1)) {
                lbl_802CBFF0[0].a = lbl_80388658;
                lbl_802CBFF0[0].b = lbl_80388658;
                lbl_802CBFF0[0].c = lbl_80388658;
            }
            e = o->unk0 + o->idxA;
            if (!(e->flags & 2)) {
                lbl_802CBFF0[0].x = 0;
                lbl_802CBFF0[0].y = 0;
                lbl_802CBFF0[0].z = 0;
            }
        }
    } else {
        fn_80092630(lbl_802CC4F0, kind, o->count, o->v18);
        src = lbl_802CC4F0 + 64;
        fn_80092630(src, o->idxC, o->count, o->v1C);

        if (o->idxA >= 0) {
            e = o->unk0 + o->idxA;
            if (!(e->flags & 1)) {
                lbl_802CC4F0[0].a = lbl_80388658;
                lbl_802CC4F0[0].b = lbl_80388658;
                lbl_802CC4F0[0].c = lbl_80388658;
            }
            e = o->unk0 + o->idxA;
            if (!(e->flags & 2)) {
                lbl_802CC4F0[0].x = 0;
                lbl_802CC4F0[0].y = 0;
                lbl_802CC4F0[0].z = 0;
            }
        }
        if (o->idxB >= 0) {
            e = o->unk0 + o->idxB;
            if (!(e->flags & 1)) {
                src->a = lbl_80388658;
                src->b = lbl_80388658;
                src->c = lbl_80388658;
            }
            e = o->unk0 + o->idxB;
            if (!(e->flags & 2)) {
                src->x = 0;
                src->y = 0;
                src->z = 0;
            }
        }

        {
        f32 t2;
        f32 u;
        dst = lbl_802CBFF0;
        cnt = o->count;
        t2 = o->t;
        u = lbl_8038864C - t2;
        for (i = 0; i < cnt; i++) {
            s16 sx = src->x + 0x8000;
            s16 ny = 0x8000 - src->y;
            s16 sz = src->z + 0x8000;
            s16 ax = dst->x - src->x;
            s16 ay = dst->y - src->y;
            s16 az = dst->z - src->z;
            s16 bx = dst->x - sx;
            s16 by = dst->y - ny;
            s16 bz = dst->z - sz;

            dst->a = src->a * u + lbl_802CC4F0[0].a * t2;
            dst->b = src->b * u + lbl_802CC4F0[0].b * t2;
            dst->c = src->c * u + lbl_802CC4F0[0].c * t2;

            if ((u32)(ax * ax + ay * ay + az * az) >= (u32)(bx * bx + by * by + bz * bz)) {
                dst->x = (s16)((f32)bx * t2 + sx);
                dst->y = (s16)((f32)by * t2 + ny);
                dst->z = (s16)((f32)bz * t2 + sz);
            } else {
                dst->x = (s16)((f32)ax * t2 + src->x);
                dst->y = (s16)((f32)ay * t2 + src->y);
                dst->z = (s16)((f32)az * t2 + src->z);
            }
            src++;
            dst++;
        }
        }
    }

    {
        Node *s = lbl_802CBFF0;
        u8 *p = arg0;
        s32 n = 0;

        while (n < o->count) {
            Local tmp;
            tmp.a = s->a;
            tmp.b = s->b;
            tmp.c = s->c;
            tmp.x = s->x;
            tmp.y = s->y;
            tmp.z = s->z;
            fn_800139B8(p + 0xDC8, &tmp.x, 0, &tmp.a);
            if ((s8) p[n + 0x24] >= 0) {
                res = fn_800134B4(p + 0x708, p + 0xDC8, p + 0x708 + n * 0x30);
            } else {
                res = fn_8001475C(p + 0x708, p + 0xDC8);
            }
            s++;
            n++;
        }
    }
    return res;
}
