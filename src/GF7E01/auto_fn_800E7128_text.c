#include "types.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad0[0x20];
    void (*fn20)(void);
    u8 pad24[0x18];
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 i48;
    s32 i4C;
    f32 f50;
    f32 f54;
    Pair arr58[2];
    Pair arr68[2];
} Obj;

extern f32 lbl_803895A8;
extern const f32 lbl_803896E8;
extern const f32 lbl_80389650;
extern const f32 lbl_803896EC;
extern const f32 lbl_803895FC;
extern const f32 lbl_803896E4;
extern const f32 lbl_80389610;
extern s32 lbl_80385588;
extern s32 lbl_8038558C;
extern const u32 lbl_80389570;
extern u8 lbl_80213D60[];
extern u8 lbl_802A2B60[];

extern void fn_800E7490(void);
extern void fn_800D335C(void *, void *, s32, s32, void *, s32, s32, s32, f32);
extern void fn_800D1780(void *, s32, s32, s32, s32, s32);
extern void fn_800D1B50(void *, s32, void *, void *, s32);
extern void fn_800D1680(void *, s32, f32);
extern void fn_800D1834(void *, void *, s32);
extern s32 fn_800F287C(void *);

void fn_800E7128(Obj *arg0) {
    f32 vec[3];
    Pair st;
    Pair out1;
    Pair out2;
    Pair pa;
    Pair pb;
    Pair pc;
    Pair out3;
    Pair qa;
    Pair qb;
    Pair qc;
    Pair out4;
    Pair ra;
    Pair rb;
    Pair out5;
    Pair rc;
    Pair rd;
    s32 cfgA;
    s32 cfgB;
    u32 ret;
    f32 z;
    u8 *base;
    u8 *q1;
    u8 *q2;
    Obj *o;
    Obj *o2;
    s32 i;
    s32 i2;

    base = lbl_80213D60;
    st.a = 0;
    st.b = -1;
    arg0->fn20 = fn_800E7490;
    z = lbl_803895A8;
    arg0->f3C = z;
    arg0->f40 = z;
    arg0->f44 = z;
    arg0->i48 = 0;
    arg0->i4C = 0;
    arg0->f50 = z;
    arg0->f54 = z;
    if (lbl_802A2B60[0x13C] != 0x2D) {
        vec[0] = z;
        vec[1] = lbl_803896E8;
        vec[2] = z;
        fn_800D335C(&out1, &st.a, 0, 0x153, vec, 0, 0, 1, lbl_80389650);
    }
    if (lbl_802A2B60[0x13C] != 0x2D) {
        fn_800D335C(&out2, &st.a, 0, 0x178, NULL, 0, 0, 1, lbl_803896EC);
        pa.a = st.a;
        pa.b = st.b;
        fn_800D1780(&pa, 0xDC, 0xEF, 0xD4, 0x55, -1);
        pb.a = st.a;
        pb.b = st.b;
        fn_800D1B50(&pb, 0x13, base + 0xA8, NULL, 0);
        pc.a = st.a;
        pc.b = st.b;
        fn_800D1680(&pc, -1, lbl_803895FC);
    }
    if (lbl_802A2B60[0x13C] != 0x2D) {
        fn_800D335C(&out3, &st.a, 0, 0x178, NULL, 0, 0, 1, lbl_803896EC);
        qa.a = st.a;
        qa.b = st.b;
        fn_800D1780(&qa, 0xDC, 0xEF, 0xD4, 0x55, -1);
        qb.a = st.a;
        qb.b = st.b;
        fn_800D1B50(&qb, 3, base + 0x18C, base + 0x1B0, 0);
        qc.a = st.a;
        qc.b = st.b;
        fn_800D1680(&qc, -1, lbl_803895FC);
    }
    o = arg0;
    q1 = base + 0x48;
    q2 = base + 0x18;
    for (i = 0; i < 2; i++) {
        fn_800D335C(&out4, &o->arr58[0], 0, 0x15E, NULL, 0, 0, 1, lbl_803896E4);
        ra = o->arr58[0];
        cfgA = lbl_80385588;
        fn_800D1834(&ra, &cfgA, -1);
        rb = o->arr58[0];
        fn_800D1B50(&rb, 2, q2, q1, 0);
        q1 += 0xC;
        q2 += 0x18;
        o = (Obj *)((u8 *)o + 8);
    }
    o2 = arg0;
    q1 = base + 0x90;
    q2 = base + 0x60;
    for (i2 = 0; i2 < 2; i2++) {
        fn_800D335C(&out5, &o2->arr68[0], 0, 0x15E, NULL, 0, 0, 1, lbl_80389610);
        rc = o2->arr68[0];
        cfgB = lbl_8038558C;
        fn_800D1834(&rc, &cfgB, -1);
        rd = o2->arr68[0];
        fn_800D1B50(&rd, 2, q2, q1, 0);
        q1 += 0xC;
        q2 += 0x18;
        o2 = (Obj *)((u8 *)o2 + 8);
    }
    ret = lbl_80389570;
    fn_800F287C(&ret);
}
