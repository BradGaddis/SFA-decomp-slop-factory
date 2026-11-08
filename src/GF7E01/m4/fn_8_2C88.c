#include "types.h"

extern u8 lbl_8_data_2638[];
extern u8 lbl_8_data_2650[];
extern void fn_8_3EE4(void *, void *);
extern void fn_8_4F650(s32, u8 *, u8 *, f32);

typedef struct S {
    u8 f0;
    u8 pad1[3];
    f32 f4;
    u8 pad8[4];
    u8 *fC;
    u8 pad10[0xC0];
    u8 *fD0;
    u8 padD4[0xC];
    u8 *fE0;
    s32 fE4;
    u8 padE8[4];
    void *fEC;
    s32 fF0;
    s32 fF4;
    f32 fF8;
    u8 padFC[4];
    u8 *f100;
    s32 f104;
} S;

void fn_8_2C88(S *self, f32 dt) {
    f32 t;
    u8 *o;
    void *r;
    u8 *p;

    self->f4 = self->f4 + dt;
    if (self->f0 != 0) {
        return;
    }
    while (self->fF8 >= (f32) self->fF4) {
        self->fF0 = -1;
        if (self->fF0 != -1) {
            p = 0;
            self->f100 = p;
            self->f104 = *(s32 *) (p + 0xA0);
        }
        t = self->fF8;
        self->fF8 = t - (f32) self->fF4;
        fn_8_4F650(self->fE4, lbl_8_data_2638, lbl_8_data_2650, t);
        if (self->fF0 == -1) {
            self->fEC = 0;
        } else {
            o = self->fD0;
            r = (*(void *(**)(u8 *)) (*(u8 **) o + 0x24))(o);
            if (r != self->fEC) {
                self->fEC = r;
                fn_8_3EE4(self->fEC, self);
            }
            o = self->fEC;
            *(s32 *) (o + 0x24) = (s32) self->f100;
            *(s32 *) (o + 0x28) = self->f104;
        }
        o = self->fE0;
        if (o != 0) {
            (*(void (**)(u8 *)) (*(u8 **) (o + 4) + 0x18))(o);
        }
    }
    self->fF8 = dt * (f32) *(s32 *) (self->fC + 0x2C) + self->fF8;
}
