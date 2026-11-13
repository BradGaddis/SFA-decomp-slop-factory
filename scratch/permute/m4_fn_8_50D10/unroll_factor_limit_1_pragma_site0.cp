#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern "C" u32 fn_801EF850(u32, u32, u32, u32, u32);
extern "C" f32 *fn_8_4E694(s32, u8 *);
extern "C" f32 *fn_8_4E378(s32, u8 *);
extern "C" u8 lbl_8_data_2B00[];
extern "C" u8 lbl_8_data_2AEC[];

typedef struct S_fn_8_50D10_1 {
    u8 pad_000[0x4];
    u32 f_004;
} S_fn_8_50D10_1;

extern "C" void fn_8_50D10(u8 *arg0, S_fn_8_50D10_1 *arg1, u8 *arg2) {
    f32 sp28[6];
    f32 sp8[8];
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
    f32 f;
    f32 t26;
    f32 t27;
    f32 t28;
    f32 t29;
    f32 t30;
    f32 t31;
    f32 *m;
    f32 *q;
    f32 *h;
    u32 r30;
    u32 v;
    u8 *obj;
    u8 *tbl;
    void *fnp;
    u8 *vt;
    void *vf;

    if (*(u32 *) (arg0 + 0xF8) != 0) {
        obj = *(u8 **) (arg0 + 0x10);
        vt = *(u8 **) obj;
        vf = *(void **) (vt + 0x10);
        v = ((u32(*)(u8 *, u32)) vf)(obj, arg1->f_004);
        r30 = fn_801EF850(v, 8, (u32) lbl_8_data_2B00, (u32) lbl_8_data_2AEC, 0);
        if (r30 != 0) {
            h = *(f32 **) (r30 + 0xC);
            if (arg2 == NULL) {
                arg2 = (u8 *) arg1;
            }
            m = fn_8_4E694((s32) arg0, arg2);
            a = *(f32 *) (arg0 + 0xC0);
            b = *(f32 *) (arg0 + 0xC8);
            c = *(f32 *) (arg0 + 0xBC);
            d = *(f32 *) (arg0 + 0xC4);
            e = *(f32 *) (arg0 + 0xCC);
            f = *(f32 *) (arg0 + 0xD0);
            t31 = (c * m[0]) + (a * m[2]);
            t30 = (c * m[1]) + (a * m[3]);
            t29 = e + ((c * m[4]) + (a * m[5]));
            t28 = (d * m[0]) + (b * m[2]);
            t27 = (d * m[1]) + (b * m[3]);
            t26 = f + ((d * m[4]) + (b * m[5]));
            q = fn_8_4E378((s32) arg0, arg2);
            sp8[0] = *(f32 *) (arg0 + 0xD4) * q[0];
            sp8[4] = (*(f32 *) (arg0 + 0xE4) * q[0]) + q[4];
            sp8[1] = *(f32 *) (arg0 + 0xD8) * q[1];
            sp8[5] = (*(f32 *) (arg0 + 0xE8) * q[1]) + q[5];
            sp8[2] = *(f32 *) (arg0 + 0xDC) * q[2];
            sp8[6] = (*(f32 *) (arg0 + 0xEC) * q[2]) + q[6];
            sp8[3] = *(f32 *) (arg0 + 0xE0) * q[3];
            sp8[7] = (*(f32 *) (arg0 + 0xF0) * q[3]) + q[7];
            sp28[0] = (t31 * h[4]) + (t30 * h[6]);
            sp28[1] = (t31 * h[5]) + (t30 * h[7]);
            sp28[2] = (t28 * h[4]) + (t27 * h[6]);
            sp28[3] = (t28 * h[5]) + (t27 * h[7]);
            sp28[4] = t29 + ((t31 * h[8]) + (t30 * h[9]));
            sp28[5] = t26 + ((t28 * h[8]) + (t27 * h[9]));
            obj = *(u8 **) (arg0 + 0xF8);
            tbl = *(u8 **) (obj + 4);
            fnp = *(void **) (tbl + 0x24);
            ((void (*)(u8 *, u32, u32, f32 *, f32 *)) fnp)(obj, *(u32 *) (arg0 + 0xF4), r30, sp28, sp8);
        }
    }
}
