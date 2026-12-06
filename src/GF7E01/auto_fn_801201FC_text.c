#include "types.h"

extern u8 lbl_802B2900[];
extern s32 lbl_80215B10[3];
extern const s32 lbl_8038A6C8;
extern const u16 lbl_8038A6CC;
extern const f32 lbl_8038A6DC;
extern const f32 lbl_8038A7B8;

extern void *fn_8003D1D4(void *, void *, int, u32);
extern void fn_8002010C(void *, int, int);
extern void fn_80014E84(void *, s16 *, u8, void *);
extern void fn_8001F4C0(void *, int);
extern void *fn_80067D2C(int, void *, int, void *, int);
extern void fn_801203DC();
extern void fn_801207D0();

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    u8 pad[0x40];
    Vec3 vec;     /* +0x40 */
    u8 pad2[4];
    s32 a;        /* +0x50 */
    s32 b;        /* +0x54 */
    s32 c;        /* +0x58 */
    u8 pad3[0xC];
    s32 f68;      /* +0x68 */
    u8 pad4[4];
    u8 flags_hi : 1;  /* +0x70 */
    u8 flags_lo : 7;
} Sub;

typedef struct {
    u32 id;         /* 0x00 */
    u16 f04;        /* 0x04 */
    u16 flags;      /* 0x06 */
    u8 pad1[0x18];  /* 0x08 */
    void (*fp20)(); /* 0x20 */
    u8 pad2[8];
    void (*fp2c)(); /* 0x2C */
    u8 pad3[4];
    u32 f34;        /* 0x34 */
    u8 pad4[8];
    Sub sub;        /* 0x40 */
    u8 pad5[0x30];  /* 0xB4 */
    s16 fE4;        /* 0xE4 */
    u8 pad7[0xA];
    f32 fF0;        /* 0xF0 */
    u8 pad8[0xC];
    s32 f100;       /* 0x100 */
    u8 pad10[4];
    f32 f108;       /* 0x108 */
    u8 pad9[0xC];
    u32 f118;       /* 0x118 */
    s32 f11C;       /* 0x11C */
} Obj;

u32 fn_801201FC(u32 arg0, Vec3 *arg1, s16 *arg2, s8 arg3) {
    Obj *o;
    Sub *sub;
    u8 *raw;
    int var;
    struct {
        s16 buf[3];                    /* +0x00 */
        u16 pad;
        struct { s32 a; u16 b; } pair; /* +0x08 */
        s32 vec[3];                    /* +0x10 */
    } st;
    u32 cond;
    f32 tx, ty, tz;

    if (arg3 > 1) {
        return 0;
    }
    o = (Obj *) fn_8003D1D4(lbl_802B2900, (void *) arg0, -1, 0x160);
    if (o != 0) {
        raw = (u8 *) o;
        sub = &o->sub;
        fn_8002010C(o, 4, 1);
        o->fF0 = lbl_8038A7B8;
        o->fp20 = fn_801203DC;
        o->fp2c = fn_801207D0;
        sub->flags_hi = (arg3 != 0);
        tx = arg1->x;
        ty = arg1->y;
        tz = arg1->z;
        sub->vec.x = tx;
        sub->vec.y = ty;
        sub->vec.z = tz;
        sub->a = arg2[0];
        sub->b = arg2[1];
        sub->c = arg2[2];
        st.buf[0] = (s16) *(s32 *) (raw + 0x90);
        st.buf[1] = (s16) *(s32 *) (raw + 0x94);
        st.buf[2] = (s16) *(s32 *) (raw + 0x98);
        fn_80014E84(sub, st.buf, *(u8 *) (raw + 0xAC), &sub->vec);
        fn_8001F4C0(o, 0x3E8);
        *(s16 *) (raw + 0xE4) = 1;
        o->flags = (u16) (o->flags & ~2);
        var = 0x2B5;
        if (arg3 == 0) {
            var = 0x2B3;
        }
        o->f34 = (u32) fn_80067D2C(var, o, 0, sub, 0x11FF);
        o->f118 = arg0;
        o->f11C = *(s32 *) arg0;
        o->f108 = lbl_8038A6DC;
        if (arg3 == 0) {
            sub->f68 = 0x1BED;
            o->f100 = 0x3555;
            st.vec[0] = lbl_80215B10[0];
            st.vec[1] = lbl_80215B10[1];
            st.vec[2] = lbl_80215B10[2];
            st.pair.a = lbl_8038A6C8;
            st.pair.b = lbl_8038A6CC;
            fn_801201FC((u32) o, (Vec3 *) st.vec, (s16 *) &st.pair, 1);
        } else {
            sub->f68 = 0x1BEF;
            o->f100 = 0x6AAA;
        }
    }
    return (u32) o;
}
