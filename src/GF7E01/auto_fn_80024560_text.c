#include "types.h"

typedef struct W {
    u8 pad00[6];
    s16 f06;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[0x0C];
    f32 f2C;
    u32 f30;
} W;

typedef struct C {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    u16 f28;
    u8 f2A;
    u8 pad2B;
} C;

extern void fn_8015E8A8();
extern f32 fn_80020510();
extern f32 fn_80061F84();
extern void fn_8015E8DC();
extern s32 fn_8002478C();
extern const f32 lbl_80387088;

s32 fn_80024560(u8 *arg0, u8 *arg1)
{
    f32 v[4] __attribute__((aligned(16)));
    C c;
    W w;
    f32 f30;
    f32 f31;
    f32 temp_f1;
    u32 temp_r6;
    u8 *var_r3;
    void *var_r12;

    fn_8015E8A8(v, arg0 + 0x10, arg0 + 4);
    f31 = fn_80020510(v, v);
    temp_f1 = *(f32 *) (arg0 + 0x1C);
    temp_r6 = *(u32 *) arg0;
    f30 = fn_80061F84(arg0 + 4, v, &w, temp_r6, 0x2810, temp_f1, f31);
    if (f30 >= lbl_80387088) {
        c = *(C *) arg0;
        fn_8015E8DC(&c.f10, v, f31 - f30);
        c.f10 = c.f10 + c.f04;
        c.f14 = c.f14 + c.f08;
        c.f18 = c.f18 + c.f0C;
    }
    if (fn_8002478C(arg0, arg1) == 0) {
        if (f30 >= lbl_80387088) {
            *(u32 *) (arg1 + 0x00) = w.f30;
            *(f32 *) (arg1 + 0x08) = w.f14;
            *(f32 *) (arg1 + 0x0C) = w.f18;
            *(f32 *) (arg1 + 0x10) = w.f1C;
            *(f32 *) (arg1 + 0x14) = w.f08;
            *(f32 *) (arg1 + 0x18) = w.f0C;
            *(f32 *) (arg1 + 0x1C) = w.f10;
            *(f32 *) (arg1 + 0x04) = (f31 - w.f2C) / f31;
            *(u8 *) (arg1 + 0x20) = (u8) w.f06;
            var_r3 = *(u8 **) arg1;
            if (var_r3 != NULL) {
                if ((*(u8 *) (var_r3 + 5) & 2) != 0) {
                    if ((u32) (*(u32 *) var_r3 + 0x10000) != 0xFFFF) {
                        var_r12 = *(void **) (var_r3 + 0xC4);
                        if (var_r12 != NULL) {
                            if (*(u16 *) (arg0 + 0x28) < 0xA8) {
                                ((void (*)(u8 *, u8 *)) var_r12)(arg0, arg1);
                            }
                        }
                    }
                }
            }
            return 1;
        }
        return 0;
    }
    return 1;
}
