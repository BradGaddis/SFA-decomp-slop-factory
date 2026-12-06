#include "types.h"

typedef struct {
    f32 m[16];
} Tbl;

typedef struct {
    f32 m[9];
} Node;

typedef struct {
    u8 pad00[0x14];
    f32 f14;
    u8 pad18[0x04];
    f32 f1C;
    u8 pad20[0xA0];
    f32 axis[0x3F];
    Node *nodes;
} Obj;

extern Tbl lbl_80215650;
extern u32 lbl_80385694;
extern const f32 lbl_80389A14;
extern const f32 lbl_80389A18;
extern const f32 lbl_80389A1C;
extern const f32 lbl_80389A20;
extern const f32 lbl_80389A24;
extern const f32 lbl_80389A28;
extern const f32 lbl_80389A2C;
extern const f32 lbl_80389A30;
extern const f32 lbl_80389A34;
extern const f32 lbl_80389A38;
extern const f32 lbl_80389A3C;
extern const f32 lbl_80389A40;

extern f64 fn_801FF69C(f32);
extern f32 fn_8015F068(s32);
extern f64 __fabs(f64);

void fn_800F29EC(Obj *obj) {
    Tbl tmp = lbl_80215650;
    f32 s;
    f32 d;
    f32 w;
    f32 f;
    f32 t;
    f32 sc;
    f32 diff;
    Node *p;
    s32 i;
    s32 n;
    s32 k;
    s32 j;

    d = obj->f1C - lbl_80389A14;
    s = lbl_80389A18;
    s = d < s ? s : lbl_80389A1C;
    w = d * s;
    for (i = 0; i < 0x12; i += 3) {
        f = tmp.m[i / 3];
        t = (f32)fn_801FF69C(obj->f14 / f);
        obj->nodes[i / 3].m[0] = lbl_80389A24 *
            fn_8015F068((s32)(lbl_80389A20 * (obj->f14 - f * t) / f));
    }
    obj->nodes[6].m[0] = obj->nodes[0].m[0];
    j = 0;
    n = 0;
    for (k = 0; k < 6; k++) {
        diff = obj->nodes[j + 1].m[0] - obj->nodes[j].m[0];
        obj->nodes[j].m[3] = lbl_80389A28 * diff + obj->nodes[j].m[0];
        obj->nodes[j].m[6] = lbl_80389A2C * diff + obj->nodes[j].m[0];
        sc = w * (f32)__fabs(diff);
        obj->nodes[j].m[2] = ((f32)n - lbl_80389A30) / lbl_80389A34;
        obj->nodes[j].m[5] = ((f32)(n + 1) - lbl_80389A30) / lbl_80389A34 + sc;
        obj->nodes[j].m[8] = ((f32)(n + 2) - lbl_80389A30) / lbl_80389A34 - sc;
        n += 3;
        j++;
    }
    p = obj->nodes;
    p[6].m[2] = lbl_80389A24;
    p = obj->nodes;
    p[-1].m[6] = p[5].m[6];
    p[-1].m[7] = p[5].m[7];
    p[-1].m[8] = p[5].m[8];
    p = obj->nodes;
    p[-1].m[8] = p[-1].m[8] - lbl_80389A38;
    p = obj->nodes;
    p[6].m[3] = p[0].m[3];
    p[6].m[4] = p[0].m[4];
    p[6].m[5] = p[0].m[5];
    p = obj->nodes;
    p[6].m[5] = p[6].m[5] + lbl_80389A38;
    if (lbl_80385694 == 0) {
        n = 0;
        for (k = 0; k < 3; k++) {
            obj->axis[k * 0x15 + 0] = lbl_80389A18;
            obj->axis[k * 0x15 + 1] = lbl_80389A18;
            obj->axis[k * 0x15 + 2] = ((f32)n - lbl_80389A3C) / lbl_80389A40;
            obj->axis[k * 0x15 + 3] = lbl_80389A18;
            obj->axis[k * 0x15 + 4] = lbl_80389A18;
            obj->axis[k * 0x15 + 5] = ((f32)(n + 1) - lbl_80389A3C) / lbl_80389A40;
            obj->axis[k * 0x15 + 6] = lbl_80389A18;
            obj->axis[k * 0x15 + 7] = lbl_80389A18;
            obj->axis[k * 0x15 + 8] = ((f32)(n + 2) - lbl_80389A3C) / lbl_80389A40;
            obj->axis[k * 0x15 + 9] = lbl_80389A18;
            obj->axis[k * 0x15 + 10] = lbl_80389A18;
            obj->axis[k * 0x15 + 11] = ((f32)(n + 3) - lbl_80389A3C) / lbl_80389A40;
            obj->axis[k * 0x15 + 12] = lbl_80389A18;
            obj->axis[k * 0x15 + 13] = lbl_80389A18;
            obj->axis[k * 0x15 + 14] = ((f32)(n + 4) - lbl_80389A3C) / lbl_80389A40;
            obj->axis[k * 0x15 + 15] = lbl_80389A18;
            obj->axis[k * 0x15 + 16] = lbl_80389A18;
            obj->axis[k * 0x15 + 17] = ((f32)(n + 5) - lbl_80389A3C) / lbl_80389A40;
            obj->axis[k * 0x15 + 18] = lbl_80389A18;
            obj->axis[k * 0x15 + 19] = lbl_80389A18;
            obj->axis[k * 0x15 + 20] = ((f32)(n + 6) - lbl_80389A3C) / lbl_80389A40;
            n += 7;
        }
    }
}
