#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 lbl_802B2900[];
extern f32 lbl_80387CEC;
extern const f32 lbl_80387CF0;

extern void fn_80089FA4(f32 *arg0);
extern void fn_80106FBC(void *arg0);
extern f32 fn_8003C180(s32 arg0, f32 arg1, f32 arg2, f32 arg3);
extern void fn_8003CFD0(void *arg0, void *arg1);

typedef struct {
    u8  pad00[0x38];
    u32 *f38;
    u32  f3C;
    f32  f40;
    f32  f44;
    f32  f48;
    f32  f4C;
    f32  f50;
    f32  f54;
} Obj;

typedef struct {
    u8  pad00[0xE0];
    f32 f0E0;
    f32 f0E4;
    f32 f0E8;
} Sub;

void fn_8005E62C(Obj *o) {
    u8 out[0x80] __attribute__((aligned(16)));
    f32 v[3];
    u32 *p;
    f32 a;

    if (o->f38 != NULL && *o->f38 == o->f3C) {
        p = o->f38;
    } else {
        p = NULL;
    }
    if (p != NULL) {
        fn_80089FA4(v);
        o->f40 = o->f40 + v[0];
        o->f44 = o->f44 + v[1];
        o->f48 = o->f48 + v[2];
        fn_80106FBC(out);
        a = o->f48 / o->f54;
        if (a < lbl_80387CEC) {
            a = lbl_80387CEC;
        }
        if (o->f4C > *(f32 *)(out + 0x10)) {
            o->f40 = fn_8003C180(0, *(f32 *)(out + 0x10), o->f4C, a);
        } else if (o->f4C < *(f32 *)(out + 0xC)) {
            o->f40 = fn_8003C180(0, *(f32 *)(out + 0xC), o->f4C, a);
        }
        if (o->f44 > *(f32 *)(out + 0x14)) {
            o->f44 = fn_8003C180(0, *(f32 *)(out + 0x14), o->f50, a);
        } else if (o->f44 < *(f32 *)(out + 0x18)) {
            o->f44 = fn_8003C180(0, *(f32 *)(out + 0x18), o->f50, a);
        }
        ((Sub *)p)->f0E0 = o->f40;
        ((Sub *)p)->f0E4 = o->f44;
        ((Sub *)p)->f0E8 = o->f48;
        if (o->f48 < lbl_80387CF0) {
            fn_8003CFD0(lbl_802B2900, p);
            fn_8003CFD0(lbl_802B2900, o);
        }
    } else {
        fn_8003CFD0(lbl_802B2900, o);
    }
}
