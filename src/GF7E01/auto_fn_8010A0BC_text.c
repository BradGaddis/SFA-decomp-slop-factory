#include "types.h"

typedef struct {
    f32 x;
    f32 y;
} Vec2;

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Ent20;

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1[4];
    f32 w;
    f32 v;
    f32 u;
    u8 pad2[4];
    u32 h;
} Ent40;

typedef struct {
    u8 pad00[0x40];
    f32 f40[8];
    f32 f60;
    f32 f64;
    u8 pad68[0x14];
    f32 f7C;
    u8 pad80[0x14];
    s32 n94;
    u8 pad98[8];
    f32 fA0;
    f32 fA4;
} Obj;

typedef struct {
    u8 pad0[0x13C];
    u8 idx;
    u8 pad1[0xD];
    u16 flags;
} Glo;

extern Glo lbl_802A2B60;
extern Vec2 lbl_8025EC50[44];
extern f32 lbl_8025EDB0[5][12];
extern Ent20 lbl_802DC610[32];
extern Ent40 lbl_802DCA10[4];
extern s32 lbl_80385B14;

extern const f32 lbl_8038A09C;
extern const f32 lbl_8038A0A0;
extern const f32 lbl_8038A0A4;
extern const f32 lbl_8038A0A8;
extern const f32 lbl_8038A0AC;
extern const f32 lbl_8038A0B0;
extern const f32 lbl_8038A0B4;
extern const f32 lbl_8038A0B8;
extern const f32 lbl_8038A0BC;
extern const f32 lbl_8038A0C0;
extern const f32 lbl_8038A0C4;

extern void fn_8001DA20(s32, void *);
extern void fn_800FADE0(f32 *, s32, char *, f32, f32, f32, f32, f32);
extern void fn_800FAF2C(f32 *, f32 *, f32 *, f32 *);
extern void fn_8015D1C4(void);
extern void fn_8015E8A8(void *, void *, Ent20 *);
extern void fn_8015EB54(f32 *, Ent20 *);
extern f32 fn_8015ECE4(void *);
extern void fn_8016F89C(f32 *);
extern void fn_80171A34(f32 *, s32, u32, s32);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

void fn_8010A0BC(Obj *obj) {
    Vec4 v __attribute__((aligned(16)));
    Ent20 *e;
    Ent40 *q;
    f32 fx;
    f32 fy;
    f32 fz;
    f32 fw;
    f32 ft;
    f32 fprod;
    f32 f30;
    char *msg;
    s32 i;
    s32 j;

    s32 n = lbl_80385B14;
    if (lbl_802A2B60.flags & 0x10) {
        return;
    }
    if (n > 4) {
        return;
    }
    obj->fA0 = lbl_8025EC50[lbl_802A2B60.idx].x;
    obj->fA4 = lbl_8025EC50[lbl_802A2B60.idx].y;
    for (e = lbl_802DC610, i = 0; i < obj->n94; e++, i++) {
        fn_8001DA20(0, &v);
        fn_8015E8A8(&v, &v, e);
        f30 = fn_8015ECE4(&v);
        fn_8015D1C4();
        fn_8015EB54(&e->x, e);
        if (e->z < lbl_8038A0A4) {
            if (f30 < obj->fA4) {
                if (f30 > obj->fA0) {
                    if (lbl_802A2B60.idx == 0xD || lbl_802A2B60.idx == 0x15) {
                        msg = (char *)0x100037EA;
                    } else {
                        msg = (char *)0x10002D58;
                    }
                    fn_800FADE0(obj->f40, 2, msg, e->x - lbl_8038A0A8,
                                lbl_8038A0A8 + e->y, lbl_8038A0AC,
                                lbl_8038A09C, lbl_8038A0A0);
                    fn_800FAF2C(&obj->f40[0], &obj->f40[1], &obj->f60,
                                &obj->f64);
                    fn_8016F89C(obj->f40);
                    fx = lbl_8038A0B4 + e->x;
                    fy = lbl_8038A0B8 + e->y;
                    fz = lbl_8038A0AC + e->z;
                    fprod = lbl_8038A0B0 * e->w;
                    fw = fx + fprod;
                    ft = lbl_8038A0BC + fy;
                    lbl_8025EDB0[0][0] = fx;
                    lbl_8025EDB0[0][1] = fy;
                    lbl_8025EDB0[0][2] = fz;
                    lbl_8025EDB0[1][0] = fw;
                    lbl_8025EDB0[1][1] = fy;
                    lbl_8025EDB0[1][2] = fz;
                    lbl_8025EDB0[2][0] = fw;
                    lbl_8025EDB0[2][1] = ft;
                    lbl_8025EDB0[2][2] = fz;
                    lbl_8025EDB0[3][0] = fx;
                    lbl_8025EDB0[3][1] = ft;
                    lbl_8025EDB0[3][2] = fz;
                    lbl_8025EDB0[4][0] = fx;
                    lbl_8025EDB0[4][1] = fy;
                    lbl_8025EDB0[4][2] = fz;
                    fn_80171A34(&lbl_8025EDB0[0][0], 5, 0x10000EC4, 4);
                }
            }
        }
    }
    i = 0;
    e = (Ent20 *)lbl_802DCA10;
    do {
        q = (Ent40 *)e;
        if (q->h != 0) {
            fn_8015D1C4();
            fn_8015EB54(&q->x, (Ent20 *)q);
            if (q->z < lbl_8038A0A4) {
                fn_800FADE0(obj->f40, 4, (char *)0x100037F6, q->x, q->y,
                            lbl_8038A0AC, lbl_8038A0C0, lbl_8038A0C4);
                obj->f60 = q->w;
                obj->f64 = q->v;
                obj->f7C = q->u;
                fn_8016F89C(obj->f40);
            }
        }
        i++;
        e += 2;
    } while (i < 4);
}
