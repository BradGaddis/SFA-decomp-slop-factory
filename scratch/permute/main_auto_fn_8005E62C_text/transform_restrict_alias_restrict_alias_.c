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

void fn_8005E62C(Obj * __restrict o) {
    Obj *self = o;
    u8 out[0x80] __attribute__((aligned(16)));
    f32 v[3];
    u32 *p;
    f32 a;

    if (self->f38 != NULL && *self->f38 == self->f3C) {
        p = self->f38;
    } else {
        p = NULL;
    }
    if (p != NULL) {
        fn_80089FA4(v);
        self->f40 = self->f40 + v[0];
        self->f44 = self->f44 + v[1];
        self->f48 = self->f48 + v[2];
        fn_80106FBC(out);
        a = self->f48 / self->f54;
        if (a < lbl_80387CEC) {
            a = lbl_80387CEC;
        }
        if (self->f4C > *(f32 *)(out + 0x10)) {
            self->f40 = fn_8003C180(0, *(f32 *)(out + 0x10), self->f4C, a);
        } else if (self->f4C < *(f32 *)(out + 0xC)) {
            self->f40 = fn_8003C180(0, *(f32 *)(out + 0xC), self->f4C, a);
        }
        if (self->f44 > *(f32 *)(out + 0x14)) {
            self->f44 = fn_8003C180(0, *(f32 *)(out + 0x14), self->f50, a);
        } else if (self->f44 < *(f32 *)(out + 0x18)) {
            self->f44 = fn_8003C180(0, *(f32 *)(out + 0x18), self->f50, a);
        }
        ((Sub *)p)->f0E0 = self->f40;
        ((Sub *)p)->f0E4 = self->f44;
        ((Sub *)p)->f0E8 = self->f48;
        if (self->f48 < lbl_80387CF0) {
            fn_8003CFD0(lbl_802B2900, p);
            fn_8003CFD0(lbl_802B2900, self);
        }
    } else {
        fn_8003CFD0(lbl_802B2900, self);
    }
}
